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

#include "MillSimulation.h"

#include "GlUtils.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <numbers>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

#define DRAG_ZOOM_FACTOR 10

namespace CAMSimulator
{

namespace
{

// the turn q about the point at
void RotationAbout(mat4x4 out, const quat q, const float* at)
{
    mat4x4 rot;
    mat4x4_from_quat(rot, q);
    mat4x4_translate(out, at[0], at[1], at[2]);
    mat4x4_mul(out, out, rot);
    mat4x4_translate_in_place(out, -at[0], -at[1], -at[2]);
}

// a move that only turns the rotaries between work planes: it cuts nothing new
bool IsIndex(const MillPathSegment* p)
{
    return !p->continuous && !p->isCutting && (p->index || p->frameFrom != p->frameTo);
}

// how much farther off CSG draws the sweeps, in the depth buffer's steps (see GlsimToolStep2)
constexpr float SweepDepthUnits = 2.f;

}  // namespace

MillSimulation::MillSimulation()
{}

MillSimulation::~MillSimulation()
{
    Clear();
}

void MillSimulation::ClearMillPathSegments()
{
    for (unsigned int i = 0; i < MillPathSegments.size(); i++) {
        delete MillPathSegments[i];
    }
    MillPathSegments.clear();
    mSweepBoxes.clear();
}

void MillSimulation::Clear()
{
    mCodeParser.Clear();

    ClearMillPathSegments();
    mTimeline.Clear();
    mDexelSim.Free();

    for (unsigned int i = 0; i < mToolTable.size(); i++) {
        delete mToolTable[i];
    }
    mToolTable.clear();

    mStockObject.Clear();
    simDisplay.CleanGL();

    mCurStep = 0;
    mPathStep = -1;
    mNTotalSteps = 0;
    mNPathSteps = 0;
    mSimTime = 0;
    mTotalTime = 0;

    simulationInitiated = false;
}

void MillSimulation::InitSimulation(
    float quality,
    float maxStockDimension,
    const std::vector<Vertex>& stockVerts
)
{
    ClearMillPathSegments();
    mStockCache.Invalidate();
    // the stock's ray spacing, and how fine each tool's cuts are shown, before the moves are made
    std::vector<EndMill*> used;
    for (const MillMotion& motion : mCodeParser.Operations) {
        EndMill* tool = GetTool(motion.tool);
        if (tool != nullptr && std::ranges::find(used, tool) == used.end()) {
            used.push_back(tool);
        }
    }
    const float spacing
        = DexelSimulation::PlanSpacing(quality, maxStockDimension, used, mSurfaceSpacing, mStockDetailed);
    mDexelSim.Restart(quality, spacing, mSurfaceSpacing);
    mDexelSim.Free();
    // a new program tries the dexels again
    if (mDexelFellBack) {
        EnableDexel(true);
    }
    millPathLine.Clear();
    // mViewSSAO = guiDisplay.IsChecked(eGuiItemAmbientOclusion);

    // gDestPos = curMillOperation->startPos;
    mCurStep = 0;
    mPathStep = -1;
    mNTotalSteps = 0;
    mSimPlaying = false;
    mSimSpeed = 1;
    mSimTime = 0;
    mTotalTime = 0;

    MillPathSegment::SetQuality(quality, maxStockDimension);
    MakeSegments();
    // the moves made again, for a new cutTolerance
    auto remake = [this] {
        ClearMillPathSegments();
        mTimeline.Clear();
        millPathLine.Clear();
        mNTotalSteps = 0;
        MakeSegments();
    };
    // how deep pointed tools cut can make their cuts finer, with their arcs in more pieces
    auto planCutDepths = [&](float rays) {
        if (mDexelSim.PlanCutDepths(quality, rays, used, MillPathSegments, mSurfaceSpacing)) {
            remake();
        }
    };
    planCutDepths(spacing);
    // one grid as close as the fine patches everywhere, where that costs less
    const float uniform
        = mDexelSim.PlanUniform(quality, spacing, used, MillPathSegments, stockVerts, mSurfaceSpacing);
    if (uniform != spacing) {
        DexelSimulation::PlanLevels(quality, uniform, used, mSurfaceSpacing);
        mDexelSim.Restart(quality, uniform, mSurfaceSpacing);
        remake();
        planCutDepths(uniform);
    }

    assert(mNTotalSteps >= 0);

    mTotalTime = mTimeline.ComputeTimes();
    mTimesComputed++;
    mRotary.MarkClearRapids(MillPathSegments, mStockPoints);

    mNPathSteps = (int)MillPathSegments.size();
    millPathLine.GenerateModel();

    InitDisplay();

    simulationInitiated = true;
}

void MillSimulation::MakeSegments()
{
    int nOperations = (int)mCodeParser.Operations.size();
    int segId = 0;

    MillMotion prevMotion = !mCodeParser.Operations.empty() ? mCodeParser.Operations.front()
                                                            : MillMotion();

    AddPathStart(prevMotion);
    segId++;

    for (int i = 1; i < nOperations; i++) {
        const MillMotion curMotion = mCodeParser.Operations[i];
        const EndMill* tool = GetTool(curMotion.tool);
        if (tool != nullptr) {
            // a move that turns the rotary axes while it cuts is drawn in pieces
            const std::vector<MillPathSegment*> segments = mRotary.TurnsWhileCutting(curMotion)
                ? mRotary.MakeContinuousSegments(*tool, prevMotion, curMotion)
                : std::vector<MillPathSegment*> {mRotary.MakeSegment(*tool, prevMotion, curMotion)};
            // the first move of a new tool, or after a program or optional stop, may pause
            const bool newTool = prevMotion.tool >= 0 && curMotion.tool != prevMotion.tool;
            for (MillPathSegment* segment : segments) {
                const bool first = segment == segments.front();
                segment->programStop = curMotion.stop && first;
                segment->newTool = newTool && first;
                segment->roughing = curMotion.op >= 0
                    && curMotion.op < (int)mCodeParser.OpRoughing.size()
                    && mCodeParser.OpRoughing[curMotion.op];
                segment->firstStep = mNTotalSteps;
                segment->indexInArray = i;
                segment->segmentIndex = segId++;
                mNTotalSteps += segment->numSimSteps;
                MillPathSegments.push_back(segment);
                millPathLine.BeginOperationPoints(segment->op);
                segment->AppendPathPoints(millPathLine.MillPathPointsBuffer);
                millPathLine.EndOperationPoints(segment->op);
            }
        }

        prevMotion = curMotion;
    }
}

EndMill* MillSimulation::GetTool(int toolId)
{
    for (unsigned int i = 0; i < mToolTable.size(); i++) {
        if (mToolTable[i]->toolId == toolId) {
            return mToolTable[i];
        }
    }
    return nullptr;
}

void MillSimulation::RemoveTool(const int toolId)
{
    EndMill* tool = GetTool(toolId);
    if (tool == nullptr) {
        return;
    }

    if (const auto it = std::ranges::find(mToolTable, tool); it != mToolTable.end()) {
        mToolTable.erase(it);
    }
    delete tool;
}


void MillSimulation::AddTool(EndMill* tool)
{
    // if we have another tool with same id, remove it
    RemoveTool(tool->toolId);
    mToolTable.push_back(tool);
}

void MillSimulation::AddTool(const std::vector<float>& toolProfile, int toolid, float diameter, bool toothed)
{
    EndMill* tool = new EndMill(toolProfile, toolid, diameter, toothed);
    AddTool(tool);
}

bool MillSimulation::ToolExists(int toolid)
{
    return GetTool(toolid) != nullptr;
}

void MillSimulation::GlsimStart()
{
    glDisable(GL_BLEND);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glEnable(GL_STENCIL_TEST);
}

void MillSimulation::GlsimToolStep1(void)
{
    glDisable(GL_POLYGON_OFFSET_FILL);
    glCullFace(GL_BACK);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_FALSE);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_ZERO, GL_ZERO, GL_REPLACE);
}

