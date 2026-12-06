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

#include "CAMSettings.h"
#include "Dummy3DViewer.h"
#include "GuiDisplay.h"
#include "MillSimulation.h"
#include "SimUnits.h"
#include "ViewCAMSimulator.h"
#include <atomic>
#include <Base/Matrix.h>
#include <Base/Placement.h>
#include <Base/Rotation.h>
#include <Gui/MainWindow.h>
#include <Gui/View3DInventorViewer.h>
#include <Inventor/nodes/SoCamera.h>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMetaMethod>
#include <QPointer>
#include <QRegularExpression>
#include <QScreen>
#include <QSurfaceFormat>
#include <BRepTools.hxx>
#include <chrono>
#include <deque>
#include <limits>
#include <numeric>
#include <string>
#include <utility>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

using namespace std::literals;

namespace CAMSimulator
{

namespace
{

// A path command's line in the post's units: its lengths in the post's length unit, its feed per
// minute. In the user's unit schema, with no post to follow, it stays as the path has it.
std::string inPostUnits(const std::string& line)
{
    if (simUnits() == SimUnits::Schema || line.empty() || line[0] == '(') {
        return line;
    }
    double length = 1;
    double feed = 1;
    std::string unit;
    simLengthUnit(length, unit);
    simFeedUnit(0, feed, unit);
    static const QRegularExpression word(QStringLiteral("([A-Z])(-?\\d+(?:\\.\\d+)?)"));
    const QString text = QString::fromStdString(line);
    QString shown;
    qsizetype from = 0;
    for (auto it = word.globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QChar letter = m.captured(1).at(0);
        double factor = 0;
        if (QStringLiteral("XYZIJKRQ").contains(letter)) {
            factor = length;
        }
        else if (letter == QLatin1Char('F')) {
            factor = feed;
        }
        if (factor == 0) {
            continue;
        }
        shown += text.mid(from, m.capturedStart() - from) + letter
            + QString::number(m.captured(2).toDouble() / factor, 'f', 6);
        from = m.capturedEnd();
    }
    shown += text.mid(from);
    return shown.toStdString();
}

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

// A panel switch passed straight to the simulation. kept: the preference it is kept in between
// sessions and its place in the state, none for the compare view (ViewItems keeps it). drive:
// the signal the panel sends, the simulation's setter it calls, and whether that redraws at once.
struct ViewSwitch
{
    struct
    {
        const char* key = nullptr;
        bool MillSimulationState::* state = nullptr;
    } kept;
    struct
    {
        void (GuiDisplay::*changed)(bool) = nullptr;
        void (MillSimulation::*apply)(bool) = nullptr;
        bool redraw = false;
    } drive;
};

const ViewSwitch ViewSwitches[] = {
    {{"ViewPath", &MillSimulationState::mViewPath},
     {&GuiDisplay::pathVisibleChanged, &MillSimulation::SetPathVisible}},
    {{"AmbientOcclusion", &MillSimulationState::mViewSSAO},
     {&GuiDisplay::ssaoEnableChanged, &MillSimulation::EnableSsao}},
    {{"Outlines", &MillSimulationState::mViewEdges},
     {&GuiDisplay::edgesEnableChanged, &MillSimulation::EnableEdges}},
    {{"Antialias", &MillSimulationState::mAntialias},
     {&GuiDisplay::antialiasEnableChanged, &MillSimulation::EnableAntialias}},
    {{"TablePose", &MillSimulationState::mViewTablePose},
     {&GuiDisplay::tablePoseEnableChanged, &MillSimulation::EnableTablePose}},
    {{"Dexel", &MillSimulationState::mDexelEngine},
     {&GuiDisplay::dexelEnableChanged, &MillSimulation::EnableDexel}},
    {{"Axes", &MillSimulationState::mViewAxes},
     {&GuiDisplay::axesEnableChanged, &MillSimulation::EnableAxes, true}},
    {{"PauseAtStops", &MillSimulationState::mPauseAtStops},
     {&GuiDisplay::pauseAtStopsChanged, &MillSimulation::EnablePauseAtStops}},
    {{"PauseAtToolChanges", &MillSimulationState::mPauseAtToolChanges},
     {&GuiDisplay::pauseAtToolChangesChanged, &MillSimulation::EnablePauseAtToolChanges}},
};

}  // namespace
float SimShape::maxDimension() const
{
    float xmin = NAN, ymin = NAN, zmin = NAN;
    float xmax = NAN, ymax = NAN, zmax = NAN;

    for (const auto& v : verts) {
        xmin = std::fmin(xmin, v.x);
        ymin = std::fmin(ymin, v.y);
        zmin = std::fmin(zmin, v.z);

        xmax = std::fmax(xmax, v.x);
        ymax = std::fmax(ymax, v.y);
        zmax = std::fmax(zmax, v.z);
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
    // restore the switches from last time
    MillSimulationState state = mMillSimulator->GetState();
    loadViewState(state);
    mState = std::make_unique<MillSimulationState>(state);
    // brought to the front from behind another tab: draw again (see onScreen)
    if (Gui::MainWindow* main = Gui::getMainWindow()) {
        connect(main->getMdiArea(), &QMdiArea::subWindowActivated, this, &DlgCAMSimulator::wake);
    }
}

bool DlgCAMSimulator::onScreen() const
{
    if (!isVisible()) {
        return false;
    }
    // A tab behind another stays visible to Qt; it shows only as the main window's current one.
    // Undocked, the simulation has its own window.
    QMdiArea* area = Gui::getMainWindow() ? Gui::getMainWindow()->getMdiArea() : nullptr;
    if (!area || area->viewMode() != QMdiArea::TabbedView) {
        return true;
    }
    for (QWidget* w = parentWidget(); w; w = w->parentWidget()) {
        if (auto sub = qobject_cast<QMdiSubWindow*>(w)) {
            return sub == area->currentSubWindow();
        }
    }
    return true;
}

void DlgCAMSimulator::loadViewState(MillSimulationState& state)
{
    const ParameterGrp::handle p = SimulatorParams();
    state.mViewItems = (int)p->GetInt("ViewItems", state.mViewItems);
    for (const ViewSwitch& s : ViewSwitches) {
        if (s.kept.key != nullptr) {
            state.*s.kept.state = p->GetBool(s.kept.key, state.*s.kept.state);
        }
    }
}

void DlgCAMSimulator::saveViewState()
{
    const MillSimulationState& state = mMillSimulator->GetState();
    const ParameterGrp::handle p = SimulatorParams();
    p->SetInt("ViewItems", state.mViewItems);
    for (const ViewSwitch& s : ViewSwitches) {
        if (s.kept.key != nullptr) {
            // a stock the dexels could not take is drawn with CSG; Dexel stays the choice kept
            const bool fellBack = s.kept.state == &MillSimulationState::mDexelEngine
                && mMillSimulator->DexelFellBack();
            p->SetBool(s.kept.key, state.*s.kept.state || fellBack);
        }
    }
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
    mShownTimes = -1;
    updateGui();

    connect(&gui, &GuiDisplay::play, this, [this](bool b) { mMillSimulator->SetPlaying(b); });

    connect(&gui, &GuiDisplay::singleStep, this, [this] { mMillSimulator->SingleStep(); });
    connect(&gui, &GuiDisplay::stepLine, this, [this] { mMillSimulator->StepLine(); });

    connect(&gui, &GuiDisplay::nextMark, this, [this] { mMillSimulator->SkipToNextMark(); });
    connect(&gui, &GuiDisplay::previousMark, this, [this] { mMillSimulator->SkipToPreviousMark(); });

    connect(&gui, &GuiDisplay::speedChanged, this, [this](float speed) {
        mMillSimulator->SetSpeed(speed);
    });

    connect(&gui, &GuiDisplay::stageChanged, this, [this](float f) {
        mMillSimulator->SetSimulationStage(f);
    });

    connect(&gui, &GuiDisplay::rotateEnableChanged, this, &DlgCAMSimulator::setRotateEnabled);
    connect(&gui, &GuiDisplay::programLineClicked, this, [this](int line) {
        mMillSimulator->JumpToLine(line);
        update();
    });
    connect(&gui, &GuiDisplay::stockVisibleChanged, this, &DlgCAMSimulator::setStockVisible);
    connect(&gui, &GuiDisplay::baseVisibleChanged, this, &DlgCAMSimulator::setBaseVisible);

    // apply each switch, then save it for next time
    for (const ViewSwitch& s : ViewSwitches) {
        connect(&gui, s.drive.changed, this, [this, &s](bool b) {
            (mMillSimulator.get()->*s.drive.apply)(b);
            if (s.drive.redraw) {
                update();
            }
            saveViewState();
        });
    }
    auto keep = [this] {
        saveViewState();
    };
    for (auto signal : {&GuiDisplay::stockVisibleChanged, &GuiDisplay::baseVisibleChanged}) {
        connect(&gui, signal, this, keep);
    }
    // every control changes what is shown: draw it (after the connections above apply it)
    const QMetaObject* controls = gui.metaObject();
    const QMetaMethod wakeMethod = metaObject()->method(metaObject()->indexOfSlot("wake()"));
    for (int i = controls->methodOffset(); i < controls->methodCount(); i++) {
        if (controls->method(i).methodType() == QMetaMethod::Signal) {
            connect(&gui, controls->method(i), this, wakeMethod);
        }
    }

    // connect to dummy viewer

    mDummyViewer = &dv;
    // the camera moved, or the NaviCube changed
    dv.setChangedCallback([self = QPointer<DlgCAMSimulator>(this)] {
        if (self) {
            self->wake();
        }
    });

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

    // the readout box and the program listing wait for the simulation to be ready
    mGui->setReady(state.mNPathSteps > 0);
    mGui->setPlaying(state.mSimPlaying);
    mGui->setSpeed(state.mSimSpeed);

    const float stage = state.mTotalTime > 0 ? state.mSimTime / state.mTotalTime : 0.f;
    mGui->setStage(stage, state.mNTotalSteps);
    mGui->setTime(state.mSimTime, state.mTotalTime);
    mGui->setOperationStarts(mMillSimulator->GetOperationStarts());
    int opCount = 0;
    const int opIndex = mMillSimulator->GetCurrentOperationIndex(opCount);
    mGui->setOperation(QString::fromStdString(mMillSimulator->GetCurrentOperation()), opIndex, opCount);
    // the bars measure the feed and spindle against the machine's fastest, else the program's;
    // these and the pauses change only when the program is timed
    if (mMillSimulator->TimesComputed() != mShownTimes) {
        mShownTimes = mMillSimulator->TimesComputed();
        mGui->setRates(
            mMachineFeed > 0 ? mMachineFeed : mMillSimulator->GetFastestFeed(),
            mMachineRpm > 0 ? mMachineRpm : mMillSimulator->GetFastestSpindle()
        );
        mGui->setPauses(mMillSimulator->GetPauses(false), mMillSimulator->GetPauses(true));
    }
    // the tool in the spindle, named as the Job names it (the first of its number is the one
    // used), and the tool the next change takes
    const int next = opIndex >= 0 && opIndex < (int)mOpNextTools.size() ? mOpNextTools[opIndex] : 0;
    const EndMill* tool = mMillSimulator->GetCurrentTool();
    // a probe's or a laser's spindle does not turn
    bool spins = true;
    if (tool != nullptr) {
        const auto named = std::ranges::find(mTools, tool->toolId, &SimTool::id);
        const bool known = named != mTools.end();
        spins = !known || named->spins;
        mGui->setTool(
            tool->toolId,
            QString::fromStdString(known ? named->name : std::string()),
            tool->radius * 2,
            next
        );
    }
    else {
        mGui->setTool(-1, {}, 0, 0);
    }
    mGui->setSpindle(state.mCurSpindle, state.mCurCutting && spins);

    QStringList axisNames;
    for (const SimRotaryAxis& axis : mMillSimulator->GetRotaryAxes()) {
        axisNames << QString::fromStdString(axis.name);
    }
    mGui->setRotaryTurns(mMillSimulator->GetRotaryTurns(), axisNames);
    // the tool tip and rotary positions, as a machine's display reads them, and how far the
    // move still goes
    vec3 tip;
    std::vector<float> turned;
    if (mMillSimulator->GetCurrentPosition(tip, turned)) {
        vec3 toGo = {0, 0, 0};
        std::vector<float> turnsToGo;
        mMillSimulator->GetDistanceToGo(toGo, turnsToGo);
        mGui->setPosition(
            {tip[0], tip[1], tip[2]},
            axisNames,
            turned,
            {toGo[0], toGo[1], toGo[2]},
            turnsToGo
        );
    }
    else {
        mGui->setPosition({}, axisNames, {}, {}, {});
    }
    // the rotary angles during an index turn, else the feed
    std::vector<float> angles;
    if (mMillSimulator->GetIndexAngles(angles)) {
        mGui->showIndexAngles(axisNames, angles);
    }
    else {
        mGui->setFeed(state.mCurFeed, state.mCurRapid, state.mCurCutting);
    }

    mGui->setStockVisible(state.mViewItems & VIEWITEM_SIMULATION);
    mGui->setBaseVisible(state.mViewItems & VIEWITEM_BASE_SHAPE);

    // the plain switch buttons; setSwitch passes over the rest, which have setters of their own
    for (const ViewSwitch& s : ViewSwitches) {
        if (s.kept.state != nullptr) {
            mGui->setSwitch(s.drive.changed, state.*s.kept.state);
        }
    }
    mGui->setTablePose(state.mViewTablePose);
    mGui->setDexelEnabled(state.mDexelEngine);
    // the listing, with the current line and the lines that hit something
    if (mListingChanged) {
        QStringList rows;
        rows.reserve((int)mListing.size());
        // show numbers to three places, four in inches, as a post writes them
        static const QRegularExpression number(QStringLiteral("([A-Z])(-?\\d+\\.\\d+)"));
        const int places = simUnits() == SimUnits::Imperial ? 4 : 3;
        // numbered as listed: the lines left out take no number
        int listed = 0;
        for (size_t r = 0; r < mListing.size(); r++) {
            QString text = QString::fromStdString(mListing[r]);
            if (mListingLines[r] < 0) {
                rows << QStringLiteral("== %1 ==").arg(text);
                continue;
            }
            QString shown;
            qsizetype from = 0;
            for (auto it = number.globalMatch(text); it.hasNext();) {
                const QRegularExpressionMatch m = it.next();
                shown += text.mid(from, m.capturedStart() - from) + m.captured(1);
                QString value = QString::number(m.captured(2).toDouble(), 'f', places);
                while (value.endsWith(QLatin1Char('0'))) {
                    value.chop(1);
                }
                if (value.endsWith(QLatin1Char('.'))) {
                    value.chop(1);
                }
                shown += value == QLatin1String("-0") ? QStringLiteral("0") : value;
                from = m.capturedEnd();
            }
            shown += text.mid(from);
            rows << QStringLiteral("N%1  %2").arg(++listed).arg(shown);
        }
        mGui->setProgram(rows, mListingLines);
        mListingChanged = false;
        mListedLine = -2;
    }
    const int line = mMillSimulator->GetCurrentLine();
    if (line != mListedLine) {
        mGui->setProgramLine(line);
        mListedLine = line;
    }
    // the frame rate only with DebugFps on, where every frame is drawn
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
    mDetail = from.mDetail;

    mGCode = from.mGCode;
    mTools = from.mTools;
    mRotaryAxes = from.mRotaryAxes;

    mStock = from.mStock;
    mStock.needsUpdate = true;
    mStockDetailed = from.mStockDetailed;

    mBase = from.mBase;
    mBaseNeedsUpdate = true;

    setWorkZero(from.mWorkZero);

    auto state = from.mMillSimulator->GetState();
    // the copy tries the dexels again, as a new stock does
    state.mDexelEngine = state.mDexelEngine || from.mMillSimulator->DexelFellBack();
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

    if (animating) {
        wake();
    }
    else if (mAnimatingTimer != 0) {
        killTimer(mAnimatingTimer);
        mAnimatingTimer = 0;
    }
}

void DlgCAMSimulator::wake()
{
    mFrameWanted = true;
    if (mAnimating && mAnimatingTimer == 0) {
        mAnimatingTimer = startTimer(0);
    }
}

void DlgCAMSimulator::startSimulation(const Part::TopoShape& stock, float quality, float detail)
{
    mQuality = quality;
    mDetail = detail;
    mNeedsInitialize = true;
    // a debugging switch, set only in the parameter editor
    mDebugFps = SimulatorParams()->GetBool("DebugFps", false);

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
    mMachineFeed = 0;
    mMachineRpm = 0;
    setWorkZero(Base::Placement());
    mStock = {};
    // a Job without a model leaves none of the last one's behind
    mBase.clear();
    mBaseNeedsUpdate = true;
}

void DlgCAMSimulator::addGcodeCommand(const char* cmd, bool listed, const std::string& program)
{
    mHasProgram = true;
    SimGCode gcode;
    gcode.line = cmd;
    gcode.program = program;
    gcode.listed = listed;
    mGCode.push_back(gcode);
}

void DlgCAMSimulator::beginOperation(const std::string& name, int next, bool roughing)
{
    SimGCode gcode;
    gcode.line = name;
    gcode.isOpStart = true;
    gcode.roughing = roughing;
    gcode.nextTool = next;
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

void DlgCAMSimulator::setMachineRates(float feed, float rpm)
{
    mMachineFeed = feed;
    mMachineRpm = rpm;
}

void DlgCAMSimulator::setFrame(
    const Base::Placement& placement,
    const Base::Rotation& pose,
    float indexRate,
    const std::vector<float>& angles,
    const Base::Placement& program
)
{
    SimGCode gcode;
    gcode.isFrame = true;
    placementToMatrix(placement, gcode.frame.mat);
    placementToMatrix(program, gcode.frame.program);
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
    float resolution,
    const std::string& name,
    bool spins,
    bool toothed
)
{
    // the tool the operation uses; not listed: the post writes no such T word (an M6 changes the
    // tool)
    std::string toolCmd = "T" + std::to_string(toolNumber);
    addGcodeCommand(toolCmd.c_str(), false);
    mTools.push_back({
        toolProfilePoints,
        toolNumber,
        diameter,
        resolution,
        name,
        spins,
        toothed,
    });
}

// A stock with more faces than a box has shapes of its own, such as one cut by an earlier Job
// (see DexelSimulation::PlanSpacing).
constexpr unsigned long PlainStockFaces = 6;

static bool hasShapesOfItsOwn(const Part::TopoShape& shape)
{
    if (shape.countSubShapes(TopAbs_FACE) > PlainStockFaces) {
        return true;
    }
    // so has one with a face that is not flat, such as a round blank
    for (const Part::TopoShape& face : shape.getSubTopoShapes(TopAbs_FACE)) {
        if (!face.isPlanarFace()) {
            return true;
        }
    }
    return false;
}

// The shape's faces meshed: their vertices, with normals, and their triangles' vertex numbers
static void meshFaces(
    const Part::TopoShape& shape,
    float resolution,
    std::vector<Vertex>& verts,
    std::vector<int>& indices
)
{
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
            indices.push_back(face.I1 + nVerts);
            indices.push_back(face.I2 + nVerts);
            indices.push_back(face.I3 + nVerts);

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
            verts.push_back(Vertex(point.x, point.y, point.z, normal.x, normal.y, normal.z));
        }

        nVerts = verts.size();
    }
}

// The shape's mesh; with wide set, its wideIndices too.
static SimShape getMeshData(const Part::TopoShape& shape, float resolution, bool wide = false)
{
    SimShape ret;
    std::vector<int> indices;
    meshFaces(shape, resolution, ret.verts, indices);
    ret.indices.assign(indices.begin(), indices.end());
    if (wide) {
        ret.wideIndices.assign(indices.begin(), indices.end());
    }
    ret.needsUpdate = true;
    return ret;
}

namespace
{


// Meshes the shape face by face, grouping faces into pieces of at most MaxShortVertices.
std::vector<SimShape> meshInPieces(const Part::TopoShape& shape, float resolution)
{
    std::vector<SimShape> pieces;
    for (auto& face : shape.getSubTopoShapes(TopAbs_FACE)) {
        std::vector<Vertex> verts;
        std::vector<int> indices;
        meshFaces(face, resolution, verts, indices);
        if (verts.size() > (size_t)MaxShortVertices) {
            // a face too big for one piece: its triangles spread over pieces of their own, each
            // with the vertices it uses
            std::vector<int> local(verts.size(), -1);  // each vertex's number in the last piece
            pieces.emplace_back();
            for (size_t t = 0; t + 2 < indices.size(); t += 3) {
                if (pieces.back().verts.size() + 3 > (size_t)MaxShortVertices) {
                    pieces.emplace_back();
                    std::ranges::fill(local, -1);
                }
                SimShape& piece = pieces.back();
                for (size_t k = t; k < t + 3; k++) {
                    int& at = local[indices[k]];
                    if (at < 0) {
                        at = (int)piece.verts.size();
                        piece.verts.push_back(verts[indices[k]]);
                    }
                    piece.indices.push_back((GLushort)at);
                }
            }
            continue;
        }
        SimShape mesh;
        mesh.verts = std::move(verts);
        mesh.indices.assign(indices.begin(), indices.end());
        if (mesh.verts.empty()) {
            continue;
        }
        if (pieces.empty()
            || pieces.back().verts.size() + mesh.verts.size() > (size_t)MaxShortVertices) {
            pieces.emplace_back();
        }
        SimShape& piece = pieces.back();
        const auto offset = (GLushort)piece.verts.size();
        piece.verts.insert(piece.verts.end(), mesh.verts.begin(), mesh.verts.end());
        for (GLushort i : mesh.indices) {
            piece.indices.push_back((GLushort)(i + offset));
        }
    }
    return pieces;
}

}  // namespace

bool DlgCAMSimulator::plannedRays(float& spacing, float& closest, int& coarsened) const
{
    // none while a new start waits: the old stock's would pass for the new settings'
    return !mNeedsInitialize && mMillSimulator
        && mMillSimulator->mDexelSim.Planned(spacing, closest, coarsened);
}

void DlgCAMSimulator::setStockShape(const Part::TopoShape& shape, float resolution)
{
    mStockDetailed = hasShapesOfItsOwn(shape);
    mStock = getMeshData(shape, resolution, true);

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
    mBase = meshInPieces(shape, resolution);
    mBaseNeedsUpdate = true;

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
    update();
}

void DlgCAMSimulator::setViewLights(const ViewLights& lights)
{
    mMillSimulator->SetViewLights(lights);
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

void DlgCAMSimulator::setSimColors(const std::vector<QColor>& colors)
{
    for (size_t i = 0; i < colors.size(); i++) {
        const vec3 c = {(float)colors[i].redF(), (float)colors[i].greenF(), (float)colors[i].blueF()};
        mMillSimulator->SetSimColor((int)i, c);
    }
    update();
}

void DlgCAMSimulator::recolorPanels()
{
    if (mGui != nullptr) {
        mGui->recolorPanels();
    }
    // the rotary axes in the view too
    update();
}

bool DlgCAMSimulator::event(QEvent* event)
{
    const bool handled = QOpenGLWidget::event(event);
    // The simulation draws every pixel of its area, so the widgets under it need no painting.
    // Without this, while playing, Qt repaints all of that area on each frame a readout changes.
    // A style sheet clears it when it polishes the widget, so it is set again after.
    if (event->type() == QEvent::Polish || event->type() == QEvent::StyleChange) {
        setAttribute(Qt::WA_OpaquePaintEvent);
    }
    return handled;
}

void DlgCAMSimulator::timerEvent(QTimerEvent* event)
{
    if (event->timerId() != mAnimatingTimer) {
        QOpenGLWidget::timerEvent(event);
        return;
    }

    // with DebugFps on, every frame is drawn while the simulation shows, so the frame rate shows
    // how fast it draws
    bool frame = std::exchange(mFrameWanted, false) || mMillSimulator->NeedsFrames()
        || (mDebugFps && onScreen());

    if (frame) {
        update();
    }
    else {
        // Nothing moves: no frames until something changes (wake). The clock and the frame rate
        // start afresh then.
        killTimer(mAnimatingTimer);
        mAnimatingTimer = 0;
        mLastProcessSim = clock::time_point::min();
        mShownLag = clock::duration::zero();
        mFrameTimes.clear();
        mFps = 0;
    }

    // The readouts a few times a second while playing, as each change repaints the controls.
    const auto now = clock::now();
    if (!mMillSimulator->GetState().mSimPlaying
        || now - mGuiUpdated >= std::chrono::milliseconds(100)) {
        mGuiUpdated = now;
        updateGui();
    }
}

void DlgCAMSimulator::updateResources()
{
    // clear simulator

    if (mNeedsClear) {
        mMillSimulator->Clear();
        mLastGCode = 0;
        mNeedsClear = false;
        mListing.clear();
        mListingLines.clear();
        mListedLineCount = 0;
        mOpNextTools.clear();
        mListingChanged = true;
        mListedLine = -2;
    }

    // update gcode

    for (int i = mLastGCode; i < (int)mGCode.size(); i++) {
        const SimGCode& cmd = mGCode[i];
        if (cmd.isFrame) {
            mMillSimulator->SetFrame(cmd.frame);
        }
        else if (cmd.isOpStart) {
            mMillSimulator->BeginOperation(cmd.line, cmd.roughing);
            mOpNextTools.push_back(cmd.nextTool);
            // the listing groups lines under their operation's name
            mListing.push_back(cmd.line);
            mListingLines.push_back(-1);
            mListingChanged = true;
        }
        else {
            mMillSimulator->AddGcodeLine(cmd.line.c_str());
            // a line the program listing leaves out still counts, so later rows find their lines
            if (cmd.listed) {
                // the command as the program writes it, from the Job's zero
                const std::string& written = cmd.program.empty() ? cmd.line : cmd.program;
                mListing.push_back(inPostUnits(written));
                mListingLines.push_back(mListedLineCount);
                mListingChanged = true;
            }
            mListedLineCount++;
        }
    }

    mLastGCode = mGCode.size();

    // update tools

    for (const auto& tool : mTools) {
        if (!mMillSimulator->ToolExists(tool.id)) {
            mMillSimulator->AddTool(tool.profile, tool.id, tool.diameter, tool.toothed);
        }
    }

    // the model: how deep pointed tools cut below it sets how finely their cuts are shown
    if (mBaseNeedsUpdate) {
        std::vector<std::pair<std::vector<Vertex>, std::vector<GLushort>>> pieces;
        for (const SimShape& piece : mBase) {
            pieces.emplace_back(piece.verts, piece.indices);
        }
        mMillSimulator->SetBaseObject(pieces);
        mBaseNeedsUpdate = false;
    }

    // initialize simulator

    if (mNeedsInitialize) {
        // TODO: mStock is set when we arrive here, still this could be handled nicer
        const float maxStockDimension = mStock.maxDimension();

        mMillSimulator->SetRotaryAxes(mRotaryAxes);
        // the rays' spacing near the model, from the task panel's detail slider
        mMillSimulator->SetSurfaceSpacing(mDetail);
        mMillSimulator->SetStockDetailed(mStockDetailed);
        mMillSimulator->InitSimulation(mQuality, maxStockDimension, mStock.verts);
        mNeedsInitialize = false;

        mLastProcessSim = clock::time_point::min();
    }

    // update stock and base

    if (mStock.needsUpdate) {
        mMillSimulator->SetArbitraryStock(mStock.verts, mStock.indices, mStock.wideIndices);
        mStock.needsUpdate = false;
    }

    // update state

    if (mState) {
        mMillSimulator->SetState(*mState);
        mState = nullptr;
        // keep the viewer underneath in step with the simulation
        if (mDummyViewer) {
            mDummyViewer->setStockVisible(mMillSimulator->IsStockVisible());
            mDummyViewer->setBaseVisible(mMillSimulator->IsBaseVisible());
        }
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
    // after each frame, timerEvent updates the readouts and asks for the next frame if needed
    if (mAnimating && mAnimatingTimer == 0) {
        mAnimatingTimer = startTimer(0);
    }

    updateResources();

    // We need to call updateWindowScale on every render since the devicePixelRatio we get in
    // resizeGL might be wrong on the first resize.

    updateWindowScale();
    updateCamera();

    const auto now = clock::now();
    const auto elapsed = mLastProcessSim != clock::time_point::min() ? now - mLastProcessSim : 0s;
    // Frames reach the screen at its refresh rate, but paintGL's timing jitters. Advance by
    // whole refresh periods, kept in step with the clock, so the tool moves evenly.
    auto shown = elapsed;
    const double hz = screen() != nullptr ? screen()->refreshRate() : 0.0;
    if (hz > 0 && mLastProcessSim != clock::time_point::min()) {
        const auto period = std::chrono::duration_cast<clock::duration>(
            std::chrono::duration<double>(1.0 / hz)
        );
        const auto periods
            = std::max<long long>(1, std::llround((double)elapsed.count() / period.count()));
        shown = period * periods;
        mShownLag += elapsed - shown;
        // more than a period off the clock (a slow frame, a stall): catch up at once
        if (mShownLag > period || mShownLag < -period) {
            shown += mShownLag;
            mShownLag = clock::duration::zero();
            if (shown < clock::duration::zero()) {
                // never show negative progress; carry the rest forward instead
                mShownLag = shown;
                shown = clock::duration::zero();
            }
        }
    }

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


    mMillSimulator->ProcessSim(shown);

    // frames per second over about the last second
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

    // Paint the axis indicators, then the viewer's NaviCube where it takes its clicks, in place
    // of the corner axis triad, from a clean GL state.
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
    const bool naviCube = mDummyViewer && mDummyViewer->naviCubeShown();
    mMillSimulator->mAxisIndicators.ShowCornerTriad(!naviCube);
    {
        QPainter painter(this);
        mMillSimulator->mAxisIndicators.Paint(painter);
    }
    if (naviCube) {
        // Coin draws with the GL's own vertex arrays, which the simulation's attribute arrays left
        // on would override: its frames set theirs up again before they draw
        GLint attributes = 0;
        glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &attributes);
        for (GLint i = 0; i < attributes; i++) {
            glDisableVertexAttribArray(i);
        }
        mDummyViewer->drawNaviCube();
    }
}

void DlgCAMSimulator::resizeGL(int w, int h)
{
    (void)w, (void)h;
}

}  // namespace CAMSimulator
