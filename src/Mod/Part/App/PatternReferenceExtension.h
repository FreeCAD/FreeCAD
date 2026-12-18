// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <optional>
#include <Base/Vector3D.h>
#include <Base/Placement.h>
#include <gp_Pnt.hxx>
#include <App/DocumentObjectExtension.h>
#include <App/PropertyLinks.h>
#include <App/PropertyStandard.h>
#include <Mod/Part/PartGlobal.h>

namespace Part
{

class PartExport PatternReferenceExtension: public App::DocumentObjectExtension
{
    EXTENSION_PROPERTY_HEADER_WITH_OVERRIDE(Part::PatternReferenceExtension);

public:
    enum class ReferenceType
    {
        Origin,
        Reference,
        Solid,
        Feature,
        WholeBody,
        AllFeatures,
        WholeShape
    };

    struct Positions
    {
        Base::Vector3d reference;
        std::optional<Base::Vector3d> target;
    };

    /// Positions in pattern coordinates, before transforming the source geometry.
    virtual std::optional<Positions> getReferencePositions() const
    {
        return std::nullopt;
    }

    PatternReferenceExtension();

    App::PropertyLinkSub Reference;
    App::PropertyEnumeration ReferenceMode;

    ReferenceType referenceType() const;
    void setReferenceType(ReferenceType type);

    short extensionMustExecute() override;

protected:
    void enableFeatureReferences();
    void extensionOnChanged(const App::Property* property) override;
    std::optional<gp_Pnt> referencePoint(const Base::Placement& frame) const;
    virtual Base::Vector3d featureCenter() const;
};

}  // namespace Part