void MillSimulation::GlsimToolStep2(void)
{
    // A sweep exactly at a face of the stock ties with it in depth and flickers; a little farther
    // off in depth only, it shows as cut. GlsimRenderTools draws at the same depth.
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(0.f, SweepDepthUnits);
    glCullFace(GL_FRONT);
    glDepthFunc(GL_GREATER);
    glDepthMask(GL_TRUE);
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

void MillSimulation::GlsimClipBack(void)
{
    glCullFace(GL_FRONT);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_FALSE);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_REPLACE, GL_REPLACE, GL_ZERO);
}

void MillSimulation::GlsimRenderStock(void)
{
    glCullFace(GL_BACK);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthFunc(GL_EQUAL);
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

void MillSimulation::GlsimRenderTools(void)
{
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(0.f, SweepDepthUnits);
    glCullFace(GL_FRONT);
}

void MillSimulation::GlsimEnd(void)
{
    glDisable(GL_POLYGON_OFFSET_FILL);
    glCullFace(GL_BACK);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);

    glDisable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
}

void MillSimulation::renderSegmentForward(int iSeg)
{
    MillPathSegment* p = MillPathSegments.at(iSeg);
    if (!p->isCutting) {
        return;
    }
    int step = iSeg == mPathStep ? StepBehindTool() : p->numSimSteps;
    int start = p->isMultyPart ? 1 : step;
    for (int i = start; i <= step; i++) {
        GlsimToolStep1();
        p->render(i, 0, true);
        GlsimToolStep2();
        p->render(i, 0, true);
    }
}

void MillSimulation::renderSegmentReversed(int iSeg)
{
    MillPathSegment* p = MillPathSegments.at(iSeg);
    if (!p->isCutting) {
        return;
    }
    int step = iSeg == mPathStep ? StepBehindTool() : p->numSimSteps;
    int end = p->isMultyPart ? 1 : step;
    for (int i = step; i >= end; i--) {
        GlsimToolStep1();
        p->render(i, 0, true);
        GlsimToolStep2();
        p->render(i, 0, true);
    }
}

const std::vector<SimTimeSpan>& MillSimulation::GetRotaryTurns() const
{
    return mTimeline.RotaryTurns();
}

const std::vector<SimRotaryAxis>& MillSimulation::GetRotaryAxes() const
{
    return mRotary.Axes();
}

bool MillSimulation::GetIndexAngles(std::vector<float>& angles) const
{
    // the rotary positions during an index that turns the axes one by one; false when none runs
    if (mPathStep < 0 || mPathStep >= (int)MillPathSegments.size()) {
        return false;
    }
    return mRotary.IndexAnglesAtStep(MillPathSegments[mPathStep], mShownStep, angles);
}

void MillSimulation::SetRotaryAxes(const std::vector<SimRotaryAxis>& axes)
{
    mRotary.SetAxes(axes);
}

void MillSimulation::StepFromTime()
{
    mCurStep = mTimeline.StepAtTime(mSimTime, mNTotalSteps);
}

double MillSimulation::TimeOfStep(int step) const
{
    return mTimeline.TimeOfStep(step, mNTotalSteps);
}

void MillSimulation::CalcSegmentPositions()
{
    if (mNPathSteps == 0) {
        mPathStep = -1;
        mSubStep = 0;
        return;
    }
    mSubStep = mCurStep;
    for (mPathStep = 0; mPathStep < mNPathSteps; mPathStep++) {
        MillPathSegment* p = MillPathSegments[mPathStep];
        if (mSubStep < p->numSimSteps) {
            break;
        }
        mSubStep -= p->numSimSteps;
    }
    if (mPathStep >= mNPathSteps) {
        mPathStep = mNPathSteps - 1;
        mSubStep = MillPathSegments[mPathStep]->numSimSteps;
    }
    else {
        mSubStep++;
    }
    mShownStep = (float)mSubStep;
    if (mPathStep >= 0) {
        const MillPathSegment* p = MillPathSegments[mPathStep];
        mCurFeed = p->feed;
        mCurSpindle = p->spindle;
        mCurRapid = p->isRapid;
        mCurCutting = p->isCutting && !p->isRapid && !p->index && p->Length() > 0;
        // the tool sits where the time says, between the steps: playing it moves on smoothly,
        // paused it stays where playback resumes, at a stop at the end of the move before
        if (p->duration > 0 && mCurStep < mNTotalSteps) {
            const float along = (mSimTime - p->startTime) / p->duration * (float)p->numSimSteps;
            mShownStep = std::clamp(along, (float)mSubStep - 1.f, (float)mSubStep);
        }
    }
}

