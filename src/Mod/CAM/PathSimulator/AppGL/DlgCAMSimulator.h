// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2017 Shai Seger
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

#ifdef _MSC_VER
# pragma warning(disable : 4251)
#endif

#include <deque>
#include <queue>
#include <functional>
#include <chrono>
#include <string>
#include <vector>

#include <QOpenGLWidget>
#include <QPainter>
#include <QTimer>
#include <QExposeEvent>
#include <QResizeEvent>
#include <QMouseEvent>
#include <QOpenGLContext>

#include <Base/Placement.h>
#include <Mod/Part/App/TopoShape.h>

#include "MillMotion.h"

class SoCamera;

namespace Base
{
class Rotation;
}  // namespace Base

namespace Gui
{
class MDIView;
class Document;
}  // namespace Gui

namespace CAMSimulator
{

// use short declaration as using 'include' causes a header loop
class MillSimulation;
struct MillSimulationState;
struct Vertex;
class ViewCAMSimulator;
class GuiDisplay;
class Dummy3DViewer;
struct ViewLights;

struct SimShape
{
public:
    float maxDimension() const;

public:
    std::vector<Vertex> verts;
    std::vector<GLushort> indices;
    // the same at 32 bits, for a mesh past 65,535 vertices; filled for the stock only
    std::vector<std::uint32_t> wideIndices;
    bool needsUpdate = false;
};

// A program entry: a G-code line, an operation start, or a new work plane frame
struct SimGCode
{
public:
    std::string line;  // the G-code line, or the operation name when isOpStart is set
    // the line as the program writes it, measured from the Job's zero, when not as the line
    std::string program;
    // shown in the program listing; false for the simulator's own lines the post never writes
    bool listed = true;
    bool isFrame = false;
    bool isOpStart = false;
    bool roughing = false;  // an operation start that leaves stock for a later one
    int nextTool = 0;       // an operation start: the tool the next change takes, 0 for none
    MillFrame frame;
};

struct SimTool
{
public:
    std::vector<float> profile;
    int id;
    float diameter;
    float resolution;
    std::string name;      // as the Job names it; empty if none
    bool spins = true;     // its spindle turns; not a probe's or a laser's
    bool toothed = false;  // its teeth reach out past what is below them (see EndMill::detail)
};

class DlgCAMSimulator: public QOpenGLWidget
{
    Q_OBJECT

    typedef std::chrono::steady_clock clock;

public:
    explicit DlgCAMSimulator(QWidget* parent = nullptr);
    ~DlgCAMSimulator() override;

    void connectTo(GuiDisplay& gui, Dummy3DViewer& dv);
    void cloneFrom(const DlgCAMSimulator& from);

    static DlgCAMSimulator* instance(Gui::Document* doc = nullptr);

    void setAnimating(bool animating);
    // detail: the rays' spacing near the model, mm; 0 automatic, below 0 none
    void startSimulation(const Part::TopoShape& stock, float quality, float detail = 0);
    // whether a program was run; still so while the next one is set up
    bool hasProgram() const
    {
        return mHasProgram;
    }
    void resetSimulation();

    // program: the line as the program writes it, when not as the line itself
    void addGcodeCommand(const char* cmd, bool listed = true, const std::string& program = {});
    void beginOperation(const std::string& name, int next = 0, bool roughing = false);
    void setFrame(
        const Base::Placement& placement,
        const Base::Rotation& pose,
        float indexRate,
        const std::vector<float>& angles,
        const Base::Placement& program = Base::Placement()
    );
    void setRotaryAxes(const std::vector<SimRotaryAxis>& axes);
    void addTool(
        const std::vector<float>& toolProfilePoints,
        int toolNumber,
        float diameter,
        float resolution,
        const std::string& name = {},
        bool spins = true,
        bool toothed = false
    );

    void setStockShape(const Part::TopoShape& shape, float resolution);
    void setStockVisible(bool b);
    void setBaseShape(const Part::TopoShape& shape, float resolution);
    // the dexel stock's ray spacings as set up; false until it is
    bool plannedRays(float& spacing, float& closest, int& coarsened) const;
    void setBaseVisible(bool b);
    // the Job's zero, where the work coordinates are drawn
    void setWorkZero(const Base::Placement& zero);
    void setMachineRates(float feed, float rpm);

    void setRotateEnabled(bool b);

    void setBackgroundColor(const QColor& c);
    // FreeCAD's axis and origin colors from the view preferences, as 0xRRGGBBAA
    void setAxisColors(unsigned long x, unsigned long y, unsigned long z, unsigned long origin);
    // the lights of FreeCAD's 3D views (see View3DSettings)
    void setViewLights(const ViewLights& lights);
    void setPathColor(const QColor& normal, const QColor& rapid);
    // stock, cut and model colors
    void setSimColors(const std::vector<QColor>& colors);
    // the readouts, the program listing, the timeline and the view's rotary axes in the colors as
    // the preferences have them
    void recolorPanels();

Q_SIGNALS:
    void simulationStarted();

protected:
    bool event(QEvent* event) override;
    void timerEvent(QTimerEvent* event) override;

    void updateResources();
    void updateWindowScale();
    void updateCamera();

    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    void updateGui();
    // shown, and not a main window tab behind another
    bool onScreen() const;

private Q_SLOTS:
    // something shown changed: draw a frame, then more while the simulation needs them
    void wake();

private:
    bool mNeedsInitialize = false;
    bool mNeedsClear = false;
    bool mAnimating = false;
    // runs while frames are drawn: once after each, for the readouts and the next frame
    int mAnimatingTimer = 0;
    bool mFrameWanted = false;  // see wake()
    clock::time_point mGuiUpdated {};
    // the DebugFps preference: draw every frame and show the frame rate
    bool mDebugFps = false;

    std::unique_ptr<MillSimulation> mMillSimulator;
    float mQuality = 10;
    float mDetail = 0;  // see startSimulation
    // the stock has shapes of its own (see MillSimulation::SetStockDetailed)
    bool mStockDetailed = false;

    std::vector<SimGCode> mGCode;
    bool mHasProgram = false;
    std::size_t mLastGCode = 0;
    // the program listing: rows, each row's line (-1 for an operation header), and a dirty flag
    std::vector<std::string> mListing;
    std::vector<int> mListingLines;
    bool mListingChanged = false;
    int mListedLine = -2;
    int mShownTimes = -1;  // the simulation's TimesComputed the readouts show the rates for
    int mListedLineCount = 0;

    std::vector<SimTool> mTools;
    std::vector<SimRotaryAxis> mRotaryAxes;
    Base::Placement mWorkZero;

    const SoCamera* mCamera = nullptr;
    SimShape mStock;
    // the Job's model, in pieces that fit GLushort indices
    std::vector<SimShape> mBase;
    bool mBaseNeedsUpdate = false;
    // the machine's fastest feed (mm/s) and spindle speed (rpm), 0 when not known
    float mMachineFeed = 0;
    float mMachineRpm = 0;
    // each operation's next tool, as beginOperation gives it, in the order the operations play
    std::vector<int> mOpNextTools;

    // view switches kept in the CAM preferences between sessions
    static void loadViewState(MillSimulationState& state);
    void saveViewState();
    std::unique_ptr<MillSimulationState> mState;
    clock::time_point mLastProcessSim = clock::time_point::min();
    clock::duration mShownLag {};  // the clock's time not yet given to the simulation
    std::deque<clock::time_point> mFrameTimes;
    float mFps = 0;

    GuiDisplay* mGui = nullptr;
    QColor mBackground;
    Dummy3DViewer* mDummyViewer = nullptr;
};

}  // namespace CAMSimulator
