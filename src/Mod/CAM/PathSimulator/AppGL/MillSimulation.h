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

#include "AxisIndicators.h"
#include "DexelSimulation.h"
#include "GCodeParser.h"
#include "MillPathLine.h"
#include "MillPathSegment.h"
#include "SimDisplay.h"
#include "SimRotary.h"
#include "SimTimeline.h"
#include "StockCache.h"
#include "SolidObject.h"
#include "StockObject.h"
#include "linmath.h"
#include <chrono>
#include <memory>
#include <vector>

#define VIEWITEM_SIMULATION 1
#define VIEWITEM_BASE_SHAPE 2
#define VIEWITEM_MAX 4

namespace CAMSimulator
{

struct MillSimulationState
{
    int mCurStep = 0;
    int mNTotalSteps = 0;
    int mPathStep = -1;
    int mSubStep = 0;
    // Where the tool is drawn on the segment, in steps: while playing, between mSubStep - 1 and
    // mSubStep; else mSubStep. The cuts stop at the last whole step behind it.
    float mShownStep = 0;
    int mCutPath = -1;  // the segment and step the dexel stock was last cut to
    int mCutSub = 0;
    int mNPathSteps = 0;
    float mSimSpeed = 1;    // playback speed: 60 steps a second for each 1
    double mSimTime = 0;    // machine time into the program, in seconds
    double mTotalTime = 0;  // machine time of the whole program, in seconds
    float mCurFeed = 0;     // feed rate of the current move in mm/s, 0 when unknown
    float mCurSpindle = 0;  // spindle speed of the current move in rpm, 0 when stopped or unknown
    bool mCurRapid = false;
    // the current move cuts at a feed: it goes somewhere, and is not a rapid or an index turn
    bool mCurCutting = false;
    int mViewItems = VIEWITEM_SIMULATION;
    bool mViewPath = false;
    bool mViewSSAO = false;
    bool mViewEdges = true;           // thin outlines where surfaces end
    bool mAntialias = true;           // stair-stepped edges smoothed (FXAA)
    bool mViewTablePose = true;       // the part turns with the rotary table, else the tool tilts
    bool mDexelEngine = true;         // cut the stock as dexels once, instead of CSG every frame
    bool mViewAxes = true;            // draw the work coordinates, work plane and rotary axes
    bool mPauseAtStops = true;        // pause playback at program stops, M00 and M01
    bool mPauseAtToolChanges = true;  // pause playback at tool changes

    bool mSimPlaying = false;
    bool mSingleStep = false;
    int mStopAt = -1;  // the step StepLine plays to and pauses at; -1 for none
};

class MillSimulation: private MillSimulationState
{
    typedef std::chrono::steady_clock clock;

public:
    MillSimulation();
    ~MillSimulation();
    void ClearMillPathSegments();
    // the program's moves as segments, with the path line and the step count
    void MakeSegments();
    void Clear();
    // stockVerts: the stock the program will cut, to plan its rays
    void InitSimulation(float quality, float maxStockDimension, const std::vector<Vertex>& stockVerts);
    // the rays' spacing near the model, mm, from the next InitSimulation; 0 from its quality,
    // below 0 none
    void SetSurfaceSpacing(float mm)
    {
        mSurfaceSpacing = mm;
    }
    // the stock has shapes of its own, from the next InitSimulation (see
    // DexelSimulation::PlanSpacing)
    void SetStockDetailed(bool detailed)
    {
        mStockDetailed = detailed;
    }
    void AddTool(EndMill* tool);
    void AddTool(const std::vector<float>& toolProfile, int toolid, float diameter, bool toothed = false);
    bool ToolExists(int toolid);
    void RenderSimulation(int first = 0, int firstStep = 0, bool fromScratch = true);
    void RenderTool();
    void RenderPath();
    void RenderBaseShape();
    void Render();
    void ProcessSim(const clock::duration& elapsed);
    void SimNext(const clock::duration& elapsed);
    // true while the view must go on drawing: playing, or the stock still catching up
    bool NeedsFrames() const;

