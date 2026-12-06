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

#pragma once

#include "TopoShapeViewProvider.h"
#include <Gui/View3DInventorViewer.h>
#include <Inventor/SbLinear.h>
#include <Inventor/SoType.h>
#include <Inventor/sensors/SoNodeSensor.h>
#include <QImage>
#include <QRect>
#include <functional>

namespace CAMSimulator
{

class Dummy3DViewer: public Gui::View3DInventorViewer
{
public:
    Dummy3DViewer(QWidget* parent = nullptr);

    void cloneFrom(Dummy3DViewer& viewer);

    void setStockShape(const Part::TopoShape& shape);
    void setStockVisible(bool b);
    void setBaseShape(const Part::TopoShape& shape);
    void setBaseVisible(bool b);

    // FreeCAD's NaviCube: this viewer under the simulation handles its mouse events and renders
    // it into an image the simulation draws on top. updateNaviCube() returns true when the image
    // was redrawn or removed. The rectangle is in device pixels from the top left; the image is
    // null when the cube is hidden.
    bool updateNaviCube();
    const QImage& naviCubeImage() const
    {
        return naviImage;
    }
    QRect naviCubeRect() const
    {
        return naviRect;
    }

    // called when the camera, the scene or the NaviCube changes, so the simulation draws again
    void setChangedCallback(std::function<void()> callback)
    {
        changed = std::move(callback);
    }

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    bool discardPaintEvent_ = true;

private:
    static void naviCubeChanged(void* data, SoSensor* sensor);
    static void sceneChanged(void* data, SoSensor* sensor);

    // the render manager's scene, which holds the camera
    SoNodeSensor sceneSensor;
    std::function<void()> changed;

    TopoShapeViewProvider stockViewProvider;
    TopoShapeViewProvider baseViewProvider;

    // the sensor marks the image dirty when naviNode changes; naviCameraRot, naviCameraType and
    // naviSize are what the image was rendered for
    SoNodeSensor naviSensor;
    SoNode* naviNode = nullptr;
    bool naviDirty = true;
    SbRotation naviCameraRot;
    SoType naviCameraType = SoType::badType();
    SbVec2s naviSize {0, 0};
    QImage naviImage;
    QRect naviRect;
};

}  // namespace CAMSimulator
