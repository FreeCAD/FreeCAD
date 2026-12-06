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

#include <CXX/Extensions.hxx>
#include <Gui/MDIViewPy.h>
#include <Gui/MDIViewWithCamera.h>

class SoCamera;

namespace Gui
{
class View3DSettings;
class NaviCubeSettings;
}  // namespace Gui

namespace CAMSimulator
{
class GuiDisplay;
class DlgCAMSimulator;
class Dummy3DViewer;
class View3DSettings;
class CAMSettings;

class ViewCAMSimulator: public Gui::MDIViewWithCamera
{
    TYPESYSTEM_HEADER_WITH_OVERRIDE();

public:
    ViewCAMSimulator(
        Gui::Document* pcDocument,
        QWidget* parent,
        Qt::WindowFlags wflags = Qt::WindowFlags()
    );

    ViewCAMSimulator* clone() override;
    ViewCAMSimulator* clone(Gui::Document* doc);

    static ViewCAMSimulator& instance(Gui::Document* doc = nullptr);
    DlgCAMSimulator& dlg();
    Dummy3DViewer& viewer();

    PyObject* getPyObject() override;

    bool onMsg(const char* pMsg) override;
    bool onHasMsg(const char* pMsg) const override;

    const std::string& getCamera() const override;
    bool setCamera(const char* pCamera) override;

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private Q_SLOTS:
    void onSimulationStarted();

private:
    void initCamera();
    void cloneCamera(SoCamera& camera);
    void applySettings();

protected:
    GuiDisplay* mGui = nullptr;
    DlgCAMSimulator* mDlg = nullptr;
    Dummy3DViewer* mDummyViewer = nullptr;

    std::unique_ptr<View3DSettings> mViewSettings;
    std::unique_ptr<Gui::NaviCubeSettings> mNaviSettings;
    std::unique_ptr<CAMSettings> mCAMSettings;
};

// The simulator's ActiveView in Python. Besides the MDIView methods it has the camera and scene
// graph calls of a 3D view, on the viewer under the simulation, so navigation add-ons that move
// the camera through them (e.g. 3D input devices) also turn the simulation.
class ViewCAMSimulatorPy: public Py::PythonExtension<ViewCAMSimulatorPy>
{
public:
    using BaseType = Py::PythonExtension<ViewCAMSimulatorPy>;
    static void init_type();

    explicit ViewCAMSimulatorPy(ViewCAMSimulator* view);

    Py::Object repr() override;
    Py::Object getattr(const char* attrName) override;

    Py::Object getCameraNode();
    Py::Object getSceneGraph();
    Py::Object getViewer();
    Py::Object getCursorPos();
    Py::Object getObjectInfo(const Py::Tuple& args);
    Py::Object cast_to_base(const Py::Tuple& args);

private:
    ViewCAMSimulator* getView();

    Gui::MDIViewPy base;
};

}  // namespace CAMSimulator
