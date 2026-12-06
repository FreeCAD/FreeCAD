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
#include <Inventor/fields/SoSFVec4f.h>
#include <Inventor/nodes/SoCamera.h>
#include <Inventor/nodes/SoGroup.h>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>
#include <algorithm>
#include <vector>

using namespace Gui;

namespace CAMSimulator
{

Dummy3DViewer::Dummy3DViewer(QWidget* parent)
    : View3DInventorViewer(parent)
{
    addViewProvider(&stockViewProvider);
    addViewProvider(&baseViewProvider);
    naviSensor.setFunction(&Dummy3DViewer::naviCubeChanged);
    naviSensor.setData(this);
    sceneSensor.setFunction(&Dummy3DViewer::sceneChanged);
    sceneSensor.setData(this);
    sceneSensor.attach(getSoRenderManager()->getSceneGraph());
}

void Dummy3DViewer::naviCubeChanged(void* data, SoSensor* sensor)
{
    static_cast<Dummy3DViewer*>(data)->naviDirty = true;
    sceneChanged(data, sensor);
}

void Dummy3DViewer::sceneChanged(void* data, SoSensor* /*sensor*/)
{
    auto viewer = static_cast<Dummy3DViewer*>(data);
    if (viewer->changed) {
        viewer->changed();
    }
}

namespace
{

// The NaviCube image from renders over black and over white (GL rows, bottom first). Over black
// the color is premultiplied; alpha is 255 minus the white-black difference.
QImage imageFromBlackAndWhite(
    const std::vector<unsigned char>& overBlack,
    const std::vector<unsigned char>& overWhite,
    int w,
    int h
)
{
    QImage image(w, h, QImage::Format_RGBA8888_Premultiplied);
    for (int row = 0; row < h; row++) {
        const unsigned char* black = overBlack.data() + (size_t)(h - 1 - row) * w * 4;
        const unsigned char* white = overWhite.data() + (size_t)(h - 1 - row) * w * 4;
        uchar* out = image.scanLine(row);
        for (int col = 0; col < w; col++, black += 4, white += 4, out += 4) {
            const int through = std::clamp((int)white[1] - (int)black[1], 0, 255);
            const int alpha = 255 - through;
            // a premultiplied color component may not exceed alpha
            out[0] = std::min<int>(black[0], alpha);
            out[1] = std::min<int>(black[1], alpha);
            out[2] = std::min<int>(black[2], alpha);
            out[3] = (uchar)alpha;
        }
    }
    return image;
}

}  // namespace

bool Dummy3DViewer::updateNaviCube()
{
    // drop the image; returns true when there was one, as the simulation must then repaint
    auto clearImage = [this] {
        const bool hadImage = !naviImage.isNull();
        naviImage = QImage();
        return hadImage;
    };

    NaviCube* cube = isEnabledNaviCube() ? getNaviCube() : nullptr;
    auto glw = qobject_cast<QOpenGLWidget*>(viewport());
    if (!cube || !glw || !glw->isValid() || !glw->context()) {
        return clearImage();
    }
    // any change to the cube's scene graph marks the image out of date
    SoNode* root = cube->getCoinNode();
    if (root != naviNode) {
        naviSensor.detach();
        naviSensor.attach(root);
        naviNode = root;
        naviDirty = true;
    }
    // render again only when the cube, the camera orientation or type (the cube shows which), or
    // the viewport size changed
    SoRenderManager* manager = getSoRenderManager();
    const SoCamera* camera = manager->getCamera();
    const SbRotation rot = camera ? camera->orientation.getValue() : SbRotation();
    const SoType type = camera ? camera->getTypeId() : SoType::badType();
    const SbViewportRegion region = manager->getViewportRegion();
    const SbVec2s size = region.getViewportSizePixels();
    if (!naviDirty && rot == naviCameraRot && type == naviCameraType && size == naviSize) {
        return false;
    }
    naviDirty = false;
    naviCameraRot = rot;
    naviCameraType = type;
    naviSize = size;
    if (size[0] <= 0 || size[1] <= 0) {
        return false;
    }

    // Render in this viewer's framebuffer, since Coin's caches for the cube belong to its context.
    // The sensor is detached because rendering sets fields on the cube's own nodes.
    naviSensor.detach();
    glw->makeCurrent();
    QOpenGLFunctions* gl = glw->context()->functions();
    gl->glBindFramebuffer(GL_FRAMEBUFFER, glw->defaultFramebufferObject());
    SoGLRenderAction* action = manager->getGLRenderAction();
    action->setViewportRegion(region);
    // the cube node, the root's second child, holds the rectangle it is drawn in
    auto group = static_cast<SoGroup*>(root);
    SoNode* cubeNode = group->getNumChildren() > 1 ? group->getChild(1) : nullptr;
    auto rectField = cubeNode ? dynamic_cast<SoSFVec4f*>(cubeNode->getField(SbName("viewportRect")))
                              : nullptr;
    std::vector<unsigned char> pixels[2];  // RGBA over black, then over white
    int x = 0, y = 0, w = 0, h = 0;        // the cube's rectangle in GL pixels, origin bottom left
    for (int pass = 0; pass < 2; pass++) {
        gl->glViewport(0, 0, size[0], size[1]);
        gl->glDisable(GL_SCISSOR_TEST);
        gl->glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        gl->glDepthMask(GL_TRUE);
        gl->glClearColor((float)pass, (float)pass, (float)pass, 1.f);
        gl->glClearDepthf(1.f);
        gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        action->apply(root);
        if (pass == 0) {
            // the rectangle is set during rendering, so read it after the first pass
            if (!rectField) {
                break;
            }
            // the part of the rectangle inside the viewport
            const SbVec4f r = rectField->getValue();
            x = std::max(0, (int)r[0]);
            y = std::max(0, (int)r[1]);
            w = std::min((int)size[0], (int)r[0] + (int)r[2]) - x;
            h = std::min((int)size[1], (int)r[1] + (int)r[3]) - y;
            if (w <= 0 || h <= 0) {
                break;
            }
        }
        pixels[pass].resize((size_t)w * h * 4);
        gl->glPixelStorei(GL_PACK_ALIGNMENT, 1);
        gl->glReadPixels(x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels[pass].data());
    }
    glw->doneCurrent();
    naviSensor.attach(root);

    if (pixels[1].empty()) {
        return clearImage();
    }
    naviImage = imageFromBlackAndWhite(pixels[0], pixels[1], w, h);
    // flip the rectangle from GL's bottom-left origin to Qt's top-left origin
    naviRect = QRect(x, size[1] - y - h, w, h);
    return true;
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
