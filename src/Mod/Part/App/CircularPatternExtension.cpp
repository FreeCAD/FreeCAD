// SPDX-License-Identifier: LGPL-2.1-or-later

#include "CircularPatternExtension.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>

#include <BRepAdaptor_Curve.hxx>
#include <gp_Ax1.hxx>
#include <gp_Dir.hxx>
#include <gp_Vec.hxx>
#include <Precision.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>

#include <App/Datums.h>
#include <App/DocumentObject.h>
#include <App/GeoFeature.h>
#include <Base/Axis.h>
#include <Base/Exception.h>
#include <Base/Placement.h>

#include "Part2DObject.h"
#include "PartFeature.h"
#include "PatternConstants.h"
#include "TopoShape.h"
#include "Tools.h"
#include "BaseGeometry.h"

using namespace Part;

std::optional<gp_Ax2> Part::getAxis(
    const App::PropertyLinkSub& property,
    const App::DocumentObject* extendedObject
)
{
    App::DocumentObject* reference = property.getValue();
    const auto subnames = property.getSubValues();
    const std::string subname = subnames.empty() ? std::string() : subnames.front();

    if (!reference) {
        if (subname == "X_Axis") {
            return BaseGeometry::X_AXIS;
        }
        if (subname == "Y_Axis") {
            return BaseGeometry::Y_AXIS;
        }
        if (subname == "Z_Axis") {
            return BaseGeometry::Z_AXIS;
        }
        return std::nullopt;
    }

    gp_Pnt base;
    gp_Dir direction;

    if (auto* sketch = freecad_cast<Part::Part2DObject*>(reference); sketch
        && (subname.empty() || subname == "H_Axis" || subname == "V_Axis" || subname == "N_Axis")) {
        Base::Axis axis;

        if (subname == "H_Axis") {
            axis = sketch->getAxis(Part::Part2DObject::H_Axis);
        }
        else if (subname == "V_Axis") {
            axis = sketch->getAxis(Part::Part2DObject::V_Axis);
        }
        else {
            axis = sketch->getAxis(Part::Part2DObject::N_Axis);
        }

        axis *= sketch->Placement.getValue();

        base = Base::convertTo<gp_Pnt>(axis.getBase());
        direction = Base::convertTo<gp_Dir>(axis.getDirection());
    }
    else if (auto* line = freecad_cast<App::Line*>(reference)) {
        base = Base::convertTo<gp_Pnt>(line->getBasePoint());
        direction = Base::convertTo<gp_Dir>(line->getDirection());
    }
    else if (auto* feature = freecad_cast<Part::Feature*>(reference)) {
        TopoDS_Edge edge = TopoDS::Edge(feature->Shape.getShape().getSubShape(subname.c_str()));

        BRepAdaptor_Curve curve(edge);

        if (curve.GetType() == GeomAbs_Line) {
            base = curve.Line().Location();
            direction = curve.Line().Direction();
        }
        else if (curve.GetType() == GeomAbs_Circle) {
            base = curve.Circle().Location();
            direction = curve.Circle().Axis().Direction();
        }
        else {
            throw Base::TypeError(
                "Rotation edge must be a straight line, circle "
                "or arc of circle"
            );
        }
    }
    else {
        throw Base::TypeError("Axis reference must be edge of a feature or datum line");
    }

    Base::Placement placement;

    if (auto* object = extendedObject) {
        if (auto* property = object->getPropertyByName<App::PropertyPlacement>("Placement")) {
            placement = property->getValue();
        }
    }

    const Base::Placement inversePlacement = placement.inverse();

    Base::Vector3d rotationAxis;
    double angle;
    inversePlacement.getRotation().getValue(rotationAxis, angle);

    gp_Trsf inverse;
    inverse.SetRotation(gp_Ax1(gp_Pnt(), Base::convertTo<gp_Dir>(rotationAxis)), angle);
    inverse.SetTranslationPart(Base::convertTo<gp_Vec>(inversePlacement.getPosition()));

    base.Transform(inverse);
    direction.Transform(inverse);

    return gp_Ax2(base, direction);
}

