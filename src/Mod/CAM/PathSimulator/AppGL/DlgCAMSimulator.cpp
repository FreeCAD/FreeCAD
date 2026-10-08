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


#include "DlgCAMSimulator.h"

#include "Dummy3DViewer.h"
#include "GuiDisplay.h"
#include "MillSimulation.h"
#include "ViewCAMSimulator.h"
#include <App/Application.h>
#include <Base/Matrix.h>
#include <Base/Placement.h>
#include <Base/Rotation.h>
#include <Gui/View3DInventorViewer.h>
#include <Inventor/nodes/SoCamera.h>
#include <QSurfaceFormat>
#include <BRepTools.hxx>
#include <deque>
#include <limits>
#include <numeric>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

using namespace std::literals;

namespace CAMSimulator
{

namespace
{

// Base::Matrix4D is row-major, linmath is column-major: transpose while copying
void placementToMatrix(const Base::Placement& placement, mat4x4 out)
{
    const Base::Matrix4D mat = placement.toMatrix();
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 4; r++) {
            out[c][r] = (float)mat[r][c];
        }
    }
}

}  // namespace

float SimShape::maxDimension() const
{
    float xmin = NAN, ymin = NAN, zmin = NAN;
    float xmax = NAN, ymax = NAN, zmax = NAN;

    for (const auto& v : verts) {
        xmin = std::fmin(xmin, v.x);
        ymin = std::fmin(ymin, v.x);
        zmin = std::fmin(zmin, v.x);

        xmax = std::fmax(xmax, v.x);
        ymax = std::fmax(ymax, v.x);
        zmax = std::fmax(zmax, v.x);
    }

    const float xsize = xmax - xmin;
    const float ysize = ymax - ymin;
    const float zsize = zmax - zmin;

    return std::max(std::max(xsize, ysize), zsize);
}


DlgCAMSimulator::DlgCAMSimulator(QWidget* parent)
    : QOpenGLWidget(parent)
{
    QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    int samples = Gui::View3DInventorViewer::getNumSamples();
    if (samples > 1) {
        format.setSamples(samples);
    }
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    setFormat(format);

    setMouseTracking(true);

    mMillSimulator.reset(new MillSimulation);
}

DlgCAMSimulator::~DlgCAMSimulator()
{
    makeCurrent();
    mMillSimulator = nullptr;
}

void DlgCAMSimulator::connectTo(GuiDisplay& gui, Dummy3DViewer& dv)
{
    // connect to gui

    mGui = &gui;
    if (mBackground.isValid()) {
        mGui->setBackgroundColor(mBackground);
    }
    updateGui();

    connect(&gui, &GuiDisplay::play, this, [this](bool b) { mMillSimulator->SetPlaying(b); });

    connect(&gui, &GuiDisplay::singleStep, this, [this] { mMillSimulator->SingleStep(); });

    connect(&gui, &GuiDisplay::nextMark, this, [this] { mMillSimulator->SkipToNextMark(); });
    connect(&gui, &GuiDisplay::previousMark, this, [this] { mMillSimulator->SkipToPreviousMark(); });

    connect(&gui, &GuiDisplay::speedChanged, this, [this](int speed) {
        mMillSimulator->SetSpeed(speed);
    });

    connect(&gui, &GuiDisplay::stageChanged, this, [this](float f) {
        mMillSimulator->SetSimulationStage(f);
    });

    connect(&gui, &GuiDisplay::rotateEnableChanged, this, &DlgCAMSimulator::setRotateEnabled);

    connect(&gui, &GuiDisplay::pathVisibleChanged, this, [this](bool b) {
        mMillSimulator->SetPathVisible(b);
    });

    connect(&gui, &GuiDisplay::ssaoEnableChanged, this, [this](bool b) {
        mMillSimulator->EnableSsao(b);
    });

    connect(&gui, &GuiDisplay::tablePoseEnableChanged, this, [this](bool b) {
        mMillSimulator->EnableTablePose(b);
    });

    connect(&gui, &GuiDisplay::axesEnableChanged, this, [this](bool b) {
        mMillSimulator->EnableAxes(b);
        update();
    });

    connect(&gui, &GuiDisplay::stockVisibleChanged, this, &DlgCAMSimulator::setStockVisible);
    connect(&gui, &GuiDisplay::baseVisibleChanged, this, &DlgCAMSimulator::setBaseVisible);

    // connect to dummy viewer

    mDummyViewer = &dv;

    mDummyViewer->setStockVisible(mMillSimulator->IsStockVisible());
    mDummyViewer->setBaseVisible(mMillSimulator->IsBaseVisible());

    // connect gui and dummy viewer

    connect(
        &gui,
        &GuiDisplay::viewAll,
        &dv,
        static_cast<void (Dummy3DViewer::*)()>(&Dummy3DViewer::viewAll)
    );
}

