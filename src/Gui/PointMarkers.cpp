// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PointMarkers.h"

#include <Inventor/nodes/SoAnnotation.h>
#include <Inventor/nodes/SoBaseColor.h>
#include <Inventor/nodes/SoCoordinate3.h>
#include <Inventor/nodes/SoLightModel.h>
#include <Inventor/nodes/SoMarkerSet.h>
#include <Inventor/nodes/SoPickStyle.h>

#include "View3DInventorViewer.h"

using namespace Gui;

PointMarkers::PointMarkers(View3DInventorViewer* view)
    : viewer(view)
    , root(new SoAnnotation)
{
    root->ref();
    root->renderCaching = SoSeparator::OFF;
    static_cast<SoSeparator*>(viewer->getSceneGraph())->addChild(root);
}

PointMarkers::~PointMarkers()
{
    if (viewer && viewer->getSceneGraph()) {
        auto* scene = static_cast<SoSeparator*>(viewer->getSceneGraph());
        if (scene->findChild(root) >= 0) {
            scene->removeChild(root);
        }
    }
    root->unref();
}

void PointMarkers::setMarkers(const std::vector<Marker>& markers)
{
    root->removeAllChildren();
    if (markers.empty()) {
        return;
    }
    auto* pick = new SoPickStyle;
    pick->style = SoPickStyle::UNPICKABLE;
    root->addChild(pick);
    auto* lighting = new SoLightModel;
    lighting->model = SoLightModel::BASE_COLOR;
    root->addChild(lighting);
    for (const auto& marker : markers) {
        auto* color = new SoBaseColor;
        color->rgb.setValue(marker.color);
        root->addChild(color);
        auto* coords = new SoCoordinate3;
        const auto& p = marker.position;
        coords->point.setValue(p.x, p.y, p.z);
        root->addChild(coords);
        auto* symbol = new SoMarkerSet;
        symbol->markerIndex.setValue(marker.symbol);
        root->addChild(symbol);
    }
}