EXTENSION_PROPERTY_SOURCE(Part::CircularPatternExtension, Part::PatternReferenceExtension)

const App::PropertyIntegerConstraint::Constraints CircularPatternExtension::intNumberCircles
    = {1, std::numeric_limits<int>::max(), 1};
const App::PropertyIntegerConstraint::Constraints CircularPatternExtension::intSymmetry
    = {1, std::numeric_limits<int>::max(), 1};

CircularPatternExtension::CircularPatternExtension()
{
    initExtensionType(CircularPatternExtension::getExtensionClassTypeId());

    EXTENSION_ADD_PROPERTY_TYPE(
        Axis,
        (nullptr),
        "CircularPattern",
        App::Prop_None,
        "The axis and center of the circular pattern."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        RadialDistance,
        (50.0),
        "CircularPattern",
        App::Prop_None,
        "Distance between consecutive concentric circles."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        TangentialDistance,
        (25.0),
        "CircularPattern",
        App::Prop_None,
        "Approximate distance between consecutive elements on the same circle."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        NumberCircles,
        (3),
        "CircularPattern",
        App::Prop_None,
        "Number of concentric circles, including the original element."
    );
    NumberCircles.setConstraints(&intNumberCircles);
    EXTENSION_ADD_PROPERTY_TYPE(
        Symmetry,
        (1),
        "CircularPattern",
        App::Prop_None,
        "Number of symmetry divisions used to round each circle's element count."
    );
    Symmetry.setConstraints(&intSymmetry);
    EXTENSION_ADD_PROPERTY_TYPE(
        StartAtShape,
        (false),
        "CircularPattern",
        App::Prop_None,
        "Use the distance from the reference point to the axis as the first circle's radius."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        BinormalAxis,
        (nullptr),
        "CircularPattern",
        App::Prop_None,
        "The axis representing the binormal of the first transformation on the first circle."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        FlipBinormalAxis,
        (false),
        "CircularPattern",
        App::Prop_None,
        "Flip the binormal axis' direction."
    );
}

std::optional<PatternReferenceExtension::Positions> CircularPatternExtension::getReferencePositions() const
{
    std::optional<Positions> positions;
    evaluatePattern(&positions);
    return positions;
}

std::list<gp_Trsf> CircularPatternExtension::calculateTransformations() const
{
    return evaluatePattern(nullptr);
}

