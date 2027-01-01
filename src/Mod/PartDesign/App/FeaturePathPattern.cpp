// SPDX-License-Identifier: LGPL-2.1-or-later

#include "FeaturePathPattern.h"

#include <Mod/Part/App/Tools.h>
#include <gp_Dir.hxx>
#include <Mod/Part/App/Converter.h>

#include "DatumLine.h"

using namespace PartDesign;

PROPERTY_SOURCE_WITH_EXTENSIONS(PartDesign::PathPattern, PartDesign::Transformed)

PathPattern::PathPattern()
{
    enableFeatureReferences();
    Part::PathPatternExtension::initExtension(this);
}

const std::list<gp_Trsf> PathPattern::getTransformations(const std::vector<App::DocumentObject*>)
{
    return calculateTransformations();
}

Base::Vector3d PathPattern::featureCenter() const
{
    return patternFeatureCenter(*this);
}

bool PathPattern::deleteOriginalTransformation() const
{
    return identityTransformSuppressed();
}

bool PathPattern::hasOriginalTransformation() const
{
    return deleteOriginalTransformation() ? false : Transformed::hasOriginalTransformation();
}

std::optional<gp_Ax2> PathPattern::getAxis(const App::PropertyLinkSub& property) const
{
    if (auto* line = freecad_cast<PartDesign::Line*>(property.getValue())) {
        const Base::Vector3d point = line->getBasePoint();
        const Base::Vector3d vector = line->getDirection();

        gp_Ax2 axis(Base::convertTo<gp_Pnt>(point), Base::convertTo<gp_Dir>(vector));

        const Base::Placement referenceToBody
            = parentGlobalPlacement(Part::PathPatternExtension::getExtendedObject()).inverse()
            * parentGlobalPlacement(line);

        axis.Transform(Base::convertTo<gp_Trsf>(referenceToBody));
        return axis;
    }

    return Part::PathPatternExtension::getAxis(property);
}
