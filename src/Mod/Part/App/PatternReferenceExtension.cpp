// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PatternReferenceExtension.h"

#include <BRep_Tool.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <TopoDS.hxx>

#include <App/GeoFeature.h>
#include <Base/Exception.h>
#include <Mod/Part/App/Converter.h>

#include "LinkArray.h"
#include "PartFeature.h"

using namespace Part;

EXTENSION_PROPERTY_SOURCE(Part::PatternReferenceExtension, App::DocumentObjectExtension)

PatternReferenceExtension::PatternReferenceExtension()
{
    initExtensionType(PatternReferenceExtension::getExtensionClassTypeId());
    static const char* modes[] = {"Origin", "Reference", "Solid", "Whole shape", nullptr};
    EXTENSION_ADD_PROPERTY_TYPE(
        ReferenceMode,
        (0L),
        "Reference",
        App::Prop_None,
        "Determines which point on the source geometry is placed at each target."
    );
    ReferenceMode.setEnums(modes);
    EXTENSION_ADD_PROPERTY_TYPE(
        Reference,
        (nullptr),
        "Reference",
        App::Prop_None,
        "Geometry used to locate the reference point."
    );
}

void PatternReferenceExtension::enableFeatureReferences()
{
    static const char* modes[]
        = {"Origin", "Reference", "Solid", "Feature", "Whole body", "All features", nullptr};
    ReferenceMode.setEnums(modes);
}

PatternReferenceExtension::ReferenceType PatternReferenceExtension::referenceType() const
{
    // Part and Part Design have different choices after the three shared modes.
    // Keep their stored enumeration indices unchanged.
    return ReferenceMode.isValue("Whole shape")
        ? ReferenceType::WholeShape
        : static_cast<ReferenceType>(ReferenceMode.getValue());
}

void PatternReferenceExtension::setReferenceType(ReferenceType type)
{
    if (type == ReferenceType::WholeShape) {
        ReferenceMode.setValue("Whole shape");
    }
    else {
        ReferenceMode.setValue(static_cast<long>(type));
    }
}

short PatternReferenceExtension::extensionMustExecute()
{
    return Reference.isTouched() || ReferenceMode.isTouched();
}

void PatternReferenceExtension::extensionOnChanged(const App::Property* property)
{
    const auto* object = getExtendedObject();
    if (object && !object->isRestoring() && property == &Reference) {
        const auto mode = referenceType();
        if (Reference.getValue()
            && (mode == ReferenceType::Origin || mode == ReferenceType::WholeShape)) {
            setReferenceType(ReferenceType::Reference);
        }
        else if (
            !Reference.getValue()
            && (mode == ReferenceType::Reference || mode == ReferenceType::Solid
                || mode == ReferenceType::Feature)
        ) {
            setReferenceType(ReferenceType::Origin);
        }
    }
    App::DocumentObjectExtension::extensionOnChanged(property);
}

Base::Vector3d PatternReferenceExtension::featureCenter() const
{
    throw Base::ValueError("This pattern does not support feature references");
}

std::optional<gp_Pnt> PatternReferenceExtension::referencePoint(const Base::Placement& frame) const
{
    const auto type = referenceType();
    if (type == ReferenceType::Origin) {
        return std::nullopt;
    }

    // Explicit elements supply their own placement. With a PlacementList, Link
    // also applies the source transform after each entry if LinkTransform is set.
    Base::Matrix4D linked;
    const auto* array = freecad_cast<const Part::LinkArray*>(getExtendedObject());
    const auto* linkedObject = array
        ? array->getTrueLinkedObject(false, array->ShowElement.getValue() ? nullptr : &linked)
        : nullptr;

    if (type == ReferenceType::WholeShape) {
        const auto shape = Part::Feature::getShape(linkedObject, ShapeOption::NoFlag);
        if (shape.IsNull()) {
            throw Base::ValueError("The linked object has no shape");
        }
        GProp_GProps properties;
        BRepGProp::VolumeProperties(shape, properties, true);
        if (properties.Mass() <= 0) {
            throw Base::ValueError("The linked shape has no volume");
        }
        const auto center = Base::convertTo<Base::Vector3d>(properties.CentreOfMass());
        return Base::convertTo<gp_Pnt>(linked * center);
    }

    Base::Vector3d center;
    const Part::Feature* owner = nullptr;
    if (type == ReferenceType::Feature || type == ReferenceType::WholeBody
        || type == ReferenceType::AllFeatures) {
        owner = freecad_cast<const Part::Feature*>(getExtendedObject());
        if (!owner) {
            throw Base::ValueError("Feature references require a Part feature");
        }
        center = featureCenter();
    }
    else {
        owner = freecad_cast<Part::Feature*>(Reference.getValue());
        const auto& names = Reference.getSubValues();
        if (!owner || names.size() > 1) {
            throw Base::ValueError("Select one pattern reference");
        }
        const auto& source = owner->Shape.getShape();
        const auto shape = names.empty() || names.front().empty()
            ? source
            : source.getSubTopoShape(names.front().c_str(), true);
        if (shape.isNull()) {
            throw Base::ValueError("The pattern reference is missing");
        }
        const auto kind = shape.getShape().ShapeType();
        if (type == ReferenceType::Solid && kind != TopAbs_SOLID) {
            throw Base::ValueError("Select one solid as the pattern reference");
        }
        if (kind == TopAbs_VERTEX) {
            center = Base::convertTo<Base::Vector3d>(BRep_Tool::Pnt(TopoDS::Vertex(shape.getShape())));
        }
        else if (
            (kind != TopAbs_EDGE && kind != TopAbs_FACE && kind != TopAbs_SOLID)
            || !shape.getCenterOfGravity(center)
        ) {
            throw Base::ValueError("Cannot determine the center of the pattern reference");
        }
    }

    gp_Pnt point = Base::convertTo<gp_Pnt>(center);
    if (linkedObject == owner) {
        point.Transform(Base::convertTo<gp_Trsf>(owner->Placement.getValue().inverse()));
        return Base::convertTo<gp_Pnt>(linked * Base::convertTo<Base::Vector3d>(point));
    }

    // Shape coordinates already include the feature placement.
    const auto parent = owner->globalPlacement() * owner->Placement.getValue().inverse();
    point.Transform(Base::convertTo<gp_Trsf>(frame.inverse() * parent));
    return point;
}