void DlgCAMSimulator::updateGui()
{
    if (!mGui) {
        return;
    }

    const auto state = mMillSimulator->GetState();

    mGui->setPlaying(state.mSimPlaying);
    mGui->setSpeed(state.mSimSpeed);

    const float stage = state.mTotalTime > 0 ? state.mSimTime / state.mTotalTime : 0.f;
    mGui->setStage(stage, state.mNTotalSteps);
    mGui->setTime(state.mSimTime, state.mTotalTime);
    mGui->setOperationStarts(mMillSimulator->GetOperationStarts());
    mGui->setOperation(QString::fromStdString(mMillSimulator->GetCurrentOperation()));

    QStringList axisNames;
    for (const SimRotaryAxis& axis : mMillSimulator->GetRotaryAxes()) {
        axisNames << QString::fromStdString(axis.name);
    }
    mGui->setRotaryTurns(mMillSimulator->GetRotaryTurns(), axisNames);
    // the feed readout, or the rotary axis angles while an index turn is in progress
    std::vector<float> angles;
    if (mMillSimulator->GetIndexAngles(angles)) {
        mGui->showIndexAngles(axisNames, angles);
    }
    else {
        mGui->setFeed(state.mCurFeed, state.mCurRapid);
    }

    mGui->setStockVisible(state.mViewItems & VIEWITEM_SIMULATION);
    mGui->setBaseVisible(state.mViewItems & VIEWITEM_BASE_SHAPE);

    mGui->setPathVisible(state.mViewPath);
    mGui->setSsaoEnabled(state.mViewSSAO);
    mGui->setTablePoseEnabled(state.mViewTablePose);
    mGui->setAxesEnabled(state.mViewAxes);
    mGui->setFps(mFps, mDebugFps);

    if (mDummyViewer && !mDummyViewer->isAnimating()) {
        mGui->setRotateEnabled(false);
    }
}

void DlgCAMSimulator::cloneFrom(const DlgCAMSimulator& from)
{
    mNeedsInitialize = true;
    mNeedsClear = true;
    setAnimating(from.mAnimating);

    mQuality = from.mQuality;

    mGCode = from.mGCode;
    mTools = from.mTools;
    mRotaryAxes = from.mRotaryAxes;

    mStock = from.mStock;
    mStock.needsUpdate = true;

    mBase = from.mBase;
    mBase.needsUpdate = true;

    setWorkZero(from.mWorkZero);

    const auto state = from.mMillSimulator->GetState();
    mState = std::make_unique<MillSimulationState>(state);
}

DlgCAMSimulator* DlgCAMSimulator::instance(Gui::Document* doc)
{
    return &ViewCAMSimulator::instance(doc).dlg();
}

void DlgCAMSimulator::setAnimating(bool animating)
{
    if (animating == mAnimating) {
        return;
    }

    mAnimating = animating;

    if (animating && mAnimatingTimer == 0) {
        mAnimatingTimer = startTimer(0);
    }
    else if (!animating && mAnimatingTimer != 0) {
        killTimer(mAnimatingTimer);
        mAnimatingTimer = 0;
    }
}

void DlgCAMSimulator::startSimulation(const Part::TopoShape& stock, float quality)
{
    mQuality = quality;
    // a debugging switch, set only in the parameter editor
    mDebugFps = App::GetApplication()
                    .GetParameterGroupByPath("User parameter:BaseApp/Preferences/Mod/CAM/Simulator")
                    ->GetBool("DebugFps", false);
    mNeedsInitialize = true;

    setStockShape(stock, 1);
    setAnimating(true);

    Q_EMIT simulationStarted();
}