void MillSimulation::GetScenePose(quat pose)
{
    quat_identity(pose);
    if (MillPathSegments.empty()) {
        return;
    }
    // At the end of the program the part is shown in the main work coordinates, axes at home.
    if (mCurStep >= mNTotalSteps) {
        return;
    }
    if (mPathStep < 0) {
        mRotary.FramePose(pose, mCodeParser.Frames[MillPathSegments[0]->frameFrom]);
        return;
    }
    mRotary.ScenePose(pose, MillPathSegments.at(mPathStep), mShownStep);
}

void MillSimulation::UpdateScene()
{
    // the scene turns with the table, about the stock center so the stock stays in view
    quat pose;
    GetScenePose(pose);
    mat4x4 scene;
    RotationAbout(scene, pose, mStockObject.center);
    simDisplay.SetSceneMatrix(scene);
}

void MillSimulation::SceneAt(MillPathSegment* p, float step, mat4x4 scene) const
{
    // turned about the stock's middle
    quat pose;
    mRotary.ScenePose(pose, p, step);
    RotationAbout(scene, pose, mStockObject.center);
}

void MillSimulation::SweepsToDraw(int first, int firstStep, bool fromScratch)
{
    // The moves from `first` to the current step. A new sweep's far side can end inside room an
    // older sweep cleared, and only that older sweep, drawn again, takes the surface on down; so
    // when the cache holds the older sweeps, the ones behind what is new are drawn too.
    mSweeps.clear();
    if (!fromScratch && first <= mPathStep) {
        if (mSweepBoxes.size() != MillPathSegments.size()) {
            mSweepBoxes.resize(MillPathSegments.size());
            for (size_t i = 0; i < MillPathSegments.size(); i++) {
                MillPathSegments[i]->BoundingBox(mSweepBoxes[i].lo, mSweepBoxes[i].hi);
            }
        }
        // what is new: segment first past firstStep, on to the current step
        SweepBox box {};
        for (int i = first; i <= mPathStep; i++) {
            const MillPathSegment* p = MillPathSegments[i];
            const int to = i == mPathStep ? StepBehindTool() : p->numSimSteps;
            SweepBox b;
            p->StepBox(i == first ? firstStep : 0, to, b.lo, b.hi);
            for (int c = 0; c < 3; c++) {
                box.lo[c] = i == first ? b.lo[c] : std::min(box.lo[c], b.lo[c]);
                box.hi[c] = i == first ? b.hi[c] : std::max(box.hi[c], b.hi[c]);
            }
        }
        // The older sweeps that can take the surface on down again lie behind what is new, seen
        // from the eye: they meet its box stretched away from the eye. A box apart from it along
        // any of these six axes does not.
        vec3 eye, dir;
        const bool perspective = simDisplay.EyeInScene(eye, dir);
        vec3 axes[6] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
        for (int a = 0; a < 3; a++) {
            vec3_mul_cross(axes[3 + a], axes[a], dir);
        }
        auto span = [&axes](const SweepBox& b, int a, float& lo, float& hi) {
            lo = hi = 0;
            for (int c = 0; c < 3; c++) {
                lo += axes[a][c] * (axes[a][c] > 0 ? b.lo[c] : b.hi[c]);
                hi += axes[a][c] * (axes[a][c] > 0 ? b.hi[c] : b.lo[c]);
            }
        };
        float newLo[6], newHi[6];
        for (int a = 0; a < 6; a++) {
            span(box, a, newLo[a], newHi[a]);
            // the rays from the eye through the box go on past it up or down this axis
            const float e = vec3_mul_inner(eye, axes[a]);
            const float d = a < 3 ? dir[a] : 0.f;
            if (perspective ? newHi[a] > e : d > 0) {
                newHi[a] = std::numeric_limits<float>::infinity();
            }
            if (perspective ? newLo[a] < e : d < 0) {
                newLo[a] = -std::numeric_limits<float>::infinity();
            }
        }
        for (int i = 0; i < first; i++) {
            bool meets = MillPathSegments[i]->isCutting;
            for (int a = 0; a < 6 && meets; a++) {
                float lo, hi;
                span(mSweepBoxes[i], a, lo, hi);
                meets = lo <= newHi[a] && newLo[a] <= hi;
            }
            if (meets) {
                mSweeps.push_back(i);
            }
        }
    }
    for (int i = first; i <= mPathStep; i++) {
        mSweeps.push_back(i);
    }
}

void MillSimulation::RenderSimulation(int first, int firstStep, bool fromScratch)
{
    // Draws the stock minus the tool sweeps from segment `first` to the current step. Without
    // fromScratch the depth buffer already holds the earlier sweeps (see StockCache).
    if ((mViewItems & VIEWITEM_SIMULATION) == 0) {
        return;
    }
    SweepsToDraw(first, firstStep, fromScratch);

    simDisplay.StartDepthPass();

    GlsimStart();
    if (fromScratch) {
        mStockObject.render();
    }

    GlsimToolStep2();

    for (int i : mSweeps) {
        renderSegmentForward(i);
    }

    for (auto i = mSweeps.rbegin(); i != mSweeps.rend(); ++i) {
        renderSegmentForward(*i);
    }

    for (int i : mSweeps) {
        if (i < mPathStep) {
            renderSegmentReversed(i);
        }
    }

    for (auto i = mSweeps.rbegin(); i != mSweeps.rend(); ++i) {
        renderSegmentReversed(*i);
    }

    GlsimClipBack();
    // A sweep down to exactly the stock's bottom cuts it through. The two depths tie there, so
    // the stock's back faces are nudged toward the eye and the tie reads as a hole.
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.f, -2.f);
    mStockObject.render();
    glDisable(GL_POLYGON_OFFSET_FILL);
    simDisplay.ClearHoleDepth();

    if (!fromScratch) {
        // clear the cached pixels where the stock is now cut through
        simDisplay.ClearCacheHoles();
    }

    // start coloring
    simDisplay.StartGeometryPass(stockColor, false);
    GlsimRenderStock();
    mStockObject.render();

    // render cuts (back faces of tools)
    simDisplay.StartGeometryPass(cutColor, true);
    GlsimRenderTools();
    for (int i : mSweeps) {
        MillPathSegment* p = MillPathSegments.at(i);
        if (!p->isCutting) {
            continue;
        }
        int step = (i == mPathStep) ? StepBehindTool() : p->numSimSteps;
        int start = p->isMultyPart ? 1 : step;
        for (int j = start; j <= step; j++) {
            p->render(j, 0, true);
        }
    }

    GlsimEnd();
}

