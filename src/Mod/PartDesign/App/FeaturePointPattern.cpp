// SPDX-License-Identifier: LGPL-2.1-or-later

#include "FeaturePointPattern.h"

#include <Mod/Part/App/Tools.h>
#include <Base/ProgramVersion.h>
#include <Base/Reader.h>

using namespace PartDesign;

PROPERTY_SOURCE_WITH_EXTENSIONS(PartDesign::PointPattern, PartDesign::Transformed)

PointPattern::PointPattern()
{
    enableFeatureReferences();
    Part::PointPatternExtension::initExtension(this);
}

Base::Vector3d PointPattern::featureCenter() const
{
    return patternFeatureCenter(*this);
}

bool PointPattern::deleteOriginalTransformation() const
{
    return identityTransformSuppressed();
}

const std::list<gp_Trsf> PointPattern::getTransformations(const std::vector<App::DocumentObject*>)
{
    return calculateTransformations();
}

bool PointPattern::hasOriginalTransformation() const
{
    return deleteOriginalTransformation() ? false : Transformed::hasOriginalTransformation();
}

void PointPattern::Restore(Base::XMLReader& reader)
{
    DistanceBasedIndex.purgeTouched();

    Transformed::Restore(reader);

    // RelativeToFirst had the opposite meaning in FreeCAD 26.3.0 (#34713)
    // Method from:
    // https://github.com/FreeCAD/FreeCAD/blob/8c0b399d7c4402a8be1ea8ddc7258f7874b4b706/src/Mod/Sketcher/Gui/ViewProviderSketch.cpp#L4016
    if (!DistanceBasedIndex.isTouched()) {
        RelativeToFirst.setValue(!RelativeToFirst.getValue());
    }
}