    bool LoadGCodeFile(const char* fileName);
    bool AddGcodeLine(const char* line);
    void SetFrame(const MillFrame& frame);
    void BeginOperation(const std::string& name, bool roughing = false);
    void SkipToNextMark();
    void SkipToPreviousMark();
    const std::vector<SimTimeSpan>& GetRotaryTurns() const;
    const std::vector<SimRotaryAxis>& GetRotaryAxes() const;
    bool GetIndexAngles(std::vector<float>& angles) const;
    const std::vector<float>& GetOperationStarts() const;
    std::string GetCurrentOperation() const;
    // the current operation's index, counted from 0, and how many there are; -1 for none
    int GetCurrentOperationIndex(int& count) const;
    // How far the current move still goes, along each axis in the program's coordinates (mm), and
    // on each rotary axis (degrees, empty without rotary axes); false with no moves.
    bool GetDistanceToGo(vec3 toGo, std::vector<float>& anglesToGo) const;
    // the fastest feed (mm/s) and spindle speed (rpm) in the program, 0 when none is known
    float GetFastestFeed() const;
    float GetFastestSpindle() const;
    // how many times the program was timed; its fastest feed and spindle and its pauses change
    // only then
    int TimesComputed() const
    {
        return mTimesComputed;
    }
    // the tool of the current move, or of the first before it plays; nullptr with no moves
    const EndMill* GetCurrentTool() const;
    // The tool tip now (the first move's start before it plays), in the program's coordinates, as
    // a machine's display reads them, and the rotary positions in degrees (empty without rotary
    // axes); false with no moves.
    bool GetCurrentPosition(vec3 pos, std::vector<float>& angles) const;
    // the program line of the current move, counted from 0; -1 before the first move
    int GetCurrentLine() const;
    // moves the simulation to the start of the first move from that line on
    void JumpToLine(int line);

    // where playback pauses, at tool changes (toolChanges) or at M00 and M01, as fractions of the
    // program time
    std::vector<float> GetPauses(bool toolChanges) const;
    void EnablePauseAtStops(bool b);
    void EnablePauseAtToolChanges(bool b);
    // whether playback pauses before the segment, as the pause switches say
    bool PausesAt(const MillPathSegment* p) const;

    void SetPlaying(bool b);
    void SingleStep();
    // plays the rest of the current program line's moves and pauses where the next line starts
    void StepLine();
    void SetSpeed(float s);

    void SetSimulationStage(double stage);
    void SetState(const MillSimulationState& state);
    const MillSimulationState& GetState() const;

    void SetBoxStock(float x, float y, float z, float l, float w, float h);
    // indices for the CSG stock; wideIndices, the same at 32 bits, for the dexels
    void SetArbitraryStock(
        const std::vector<Vertex>& verts,
        const std::vector<GLushort>& indices,
        const std::vector<std::uint32_t>& wideIndices
    );
    void SetStockVisible(bool b);
    bool IsStockVisible() const;

    // the Job's model, in pieces that fit GLushort indices
    void SetBaseObject(
        const std::vector<std::pair<std::vector<Vertex>, std::vector<GLushort>>>& pieces
    );
    void SetBaseVisible(bool b);
    bool IsBaseVisible() const;

    void SetPathVisible(bool b);
    void EnableSsao(bool b);
    void EnableEdges(bool b);
    void EnableAntialias(bool b);
    void EnableDexel(bool b);
    // the dexels could not take this stock, so it is drawn with CSG; Dexel is still the choice
    bool DexelFellBack() const
    {
        return mDexelFellBack;
    }
    void EnableAxes(bool b);
    void EnableTablePose(bool b);
    void SetRotaryAxes(const std::vector<SimRotaryAxis>& axes);

    void UpdateWindowScale(int width, int height);
    void UpdateCamera(const SoCamera& camera);

