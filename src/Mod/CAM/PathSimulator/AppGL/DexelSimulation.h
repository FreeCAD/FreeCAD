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

#include "DexelStock.h"
#include "linmath.h"
#include <functional>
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
    // drops the dexels; they are set up again when needed
    void Free();
    // Returns the ray spacing, mm, for quality 1 to 10, from the stock's size and the tools, and
    // sets each tool's cutTolerance. detailed: the stock has shapes of its own, so the spacing is
    // no coarser than 16 mm / quality (1.6 mm at quality 10), however big the tools.
    // Called before the program's moves are made.
    static float PlanSpacing(
        float quality,
        float maxStockDimension,
        const std::vector<EndMill*>& tools,
        bool detailed = false
    );
    // starts a new program from the uncut stock; spacing from PlanSpacing, mm
    void Restart(float quality, float spacing);

    // Cuts up to the playback position and updates the mesh within the frame budget. False when
    // the dexels cannot be used (draw with CSG instead); Behind() says if they have not caught up.
    bool Update(
        const std::vector<MillPathSegment*>& segments,
        const StockObject& stock,
        int pathStep,
        int subStep
    );
    bool Behind() const;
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
    bool Prepare(const StockObject& stock);
    bool Cut(const std::vector<MillPathSegment*>& segments, int pathStep, int subStep);
    void CutStep(MillPathSegment* p, const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep);
    void Rewind(int seg, int snapshot);

    DexelStock mDexel;
    std::vector<Vertex> mStockVerts;
    std::vector<std::uint32_t> mStockIndices;
    float mQuality = 10;
    float mSpacing = 0;     // the rays' spacing, mm, from PlanSpacing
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
