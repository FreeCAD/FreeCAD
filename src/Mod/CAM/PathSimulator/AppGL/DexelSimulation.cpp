// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Billy Huddleston <billy@ivdc.com>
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

#include "DexelSimulation.h"

#include <Base/Console.h>
#include <QCoreApplication>

#include "EndMill.h"
#include "MillPathSegment.h"
#include "SimDisplay.h"
#include "StockObject.h"
#include <algorithm>
#include <chrono>
#include <cmath>

namespace CAMSimulator
{

namespace
{

using Clock = std::chrono::steady_clock;

// Per-frame time budgets, ms, for cutting and meshing, so a big jump spreads over frames.
constexpr double DexelCutMsPerFrame = 50.0;
constexpr double DexelMeshMsPerFrame = 12.0;
// While cuts are behind, the mesh is still updated every this many frames.
constexpr int DexelMeshEveryFramesBehind = 8;
// The time budget is checked every this many cuts.
constexpr int DexelCutsPerClockCheck = 32;
// Processor cuts collected before running them as one parallel batch.
constexpr int DexelCutBatch = 512;
// Long programs keep evenly spread snapshots, so jumping back need not recut from the start.
constexpr int DexelSnapshots = 5;
constexpr size_t DexelSnapshotMinSegments = 2000;

// Ray spacing: the longest stock side / (this * quality), but no closer than the tools need: the
// smallest tool's DexelRaysPerDiameter across it. Finer rays everywhere on a small stock only slow
// things down. Without tools, no closer than DexelMinSpacing mm / quality.
constexpr float DexelRaysPerSidePerQuality = 60.f;
constexpr float DexelMinSpacing = 4.f;
// A stock or soft jaws with shapes of their own are shown no coarser than this mm / quality,
// however big the tools: 1.6 mm at quality 10 shows a 1/8 in. wall cut by an earlier Job.
constexpr float DexelDetailSpacing = 16.f;
// Rays a tool needs across its diameter at quality 10; fewer at lower quality, never closer than
// DexelFinestSpacing mm.
constexpr float DexelRaysPerDiameter = 4.f;
constexpr float DexelFinestSpacing = 0.02f;
// The tool's cut shape is kept within this share of the ray spacing.
constexpr float DexelToleranceShare = 0.25f;


// the Accuracy slider's range
constexpr float MinQuality = 1.f;
constexpr float MaxQuality = 10.f;

float ClampQuality(float quality)
{
    return std::clamp(quality, MinQuality, MaxQuality);
}

// The spacing that puts detail this many rays across, at quality q.
float NeededSpacing(float q, float detail, float across)
{
    return std::max(detail / across * MaxQuality / q, DexelFinestSpacing);
}

// The stock spacing this tool asks for, mm: its diameter DexelRaysPerDiameter rays across.
float GridSpacing(float q, const EndMill* tool)
{
    return NeededSpacing(q, 2 * tool->radius, DexelRaysPerDiameter);
}

// Sets the tool's cutTolerance for the stock spacing, mm.
void SetTolerance(EndMill* tool, float spacing)
{
    tool->cutTolerance = DexelToleranceShare * spacing;
    // The meshes and swept paths sit inside the outline by up to the tolerance; within its growth
    // they never stop short of the tool, so no ray beside a wall it ran along is left standing
    // (stripes of stock on the model, however far apart the rays are). An arc's chords reach out
    // to it (EndMill::GenerateArcSegmentDL).
    if (tool->outlineGrow > 0) {
        tool->cutTolerance = std::min(tool->cutTolerance, tool->outlineGrow);
    }
}

}  // namespace

void DexelSimulation::SetStock(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices)
{
    mStockVerts = verts;
    mStockIndices = indices;
}

void DexelSimulation::Free()
{
    mDexel.Free();
    mTried = false;
    mMeshed = false;
}

float DexelSimulation::PlanSpacing(
    float quality,
    float maxStockDimension,
    const std::vector<EndMill*>& tools,
    bool detailed
)
{
    // Rays are spaced by stock size and quality, down to what the smallest tool needs. A stock
    // with shapes of its own (cut by an earlier Job, say) is shown no coarser than
    // DexelDetailSpacing / quality (1.6 mm at quality 10), however big the tools.
    const float q = ClampQuality(quality);
    float finest = tools.empty() ? DexelMinSpacing / q : 1e30f;
    for (const EndMill* tool : tools) {
        finest = std::min(finest, GridSpacing(q, tool));
    }
    if (detailed) {
        finest = std::min(finest, DexelDetailSpacing / q);
    }
    const float spacing = std::max(maxStockDimension / (DexelRaysPerSidePerQuality * q), finest);
    for (EndMill* tool : tools) {
        SetTolerance(tool, spacing);
    }
    return spacing;
}

void DexelSimulation::Restart(float quality, float spacing)
{
    mQuality = quality;
    mSpacing = spacing;
    mSeg = 0;
    mSub = 0;
}

bool DexelSimulation::Behind() const
{
    return mBehind || (mDexel.IsValid() && mDexel.MeshPending());
}

bool DexelSimulation::Prepare(const StockObject& stock)
{
    // Sets up the dexels when first drawn; true if they are ready.
    if (mDexel.IsValid()) {
        return true;
    }
    if (mTried || mStockVerts.empty()) {
        return false;
    }
    mTried = true;
    const float maxDim = std::max({stock.size[0], stock.size[1], stock.size[2]});
    const float resolution = mSpacing > 0 ? mSpacing : PlanSpacing(mQuality, maxDim, {});
    mSeg = 0;
    mSub = 0;
    mSnaps.clear();
    if (!mDexel.Init(mStockVerts, mStockIndices, resolution)) {
        Base::Console().warning(
            "CAM Simulator: {}\n",
            QCoreApplication::translate(
                "CAMSimulator",
                "the dexel stock could not be set up on this OpenGL; drawing with CSG."
            )
                .toStdString()
        );
        return false;
    }
    return true;
}

bool DexelSimulation::Update(
    const std::vector<MillPathSegment*>& segments,
    const StockObject& stock,
    int pathStep,
    int subStep
)
{
    if (!Prepare(stock)) {
        return false;
    }
    mBehind = !Cut(segments, pathStep, subStep);
    // flush the remaining processor cuts, so the time measured is real
    if (pathStep >= 0) {
        mDexel.Flush();
    }
    // Mesh once the cuts caught up, and every few frames while behind, to show progress.
    mFramesBehind = mBehind ? mFramesBehind + 1 : 0;
    if (!mBehind || mFramesBehind % DexelMeshEveryFramesBehind == 0) {
        if (mDexel.Sync(DexelMeshMsPerFrame)) {
            mMeshed = true;
        }
        else {
            mBehind = true;
        }
    }
    // cutting may have moved the segment's step; put it back so the tool is drawn there
    if (pathStep >= 0) {
        segments[pathStep]->SetStepNumber(subStep);
    }
    return true;
}

void DexelSimulation::Rewind(int seg, int snapshot)
{
    if (snapshot >= 0) {
        mDexel.RestoreSnapshot(mSnaps[snapshot].second);
    }
    else {
        mDexel.Reset();
    }
    mSeg = seg;
    mSub = 0;
}

bool DexelSimulation::Cut(const std::vector<MillPathSegment*>& segments, int pathStep, int subStep)
{
    // Cuts up to the current step; going back restores the latest earlier snapshot. False when
    // the time budget ran out first.
    if (pathStep < 0) {
        if (mSeg > 0 || mSub > 0) {
            Rewind(0, -1);
        }
        return true;
    }
    if (pathStep < mSeg || (pathStep == mSeg && subStep < mSub)) {
        int best = -1;
        for (size_t i = 0; i < mSnaps.size(); i++) {
            if (mSnaps[i].first <= pathStep && (best < 0 || mSnaps[i].first > mSnaps[best].first)) {
                best = (int)i;
            }
        }
        Rewind(best >= 0 ? mSnaps[best].first : 0, best);
    }

    // the frame's time budget, checked every few cuts
    const auto start = Clock::now();
    const auto until = start + std::chrono::microseconds((long)(DexelCutMsPerFrame * 1000));
    int cutsToCheck = DexelCutsPerClockCheck;
    auto spent = [&] {
        if (--cutsToCheck > 0) {
            return false;
        }
        cutsToCheck = DexelCutsPerClockCheck;
        return Clock::now() > until;
    };
    for (;;) {
        MillPathSegment* p = segments[mSeg];
        const int to = mSeg == pathStep ? subStep : p->numSimSteps;
        if (p->isCutting && to > mSub) {
            vec3 lo, hi;
            if (p->isMultyPart) {
                // an arc: cut piece by piece, each in its own small box
                while (mSub < to) {
                    const int k = ++mSub;
                    p->StepBox(k - 1, k, lo, hi);
                    CutStep(p, lo, hi, [p, k] { p->render(k); });
                    if (mSub < to && spent()) {
                        return false;
                    }
                }
            }
            else {
                // a straight move: cut only the sweep since the last cut, not the whole move again
                const int from = mSub;
                p->StepBox(from, to, lo, hi);
                CutStep(p, lo, hi, [p, from, to] { p->render(to, from); });
                mSub = to;
            }
        }
        else {
            mSub = std::max(mSub, to);
        }
        if (mSeg == pathStep) {
            return true;
        }
        mSeg++;
        mSub = 0;
        const int every = (int)segments.size() / (DexelSnapshots + 1);
        if (segments.size() >= DexelSnapshotMinSegments && mSeg % every == 0) {
            const auto have = std::ranges::find(mSnaps, mSeg, &std::pair<int, int>::first);
            const int id = have != mSnaps.end() ? -1 : mDexel.SaveSnapshot();
            if (id >= 0) {
                mSnaps.emplace_back(mSeg, id);
            }
        }
        if (spent()) {
            return false;
        }
    }
}

void DexelSimulation::CutStep(
    MillPathSegment* p,
    const vec3 lo,
    const vec3 hi,
    const std::function<void()>& drawSweep
)
{
    mDexel.Cut(lo, hi, drawSweep, p->AlongAxis());
    if (mDexel.Pending() >= DexelCutBatch) {
        mDexel.Flush();
    }
}

void DexelSimulation::Render(const SimDisplay& display, const vec3 stockColor, const vec3 cutColor)
{
    mat4x4 view, projection;
    display.GetDexelView(view, projection);
    mDexel.Render(view, projection, stockColor, cutColor, display.edges);
}

}  // namespace CAMSimulator
