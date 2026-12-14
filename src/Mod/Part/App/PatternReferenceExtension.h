// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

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
