// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PatternReferenceExtension.h"


#include <BRep_Tool.hxx>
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
    static const char* modes[] = {"Origin", "Reference", "Solid", nullptr};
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
    EXTENSION_ADD_PROPERTY_TYPE(
        RelativeToFirst,
        (false),
        "Reference",
        App::Prop_None,
        "Moves all transformations relative to the first one."
    );
    EXTENSION_ADD_PROPERTY_TYPE(
        OriginPointIndex,
        (0),
        "Reference",
        App::Prop_None,
        "The origin point index, used for the identity transformation."
    );
}

void PatternReferenceExtension::enableFeatureReferences()
{
    static const char* modes[]
        = {"Origin", "Reference", "Solid", "Feature", "Whole body", "All features", nullptr};
    ReferenceMode.setEnums(modes);
}

short PatternReferenceExtension::extensionMustExecute()
{
    return Reference.isTouched() || ReferenceMode.isTouched() || OriginPointIndex.isTouched()
        || RelativeToFirst.isTouched();
}

void PatternReferenceExtension::extensionOnChanged(const App::Property* property)
{
    const auto* object = getExtendedObject();
    if (object && !object->isRestoring() && property == &Reference) {
        const auto mode = static_cast<ReferenceType>(ReferenceMode.getValue());
        if (Reference.getValue() && mode == ReferenceType::Origin) {
            ReferenceMode.setValue(static_cast<long>(ReferenceType::Reference));
        }
        else if (
            !Reference.getValue()
            && (mode == ReferenceType::Reference || mode == ReferenceType::Solid
                || mode == ReferenceType::Feature)
        ) {
            ReferenceMode.setValue(static_cast<long>(ReferenceType::Origin));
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
    const auto type = static_cast<ReferenceType>(ReferenceMode.getValue());
    if (type == ReferenceType::Origin) {
        return std::nullopt;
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
    if (const auto* array = freecad_cast<const Part::LinkArray*>(getExtendedObject())) {
        // Explicit elements supply their own placement. With a PlacementList, Link
        // also applies the source transform after each entry if LinkTransform is set.
        Base::Matrix4D linked;
        if (array->getTrueLinkedObject(false, array->ShowElement.getValue() ? nullptr : &linked)
            == owner) {
            point.Transform(Base::convertTo<gp_Trsf>(owner->Placement.getValue().inverse()));
            return Base::convertTo<gp_Pnt>(linked * Base::convertTo<Base::Vector3d>(point));
        }
    }

    // Shape coordinates already include the feature placement.
    const auto parent = owner->globalPlacement() * owner->Placement.getValue().inverse();
    point.Transform(Base::convertTo<gp_Trsf>(frame.inverse() * parent));
    return point;
}
