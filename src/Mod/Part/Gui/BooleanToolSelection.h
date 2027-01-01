// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <algorithm>
#include <iterator>

#include <App/Document.h>
#include <App/DocumentObserver.h>
#include <App/Link.h>
#include <Base/Tools.h>
#include <Gui/Command.h>
#include <Gui/Selection/Selection.h>
#include <Mod/Part/App/PartFeature.h>

namespace PartGui
{
inline App::SubObjectT getBooleanArrayOccurrence(App::DocumentObject* root, const char* subname)
{
    if (!root) {
        return {};
    }
    if (auto* element = freecad_cast<App::LinkElement*>(root)) {
        if (auto* array = element->getLinkGroup()) {
            const auto& elements = array->ElementList.getValues();
            const auto it = std::ranges::find(elements, element);
            const auto index = std::distance(elements.begin(), it);
            return {array, (std::to_string(index) + ".").c_str()};
        }
    }
    if (!subname || !*subname) {
        return {};
    }
    std::vector<int> offsets;
    const auto path = root->getSubObjectList(subname, &offsets);
    for (std::size_t i = 0; i < path.size(); ++i) {
        auto* array = freecad_cast<App::Link*>(path[i]);
        if (array && array->ElementCount.getValue() > 0) {
            const int index = array->getElementIndex(subname + offsets[i]);
            if (index >= 0) {
                // Store the index rather than the generated object's name, which can disappear.
                const auto occurrence = std::string(subname, offsets[i]) + std::to_string(index)
                    + ".";
                return {root, occurrence.c_str()};
            }
        }
    }
    return {};
}

inline std::vector<App::SubObjectT> getBooleanOperands()
{
    std::vector<App::SubObjectT> operands;
    for (const auto& item : Gui::Selection().getSelection(nullptr, Gui::ResolveMode::NoResolve)) {
        auto operand = getBooleanArrayOccurrence(item.pObject, item.SubName);
        if (!operand.getObject()) {
            operand = item.pResolvedObject;
        }
        if (operand.getObject() && std::ranges::find(operands, operand) == operands.end()) {
            operands.push_back(std::move(operand));
        }
    }
    return operands;
}

inline TopoDS_Shape getBooleanOperandShape(const App::SubObjectT& operand)
{
    return Part::Feature::getShape(
        operand.getObject(),
        Part::ShapeOption::ResolveLink | Part::ShapeOption::Transform,
        operand.getSubName().c_str()
    );
}

inline App::DocumentObject* makeBooleanOperand(const App::SubObjectT& operand)
{
    auto* object = operand.getObject();
    if (!operand.hasSubObject()) {
        return object;
    }
    const auto name = object->getDocument()->getUniqueObjectName("ArrayOccurrence");
    FCMD_OBJ_CMD(object, "Document.addObject('App::Link', '" << name << "')");
    auto* link = object->getDocument()->getObject(name.c_str());
    FCMD_OBJ_CMD(link, "LinkTransform = True");
    FCMD_OBJ_CMD(
        link,
        "setLink(" << Gui::Command::getObjectCmd(object) << ", "
                   << Base::Tools::quoted(operand.getSubName()) << ")"
    );
    return link;
}

inline bool matchesBooleanOccurrence(const App::DocumentObject* tool, const App::SubObjectT& operand)
{
    const auto* link = freecad_cast<const App::Link*>(tool);
    if (!link || link->LinkedObject.getValue() != operand.getObject()) {
        return false;
    }
    const auto& subnames = link->LinkedObject.getSubValues();
    return subnames.size() == 1 && subnames.front() == operand.getSubName();
}
}  // namespace PartGui