    void SetBackgroundColor(const vec3& c);
    // FreeCAD's 3D view lights, which light the dexel stock and the scene with it (CSG keeps the
    // simulator's own)
    void SetViewLights(const ViewLights& lights);
    void SetPathColor(const vec3& normal, const vec3& rapid);
    // a color by index: stock, cut, model
    void SetSimColor(int index, const vec3& color);

protected:
    void InitDisplay();
    void GlsimStart();
    void GlsimToolStep1(void);
    void GlsimToolStep2(void);
    void GlsimClipBack(void);
    void GlsimRenderStock(void);
    void GlsimRenderTools(void);
    void GlsimEnd(void);
    void ToolPose(MillPathSegment* p, float step, vec3 pos, mat4x4 rmat);
    // at the end of the program, turns the tool's pose back with the part (drawing only)
    void TurnBackAtEnd(MillPathSegment* p, float step, vec3 toolPos, mat4x4 rmat) const;
    void RenderAxes();
    bool CurrentAngles(std::vector<float>& angles) const;
    void renderSegmentForward(int iSeg);
    void renderSegmentReversed(int iSeg);
    // fills mSweeps with the moves RenderSimulation draws
    void SweepsToDraw(int first, int firstStep, bool fromScratch);
    void CalcSegmentPositions();
    // The last whole step behind the tool on the current segment: the cuts are drawn to it, so
    // they never show ahead of the tool as it moves on between the steps.
    int StepBehindTool() const;
    // the step on the current segment the dexel stock is cut to
    int CutStep();
    void StepFromTime();
    void SkipTo(double time);
    double TimeOfStep(int step) const;
    void GetScenePose(quat pose);
    void UpdateScene();
    // the turn the rotary axes give the part at a step, as the machine turns it
    void SceneAt(MillPathSegment* p, float step, mat4x4 scene) const;
    // the segment shown now and the step on it; the first at its start before it plays
    const MillPathSegment* ShownSegment(float& step) const;
    // A piece of a continuous rotary move: the tool tip a fraction t through it in the move's
    // frame, as the program writes it: the machine's X, Y and Z go straight while the part turns.
    void ContinuousPosition(const MillPathSegment* p, float t, vec3 pos) const;
    // Times and draws the index moves as the machine makes them; redone once the pivots are known.
    void RefreshIndexMoves();
    // the tool tip where an index starts and ends, as the scene is turned at each
    void IndexEnds(MillPathSegment* p, vec4 from, vec4 to) const;
    // the path line, each index drawn where the tool goes on the turning part
    void BuildPathLine();
    // the path line's first point, where the first motion is
    void AddPathStart(const MillMotion& first);
    bool mPathLineStale = false;  // built again on the next frame, where OpenGL is ready
    int mTimesComputed = 0;       // see TimesComputed
    EndMill* GetTool(int tool);
    void RemoveTool(int toolId);
    void ShowViewItem(int item, bool b);
    // the program line a segment's move comes from; -1 for none
    int LineOf(int seg) const;

protected:
    bool simulationInitiated = false;

    // protected:
public:
    std::vector<EndMill*> mToolTable;
    GCodeParser mCodeParser;
    SimRotary mRotary {mCodeParser.Frames};
    SimDisplay simDisplay;
    MillPathLine millPathLine;
    std::vector<MillPathSegment*> MillPathSegments;
    SimTimeline mTimeline {MillPathSegments, mRotary, mCodeParser.Frames};
    AxisIndicators mAxisIndicators {simDisplay, mRotary, mTimeline, mCodeParser.Frames};
    std::vector<Point3D> mStockPoints;  // stock vertices, to find how far it reaches from an axis

    DexelSimulation mDexelSim;
    // see DexelFellBack
    bool mDexelFellBack = false;
    StockCache mStockCache;
    struct SweepBox
    {
        vec3 lo;
        vec3 hi;
    };
    std::vector<SweepBox> mSweepBoxes;  // world box of each move's sweep, made on first use
    std::vector<int> mSweeps;           // the moves RenderSimulation draws (SweepsToDraw)

    int mWidth = -1;
    int mHeight = -1;

    StockObject mStockObject;
    std::vector<std::unique_ptr<SolidObject>> mBaseShapes;  // one for each piece
    float mSurfaceSpacing = 0;                              // see SetSurfaceSpacing
    bool mStockDetailed = false;                            // see SetStockDetailed

    vec3 bgndColor = {0.1f, 0.2f, 0.3f};
    vec3 stockColor = {0.5f, 0.55f, 0.9f};
    vec3 cutColor = {0.5f, 0.84f, 0.73f};
    vec3 toolColor = {0.5f, 0.4f, 0.3f};
    vec3 baseShapeColor = {0.7f, 0.6f, 0.5f};
};

}  // namespace CAMSimulator