void DlgCAMSimulator::resetSimulation()
{
    mNeedsClear = true;

    mGCode.clear();
    mTools.clear();
    mRotaryAxes.clear();
    setWorkZero(Base::Placement());
    mStock = {};
    mBase = {};
}

void DlgCAMSimulator::addGcodeCommand(const char* cmd)
{
    SimGCode gcode;
    gcode.line = cmd;
    mGCode.push_back(gcode);
}

void DlgCAMSimulator::beginOperation(const std::string& name)
{
    SimGCode gcode;
    gcode.line = name;
    gcode.isOpStart = true;
    mGCode.push_back(gcode);
}

void DlgCAMSimulator::setRotaryAxes(const std::vector<SimRotaryAxis>& axes)
{
    mRotaryAxes = axes;
}

void DlgCAMSimulator::setWorkZero(const Base::Placement& zero)
{
    mWorkZero = zero;
    mat4x4 mat;
    placementToMatrix(zero, mat);
    mMillSimulator->mAxisIndicators.SetWorkZero(mat);
}

void DlgCAMSimulator::setFrame(
    const Base::Placement& placement,
    const Base::Rotation& pose,
    float indexRate,
    const std::vector<float>& angles
)
{
    SimGCode gcode;
    gcode.isFrame = true;
    placementToMatrix(placement, gcode.frame.mat);
    // Base::Rotation's quaternion order is x, y, z, w, the same as linmath's
    double q[4];
    placement.getRotation().getValue(q[0], q[1], q[2], q[3]);
    for (int i = 0; i < 4; i++) {
        gcode.frame.rot[i] = (float)q[i];
    }
    pose.getValue(q[0], q[1], q[2], q[3]);
    for (int i = 0; i < 4; i++) {
        gcode.frame.pose[i] = (float)q[i];
    }
    gcode.frame.indexRate = indexRate;
    gcode.frame.angles = angles;
    mGCode.push_back(gcode);
}

void DlgCAMSimulator::addTool(
    const std::vector<float>& toolProfilePoints,
    int toolNumber,
    float diameter,
    float resolution
)
{
    Q_UNUSED(resolution)

    std::string toolCmd = "T" + std::to_string(toolNumber);
    addGcodeCommand(toolCmd.c_str());
    mTools.emplace_back(toolProfilePoints, toolNumber, diameter);
}

static SimShape getMeshData(const Part::TopoShape& shape, float resolution)
{
    SimShape ret;

    // A copy without the triangles the shape carries, the 3D view's or a run's before: they are
    // kept when fine enough, so the stock and the model would each be meshed as the view last
    // drew them, unlike each other and unlike the next run.
    Part::TopoShape fresh(shape.makeElementCopy());
    if (!fresh.isNull()) {
        BRepTools::Clean(fresh.getShape());
    }
    std::vector<int> normalCount;
    int nVerts = 0;
    for (auto& shape : fresh.getSubTopoShapes(TopAbs_FACE)) {
        std::vector<Base::Vector3d> points;
        std::vector<Data::ComplexGeoData::Facet> facets;
        shape.getFaces(points, facets, resolution);

        std::vector<Base::Vector3d> normals(points.size());
        std::vector<int> normalCount(points.size());

        // copy triangle indices and calculate normals
        for (auto face : facets) {
            ret.indices.push_back(face.I1 + nVerts);
            ret.indices.push_back(face.I2 + nVerts);
            ret.indices.push_back(face.I3 + nVerts);

            // calculate normal
            Base::Vector3d vAB = points[face.I2] - points[face.I1];
            Base::Vector3d vAC = points[face.I3] - points[face.I1];
            Base::Vector3d vNorm = vAB.Cross(vAC).Normalize();

            normals[face.I1] += vNorm;
            normals[face.I2] += vNorm;
            normals[face.I3] += vNorm;

            normalCount[face.I1]++;
            normalCount[face.I2]++;
            normalCount[face.I3]++;
        }

        // copy points and set normals
        for (unsigned int i = 0; i < points.size(); i++) {
            Base::Vector3d& point = points[i];
            Base::Vector3d& normal = normals[i];
            int count = normalCount[i];
            normal /= count;
            ret.verts.push_back(Vertex(point.x, point.y, point.z, normal.x, normal.y, normal.z));
        }

        nVerts = ret.verts.size();
    }

    ret.needsUpdate = true;
    return ret;
}

