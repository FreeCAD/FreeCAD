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

#include "ViewCAMSimulator.h"

#include "CAMSettings.h"
#include "DlgCAMSimulator.h"
#include "Dummy3DViewer.h"
#include "GuiDisplay.h"
#include "View3DSettings.h"
#include <App/Document.h>
#include <Base/Interpreter.h>
#include <Gui/Application.h>
#include <Gui/Camera.h>
#include <Gui/Document.h>
#include <Gui/MainWindow.h>
#include <Gui/Navigation/NavigationStyle.h>
#include <Gui/SoFCDB.h>
#include <Gui/View3DInventor.h>
#include <Gui/View3DInventorViewer.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/SoRenderManager.h>
#include <Inventor/actions/SoRayPickAction.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <QApplication>
#include <QCursor>
#include <QKeyEvent>
#include <QPointer>
#include <QStackedLayout>
#include <QStackedWidget>
#include <string_view>

using namespace std::literals;
using namespace Gui;

namespace CAMSimulator
{

TYPESYSTEM_SOURCE_ABSTRACT(CAMSimulator::ViewCAMSimulator, Gui::MDIViewWithCamera)

static QPointer<ViewCAMSimulator> viewCAMSimulator;

ViewCAMSimulator::ViewCAMSimulator(Gui::Document* pcDocument, QWidget* parent, Qt::WindowFlags wflags)
    : Gui::MDIViewWithCamera(pcDocument, parent, wflags)
{

    // Under certain conditions, e.g. when docking/undocking the cam simulator, we need to create a
    // new widget (due to some OpenGL bug). The new widget becomes THE cam simulator.

    viewCAMSimulator = this;

    // named from the start: the window shows while the simulation is prepared
    if (pcDocument != nullptr) {
        setWindowTitle(
            tr("%1 - New CAM Simulator").arg(QString::fromUtf8(pcDocument->getDocument()->getName()))
        );
    }

    mDlg = new DlgCAMSimulator;
    mDlg->setAttribute(Qt::WA_TransparentForMouseEvents);

    mGui = new GuiDisplay;
    mDummyViewer = new Dummy3DViewer;

    mDlg->connectTo(*mGui, *mDummyViewer);

    connect(mDlg, &DlgCAMSimulator::simulationStarted, this, &ViewCAMSimulator::onSimulationStarted);

    // call apply settings only after mDummyViewer and mDlg have been initialized

    applySettings();
    initCamera();

    auto stack = new QStackedWidget;
    static_cast<QStackedLayout*>(stack->layout())->setStackingMode(QStackedLayout::StackAll);

    stack->addWidget(mGui);
    stack->addWidget(mDlg);

#if 1

    stack->addWidget(mDummyViewer);
    // The simulation draws the view and the NaviCube; the viewer underneath only holds the camera
    // and takes the NaviCube's clicks, so it need not redraw on each camera move.
    mDummyViewer->getSoRenderManager()->setRenderCallback(nullptr, nullptr);

    setCentralWidget(stack);

#else

    mDummyViewer->discardPaintEvent_ = false;

    auto container = new QWidget;
    auto container_layout = new QHBoxLayout;
    container->setLayout(container_layout);
    container_layout->addWidget(stack, 1);
    container_layout->addWidget(mDummyViewer, 1);

    setCentralWidget(container);

#endif

    // Space plays and pauses the simulation while the keyboard is in this view
    qApp->installEventFilter(this);
}

bool ViewCAMSimulator::eventFilter(QObject* watched, QEvent* event)
{
    // claim Space before FreeCAD's show/hide shortcut or a focused button sees it
    const auto type = event->type();
    if ((type == QEvent::ShortcutOverride || type == QEvent::KeyPress) && watched->isWidgetType()
        && isAncestorOf(static_cast<QWidget*>(watched))) {
        auto key = static_cast<QKeyEvent*>(event);
        if (key->key() == Qt::Key_Space && key->modifiers() == Qt::NoModifier) {
            if (type == QEvent::KeyPress && !key->isAutoRepeat()) {
                mGui->togglePlaying();
            }
            event->accept();
            return true;
        }
    }
    return MDIViewWithCamera::eventFilter(watched, event);
}

bool ViewCAMSimulator::onMsg(const char* pMsg)
{
    // TODO: this is a near 1-to-1 code duplication from View3DInventor.cpp

    if (pMsg == "ViewFit"sv) {
        mDummyViewer->viewAll();
        return true;
    }
    else if (pMsg == "ViewBottom"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Bottom));
        return true;
    }
    else if (pMsg == "ViewFront"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Front));
        return true;
    }
    else if (pMsg == "ViewLeft"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Left));
        return true;
    }
    else if (pMsg == "ViewRear"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Rear));
        return true;
    }
    else if (pMsg == "ViewRight"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Right));
        return true;
    }
    else if (pMsg == "ViewTop"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Top));
        return true;
    }
    else if (pMsg == "ViewAxo"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Isometric));
        return true;
    }
    else if (pMsg == "ViewDimetric"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Dimetric));
        return true;
    }
    else if (pMsg == "ViewTrimetric"sv) {
        mDummyViewer->setCameraOrientation(Camera::rotation(Camera::Trimetric));
        return true;
    }
    else if (pMsg == "OrthographicCamera"sv) {
        mDummyViewer->setCameraType(SoOrthographicCamera::getClassTypeId());
        return true;
    }
    else if (pMsg == "PerspectiveCamera"sv) {
        mDummyViewer->setCameraType(SoPerspectiveCamera::getClassTypeId());
        return true;
    }
    else if (pMsg == "ZoomIn"sv) {
        mDummyViewer->navigationStyle()->zoomIn();
        return true;
    }
    else if (pMsg == "ZoomOut"sv) {
        mDummyViewer->navigationStyle()->zoomOut();
        return true;
    }
    else if (pMsg == "StoreWorkingView"sv) {
        mDummyViewer->saveHomePosition();
        return true;
    }
    else if (pMsg == "RecallWorkingView"sv) {
        if (mDummyViewer->hasHomePosition()) {
            mDummyViewer->resetToHomePosition();
        }
        return true;
    }

    return false;
}

