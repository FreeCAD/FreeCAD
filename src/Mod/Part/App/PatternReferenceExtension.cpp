// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PatternReferenceExtension.h"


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