void MillSimulation::ToolPose(MillPathSegment* p, float step, vec3 toolPos, mat4x4 rmat)
{
    quat scene;
    GetScenePose(scene);
    mRotary.ToolPose(p, step, toolPos, rmat, scene);
    // During an index the linear axes go straight while the table turns, so the tool, drawn on
    // the part, follows the part's turn back instead of swinging through the air.
    if (!IsIndex(p) || !mViewTablePose) {
        return;
    }
    vec4 wa, wb, w, onPart;
    IndexEnds(p, wa, wb);
    p->SetStepNumber(step);
    mat4x4 now, back;
    SceneAt(p, step, now);
    const float t = SimRotary::StepFraction(p, step);
    for (int c = 0; c < 4; c++) {
        w[c] = wa[c] + (wb[c] - wa[c]) * t;
    }
    mat4x4_invert(back, now);
    mat4x4_mul_vec4(onPart, back, w);
    vec3_dup(toolPos, onPart);
}

void MillSimulation::TurnBackAtEnd(MillPathSegment* p, float step, vec3 toolPos, mat4x4 rmat) const
{
    // At the end of the program the part is shown at home (see GetScenePose); the tool is turned
    // back with it, so it stands where the machine left it.
    if (mCurStep < mNTotalSteps) {
        return;
    }
    mat4x4 scene, turn;
    SceneAt(p, step, scene);
    FramePosToWorld(toolPos, scene, toolPos[0], toolPos[1], toolPos[2]);
    FrameRotation(turn, scene);
    mat4x4_mul(rmat, turn, rmat);
}

void MillSimulation::RenderTool()
{
    if (mPathStep < 0) {
        return;
    }

    MillPathSegment* p = MillPathSegments.at(mPathStep);
    vec3 toolPos;
    mat4x4 tmat, rmat;
    ToolPose(p, mShownStep, toolPos, rmat);
    TurnBackAtEnd(p, mShownStep, toolPos, rmat);
    mat4x4_translate(tmat, toolPos[0], toolPos[1], toolPos[2]);
    mat4x4_mul(tmat, tmat, rmat);
    simDisplay.StartGeometryPass(toolColor, false);
    p->endmill->toolDrawShape.Render(tmat, rmat);
}

void MillSimulation::RenderPath()
{
    if (!mViewPath) {
        return;
    }
    // dexel stock: the current operation's toolpath only (the first before the start); CSG: all
    const int op = !mDexelEngine || MillPathSegments.empty()
        ? -1
        : MillPathSegments[std::clamp(mPathStep, 0, (int)MillPathSegments.size() - 1)]->op;
    simDisplay.SetupLinePathPass(mPathStep, false);
    millPathLine.Render(op);
    simDisplay.SetupLinePathPass(mPathStep, true);
    millPathLine.Render(op);
    simDisplay.EndLinePathPass();
    glDepthMask(GL_TRUE);
}

void MillSimulation::RenderBaseShape()
{
    if ((mViewItems & VIEWITEM_BASE_SHAPE) == 0) {
        return;
    }
    simDisplay.StartDepthPass();
    glPolygonOffset(0, -2);
    glEnable(GL_POLYGON_OFFSET_FILL);
    // a little nearer the camera, so where stock and model meet the model shows
    simDisplay.StartCloserGeometryPass(baseShapeColor);
    for (const auto& piece : mBaseShapes) {
        piece->render();
    }
    glDisable(GL_POLYGON_OFFSET_FILL);
}