bool ViewCAMSimulator::onHasMsg(const char* pMsg) const
{
    constexpr std::string_view supported[] = {
        "ViewFit",
        "ViewBottom",
        "ViewFront",
        "ViewLeft",
        "ViewRear",
        "ViewRight",
        "ViewTop",
        "ViewAxo",
        "ViewDimetric",
        "ViewTrimetric",
        "OrthographicCamera",
        "PerspectiveCamera",
        "ZoomIn",
        "ZoomOut",
        "StoreWorkingView",
        "AllowsOverlayOnHover",
    };

    const auto it = std::find(std::begin(supported), std::end(supported), pMsg);
    if (it != std::end(supported)) {
        return true;
    }

    // FreeCAD rolls its auto-hiding panels away over a window that cannot pan: they stay out until
    // there is a program to watch
    if (pMsg == "CanPan"sv) {
        return !mDlg->hasProgram();
    }

    if (pMsg == "RecallWorkingView"sv) {
        return mDummyViewer->hasHomePosition();
    }

    return false;
}

const std::string& ViewCAMSimulator::getCamera() const
{
    SoCamera* Cam = mDummyViewer->getSoRenderManager()->getCamera();
    if (!Cam) {
        throw Base::RuntimeError("Could not find reference to CAM Simulator camera");
    }
    return SoFCDB::writeNodesToString(Cam);
}

bool ViewCAMSimulator::setCamera(const char* pCamera)
{
    return mDummyViewer->setCamera(pCamera);
}

void ViewCAMSimulator::onSimulationStarted()
{
    // fit camera to scene

    mDummyViewer->viewAll();

    // window title and activate

    App::Document* doc = getAppDocument();
    setWindowTitle(tr("%1 - New CAM Simulator").arg(QString::fromUtf8(doc->getName())));

    Gui::getMainWindow()->setActiveWindow(this);
    show();
}

void ViewCAMSimulator::initCamera()
{
    Gui::Document* doc = Gui::Application::Instance->activeDocument();
    if (!doc) {
        return;
    }

    auto view = dynamic_cast<View3DInventor*>(doc->getActiveView());
    if (!view) {
        return;
    }

    cloneCamera(*view->getViewer()->getCamera());
}

void ViewCAMSimulator::cloneCamera(SoCamera& camera)
{
    const std::string str = SoFCDB::writeNodesToString(&camera);
    mDummyViewer->setCamera(str.c_str());
}

