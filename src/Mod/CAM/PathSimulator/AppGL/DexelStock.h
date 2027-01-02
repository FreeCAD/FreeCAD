// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 The FreeCAD project association AISBL              *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#pragma once

#include "DexelCutter.h"
#include "DexelMesh.h"
#include "Shader.h"
#include "SimShapes.h"
#include "linmath.h"
#include <cstdint>
#include <functional>
#include <vector>

namespace CAMSimulator
{

// A box, in stock coordinates, where cuts use rays 2^level times closer (see EndMill::level).
struct DexelRefine
{
    vec3 lo = {0, 0, 0};
    vec3 hi = {0, 0, 0};
    int level = 0;
};

// The stock as a dexel model: three grids of parallel rays along X, Y and Z, each ray holding its
// material intervals as sorted ends with a normal at each. A cut subtracts the tool's sweep from
// every ray it crosses, and only the changed surface is remeshed, so frame cost stays flat.
// Where fine tools cut, and where moves come near the model's faces, blocks get finer fine
// patches (2, 4 or 8 times closer).
// Cutting runs on the processor (DexelCutter). OpenGL 2.1 and GLSL 1.20 only.
class DexelStock
{
public:
    // the fewest ends a grid keeps per ray
    static constexpr int Ends = DexelCutter::Ends;

    ~DexelStock();

    // Set up from the stock's mesh, part coordinates, rays resolution apart and closer where refine
    // asks. Needs a current GL context; false if it lacks what is needed (the simulation then uses
    // CSG).
    bool Init(
        const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices,
        float resolution,
        const std::vector<DexelRefine>& refine = {}
    );
    // The rays Init would set up for a stock from lo to hi, resolution apart: those of the three
    // grids, and those of the fine patches refine asks for, within their budget.
    static void CountRays(
        const vec3 lo,
        const vec3 hi,
        float resolution,
        const std::vector<DexelRefine>& refine,
        double& grid,
        double& fine
    );
    // Whether no grid of a stock from lo to hi, resolution apart, is wider than the graphics
    // card's textures, as Init needs. Needs the GL context current.
    static bool FitsCard(const vec3 lo, const vec3 hi, float resolution);
    // how many times the closer rays halved less than asked, to keep within memory
    int Coarsened() const
    {
        return mCoarsened;
    }
    void Free();
    bool IsValid() const
    {
        return mValid;
    }

    // Restore the stock as set up, with nothing cut.
    void Reset();

    // Save the rays as cut so far; stepping back cuts forward from the latest snapshot before the
    // target. Returns its index, or -1.
    int SaveSnapshot();
    void RestoreSnapshot(int index);

    // Cut away what drawSweep draws; [lo, hi] is its box (part frame).
    // along is the axis the tool's axis runs along (0, 1 or 2), or -1 (see DexelCutter).
    void Cut(const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep, int along = -1);

    // True when the box reaches no material as set up; cuts only remove, so nothing there changes.
    bool MissesMaterial(const vec3 lo, const vec3 hi) const;

    // Run the cuts collected so far.
    void Flush();
    // the number of cuts collected and not yet run
    int Pending() const
    {
        return mCutter.Pending();
    }

    // Bring the mesh up to date with the cuts, spending about budgetMs; true when up to date.
    bool Sync(double budgetMs);
    // whether part of the mesh is waiting to be made again: cut, or shown finer or coarser
    bool MeshPending() const
    {
        return mMesher.HasDirty();
    }

    // Draw the surface into the bound geometry buffer, foldLines drawing sharp edges dark (see
    // DexelMesher). Also sets each tile's detail for this view, coarser while playing.
    void Render(
        const mat4x4 view,
        const mat4x4 projection,
        const vec3 stockColor,
        const vec3 cutColor,
        bool foldLines,
        bool playing = false
    );

    float Resolution() const
    {
        return mRes;
    }


private:
    struct Grid: DexelCutter::GridLayout
    {
        // a fine patch's level and its column of blocks along a and b; 0 for the stock's grids
        int level = 0;
        int column[2] = {0, 0};
        std::vector<float> initEnds;     // the ends as set up, stride per ray, for Reset
        std::vector<float> initNormals;  // their packed normals, same layout
        std::vector<float> ends;         // the ends as cut
        std::vector<float> normals;
        // Ends per ray, grown up to MaxEnds.
        int stride = Ends;
        std::vector<char> initLossy;  // one flag per ray that lost detail, as set up
        std::vector<char> lossy;      // and as cut
    };
    // Double the ends per ray of grid i; false if already at the most.
    bool Grow(int i);

    bool InitFromMesh(
        const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices,
        float resolution,
        const std::vector<DexelRefine>& refine
    );
    // Sets block levels from refine and makes a fine patch per refined column, within budget.
    void MakePatches(const std::vector<DexelRefine>& refine);
    // Sets up the rays of the grids in which (all along axis d) from the stock's mesh.
    void InitRays(
        int d,
        const std::vector<int>& which,
        const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices
    );
    // Marks the cells of mOccupied that hold material as the stock is set up.
    void MarkOccupied();
    // runs pass once for each convex band of the shapes it draws, with Shape::sBand set
    static void ForEachBand(const std::function<void()>& pass);

    bool mValid = false;
    float mRes = 1.f;
    vec3 mOrigin = {0, 0, 0};
    int mDims[3] = {0, 0, 0};  // rays across each axis
    // the stock's grids along X, Y and Z, then the fine patches
    std::vector<Grid> mGrids;
    int mBlocks[3] = {0, 0, 0};            // blocks along each axis
    std::vector<signed char> mBlockLevel;  // each block's level, X fastest
    int mCoarsened = 0;  // levels every block dropped to keep within the fine ray budget
    // per axis: a cut ran across the rays along it, so their ends are only as close as the tool's
    // polygon; until then they are exact, as the tool's axis ran along them
    bool mCutAcross[3] = {false, false, false};
    // per axis d and column of blocks across it ((d + 1) % 3 fastest): its patch in mGrids, or -1
    std::vector<int> mPatchAt[3];
    // Coarse cells of the stock's box, X fastest, 1 where it starts with material. Cuts reaching
    // only empty cells are skipped.
    std::vector<unsigned char> mOccupied;
    int mOccupiedDims[3] = {0, 0, 0};
    float mOccupiedCell = 1.f;

    Shader mMeshShader;

    void FreeSnapshots();

    DexelMesher mMesher;

    DexelCutter mCutter;
    struct CpuSnapshot
    {
        // Per grid, as in mGrids. Most rays use few of their slots, so each ray keeps only its
        // slots up to the last one in use (used), packed one ray after another; the rest are
        // unused (NoEnd, normal 0).
        std::vector<std::vector<std::uint8_t>> used;
        std::vector<std::vector<float>> ends;
        std::vector<std::vector<float>> normals;
        std::vector<std::vector<char>> lossy;
        bool cutAcross[3] = {};  // mCutAcross when saved
    };
    std::vector<CpuSnapshot> mCpuSnapshots;
};

}  // namespace CAMSimulator
