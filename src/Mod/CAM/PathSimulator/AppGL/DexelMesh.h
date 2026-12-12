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
// Tiles of Tile cells are remeshed only when touched.
class DexelMesher
{
public:
    static constexpr int Tile = 32;  // cells per tile side
    static constexpr int Block = 8;  // cells per block side

    // A ray grid as the mesher reads it. Ray (u, v) is at index u + v * w, with stride ends and
    // packed normals per ray; initEnds holds the ends as set up. The grids sit on the lattice's
    // nodes.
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
    };

    ~DexelMesher();

    // dims: nodes per axis.
    void Setup(const vec3 origin, float res, const int dims[3]);
    void Free();

    // Marks the units a change inside [lo, hi] affects.
    void MarkDirty(const vec3 lo, const vec3 hi);
    void MarkAllDirty();
    bool HasDirty() const
    {
        return !mDirty.empty();
    }

    // Meshes dirty units from the grids (the stock's three) for about budgetMs. True when none is
    // left. Needs the GL context current.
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
    // A block's unit: its tile's.
    int UnitOf(int block) const;
    // the tile holding the block at c
    int BlockTile(const int c[3]) const;
    void BuildUnit(int key, const std::vector<Grid>& grids, Built& out) const;
    // Meshes a unit of across cells per side; first is the lattice node of its lowest corner.
    void BuildUniform(const int first[3], int across, const std::vector<Grid>& grids, Built& out) const;
    // Uploads a built unit, or frees its buffers when it is empty.
    void Upload(Built& built);
    void MarkUnit(int key);

    vec3 mOrigin = {0, 0, 0};
    float mRes = 1;
    int mDims[3] = {0, 0, 0};
    int mBlocks[3] = {0, 0, 0};
    int mTiles[3] = {0, 0, 0};
    std::unordered_map<int, UnitMesh> mMeshes;
    std::vector<char> mDirtyFlag;  // per unit key: already in mDirty
    std::vector<int> mDirty;       // keys of the units to mesh again
};

}  // namespace CAMSimulator