void ViewCAMSimulator::applySettings()
{
    assert(mDummyViewer && mDlg);

    const ParameterGrp::handle hGrpView = App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/View"
    );

    const ParameterGrp::handle hGrpCAM = App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/Mod/CAM"
    );

    mViewSettings = std::make_unique<CAMSimulator::View3DSettings>(hGrpView, *mDummyViewer, *mDlg);
    mCAMSettings = std::make_unique<CAMSettings>(hGrpCAM, *mDlg);
    // NaviCube settings as for the 3D views, applied to the viewer underneath
    mNaviSettings = std::make_unique<Gui::NaviCubeSettings>(
        App::GetApplication().GetParameterGroupByPath("User parameter:BaseApp/Preferences/NaviCube"),
        mDummyViewer
    );

    mViewSettings->applySettings();
    mCAMSettings->applySettings();
    mNaviSettings->applySettings();
}

ViewCAMSimulator* ViewCAMSimulator::clone()
{
    return clone(nullptr);
}

ViewCAMSimulator* ViewCAMSimulator::clone(Gui::Document* doc)
{
    auto viewCam = new ViewCAMSimulator(doc ? doc : getGuiDocument(), nullptr);

    viewCam->cloneFrom(*this);
    viewCam->mDlg->cloneFrom(*mDlg);
    viewCam->mDummyViewer->cloneFrom(*mDummyViewer);

    // camera

    SoCamera& camera = *mDummyViewer->getSoRenderManager()->getCamera();
    viewCam->cloneCamera(camera);

    return viewCam;
}

ViewCAMSimulator& ViewCAMSimulator::instance(Gui::Document* doc)
{
    // The first call comes from CAMSim::resetSimulation giving us the correct document. All
    // subsequent calls don't provide a document and just use the one from resetSimulation.

    if (!viewCAMSimulator) {
        // No simulator exists so we create a new one. We need to make sure that we provide a valid
        // document to the constructor. Otherwise the newly created MDIView will be considered
        // "passive" and will not be able to receive messages from e.g. the view menu.

        if (!doc) {
            throw std::invalid_argument("trying to create a ViewCAMSimulator without a document");
        }

        viewCAMSimulator = new ViewCAMSimulator(doc, nullptr);
        getMainWindow()->addWindow(viewCAMSimulator);
    }
    else if (doc && doc != viewCAMSimulator->getGuiDocument()) {
        // If a document is provided, we make sure that the returned instance belongs to that
        // document. Looking at the constructor of MDIView, it seems the document of a view should
        // not be changed after creating the view (even though there is a setDocument function in
        // BaseView, the constructor of MDIView sets some variables, e.g. ActiveObjects that don't
        // seem to be updated when calling setDocument in BaseView). If the document is different,
        // we clone the simulator with the new document. Cloning the simulator is reasonably fast
        // and should not be noticeable to the user.

        // There was a previous attempt where the simulator was initialized without a document and
        // therefore becoming a "passive" view. Messages where then also delivered to passive views
        // but that caused some issues in the Assembly workbench. See issue #29901.

        auto old = viewCAMSimulator.get();

        viewCAMSimulator = old->clone(doc);
        getMainWindow()->addWindow(viewCAMSimulator);

        old->deleteSelf();
    }

    return *viewCAMSimulator;
}

DlgCAMSimulator& ViewCAMSimulator::dlg()
{
    return *mDlg;
}

Dummy3DViewer& ViewCAMSimulator::viewer()
{
    return *mDummyViewer;
}

PyObject* ViewCAMSimulator::getPyObject()
{
    if (!pythonObject) {
        pythonObject = new ViewCAMSimulatorPy(this);
    }

    Py_INCREF(pythonObject);
    return pythonObject;
}

// ----------------------------------------------------------------------------

namespace
{

// a Coin node as a pivy object, as View3DInventorPy hands them out
Py::Object pivyNode(SoNode* node, const char* type)
{
    if (!node) {
        return Py::None();
    }
    PyObject* proxy = nullptr;
    try {
        proxy = Base::Interpreter().createSWIGPointerObj("pivy.coin", type, static_cast<void*>(node), 1);
    }
    catch (const Base::Exception& e) {
        // PyCXX passes on only Python errors: anything else would end FreeCAD
        throw Py::RuntimeError(e.what());
    }
    node->ref();
    return Py::Object(proxy, true);
}

}  // namespace

