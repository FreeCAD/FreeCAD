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

#pragma once

#include "DexelAuto.h"
#include "DexelStock.h"
#include "linmath.h"
#include <array>
#include <cstdint>
#include <functional>
#include <tuple>
#include <utility>
#include <vector>

namespace CAMSimulator
{

class EndMill;
class MillPathSegment;
class SimDisplay;
class StockObject;

/**
 * The stock as dexels: rays in three directions, cut once by each move and meshed for drawing.
 * Cutting follows playback within a time budget per frame; going back restores a snapshot.
 */
class DexelSimulation
{
public:
    // the stock mesh the dexels are made from
    void SetStock(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices);
    // the job's model, whose faces get closer rays where moves come near them
    void SetModel(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices);
    // drops the dexels; they are set up again when needed
    void Free();
    // Returns the ray spacing, mm, for quality 1 to 10, from the stock's size and the tools, and
    // sets each tool's level and cutTolerance. surface: the rays' spacing near the model, mm, never
    // much finer than 4 / quality; 0 for that, below 0 for none. detailed: the stock has shapes of
    // its own, so the spacing is no coarser than 16 mm / quality (1.6 mm at quality 10), however
    // big the tools.
    // Called before the program's moves are made.
    static float PlanSpacing(
        float quality,
        float maxStockDimension,
        const std::vector<EndMill*>& tools,
        float surface = 0,
        bool detailed = false
    );
    // Sets each tool's level and cutTolerance for this ray spacing, mm (see PlanSpacing).
    static void PlanLevels(
        float quality,
        float spacing,
        const std::vector<EndMill*>& tools,
        float surface = 0
    );
    // Returns spacing, or the closest spacing the moves' fine patches are for (near the model, or
    // a fine tool's need) when one grid that close everywhere costs less than the stock's grid
    // and the patches.
    float PlanUniform(
        float quality,
        float spacing,
        const std::vector<EndMill*>& tools,
        const std::vector<MillPathSegment*>& segments,
        const std::vector<Vertex>& stockVerts,
        float surface = 0
    ) const;
    // Sets each pointed tool's level from how deep it cuts below the model, so how wide its
    // grooves are. True if a level changed: the moves must be made again for the new cutTolerance.
    bool PlanCutDepths(
        float quality,
        float spacing,
        const std::vector<EndMill*>& tools,
        const std::vector<MillPathSegment*>& segments,
        float surface = 0
    ) const;
    // The boxes where rays come closer: along each fine tool's moves at its level, and along the
    // pieces of moves near the model's faces at the surface level (see PlanSpacing); along every
    // finishing move when the model is a drawing with no faces; and at the stock's corners the
    // moves come near, at the surface level. stockVerts: the stock, as its corners are found.
    const std::vector<DexelRefine>& RefineBoxes(
        const std::vector<MillPathSegment*>& segments,
        float quality,
        float spacing,
        float surface,
        const std::vector<Vertex>& stockVerts
    ) const;
    // starts a new program from the uncut stock; spacing from PlanSpacing, mm
    void Restart(float quality, float spacing, float surface = 0);

    // Cuts up to the playback position and updates the mesh within the frame budget. False when
    // the dexels cannot be used (draw with CSG instead); Behind() says if they have not caught up.
    bool Update(
        const std::vector<MillPathSegment*>& segments,
        const StockObject& stock,
        int pathStep,
        int subStep
    );
    bool Behind() const;
    // The stock's ray spacing and the closest near the model, mm, as set up, and how many times
    // the closer rays halved less than asked to keep within memory. False until set up.
    bool Planned(float& spacing, float& closest, int& coarsened) const;
    // the mesh has been built whole once; until then it is a scatter of rays, not worth drawing
    bool Meshed() const
    {
        return mMeshed;
    }
    void Render(const SimDisplay& display, const vec3 stockColor, const vec3 cutColor);
    // setting up the dexels was tried and failed: the stock is drawn with CSG
    bool Failed() const
    {
        return mTried && !mDexel.IsValid();
    }

private:
    bool Prepare(const std::vector<MillPathSegment*>& segments, const StockObject& stock);
    DexelJob JobOf(
        const std::vector<MillPathSegment*>& segments,
        const StockObject& stock,
        float resolution
    ) const;
    bool Cut(const std::vector<MillPathSegment*>& segments, int pathStep, int subStep);
    void CutStep(MillPathSegment* p, const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep);
    void Rewind(int seg, int snapshot);
    // True if the graphics card cannot hold the stock as cut: it is cut again on the processor.
    bool LeaveCard();

    DexelStock mDexel;
    std::vector<Vertex> mStockVerts;
    std::vector<std::uint32_t> mStockIndices;
    std::vector<Vertex> mModelVerts;
    std::vector<std::uint32_t> mModelIndices;
    // RefineBoxes' last answer and what it was for: the moves, quality, spacing, surface and
    // the stock's bounds
    using RefineKey
        = std::tuple<MillPathSegment* const*, size_t, float, float, float, std::array<float, 6>>;
    mutable RefineKey mRefineKey;
    mutable std::vector<DexelRefine> mRefine;
    mutable bool mRefineValid = false;
    float mQuality = 10;
    float mSpacing = 0;     // the rays' spacing, mm, from PlanSpacing
    float mSurface = 0;     // the rays' spacing near the model, mm; 0 from quality
    bool mOffCard = false;  // this program's stock is more than the graphics card holds
    bool mTried = false;    // setup was attempted (do not retry after a failure)
    bool mBehind = false;   // the dexels have not caught up with the current step
    int mFramesBehind = 0;  // consecutive frames the dexels have been behind
    bool mMeshed = false;   // the mesh was built whole once since setup
    int mSeg = 0;           // the dexels are cut up to this segment
    int mSub = 0;           // and up to this step within it
    // snapshots: the segment each was taken before, and its id
    std::vector<std::pair<int, int>> mSnaps;
};

}  // namespace CAMSimulator
