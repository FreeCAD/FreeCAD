// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PointPatternExtension.h"

#include <vector>

#include <BRep_Tool.hxx>
#include <Precision.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Vertex.hxx>
#include <gp_Trsf.hxx>

#include <Base/Exception.h>
#include <algorithm>
#include <App/GeoFeature.h>
#include <Mod/Part/App/Converter.h>

#include "LinkArray.h"
#include "PartFeature.h"
#include "TopoShape.h"

using namespace Part;

EXTENSION_PROPERTY_SOURCE(Part::PointPatternExtension, Part::PatternReferenceExtension)

PointPatternExtension::PointPatternExtension()
{
    initExtensionType(PointPatternExtension::getExtensionClassTypeId());
    EXTENSION_ADD_PROPERTY_TYPE(
        PointObject,
        (nullptr),
        "PointPattern",
        App::Prop_None,
        "Sketch or shape object whose vertices define the pattern positions."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        DistanceBasedIndex,
        (false),
        "PointPattern",
        App::Prop_None,
        "Orders points by increasing distance to the coordinate origin."
    );
    updatePropertyStatus();
}

bool PointPatternExtension::identityTransformSuppressed() const
{
    return true;
}

std::optional<PatternReferenceExtension::Positions> PointPatternExtension::getReferencePositions() const
{
    if (!PointObject.getValue()) {
        return std::nullopt;
    }
    Positions positions;
    evaluatePattern(&positions);
    return positions;
}

std::list<gp_Trsf> PointPatternExtension::calculateTransformations() const
{
    return evaluatePattern(nullptr);
}

std::list<gp_Trsf> PointPatternExtension::evaluatePattern(Positions* positions) const
{
    if (!PointObject.getValue()) {
        return {};
    }

    auto* feature = freecad_cast<Part::Feature*>(PointObject.getValue());
    if (!feature) {
        throw Base::TypeError("Point object must reference an object with a shape");
    }

    const Part::TopoShape shape = feature->Shape.getShape();
    if (shape.isNull()) {
        throw Base::ValueError("Point object shape is empty");
    }

    // Vertex positions already include the point object's local Placement so only the object's
    // parent transform needs to be applied
    const Base::Placement pointParentGlobal = feature->globalPlacement()
        * feature->Placement.getValue().inverse();

    const auto* target = getExtendedObject();
    Base::Placement targetGlobal = App::GeoFeature::getGlobalPlacement(target);
    // Link arrays apply their own placement to the generated elements.
    if (const auto* array = freecad_cast<const Part::LinkArray*>(target)) {
        targetGlobal = targetGlobal * array->Placement.getValue().inverse();
    }

    const gp_Trsf pointToTarget = Base::convertTo<gp_Trsf>(targetGlobal.inverse() * pointParentGlobal);

    std::vector<gp_Pnt> points;
    for (const auto& vertexShape : shape.getSubShapes(TopAbs_VERTEX)) {
        gp_Pnt point = BRep_Tool::Pnt(TopoDS::Vertex(vertexShape));

        point.Transform(pointToTarget);

        bool duplicate = false;
        for (const auto& existing : points) {
            if (point.Distance(existing) <= Precision::Confusion()) {
                duplicate = true;
                break;
            }
        }

        if (!duplicate) {
            points.push_back(point);
        }
    }

    if (points.empty()) {
        throw Base::ValueError("Point object does not contain vertices");
    }

    const gp_Pnt coordinateOrigin(0.0, 0.0, 0.0);

    if (DistanceBasedIndex.getValue()) {
        std::stable_sort(
            points.begin(),
            points.end(),
            [&coordinateOrigin](const gp_Pnt& a, const gp_Pnt& b) {
                return a.SquareDistance(coordinateOrigin) < b.SquareDistance(coordinateOrigin);
            }
        );
    }

    const bool relative = RelativeToFirst.getValue();

    const auto originIndex = relative
        ? ((OriginPointIndex.getValue() % points.size()) + points.size()) % points.size()
        : 0;

    const gp_Pnt origin = relative ? points[static_cast<std::size_t>(originIndex)] : coordinateOrigin;

    const auto reference = referencePoint(targetGlobal);
    if (positions) {
        positions->reference = Base::convertTo<Base::Vector3d>(reference.value_or(coordinateOrigin));
        positions->target = Base::convertTo<Base::Vector3d>(points[originIndex]);
        return {};
    }

    std::list<gp_Trsf> transformations;

    // Place the source reference at the identity target before applying relative offsets.
    const gp_Vec offset = reference ? gp_Vec(*reference, origin) : gp_Vec(0, 0, 0);
    for (const auto& point : points) {
        gp_Trsf transform;
        transform.SetTranslation(offset + gp_Vec(origin, point));
        transformations.push_back(transform);
    }

    return transformations;
}

short PointPatternExtension::extensionMustExecute()
{
    return PointObject.isTouched() || DistanceBasedIndex.isTouched()
        || PatternReferenceExtension::extensionMustExecute();
}

void PointPatternExtension::extensionOnChanged(const App::Property* prop)
{
    if (prop == &RelativeToFirst) {
        updatePropertyStatus();
    }
    PatternReferenceExtension::extensionOnChanged(prop);
}

void PointPatternExtension::updatePropertyStatus()
{
    OriginPointIndex.setStatus(App::Property::Hidden, !RelativeToFirst.getValue());
    DistanceBasedIndex.setStatus(App::Property::Hidden, !RelativeToFirst.getValue());
}