void DlgCAMSimulator::setStockShape(const Part::TopoShape& shape, float resolution)
{
    mStock = getMeshData(shape, resolution);

    if (mDummyViewer) {
        mDummyViewer->setStockShape(shape);
    }

    update();
}

void DlgCAMSimulator::setStockVisible(bool b)
{
    if (b == mMillSimulator->IsStockVisible()) {
        return;
    }

    mMillSimulator->SetStockVisible(b);

    if (mDummyViewer) {
        mDummyViewer->setStockVisible(b);
    }

    update();
}

void DlgCAMSimulator::setBaseShape(const Part::TopoShape& shape, float resolution)
{
    mBase = getMeshData(shape, resolution);

    if (mDummyViewer) {
        mDummyViewer->setBaseShape(shape);
    }

    update();
}

void DlgCAMSimulator::setBaseVisible(bool b)
{
    if (b == mMillSimulator->IsBaseVisible()) {
        return;
    }

    mMillSimulator->SetBaseVisible(b);

    if (mDummyViewer) {
        mDummyViewer->setBaseVisible(b);
    }

    update();
}

// this is very similar to DemoMode::getDirection in Gui/DemoMode.cpp

static SbVec3f getRotationDirection(Gui::View3DInventorViewer* viewer)
{
    const SbVec3f viewAxis = {0, 0, -1};

    SoCamera* cam = viewer->getSoRenderManager()->getCamera();
    if (!cam) {
        return viewAxis;
    }
    SbRotation rot = cam->orientation.getValue();
    SbRotation inv = rot.inverse();
    SbVec3f vec(viewAxis);
    inv.multVec(vec, vec);
    if (vec.length() < std::numeric_limits<float>::epsilon()) {
        vec = viewAxis;
    }
    vec.normalize();
    return vec;
}

void DlgCAMSimulator::setRotateEnabled(bool b)
{
    if (b) {
        mDummyViewer->startSpinningAnimation(getRotationDirection(mDummyViewer), 0.5f);
    }
    else {
        mDummyViewer->stopAnimating();
    }
}

void DlgCAMSimulator::setBackgroundColor(const QColor& c)
{
    mMillSimulator->SetBackgroundColor({c.redF(), c.greenF(), c.blueF()});
    mBackground = c;
    if (mGui) {
        mGui->setBackgroundColor(c);
    }
    update();
}

void DlgCAMSimulator::setAxisColors(unsigned long x, unsigned long y, unsigned long z, unsigned long origin)
{
    mMillSimulator->mAxisIndicators.SetColors(x, y, z, origin);
    update();
}

void DlgCAMSimulator::setPathColor(const QColor& normal, const QColor& rapid)
{
    const vec3 vnormal = {normal.redF(), normal.greenF(), normal.blueF()};
    const vec3 vrapid = {rapid.redF(), rapid.greenF(), rapid.blueF()};
    mMillSimulator->SetPathColor(vnormal, vrapid);
}

void DlgCAMSimulator::timerEvent(QTimerEvent* event)
{
    (void)event;

    // The viewer underneath renders the NaviCube; paintGL() draws its image over the simulation,
    // in place of the corner axis triad.
    if (mDummyViewer && mDummyViewer->updateNaviCube()) {
        mMillSimulator->mAxisIndicators.ShowCornerTriad(mDummyViewer->naviCubeImage().isNull());
    }

    update();

    // TODO: keep things simple for now, should probably only update gui if something changed

    updateGui();
}

