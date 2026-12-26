// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include "PreCompiled.h"

#include "Dummy3DViewer.h"
#include <Gui/NaviCube.h>
#include <Inventor/SoRenderManager.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/system/gl.h>
#include <QOpenGLFunctions>

using namespace Gui;

namespace CAMSimulator
{

Dummy3DViewer::Dummy3DViewer(QWidget* parent)
    : View3DInventorViewer(parent)
{
    addViewProvider(&stockViewProvider);
    addViewProvider(&baseViewProvider);
    naviSensor.setFunction(&Dummy3DViewer::sceneChanged);
    naviSensor.setData(this);
    sceneSensor.setFunction(&Dummy3DViewer::sceneChanged);
    sceneSensor.setData(this);
    sceneSensor.attach(getSoRenderManager()->getSceneGraph());
}

void Dummy3DViewer::sceneChanged(void* data, SoSensor* /*sensor*/)
{
    auto viewer = static_cast<Dummy3DViewer*>(data);
    if (viewer->changed) {
        viewer->changed();
    }
}

bool Dummy3DViewer::naviCubeShown() const
{
    return isEnabledNaviCube() && getNaviCube();
}

void Dummy3DViewer::drawNaviCube()
{
    if (!naviCubeShown()) {
        return;
    }
    // Where this viewer draws it and takes its clicks, as the main view does. With this viewer's
    // caches: the GL contexts share their objects, and caches of a context of the simulation's
    // own drew the cube black on NVIDIA.
    SoRenderManager* manager = getSoRenderManager();
    const SoGLRenderAction* own = manager->getGLRenderAction();
    naviAction.setViewportRegion(manager->getViewportRegion());
    naviAction.setTransparencyType(own->getTransparencyType());
    naviAction.setCacheContext(own->getCacheContext());
    // Drawing sets fields on the cube's own nodes, which must not wake the simulation again. The
    // GL state is the simulation's, so Coin's changes to it are undone.
    SoNode* root = getNaviCube()->getCoinNode();
    naviSensor.detach();
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_ALL_ATTRIB_BITS);
    // Smooth edges as in the main view (painting turns multisampling off). The alpha stays the
    // simulation's: where Coin's blending lowered it, what is under the view showed through.
    glEnable(GL_MULTISAMPLE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
    // Coin sets parts of the GL state up once for an action (color material, depth test), and
    // those are undone after each draw
    naviAction.invalidateState();
    naviAction.apply(root);
    glPopClientAttrib();
    glPopAttrib();
    naviSensor.attach(root);
}

void Dummy3DViewer::cloneFrom(Dummy3DViewer& viewer)
{
    // move view providers from viewer to us

    stockViewProvider = std::move(viewer.stockViewProvider);
    baseViewProvider = std::move(viewer.baseViewProvider);
}

void Dummy3DViewer::setStockShape(const Part::TopoShape& shape)
{
    stockViewProvider.setShape(shape);
}

void Dummy3DViewer::setStockVisible(bool b)
{
    stockViewProvider.setShapeVisible(b);
}

void Dummy3DViewer::setBaseShape(const Part::TopoShape& shape)
{
    baseViewProvider.setShape(shape);
}

void Dummy3DViewer::setBaseVisible(bool b)
{
    baseViewProvider.setShapeVisible(b);
}

void Dummy3DViewer::paintEvent(QPaintEvent* event)
{
    if (discardPaintEvent_) {
        return;
    }

    View3DInventorViewer::paintEvent(event);
}

}  // namespace CAMSimulator
