// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <optional>
#include <Base/Vector3D.h>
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
        AllFeatures
    };

    struct Positions
    {
        Base::Vector3d reference;
        Base::Vector3d target;
    };

    /// Positions in pattern coordinates, before transforming the source geometry.
    virtual std::optional<Positions> getReferencePositions() const
    {
        return std::nullopt;
    }

    PatternReferenceExtension();

    App::PropertyLinkSub Reference;
    App::PropertyEnumeration ReferenceMode;
    App::PropertyInteger OriginPointIndex;
    App::PropertyBool RelativeToFirst;

    short extensionMustExecute() override;

protected:
    void enableFeatureReferences();
};

}  // namespace Part