void DlgCAMSimulator::updateResources()
{
    // clear simulator

    if (mNeedsClear) {
        mMillSimulator->Clear();
        mLastGCode = 0;
        mNeedsClear = false;
    }

    // update gcode

    for (int i = mLastGCode; i < (int)mGCode.size(); i++) {
        const SimGCode& cmd = mGCode[i];
        if (cmd.isFrame) {
            mMillSimulator->SetFrame(cmd.frame);
        }
        else if (cmd.isOpStart) {
            mMillSimulator->BeginOperation(cmd.line);
        }
        else {
            mMillSimulator->AddGcodeLine(cmd.line.c_str());
        }
    }

    mLastGCode = mGCode.size();

    // update tools

    for (const auto& tool : mTools) {
        if (!mMillSimulator->ToolExists(tool.id)) {
            mMillSimulator->AddTool(tool.profile, tool.id, tool.diameter);
        }
    }

    // initialize simulator

    if (mNeedsInitialize) {
        // TODO: mStock is set when we arrive here, still this could be handled nicer
        const float maxStockDimension = mStock.maxDimension();

        mMillSimulator->SetRotaryAxes(mRotaryAxes);
        mMillSimulator->InitSimulation(mQuality, maxStockDimension);
        mNeedsInitialize = false;

        mLastProcessSim = clock::time_point::min();
    }

    // update stock and base

    if (mStock.needsUpdate) {
        mMillSimulator->SetArbitraryStock(mStock.verts, mStock.indices);
        mStock.needsUpdate = false;
    }

    if (mBase.needsUpdate) {
        mMillSimulator->SetBaseObject(mBase.verts, mBase.indices);
        mBase.needsUpdate = false;
    }

    // update state

    if (mState) {
        mMillSimulator->SetState(*mState);
        mState = nullptr;
    }
}

void DlgCAMSimulator::updateWindowScale()
{
    const qreal ratio = devicePixelRatioF();
    mMillSimulator->mAxisIndicators.SetPixelRatio((float)ratio);
    mMillSimulator->UpdateWindowScale(width() * ratio, height() * ratio);
}

void DlgCAMSimulator::updateCamera()
{
    if (!mDummyViewer) {
        return;
    }

    const SoCamera& camera = *mDummyViewer->getCamera();
    mMillSimulator->UpdateCamera(camera);
}

void DlgCAMSimulator::initializeGL()
{
    gOpenGLFunctions.initializeOpenGLFunctions();
}

void DlgCAMSimulator::paintGL()
{
    updateResources();

    // We need to call updateWindowScale on every render since the devicePixelRatio we get in
    // resizeGL might be wrong on the first resize.

    updateWindowScale();
    updateCamera();

    const auto now = clock::now();
    const auto elapsed = mLastProcessSim != clock::time_point::min() ? now - mLastProcessSim : 0s;

#if 0

    static std::deque<clock::duration> q;
    while (q.size() >= 60) {
        q.pop_front();
    }

    q.push_back(elapsed);

    const auto average = std::accumulate(q.begin(), q.end(), clock::duration()) / (float)q.size();

    std::cerr
        << "elapsed: "
        << std::chrono::duration_cast<std::chrono::duration<float, std::milli>>(average).count()
        << "ms" << std::endl;

#endif


    mMillSimulator->ProcessSim(elapsed);

    // frames per second over about the last second, to compare drawing methods
    if (mLastProcessSim != clock::time_point::min()) {
        mFrameTimes.push_back(now);
        while (mFrameTimes.size() > 2 && now - mFrameTimes.front() > std::chrono::seconds(1)) {
            mFrameTimes.pop_front();
        }
        const float span
            = std::chrono::duration<float>(mFrameTimes.back() - mFrameTimes.front()).count();
        mFps = span > 0 ? (float)(mFrameTimes.size() - 1) / span : 0.f;
    }

    mLastProcessSim = now;

    // Paint the axis indicators, then the NaviCube image where the viewer underneath takes its
    // clicks, from a clean GL state.
    glUseProgram(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_CULL_FACE);
    glActiveTexture(GL_TEXTURE0);
    QPainter painter(this);
    mMillSimulator->mAxisIndicators.Paint(painter);
    if (mDummyViewer && !mDummyViewer->naviCubeImage().isNull()) {
        const qreal ratio = mDummyViewer->devicePixelRatioF();
        const QRect cube = mDummyViewer->naviCubeRect();
        painter.drawImage(
            QRectF(cube.x() / ratio, cube.y() / ratio, cube.width() / ratio, cube.height() / ratio),
            mDummyViewer->naviCubeImage()
        );
    }
}

void DlgCAMSimulator::resizeGL(int w, int h)
{
    (void)w, (void)h;
}

}  // namespace CAMSimulator
