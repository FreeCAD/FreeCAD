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

#include "SimShapes.h"
#include "linmath.h"
#include <functional>
#include <memory>
#include <mutex>
#include <vector>

namespace CAMSimulator
{

// Cuts the dexel stock on the processor, matching the graphics card passes.
// Each cut's tool sweep triangles are rasterized over the three ray grids to find where every ray
// enters and leaves the sweep, and that interval is removed from the ray's material.
// Cuts are queued in batches: sweeps are rasterized in parallel, one cut per task, then applied
// in order, each task owning a band of rows so no two threads write the same ray.
class DexelCutter
{
public:
    // ends a ray holds by default: six material stretches
    static constexpr int Ends = 12;
    // The most ends a grid may grow to; beyond that a ray drops its narrowest gaps or stretches.
    static constexpr int MaxEnds = 64;
    // In ray spacings: slivers thinner than SliverFraction are removed.
    static constexpr float SliverFraction = 0.05f;
    // Along the tool's axis, where a cut's ends are exact (the tool's tip is not grown), it is
    // this many mm instead: 0.001 in., less a micron so a cut 0.001 in. deep still counts after
    // rounding in the path and in single precision.
    static constexpr float AxisTolerance = 0.0254f - 0.001f;

    // A ray grid. Rays run along axis; ray (u, v) is at index u + v * w, at oa + u * step along
    // a and ob + v * step along b, with stride ends and packed normals. lossy flags rays that lost
    // detail.
    struct GridLayout
    {
        int axis = 0;    // the rays run along this axis
        int a = 1;       // the grid's columns run along this axis
        int b = 2;       // and its rows along this one
        int w = 0;       // columns
        int h = 0;       // rows
        float oa = 0;    // position along a of column 0
        float ob = 0;    // position along b of row 0
        float step = 1;  // spacing of the columns and rows
    };
    struct Grid: GridLayout
    {
        float* ends = nullptr;
        float* normals = nullptr;
        int stride = Ends;
        char* lossy = nullptr;
    };
    // Grow(i, g) gives grid i more ends per ray and updates g; false when already at MaxEnds.
    using Grow = std::function<bool(int, Grid&)>;

    // The lattice: dims rays per axis, res apart, starting at origin.
    void Setup(const vec3 origin, float res, const int dims[3]);

    // Records one cut: Begin with its bounding box, Draw for each shape of its sweep, then End.
    // along is the axis the tool's axis runs along (0, 1 or 2), or -1.
    void Begin(const vec3 lo, const vec3 hi, int along = -1);
    void Draw(const Shape& shape, const mat4x4 model, const mat4x4 normalRot);
    void End();

    int Pending() const
    {
        return (int)mCuts.size();
    }

    // Applies the queued cuts in order. A ray that overflows its grid stops there; the grid grows
    // and the rest of the batch is applied to that ray from the cut that stopped it.
    void Flush(std::vector<Grid>& grids, const Grow& grow);
    // Appends boxes (lo, hi, stock coordinates) where material was removed since the last call.
    void TakeChanged(std::vector<float>& boxes)
    {
        boxes.insert(boxes.end(), mChanged.begin(), mChanged.end());
        mChanged.clear();
    }

private:
    struct Cut
    {
        vec3 lo;
        vec3 hi;
        size_t first = 0;  // index of its first draw in mDraws
        size_t count = 0;  // number of draws
        int along = -1;    // the axis the tool's axis runs along, or -1
    };
    struct DrawCall
    {
        std::shared_ptr<const std::vector<Vertex>> verts;
        std::shared_ptr<const std::vector<GLushort>> indices;
        int first = 0;  // the range of indices drawn: the band Shape::sBand selects
        int count = 0;
        mat4x4 model;
        mat4x4 normalRot;
    };
    // One cut's sweep over one grid: its ray rectangle (u0, v0, u1, v1, end exclusive) and,
    // per ray, the nearest entry and farthest exit with their normals.
    struct Capture
    {
        int grid = 0;
        int rect[4] = {0, 0, 0, 0};
        std::vector<float> tIn;
        std::vector<float> tOut;
        std::vector<float> nIn;  // packed the same way the rays store normals
        std::vector<float> nOut;
    };
    // a cut's capture over a grid, as the grid's rows are applied
    struct Applied
    {
        int cut = 0;
        const Capture* capture = nullptr;
    };
    // The rectangle of rays of g that the box [lo, hi] can reach; false if empty.
    bool GridRect(const Grid& g, const vec3 lo, const vec3 hi, int rect[4]) const;
    // Expands a cut's draws into stock-frame triangles: 3 positions then 3 normals, 18 floats.
    void CutTriangles(const Cut& cut, std::vector<float>& tris) const;
    // bounds: each triangle's lowest then highest corner, 6 floats, to pass over far ones quickly
    void CaptureCut(
        const Grid& g,
        const int rect[4],
        const std::vector<float>& tris,
        const std::vector<float>& bounds,
        Capture& cap
    ) const;
    // A ray a cut overflowed, left as the cuts before it left it: from that cut on, the batch is
    // applied to it again once its grid has grown.
    struct Stopped
    {
        int u = 0;
        int v = 0;
        size_t from = 0;  // the cut that overflowed it, by its place in the grid's cuts
    };
    void ApplyRows(
        const Grid& g,
        const std::vector<Applied>& cuts,
        int row0,
        int row1,
        bool lossy,
        const std::vector<Stopped>* resume,
        std::vector<Stopped>& stopped
    ) const;

    vec3 mOrigin = {0, 0, 0};
    float mRes = 1;
    vec3 mFar = {0, 0, 0};  // the lattice's far corner
    std::vector<Cut> mCuts;
    std::vector<DrawCall> mDraws;
    std::vector<std::vector<Capture>> mCaptures;  // per cut, one for each grid its box reaches
    mutable std::vector<float> mChanged;          // see TakeChanged
    mutable std::mutex mChangedMutex;
};

// Unused end slots hold NoEnd so ends stay sorted; any end at or above NoEndLimit is unused.
constexpr float NoEnd = 1e30f;
constexpr float NoEndLimit = 1e29f;

// Twice a triangle's projected area below which it is edge-on to the rays and skipped, mm².
constexpr float EdgeOnArea = 1e-12f;

// A normal packed into one float (octahedral, 12 bits per coordinate), as the shaders pack it.
float PackNormal(float x, float y, float z);
void UnpackNormal(float packed, float n[3]);

}  // namespace CAMSimulator