void ViewCAMSimulatorPy::init_type()
{
    behaviors().name("ViewCAMSimulatorPy");
    behaviors().doc("Python binding class for the CAM simulator view");
    behaviors().supportRepr();
    behaviors().supportGetattr();
    behaviors().supportSetattr();

    add_noargs_method(
        "getCameraNode",
        &ViewCAMSimulatorPy::getCameraNode,
        "getCameraNode() -> the camera the simulation is drawn with"
    );
    add_noargs_method(
        "getSceneGraph",
        &ViewCAMSimulatorPy::getSceneGraph,
        "getSceneGraph() -> the scene graph of the viewer under the simulation"
    );
    add_noargs_method(
        "getViewer",
        &ViewCAMSimulatorPy::getViewer,
        "getViewer() -> the viewer under the simulation"
    );
    add_noargs_method(
        "getCursorPos",
        &ViewCAMSimulatorPy::getCursorPos,
        "getCursorPos() -> the cursor position in the view, origin bottom left"
    );
    add_varargs_method(
        "getObjectInfo",
        &ViewCAMSimulatorPy::getObjectInfo,
        "getObjectInfo(pos, [radius]) -> {'x', 'y', 'z'} of the stock or model under pos, or None"
    );
    add_varargs_method(
        "cast_to_base",
        &ViewCAMSimulatorPy::cast_to_base,
        "cast_to_base() cast to MDIView class"
    );
    behaviors().readyType();
}

ViewCAMSimulatorPy::ViewCAMSimulatorPy(ViewCAMSimulator* view)
    : base(view)
{}

ViewCAMSimulator* ViewCAMSimulatorPy::getView()
{
    auto view = dynamic_cast<ViewCAMSimulator*>(base.getMDIViewPtr());
    if (!view) {
        throw Py::RuntimeError("Object already deleted");
    }
    return view;
}

Py::Object ViewCAMSimulatorPy::repr()
{
    return Py::String("CAM simulator view");
}

// PyCXX can't sub-class MDIViewPy, so MDIViewPy is a member and its attributes are joined here,
// as MDIViewPagePy does
Py::Object ViewCAMSimulatorPy::getattr(const char* attrName)
{
    getView();
    const std::string name(attrName);
    if (name == "__dict__" || name == "__class__") {
        Py::Dict dict_self(BaseType::getattr("__dict__"));
        Py::Dict dict_base(base.getattr("__dict__"));
        for (const auto& it : dict_base) {
            dict_self.setItem(it.first, it.second);
        }
        return dict_self;
    }

    try {
        return BaseType::getattr(attrName);
    }
    catch (Py::AttributeError& e) {
        e.clear();
        return base.getattr(attrName);
    }
}

Py::Object ViewCAMSimulatorPy::getCameraNode()
{
    SoCamera* camera = getView()->viewer().getSoRenderManager()->getCamera();
    if (!camera) {
        return Py::None();
    }
    // the type names lack the So prefix
    const std::string type = std::string("So") + camera->getTypeId().getName().getString() + " *";
    return pivyNode(camera, type.c_str());
}

Py::Object ViewCAMSimulatorPy::getSceneGraph()
{
    return pivyNode(getView()->viewer().getSceneGraph(), "SoSeparator *");
}

Py::Object ViewCAMSimulatorPy::getViewer()
{
    return Py::asObject(getView()->viewer().getPyObject());
}

Py::Object ViewCAMSimulatorPy::getCursorPos()
{
    Dummy3DViewer& viewer = getView()->viewer();
    const SbVec2s pos = viewer.fromQPoint(viewer.mapFromGlobal(QCursor::pos()));
    return Py::TupleN(Py::Long(pos[0]), Py::Long(pos[1]));
}

Py::Object ViewCAMSimulatorPy::getObjectInfo(const Py::Tuple& args)
{
    Dummy3DViewer& viewer = getView()->viewer();
    PyObject* object;
    float radius = viewer.getPickRadius();
    if (!PyArg_ParseTuple(args.ptr(), "O|f", &object, &radius)) {
        throw Py::Exception();
    }
    const Py::Tuple pos(object);
    const Py::Long x(pos[0]);
    const Py::Long y(pos[1]);

    SoRenderManager* manager = viewer.getSoRenderManager();
    SoRayPickAction action(manager->getViewportRegion());
    action.setPoint(SbVec2s((short)(long)x, (short)(long)y));
    action.setRadius(radius);
    action.apply(manager->getSceneGraph());
    const SoPickedPoint* point = action.getPickedPoint();
    if (!point) {
        return Py::None();
    }

    // the stock and model here are not document objects, so only the point is given
    const SbVec3f p = point->getPoint();
    Py::Dict dict;
    dict.setItem("x", Py::Float(p[0]));
    dict.setItem("y", Py::Float(p[1]));
    dict.setItem("z", Py::Float(p[2]));
    return dict;
}

Py::Object ViewCAMSimulatorPy::cast_to_base(const Py::Tuple& /*args*/)
{
    return Gui::MDIViewPy::create(base.getMDIViewPtr());
}

}  // namespace CAMSimulator
