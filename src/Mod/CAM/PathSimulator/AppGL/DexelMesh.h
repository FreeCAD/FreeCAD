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
 *   You should have received a copy of the GNU Lesser General Public     *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#pragma once

#include "DexelCutter.h"
#include "linmath.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace CAMSimulator
{

// Builds the surface mesh of a dexel stock by dual contouring.
// The three grids' rays cross at the nodes of one lattice, so each lattice edge lies on a ray whose
// ends and normals give the surface crossings. Each cell the surface passes gets one vertex at the
// best fit of its crossings (keeping sharp edges), joined by a quad around each crossed edge.
// Blocks of Block cells mesh 2^level times finer than the ray spacing where fine patches are, and
// coarser (down to MinLevel) when far away; mixed levels stay closed (octree dual contouring, after
// Ju et al., 2002). Tiles of Tile cells, and finer blocks alone, are remeshed only when touched.
class DexelMesher
{
public:
    static constexpr int Tile = 32;  // cells per tile side, at level 0
    static constexpr int Block = 8;  // cells per block side, at level 0
    static constexpr int MinLevel = -2;
    static constexpr int MaxLevel = 3;

    // A ray grid as the mesher reads it. Ray (u, v) is at index u + v * w, with stride ends and
    // packed normals per ray; initEnds holds the ends as set up. Level 0 grids sit on the lattice's
    // nodes; a fine patch is 2^level times closer over its column of blocks.
    struct Grid
    {
        int w = 0;
        int h = 0;
        const float* ends = nullptr;
        const float* normals = nullptr;
        const float* initEnds = nullptr;
        // an end this near one in initEnds, mm, is an original face of the stock, not a cut one
        float originalWithin = 0;
        int stride = DexelCutter::Ends;  // ends per ray, more where rays cross more stretches
        const char* lossy = nullptr;     // per ray: whether it lost detail; null when none did
        int level = 0;
    };

    ~DexelMesher();

    // dims: level 0 nodes per axis. levels: each block's level, X fastest. patches[d]: per column
    // of blocks across axis d, (d + 1) % 3 fastest, its fine patch's index in the grids, or -1.
    void Setup(
        const vec3 origin,
        float res,
        const int dims[3],
        const std::vector<signed char>& levels,
        const std::vector<int> patches[3]
    );
    void Free();

    // Sets each tile's level so its cells look a pixel or two across, marking changed units dirty.
    // While playing, cells look twice that and tiles out of view keep their level.
    void SetView(const mat4x4 view, const mat4x4 projection, int viewportHeight, bool playing = false);
    // whether any of tile tc's box shows through the view's clip matrix
    bool TileInView(const int tc[3], const mat4x4 clip) const;

    // Marks the units a change inside [lo, hi] affects.
    void MarkDirty(const vec3 lo, const vec3 hi);
    void MarkAllDirty();
    bool HasDirty() const
    {
        return !mDirty.empty();
    }

    // Meshes dirty units from the grids (the stock's three, then the fine patches) for about
    // budgetMs. True when none is left. Needs the GL context current.
    bool Update(const std::vector<Grid>& grids, double budgetMs);

    // Draws every unit with the bound shader, and with lines its fold lines (sharp edges, one dark
    // line each). Attributes: 0 position, 1 normal (zero on lines), 2 stock flag (1 original face,
    // 0 cut face, 2 line).
    void Render(bool lines) const;

private:
    struct UnitMesh
    {
        unsigned int vbo = 0;
        unsigned int ibo = 0;
        int nIndices = 0;
        unsigned int lineVbo = 0;  // its fold lines, two points each
        int nLinePoints = 0;
    };
    // a unit's mesh as built on a worker thread, before upload
    struct Built
    {
        int key = 0;
        std::vector<float> verts;  // 7 floats per vertex: position, normal, stock flag
        std::vector<unsigned short> indices;
        // fold lines as point pairs, zero normal, stock flag 2
        std::vector<float> lines;
        bool thin = false;  // meshed coarser than level 0, and its nodes missed a wall
    };
    class Context;

    int TileCount() const
    {
        return mTiles[0] * mTiles[1] * mTiles[2];
    }
    int BlockIndex(int x, int y, int z) const
    {
        return (z * mBlocks[1] + y) * mBlocks[0] + x;
    }
    // A block's unit: its tile's, or its own when finer than level 0.
    int UnitOf(int block) const;
    // the tile holding the block at c
    int BlockTile(const int c[3]) const;
    // the blocks a tile holds: [lo, hi) along each axis
    void TileRange(int key, int lo[3], int hi[3]) const;
    void BuildUnit(int key, const std::vector<Grid>& grids, Built& out) const;
    // Whether a tile and its neighbors share one level, 0 or coarser (returned in level), or a
    // finer block and its neighbors share the block's level: such units mesh the faster way.
    bool IsUniformTile(int key, int& level) const;
    bool IsUniformBlock(int block) const;
    // Meshes a unit of across cells per side at level, its neighbors at the same level, with
    // arrays instead of lookups; first is the lattice node, at that level, of its lowest corner.
    void BuildUniform(
        const int first[3],
        int across,
        int level,
        const std::vector<Grid>& grids,
        Built& out
    ) const;
    // Uploads a built unit, or frees its buffers when it is empty.
    void Upload(Built& built);
    void MarkUnit(int key);
    // Marks a unit to mesh again for a change of detail, its mesh held back in mStaged.
    void StageUnit(int key);
    // Sets tile t's level to lod, adding the blocks whose level changes to changed.
    void SetTileLod(int t, int lod, std::vector<int>& changed);
    // Gives the changed blocks their levels, marking their units and their neighbors' to mesh
    // again, shown all at once.
    void Relevel(const std::vector<int>& changed);

    vec3 mOrigin = {0, 0, 0};
    float mRes = 1;
    int mDims[3] = {0, 0, 0};
    int mBlocks[3] = {0, 0, 0};
    int mTiles[3] = {0, 0, 0};
    std::vector<signed char> mRefine;  // per block: the level of its rays
    std::vector<signed char> mLevel;   // per block: the level it is meshed at
    std::vector<signed char> mLod;     // per tile: the level the view asks for
    std::vector<char> mKeepFine;       // per tile: holds a wall too thin for a coarser level than 0
    int mCoarsest = 0;                 // the coarsest level any block is meshed at
    std::vector<int> mPatchAt[3];
    std::unordered_map<int, UnitMesh> mMeshes;
    // While the view's detail changes, the units Relevel marks wait here once meshed again, to be
    // shown all at once when the last is done rather than tile by tile; an empty mesh drops its
    // unit. Units only cut are shown as soon as they are meshed.
    std::unordered_map<int, UnitMesh> mStaged;
    std::vector<char> mStageFlag;  // per unit key: meshed into mStaged
    int mStagePending = 0;         // units in mStaged still to mesh
    std::vector<char> mDirtyFlag;  // per unit key: already in mDirty
    std::vector<int> mDirty;       // keys of the units to mesh again
};

}  // namespace CAMSimulator