std::list<gp_Trsf> CircularPatternExtension::evaluatePattern(std::optional<Positions>* positions) const
{
    const double radialDistance = RadialDistance.getValue();
    const double tangentialDistance = TangentialDistance.getValue();
    const int circleCount = NumberCircles.getValue();
    const int symmetry = std::max(1, static_cast<int>(Symmetry.getValue()));

    if (!std::isfinite(radialDistance) || radialDistance <= Precision::Confusion()) {
        throw Base::ValueError("Radial distance must be greater than zero");
    }
    if (!std::isfinite(tangentialDistance) || tangentialDistance <= Precision::Confusion()) {
        throw Base::ValueError("Tangential distance must be greater than zero");
    }
    if (circleCount < 1) {
        throw Base::ValueError("At least one concentric circles is required");
    }
    if (circleCount > PatternConstants::MaximumOccurrences) {
        throw Base::ValueError(
            "Circular pattern would create more than "
            + std::to_string(PatternConstants::MaximumOccurrences) + " circles"
        );
    }

    const gp_Ax2 axis = getAxis();
    gp_Ax2 binormalAxis = BaseGeometry::X_AXIS;
    if (const auto val = getAxis(BinormalAxis)) {
        binormalAxis = *val;
    }

    const gp_Pnt center = axis.Location();
    const gp_Vec axisDirection(axis.Direction());
    const gp_Vec binormalDirection(binormalAxis.Direction());

    gp_Vec radialDirection = binormalDirection
        - axisDirection.Multiplied(binormalDirection.Dot(axisDirection));

    if (radialDirection.SquareMagnitude() <= Precision::SquareConfusion()) {
        throw Base::ValueError("Binormal axis must not be parallel to the pattern axis");
    }

    if (FlipBinormalAxis.getValue()) {
        radialDirection.Reverse();
    }
    radialDirection.Normalize();

    const auto reference = referencePoint(App::GeoFeature::getGlobalPlacement(getExtendedObject()));
    const gp_Pnt source = reference.value_or(gp_Pnt());
    const bool startAtShape = StartAtShape.getValue();

    // Project the source onto the axis so the rings stay in the source's plane.
    // The first ring rotates the original in place, while later rings start
    // along the binormal at increasing distances from the axis.
    gp_Vec offset;
    double firstRadius = 0.0;
    if (startAtShape) {
        const gp_Vec toAxis(source, center);
        offset = toAxis - axisDirection * toAxis.Dot(axisDirection);
        firstRadius = offset.Magnitude();
    }
    else if (reference) {
        offset = gp_Vec(source, center);
    }

    std::list<gp_Trsf> transformations;
    transformations.emplace_back();  // The original always occupies index zero.

    const double fullCircle = 2.0 * std::acos(-1.0);
    const int startCircle = startAtShape ? 0 : 1;
    for (int circle = startCircle; circle < startCircle + circleCount; ++circle) {
        const double ringRadius = firstRadius + circle * radialDistance;
        const double requestedCount = std::floor(fullCircle * ringRadius / tangentialDistance);
        if (!std::isfinite(requestedCount)) {
            throw Base::ValueError("Invalid number of occurrences");
        }
        const double roundedCount = std::floor(requestedCount / symmetry) * symmetry;
        const int firstElement = circle == 0 ? 1 : 0;
        if (roundedCount <= firstElement) {
            continue;
        }
        if (transformations.size() + roundedCount - firstElement
            > PatternConstants::MaximumOccurrences) {
            throw Base::ValueError(
                "Circular pattern created more than "
                + std::to_string(PatternConstants::MaximumOccurrences) + " occurrences"
            );
        }

        const int elementCount = static_cast<int>(roundedCount);
        const double angularStep = fullCircle / elementCount;
        gp_Trsf translation;
        if (circle != 0) {
            translation.SetTranslation(offset + radialDirection * ringRadius);
        }

        for (int element = firstElement; element < elementCount; ++element) {
            gp_Trsf rotation;
            rotation.SetRotation(gp_Ax1(center, axis.Direction()), element * angularStep);

            gp_Trsf finalTrsf = rotation;
            finalTrsf.Multiply(translation);

            if (positions) {
                *positions = Positions {
                    Base::convertTo<Base::Vector3d>(source),
                    Base::convertTo<Base::Vector3d>(source.Transformed(finalTrsf))
                };
                return {};
            }
            transformations.push_back(finalTrsf);
        }
    }

    return transformations;
}

gp_Ax2 CircularPatternExtension::getAxis() const
{
    if (const auto axis = getAxis(Axis)) {
        return *axis;
    }
    return BaseGeometry::Z_AXIS;
}

std::optional<gp_Ax2> CircularPatternExtension::getAxis(const App::PropertyLinkSub& property) const
{
    return Part::getAxis(property, getExtendedObject());
}

short CircularPatternExtension::extensionMustExecute()
{
    return Axis.isTouched() || RadialDistance.isTouched() || TangentialDistance.isTouched()
        || NumberCircles.isTouched() || Symmetry.isTouched() || StartAtShape.isTouched()
        || BinormalAxis.isTouched() || FlipBinormalAxis.isTouched()
        || PatternReferenceExtension::extensionMustExecute();
}
