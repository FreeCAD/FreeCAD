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
// patches (2, 4 or 8 times closer), processor only.
// Cutting runs on the processor (DexelCutter) or on the graphics card in float textures (six
// intervals per ray), as the CAM preferences choose. OpenGL 2.1 and GLSL 1.20 only.
class DexelStock
{
public:
    // ends per ray on the graphics card, and the fewest a grid keeps on the processor
    static constexpr int Ends = DexelCutter::Ends;
    // intervals per ray on the graphics card
    static constexpr int Intervals = Ends / 2;

    ~DexelStock();

    // Set up from the stock's mesh, part coordinates, rays resolution apart and closer where refine
    // asks. Cuts on the processor when cpu is set, the card cannot cut, or there are fine patches.
    // Needs a current GL context; false if it lacks what is needed (the simulation then uses CSG).
    bool Init(
        const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices,
        float resolution,
        bool cpu,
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
    // The pixels of the capture targets Init would set up for that stock: the widest grid by the
    // tallest.
    static double CapturePixels(const vec3 lo, const vec3 hi, float resolution);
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

    // Cut away what drawSweep draws with the shader Cut sets up; [lo, hi] is its box (part frame).
    // along is the axis the tool's axis runs along (0, 1 or 2), or -1 (see DexelCutter).
    void Cut(const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep, int along = -1);

    // True when the box reaches no material as set up; cuts only remove, so nothing there changes.
    bool MissesMaterial(const vec3 lo, const vec3 hi) const;

    // Run the cuts collected so far, when cutting on the processor.
    void Flush();
    // the number of cuts collected and not yet run (processor only)
    int Pending() const
    {
        return mCpu ? mCutter.Pending() : 0;
    }
    bool OnProcessor() const
    {
        return mCpu;
    }
    // True if a ray on the graphics card needed more intervals than it holds, so the stock is no
    // longer right: set it up again on the processor.
    bool Overflowed();

    // Bring the mesh up to date with the cuts, spending about budgetMs; true when up to date.
    // Makes no mesh of a stock that overflowed.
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
    // Textures per set on the graphics card: ends in three RGBA textures, packed normals in three.
    static constexpr int SetTextures = 6;

    struct Grid: DexelCutter::GridLayout
    {
        // a fine patch's level and its column of blocks along a and b; 0 for the stock's grids
        int level = 0;
        int column[2] = {0, 0};
        // Graphics card only: a cut reads set 0, writes set 1, then copies back into set 0.
        unsigned int tex[2][SetTextures] = {};
        unsigned int fbo[2] = {};
        std::vector<float> initEnds;     // the ends as set up, stride per ray, for Reset
        std::vector<float> initNormals;  // their packed normals, same layout
        std::vector<float> ends;         // the ends as cut (read back from the card for the mesh)
        std::vector<float> normals;
        // Ends per ray: twelve on the graphics card; on the processor grown up to MaxEnds.
        int stride = Ends;
        std::vector<char> initLossy;  // one flag per ray that lost detail, as set up
        std::vector<char> lossy;      // and as cut, on the processor
    };
    // Double the ends per ray of grid i; false if already at the most.
    bool Grow(int i);

    bool InitFromMesh(
        const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices,
        float resolution,
        bool cpu,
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
    void UploadInitialRays(Grid& g, int set);
    // attach a texture set to the bound framebuffer's color attachments 0-5
    static void AttachSet(const unsigned int tex[SetTextures]);
    // Activates a pass's shader on g: names[i] reads unit i, set[i] for the first count, then the
    // two capture textures if capture.
    void StartPass(
        Shader& shader,
        const Grid& g,
        const char* const names[],
        const unsigned int* set,
        int count,
        bool capture
    ) const;
    // bind the full-target quad to vertex attributes 0 and 1
    void BindQuad() const;
    void ReadBack(Grid& g, const int rect[4]);
    void SetupCapture(const Grid& g);
    // Captures, per ray of g in rect, the first entry into and last exit from what draw draws.
    void CaptureSweep(const Grid& g, const int rect[4], const std::function<void()>& draw);
    // Captures draw over each grid [lo, hi] reaches and runs pass after each, restoring GL state.
    void ForEachCapture(
        const vec3 lo,
        const vec3 hi,
        const std::function<void()>& draw,
        const std::function<void(Grid&)>& pass
    );
    void CutOnCard(const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep, int along);
    // runs pass once for each convex band of the shapes it draws, with Shape::sBand set
    static void ForEachBand(const std::function<void()>& pass);
    bool GridRect(const Grid& g, const vec3 lo, const vec3 hi, int rect[4]) const;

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

    unsigned int mCaptureFbo = 0;
    unsigned int mCaptureTex[2] = {};  // per ray: the sweep's nearest entry, and farthest exit
    unsigned int mCaptureDepth = 0;
    int mCaptureW = 0;
    int mCaptureH = 0;
    unsigned int mQuadVbo = 0;

    Shader mCaptureShader;
    Shader mSubtractShader;
    Shader mMeshShader;
    Shader mCopyShader;

    struct GpuSnapshot
    {
        unsigned int tex[3][SetTextures] = {};
        unsigned int fbo[3] = {};
        bool cutAcross[3] = {};  // mCutAcross when saved
    };
    void CopyGrid(const Grid& g, const unsigned int src[SetTextures], unsigned int dstFbo);
    void FreeSnapshots();
    void FreeLastGpuSnapshot();
    std::vector<GpuSnapshot> mGpuSnapshots;

    DexelMesher mMesher;

    // Cut on the processor (default) or graphics card. On the processor the rays live only in the
    // mesher's copies and the card only draws; the threads outpace a modest card.
    bool mCpu = true;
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
    void CatchUpCpuCopy();
    bool mOverflowed = false;  // see Overflowed
    // Graphics card only: cut since the last read back, within [mPendingLo, mPendingHi].
    bool mPending = false;
    vec3 mPendingLo = {0, 0, 0};
    vec3 mPendingHi = {0, 0, 0};
};

}  // namespace CAMSimulator
