// SPDX-License-Identifier: LGPL-2.1-or-later

#include "PointMarkers.h"

#include <Inventor/nodes/SoAnnotation.h>
#include <Inventor/nodes/SoBaseColor.h>
#include <Inventor/nodes/SoCoordinate3.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoLightModel.h>
#include <Inventor/nodes/SoMarkerSet.h>
#include <Inventor/nodes/SoMaterialBinding.h>
#include <Inventor/nodes/SoPickStyle.h>
#include <Inventor/nodes/SoShapeHints.h>
#include <Inventor/nodes/SoTranslation.h>

#include "Inventor/So3DAnnotation.h"
#include "Inventor/SoAxisCrossKit.h"
#include "Inventor/SoFCBoundingBox.h"

#include "View3DInventorViewer.h"

using namespace Gui;

namespace
{
void addCube(SoAnnotation* overlay, const PointMarkers::Marker& marker, float edgePixels)
{
    // Annotations disable depth testing, so cull the back faces of the solid cube.
    auto* hints = new SoShapeHints;
    hints->vertexOrdering = SoShapeHints::COUNTERCLOCKWISE;
    hints->shapeType = SoShapeHints::SOLID;
    overlay->addChild(hints);

    auto* binding = new SoMaterialBinding;
    binding->value = SoMaterialBinding::PER_FACE;
    overlay->addChild(binding);

    const SbColor& base = marker.color;
    const SbColor highlight = base + (SbColor(1, 1, 1) - base) * 0.4F;
    const SbColor shadow = base * 0.65F;
    // Coin orders the faces in pairs along Z, X and Y.
    const SbColor faces[] = {highlight, highlight, shadow, shadow, base, base};
    auto* colors = new SoBaseColor;
    colors->rgb.setValues(0, 6, faces);
    overlay->addChild(colors);

    auto* translation = new SoTranslation;
    const auto& p = marker.position;
    translation->translation.setValue(p.x, p.y, p.z);
    overlay->addChild(translation);

    auto* scaled = new SoShapeScale;
    scaled->scaleFactor = edgePixels / 2.0F;  // SoCube has a default edge length of two.
    scaled->setPart("shape", new SoCube);
    overlay->addChild(scaled);
}
}  // namespace

PointMarkers::PointMarkers(View3DInventorViewer* view)
    : viewer(view)
    , root(new So3DAnnotation)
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
    auto* group = new SoSkipBoundingGroup;
    group->mode = SoSkipBoundingGroup::EXCLUDE_BBOX;
    root->addChild(group);
    for (const auto& marker : markers) {
        // Draw after the pattern preview, even when the point is inside the solid.
        auto* overlay = new SoAnnotation;
        group->addChild(overlay);
        if (const auto* cube = std::get_if<Cube>(&marker.symbol)) {
            addCube(overlay, marker, cube->edgePixels);
            continue;
        }
        auto* color = new SoBaseColor;
        color->rgb.setValue(marker.color);
        overlay->addChild(color);
        auto* coords = new SoCoordinate3;
        const auto& p = marker.position;
        coords->point.setValue(p.x, p.y, p.z);
        overlay->addChild(coords);
        auto* symbol = new SoMarkerSet;
        symbol->markerIndex.setValue(std::get<int>(marker.symbol));
        overlay->addChild(symbol);
    }
}