void MillSimulation::Render()
{
    if (!simulationInitiated) {
        return;
    }

    simDisplay.viewLights = mDexelEngine;
    // set background
    glClearColor(bgndColor[0], bgndColor[1], bgndColor[2], 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    simDisplay.SetBackground(bgndColor);

    // render the simulation offscreen in an FBO

    if (mPathLineStale) {
        BuildPathLine();
        mPathLineStale = false;
    }
    if (simDisplay.updateDisplay) {
        UpdateScene();
        // the dexels are needed to show the stock
        const bool dexel = mDexelEngine && (mViewItems & VIEWITEM_SIMULATION) != 0
            && mDexelSim.Update(MillPathSegments, mStockObject, mPathStep, CutStep());
        // the dexel stock could not be set up: CSG, with its speeds, toolpaths and lights
        if (mDexelEngine && mDexelSim.Failed()) {
            EnableDexel(false);
            mDexelFellBack = true;
            simDisplay.viewLights = false;
        }
        // the dexel cuts and the benchmark draw at their own sizes, even when the stock then
        // falls back to CSG
        glViewport(0, 0, simDisplay.Width(), simDisplay.Height());
        simDisplay.PrepareFrameBuffer();
        if (dexel) {
            // the stock once its mesh is whole: half built, it is a scatter of rays
            if ((mViewItems & VIEWITEM_SIMULATION) != 0 && mDexelSim.Meshed()) {
                simDisplay.playing = mSimPlaying;
                mDexelSim.Render(simDisplay, stockColor, cutColor);
            }
        }
        else if ((mViewItems & VIEWITEM_SIMULATION) != 0 && simDisplay.MakeCache()) {
            mStockCache.Render(
                simDisplay,
                mPathStep,
                StepBehindTool(),
                [this](int first, int firstStep, bool fromScratch) {
                    RenderSimulation(first, firstStep, fromScratch);
                }
            );
        }
        else {
            RenderSimulation();
        }
        RenderTool();
        RenderBaseShape();
        RenderPath();
        // if the dexels are behind the current step, they keep cutting on the next frame
        simDisplay.updateDisplay = dexel && mDexelSim.Behind();
        simDisplay.RenderResult(true, mViewSSAO);
    }
    else {
        simDisplay.RenderResult(false, mViewSSAO);
    }
    RenderAxes();

    /*   if (mDebug > 0) {
           mat4x4 test;
           mat4x4_identity(test);
           mat4x4_translate_in_place(test, 20, 20, 3);
           mat4x4_rotate_Z(test, test, 30.f * 3.14f / 180.f);
           int dpos = mNPathSteps - mDebug2;
           MillPathSegment* p = MillPathSegments.at(dpos);
           if (mDebug > p->numSimSteps) {
               mDebug = 1;
           }
           p->render(mDebug);
       }*/

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void MillSimulation::ProcessSim(const clock::duration& elapsed)
{
    SimNext(elapsed);
    Render();
}

bool MillSimulation::NeedsFrames() const
{
    // the scene is redrawn on the next frame while the dexels catch up or are meshed
    return simulationInitiated && (mSimPlaying || mSingleStep || simDisplay.updateDisplay);
}

void MillSimulation::SimNext(const clock::duration& elapsed)
{
    // calculate number of steps based on elapsed time

    const int oldStep = mCurStep;
    const double oldTime = mSimTime;

    if (mSimPlaying) {
        if (mTimeline.IsHolding()) {
            return;  // paused after a back skip
        }
        const double before = mSimTime;
        // at the programmed feeds, speed times real time
        const float seconds = std::chrono::duration_cast<std::chrono::duration<float>>(elapsed).count();
        mSimTime = mTimeline.Advance(mSimTime, seconds, mSimSpeed);
        if (mPauseAtStops || mPauseAtToolChanges) {
            // a tool change or a program stop passed: pause at it, as asked. The segments
            // are in time order, so only those starting since the last frame are looked at,
            // up to the end of a line played by StepLine.
            const double until = mStopAt >= 0 ? std::min(mSimTime, TimeOfStep(mStopAt)) : mSimTime;
            auto it
                = std::ranges::upper_bound(MillPathSegments, before, {}, &MillPathSegment::startTime);
            for (; it != MillPathSegments.end() && (*it)->startTime <= until; ++it) {
                if (PausesAt(*it)) {
                    mSimTime = (*it)->startTime;
                    mSimPlaying = false;
                    mStopAt = -1;
                    break;
                }
            }
        }
        // a program line played by StepLine ends where the next one starts
        if (mStopAt >= 0 && mSimTime >= TimeOfStep(mStopAt)) {
            mSimTime = TimeOfStep(mStopAt);
            mSimPlaying = false;
            mStopAt = -1;
        }
        StepFromTime();
    }
    else if (mSingleStep) {
        mCurStep = std::min(mCurStep + 1, mNTotalSteps);
        mSimTime = TimeOfStep(mCurStep);
        mSingleStep = false;
    }
    else {
        return;
    }

    if (mCurStep == mNTotalSteps) {
        mSimPlaying = false;
    }

    // the tool moves on between the steps too
    if (mCurStep != oldStep || mSimTime != oldTime) {
        CalcSegmentPositions();
        simDisplay.updateDisplay = true;
    }
}

int MillSimulation::StepBehindTool() const
{
    return mShownStep < (float)mSubStep ? (int)std::floor(mShownStep) : mSubStep;
}

int MillSimulation::CutStep()
{
    // The last whole step behind the tool, so the cut never shows ahead of it, but not before
    // where this segment is already cut: going back would restore a snapshot and cut again.
    int step = StepBehindTool();
    if (mPathStep == mCutPath && mSimPlaying) {
        step = std::max(step, mCutSub);
    }
    mCutPath = mPathStep;
    mCutSub = step;
    return step;
}

void MillSimulation::InitDisplay()
{
    // generate tools
    for (unsigned int i = 0; i < mToolTable.size(); i++) {
        mToolTable[i]->GenerateDisplayLists();
    }

    // Make sure the next call to UpdateWindowScale will not return early.
    mWidth = -1;
    mHeight = -1;

    // init 3d display
    simDisplay.InitGL();
}

void MillSimulation::SetBoxStock(float x, float y, float z, float l, float w, float h)
{
    mStockObject.GenerateBoxStock(x, y, z, l, w, h);
    simDisplay.ScaleViewToStock(&mStockObject);
    mStockCache.Invalidate();
    // its corners, for which rapids can reach it
    mStockPoints.clear();
    for (int i = 0; i < 8; i++) {
        mStockPoints.push_back(
            {(i & 1) != 0 ? x + l : x, (i & 2) != 0 ? y + w : y, (i & 4) != 0 ? z + h : z}
        );
    }
    mRotary.MarkClearRapids(MillPathSegments, mStockPoints);
}

void MillSimulation::SetArbitraryStock(
    const std::vector<Vertex>& verts,
    const std::vector<GLushort>& indices,
    const std::vector<std::uint32_t>& wideIndices
)
{
    mStockObject.GenerateSolid(verts, indices);
    simDisplay.ScaleViewToStock(&mStockObject);
    mStockCache.Invalidate();
    mDexelSim.SetStock(verts, wideIndices);
    mDexelSim.Free();
    // a new stock tries the dexels again
    if (mDexelFellBack) {
        EnableDexel(true);
    }
    mStockPoints.clear();
    for (const Vertex& v : verts) {
        mStockPoints.push_back({v.x, v.y, v.z});
    }
    mRotary.MarkClearRapids(MillPathSegments, mStockPoints);
    // without pivots the table turns about the stock's middle
    RefreshIndexMoves();
}

void MillSimulation::ShowViewItem(int item, bool b)
{
    if (b == ((mViewItems & item) != 0)) {
        return;
    }
    mViewItems ^= item;
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetStockVisible(bool b)
{
    ShowViewItem(VIEWITEM_SIMULATION, b);
}

bool MillSimulation::IsStockVisible() const
{
    return mViewItems & VIEWITEM_SIMULATION;
}

void MillSimulation::SetBaseObject(
    const std::vector<std::pair<std::vector<Vertex>, std::vector<GLushort>>>& pieces
)
{
    mBaseShapes.clear();
    // as one mesh, which can have more vertices than GLushort indices reach (a sheet of signs)
    std::vector<Vertex> allVerts;
    std::vector<std::uint32_t> allIndices;
    for (const auto& [verts, indices] : pieces) {
        mBaseShapes.push_back(std::make_unique<SolidObject>());
        mBaseShapes.back()->GenerateSolid(verts, indices);
        const auto offset = (std::uint32_t)allVerts.size();
        allVerts.insert(allVerts.end(), verts.begin(), verts.end());
        for (const GLushort index : indices) {
            allIndices.push_back(offset + index);
        }
    }
    mDexelSim.SetModel(allVerts, allIndices);
}

void MillSimulation::RefreshIndexMoves()
{
    if (!simulationInitiated) {
        return;
    }
    // measured as the machine turns the part, whether the view turns it or not
    const bool viewTablePose = mViewTablePose;
    const bool tablePose = mRotary.TablePose();
    mViewTablePose = true;
    mRotary.SetTablePose(true);
    bool any = false;
    for (MillPathSegment* p : MillPathSegments) {
        if (!IsIndex(p)) {
            continue;
        }
        any = true;
        vec4 wa, wb;
        IndexEnds(p, wa, wb);
        const vec3 travel = {wb[0] - wa[0], wb[1] - wa[1], wb[2] - wa[2]};
        p->indexTravel = vec3_len(travel);
    }
    mViewTablePose = viewTablePose;
    mRotary.SetTablePose(tablePose);
    if (!any) {
        return;
    }
    // keep the current step and recompute its time
    mTotalTime = mTimeline.ComputeTimes();
    mTimesComputed++;
    mSimTime = TimeOfStep(mCurStep);
    mPathLineStale = true;
    simDisplay.updateDisplay = true;
}

void MillSimulation::IndexEnds(MillPathSegment* p, vec4 from, vec4 to) const
{
    // the tool tip where the index starts and ends, turned as the machine turns the part there
    for (int end = 0; end < 2; end++) {
        const int step = end == 0 ? 0 : p->numSimSteps;
        vec3 tip;
        mat4x4 unused, scene;
        quat pose;
        mRotary.ScenePose(pose, p, step);
        mRotary.ToolPose(p, step, tip, unused, pose);
        SceneAt(p, step, scene);
        const vec4 at = {tip[0], tip[1], tip[2], 1};
        mat4x4_mul_vec4(end == 0 ? from : to, scene, at);
    }
}

void MillSimulation::AddPathStart(const MillMotion& first)
{
    vec3 startPos;
    mRotary.StartPosition(startPos, first);
    MillPathPosition point;
    point.X = startPos[0];
    point.Y = startPos[1];
    point.Z = startPos[2];
    point.SegmentId = 0;
    millPathLine.MillPathPointsBuffer.push_back(point);
}

void MillSimulation::BuildPathLine()
{
    millPathLine.Clear();
    if (mCodeParser.Operations.empty()) {
        return;
    }
    AddPathStart(mCodeParser.Operations.front());
    MillPathPosition point;
    for (MillPathSegment* p : MillPathSegments) {
        millPathLine.BeginOperationPoints(p->op);
        if (!IsIndex(p) || !mViewTablePose) {
            p->AppendPathPoints(millPathLine.MillPathPointsBuffer);
            millPathLine.EndOperationPoints(p->op);
            continue;
        }
        for (int k = 1; k <= p->numSimSteps; k++) {
            vec3 at;
            mat4x4 rmat;
            ToolPose(p, k, at, rmat);
            point.X = at[0];
            point.Y = at[1];
            point.Z = at[2];
            point.SegmentId = p->segmentIndex;
            millPathLine.MillPathPointsBuffer.push_back(point);
        }
        millPathLine.EndOperationPoints(p->op);
    }
    millPathLine.GenerateModel();
}

void MillSimulation::SetBaseVisible(bool b)
{
    ShowViewItem(VIEWITEM_BASE_SHAPE, b);
}

bool MillSimulation::IsBaseVisible() const
{
    return mViewItems & VIEWITEM_BASE_SHAPE;
}

void MillSimulation::UpdateWindowScale(int width, int height)
{
    if (width == mWidth && height == mHeight) {
        return;
    }

    mWidth = width;
    mHeight = height;

    simDisplay.UpdateWindowScale(width, height);
}

void MillSimulation::SetPathVisible(bool b)
{
    if (b == mViewPath) {
        return;
    }

    mViewPath = b;
    simDisplay.updateDisplay = true;
}

void MillSimulation::EnableEdges(bool b)
{
    mViewEdges = b;
    if (b == simDisplay.edges) {
        return;
    }

    simDisplay.edges = b;
    simDisplay.updateDisplay = true;
}

void MillSimulation::EnableAntialias(bool b)
{
    mAntialias = b;
    if (b == simDisplay.antialias) {
        return;
    }

    simDisplay.antialias = b;
    simDisplay.updateDisplay = true;
}

void MillSimulation::EnableSsao(bool b)
{
    if (b == mViewSSAO) {
        return;
    }

    mViewSSAO = b;
    simDisplay.updateDisplay = true;
}

void MillSimulation::EnableDexel(bool b)
{
    if (b == mDexelEngine) {
        return;
    }

    mDexelEngine = b;
    mDexelFellBack = false;
    // CSG plays by steps, up to x50; only dexel playback goes faster
    mSimSpeed = b ? mSimSpeed : std::min(mSimSpeed, 50.f);
    simDisplay.updateDisplay = true;
}

std::vector<float> MillSimulation::GetPauses(bool toolChanges) const
{
    std::vector<float> pauses;
    if (mTotalTime <= 0) {
        return pauses;
    }
    for (const MillPathSegment* p : MillPathSegments) {
        if (toolChanges ? p->newTool : p->programStop) {
            pauses.push_back(p->startTime / mTotalTime);
        }
    }
    return pauses;
}

void MillSimulation::EnablePauseAtStops(bool b)
{
    mPauseAtStops = b;
}

void MillSimulation::EnablePauseAtToolChanges(bool b)
{
    mPauseAtToolChanges = b;
}

bool MillSimulation::PausesAt(const MillPathSegment* p) const
{
    return (p->programStop && mPauseAtStops) || (p->newTool && mPauseAtToolChanges);
}

void MillSimulation::EnableAxes(bool b)
{
    mViewAxes = b;
}

bool MillSimulation::CurrentAngles(std::vector<float>& angles) const
{
    if (mRotary.Axes().empty() || MillPathSegments.empty()) {
        return false;
    }
    const int step = std::clamp(mPathStep, 0, (int)MillPathSegments.size() - 1);
    const MillPathSegment* p = MillPathSegments[step];
    const float t = mPathStep < 0 ? 0.f : SimRotary::StepFraction(p, mShownStep);
    return mRotary.AnglesAt(p, t, angles);
}

void MillSimulation::RenderAxes()
{
    const MillPathSegment* current = nullptr;
    std::vector<float> angles;
    if (mViewAxes) {
        if (!MillPathSegments.empty()) {
            current = MillPathSegments[std::clamp(mPathStep, 0, (int)MillPathSegments.size() - 1)];
        }
        // at the end of the program the part is drawn with the axes at home (GetScenePose)
        if (mCurStep >= mNTotalSteps || !CurrentAngles(angles)) {
            angles.assign(mRotary.Axes().size(), 0.f);
        }
        else if (!mViewTablePose) {
            // the part stays still, the tool tilting for the table axes instead; a head axis
            // turns the head either way
            const auto& axes = mRotary.Axes();
            for (size_t k = 0; k < axes.size() && k < angles.size(); k++) {
                if (!axes[k].head) {
                    angles[k] = 0.f;
                }
            }
        }
    }
    mAxisIndicators.Draw(mStockObject, current, angles, mViewAxes);
}

void MillSimulation::EnableTablePose(bool b)
{
    if (b == mViewTablePose) {
        return;
    }

    mViewTablePose = b;
    mRotary.SetTablePose(b);
    // an index is drawn on the turning part only with the table pose
    mPathLineStale = simulationInitiated;
    simDisplay.updateDisplay = true;
}

void MillSimulation::UpdateCamera(const SoCamera& camera)
{
    simDisplay.UpdateCamera(camera);
}

bool MillSimulation::LoadGCodeFile(const char* fileName)
{
    if (mCodeParser.Parse(fileName)) {
        std::cout << "GCode file loaded successfully" << std::endl;
        return true;
    }
    return false;
}

bool MillSimulation::AddGcodeLine(const char* line)
{
    return mCodeParser.AddLine(line);
}

void MillSimulation::SetFrame(const MillFrame& frame)
{
    mCodeParser.SetFrame(frame);
}

void MillSimulation::BeginOperation(const std::string& name, bool roughing)
{
    mCodeParser.BeginOperation(name, roughing);
}

const std::vector<float>& MillSimulation::GetOperationStarts() const
{
    return mTimeline.OperationStarts();
}

const MillPathSegment* MillSimulation::ShownSegment(float& step) const
{
    if (MillPathSegments.empty() || mPathStep >= (int)MillPathSegments.size()) {
        return nullptr;
    }
    // before the first move, its start
    if (mPathStep < 0) {
        step = 0;
        return MillPathSegments.front();
    }
    step = mShownStep;
    return MillPathSegments[mPathStep];
}

void MillSimulation::ContinuousPosition(const MillPathSegment* p, float t, vec3 pos) const
{
    vec4 machine = {0, 0, 0, 1};
    for (int c = 0; c < 3; c++) {
        machine[c] = p->machineFrom[c] + (p->machineTo[c] - p->machineFrom[c]) * t;
    }
    mat4x4 unframe;
    mat4x4_invert(unframe, mCodeParser.Frames[p->frameTo].mat);
    vec4 local;
    mat4x4_mul_vec4(local, unframe, machine);
    vec3_set(pos, local[0], local[1], local[2]);
}

bool MillSimulation::GetCurrentPosition(vec3 pos, std::vector<float>& angles) const
{
    float step = 0;
    const MillPathSegment* p = ShownSegment(step);
    if (p == nullptr) {
        return false;
    }
    if (p->continuous) {
        ContinuousPosition(p, SimRotary::StepFraction(p, step), pos);
    }
    else {
        p->GetProgramPosition(step, pos);
    }
    // as the program writes it: from the Job's zero
    const vec4 local = {pos[0], pos[1], pos[2], 1};
    vec4 written;
    mat4x4_mul_vec4(written, mCodeParser.Frames[p->frameTo].program, local);
    vec3_set(pos, written[0], written[1], written[2]);
    if (!CurrentAngles(angles)) {
        angles.clear();
    }
    return true;
}

const EndMill* MillSimulation::GetCurrentTool() const
{
    float step = 0;
    const MillPathSegment* p = ShownSegment(step);
    return p != nullptr ? p->endmill : nullptr;
}

int MillSimulation::GetCurrentOperationIndex(int& count) const
{
    count = (int)mCodeParser.OpNames.size();
    float step = 0;
    const MillPathSegment* p = ShownSegment(step);
    return p != nullptr && p->op >= 0 && p->op < count ? p->op : -1;
}

bool MillSimulation::GetDistanceToGo(vec3 toGo, std::vector<float>& anglesToGo) const
{
    float step = 0;
    const MillPathSegment* p = ShownSegment(step);
    if (p == nullptr) {
        return false;
    }
    // a continuous rotary move to the end of its line, its last piece, not of the piece shown
    const MillPathSegment* lineEnd = p;
    vec3 now, end;
    if (p->continuous) {
        for (size_t s = (size_t)std::max(mPathStep, 0) + 1;
             s < MillPathSegments.size() && MillPathSegments[s]->indexInArray == p->indexInArray;
             s++) {
            lineEnd = MillPathSegments[s];
        }
        ContinuousPosition(p, SimRotary::StepFraction(p, step), now);
        ContinuousPosition(lineEnd, 1.f, end);
    }
    else {
        p->GetProgramPosition(step, now);
        p->GetProgramPosition((float)p->numSimSteps, end);
    }
    vec3_sub(toGo, end, now);
    // turned as the program writes it, a distance only turning
    const vec4 local = {toGo[0], toGo[1], toGo[2], 0};
    vec4 written;
    mat4x4_mul_vec4(written, mCodeParser.Frames[p->frameTo].program, local);
    vec3_set(toGo, written[0], written[1], written[2]);
    anglesToGo.clear();
    std::vector<float> at, last;
    if (CurrentAngles(at) && mRotary.AnglesAt(lineEnd, 1.f, last) && at.size() == last.size()) {
        for (size_t k = 0; k < at.size(); k++) {
            anglesToGo.push_back(last[k] - at[k]);
        }
    }
    return true;
}

float MillSimulation::GetFastestFeed() const
{
    float fastest = 0;
    for (const MillPathSegment* p : MillPathSegments) {
        fastest = std::max(fastest, p->feed);
    }
    return fastest;
}

float MillSimulation::GetFastestSpindle() const
{
    float fastest = 0;
    for (const MillPathSegment* p : MillPathSegments) {
        fastest = std::max(fastest, p->spindle);
    }
    return fastest;
}

std::string MillSimulation::GetCurrentOperation() const
{
    int count = 0;
    const int op = GetCurrentOperationIndex(count);
    return op >= 0 ? mCodeParser.OpNames[op] : std::string();
}

void MillSimulation::SkipToPreviousMark()
{
    // Jumps back to the start of the current section, or to the mark before. While playing it
    // pauses there a moment, so another press goes further back.
    if (mSimPlaying) {
        mTimeline.HoldPlayback();
    }
    const std::vector<double>& marks = mTimeline.Marks();
    auto it = std::lower_bound(marks.begin(), marks.end(), mSimTime - SimTimeline::TimeTolerance);
    SkipTo(it == marks.begin() ? 0.0 : *(it - 1));
}

void MillSimulation::SkipToNextMark()
{
    // Jumps to the next mark: an operation start, or a rotary axis starting or stopping. After
    // the last mark, jumps to the end of the program.
    const std::vector<double>& marks = mTimeline.Marks();
    auto it = std::upper_bound(marks.begin(), marks.end(), mSimTime + SimTimeline::TimeTolerance);
    SkipTo(it == marks.end() ? mTotalTime : *it);
}

void MillSimulation::SkipTo(double time)
{
    if (time == mSimTime) {
        return;
    }
    // a jump ends a line played by StepLine, and may go back on the segment already cut
    mStopAt = -1;
    mCutPath = -1;
    mSimTime = time;
    StepFromTime();
    CalcSegmentPositions();
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetPlaying(bool b)
{
    if (b == mSimPlaying) {
        return;
    }

    mSimPlaying = b;
    // play or pause pressed: no longer playing just one line
    mStopAt = -1;
    simDisplay.updateDisplay = true;
}

void MillSimulation::SingleStep()
{
    if (!mSimPlaying && mSingleStep) {
        return;
    }

    mSimPlaying = false;
    mSingleStep = true;
    simDisplay.updateDisplay = true;
}

void MillSimulation::StepLine()
{
    // played at the current speed, then paused
    mSingleStep = false;
    if (MillPathSegments.empty()) {
        return;
    }
    // before the first move, the first line is the one played
    int seg = std::max(mPathStep, 0);
    const int line = LineOf(seg);
    while (seg < (int)MillPathSegments.size() && LineOf(seg) == line) {
        seg++;
    }
    const int stop = seg < (int)MillPathSegments.size() ? MillPathSegments[seg]->firstStep
                                                        : mNTotalSteps;
    if (stop <= mCurStep) {
        return;
    }
    mSimPlaying = true;
    mStopAt = stop;
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetSpeed(float s)
{
    mSimSpeed = s;
}

int MillSimulation::LineOf(int seg) const
{
    const int motion = seg >= 0 && seg < (int)MillPathSegments.size()
        ? MillPathSegments[seg]->indexInArray
        : -1;
    return motion >= 0 && motion < (int)mCodeParser.Operations.size()
        ? mCodeParser.Operations[motion].line
        : -1;
}

int MillSimulation::GetCurrentLine() const
{
    return LineOf(mPathStep);
}

void MillSimulation::JumpToLine(int line)
{
    if (mTotalTime <= 0) {
        return;
    }
    for (int seg = 0; seg < (int)MillPathSegments.size(); seg++) {
        const int at = LineOf(seg);
        if (at >= 0 && at >= line) {
            SetSimulationStage(MillPathSegments[seg]->startTime / mTotalTime);
            return;
        }
    }
}

void MillSimulation::SetSimulationStage(double stage)
{
    // stage is a fraction of the program time
    mSimTime = std::clamp(stage, 0.0, 1.0) * mTotalTime;
    // a jump ends a line played by StepLine, even one within the same step
    mStopAt = -1;
    const int oldStep = mCurStep;
    StepFromTime();
    if (mCurStep == oldStep) {
        return;
    }
    // a jump may go back on the segment already cut
    mCutPath = -1;

    CalcSegmentPositions();

    simDisplay.updateDisplay = true;
}

void MillSimulation::SetState(const MillSimulationState& state)
{
    SetPlaying(state.mSimPlaying);
    if (state.mSingleStep) {
        SingleStep();
    }

    SetSimulationStage(state.mTotalTime > 0 ? state.mSimTime / state.mTotalTime : 0.0);

    SetSpeed(state.mSimSpeed);

    mViewItems = state.mViewItems;
    mViewPath = state.mViewPath;
    mViewSSAO = state.mViewSSAO;
    EnableEdges(state.mViewEdges);
    EnableAntialias(state.mAntialias);
    EnableTablePose(state.mViewTablePose);
    EnableDexel(state.mDexelEngine);
    EnableAxes(state.mViewAxes);
    EnablePauseAtStops(state.mPauseAtStops);
    EnablePauseAtToolChanges(state.mPauseAtToolChanges);
}

const MillSimulationState& MillSimulation::GetState() const
{
    return *this;
}

void MillSimulation::SetBackgroundColor(const vec3& c)
{
    bgndColor[0] = c[0];
    bgndColor[1] = c[1];
    bgndColor[2] = c[2];
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetViewLights(const ViewLights& lights)
{
    simDisplay.SetViewLights(lights);
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetSimColor(int index, const vec3& color)
{
    float* const colors[] = {
        stockColor,
        cutColor,
        baseShapeColor,
    };
    if (index < 0 || index >= (int)std::size(colors)) {
        return;
    }
    vec3_dup(colors[index], color);
    // the cached stock is drawn in the old colors
    mStockCache.Invalidate();
    simDisplay.updateDisplay = true;
}

void MillSimulation::SetPathColor(const vec3& normal, const vec3& rapid)
{
    simDisplay.SetPathColor(normal, rapid);
}


}  // namespace CAMSimulator
