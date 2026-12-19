// SPDX-License-Identifier: LGPL-2.1-or-later

#include "VertexCoordinateExpression.h"

#include <cctype>
#include <functional>
#include <regex>

#include <QCoreApplication>

#include <App/ExpressionParser.h>
#include <App/GeoFeature.h>
#include <App/PropertyGeo.h>
#include <Base/Exception.h>

namespace
{
const std::regex indexedCoordinate(R"((.+)\.Shape\.(Vertex[1-9][0-9]*)\.([XYZ]))");
const std::regex mappedCoordinate(R"((.+)\.<<[^>]+>>\._shape\.Point\.([xyz]))");
const std::regex vertexIndex(R"(Vertex[1-9][0-9]*)");

bool isPlacementCoordinate(const App::ObjectIdentifier& path)
{
    const auto* property = path.getProperty();
    if (!freecad_cast<const App::PropertyPlacement*>(property)) {
        return false;
    }
    const auto suffix = path.getSubPathStr();
    return suffix == ".Base.x" || suffix == ".Base.y" || suffix == ".Base.z";
}

const App::GeoFeature* localGeometry(const App::ObjectIdentifier& source)
{
    const auto* object = freecad_cast<const App::GeoFeature*>(source.getDocumentObject());
    const auto* owner = source.getOwner();
    if (object && owner && object->getDocument() == owner->getDocument()
        && object->getPropertyOfGeometry()) {
        return object;
    }
    return nullptr;
}

std::string mappedPath(const std::string& object, const std::string& element, char axis)
{
    return object + ".<<" + element + ">>._shape.Point." + axis;
}

class VisitVariables: public App::ExpressionVisitor
{
public:
    explicit VisitVariables(std::function<void(App::VariableExpression&)> callback)
        : callback(std::move(callback))
    {}

    void visit(App::Expression& expression) override
    {
        if (auto* variable = freecad_cast<App::VariableExpression*>(&expression)) {
            callback(*variable);
        }
    }

private:
    std::function<void(App::VariableExpression&)> callback;
};

[[noreturn]] void reportMissingVertex()
{
    THROWMT(
        Base::RuntimeError,
        QT_TRANSLATE_NOOP("Exceptions", "The referenced vertex is no longer available")
    );
}
}  // namespace

std::string Gui::displayVertexCoordinates(
    const App::Expression& expression,
    const App::ObjectIdentifier& target,
    VertexCoordinateAliases* aliases
)
{
    if (!isPlacementCoordinate(target)) {
        return expression.toString();
    }

    auto display = expression.copy();
    VertexCoordinateAliases references;
    VisitVariables collectIndexed([&](App::VariableExpression& variable) {
        const auto text = variable.getPath().toString();
        if (std::regex_match(text, indexedCoordinate)) {
            references.try_emplace(text);
        }
    });
    display->visit(collectIndexed);

    VisitVariables shorten([&](App::VariableExpression& variable) {
        const auto source = variable.getPath();
        const auto text = source.toString();
        std::smatch match;
        if (!std::regex_match(text, match, mappedCoordinate)) {
            return;
        }
        try {
            const auto* geometry = localGeometry(source);
            if (!geometry) {
                return;
            }
            const auto element = geometry->getElementName(source.getSubObjectName(true).c_str());
            if (element.newName.empty() || !std::regex_match(element.oldName, vertexIndex)) {
                return;
            }

            const auto indexed = match[1].str() + ".Shape." + element.oldName + "."
                + static_cast<char>(std::toupper(*match[2].first));
            if (const auto it = references.find(indexed); it != references.end()
                && (it->second.objectId != geometry->getID()
                    || it->second.mappedName != element.newName)) {
                return;
            }
            const auto view = App::ObjectIdentifier::parse(source.getOwner(), indexed);
            if (view.getDocumentObject() == geometry
                && view.getProperty() == geometry->getPropertyOfGeometry()
                && App::isAnyEqual(source.getValue(), view.getValue())) {
                references.try_emplace(
                    indexed,
                    VertexCoordinateAlias {geometry->getID(), element.newName}
                );
                variable.setPath(view);
            }
        }
        catch (const Base::Exception&) {
            // An unresolved reference retains its original spelling in the editor.
        }
    });
    display->visit(shorten);
    if (aliases) {
        *aliases = std::move(references);
    }
    return display->toString();
}

void Gui::bindVertexCoordinates(
    App::Expression& expression,
    const App::ObjectIdentifier& target,
    const VertexCoordinateAliases& aliases
)
{
    if (!isPlacementCoordinate(target)) {
        return;
    }

    VisitVariables bind([&](App::VariableExpression& variable) {
        const auto source = variable.getPath();
        const auto text = source.toString();
        std::smatch match;
        if (!std::regex_match(text, match, indexedCoordinate)) {
            return;
        }
        const auto previous = aliases.find(text);
        const bool existing = previous != aliases.end();
        if (existing && previous->second.mappedName.empty()) {
            return;
        }
        try {
            const auto* geometry = localGeometry(source);
            if (existing && (!geometry || geometry->getID() != previous->second.objectId)) {
                reportMissingVertex();
            }
            if (!geometry || source.getProperty() != geometry->getPropertyOfGeometry()) {
                return;
            }
            const auto lookupName = existing ? previous->second.mappedName : match[2].str();
            const auto element = geometry->getElementName(lookupName.c_str());
            if (element.newName.empty() || !std::regex_match(element.oldName, vertexIndex)) {
                if (existing) {
                    reportMissingVertex();
                }
                return;
            }

            const auto mapped = mappedPath(
                match[1].str(),
                element.oldName,
                static_cast<char>(std::tolower(*match[3].first))
            );
            const auto reference = App::ObjectIdentifier::parse(source.getOwner(), mapped);
            if (existing || App::isAnyEqual(source.getValue(), reference.getValue())) {
                variable.setPath(reference);
            }
        }
        catch (const Base::Exception&) {
            if (existing) {
                throw;
            }
            // Some geometry exposes coordinates but does not support mapped expressions.
        }
    });
    expression.visit(bind);
}
