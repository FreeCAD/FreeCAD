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

#include "DexelStock.h"

#include <Base/Console.h>
#include <QCoreApplication>

#include <OSD_Parallel.hxx>

#include <algorithm>
#include <cmath>
#include <cstdint>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

namespace CAMSimulator
{

// Same-direction ends closer than this fraction of the resolution are one crossing (a mesh edge).
constexpr float DuplicateHitTolerance = 1e-4f;

// Occupancy cells are at least this many rays across, at most MaxOccupiedCells per axis.
constexpr int OccupiedCellRays = 8;
constexpr int MaxOccupiedCells = 128;

// The fold lines are drawn in the cut color darkened to this share.
constexpr float FoldLineShade = 0.3f;

// The ray budget for all fine patches: about 200 bytes each, plus about 20 per snapshot (most rays
// use few of their slots, and a snapshot keeps only those). About 1.4 GB in all, as 2e6 rays took
// when snapshots kept every slot.
constexpr double FineRayBudget = 4.5e6;

// What Shader::CompileShader returns when compiling or linking fails.
constexpr unsigned int ShaderFailed = 0xdeadbeef;

namespace
{

// Widen a buffer of rays from `from` to `to` values per ray, padding with fill.
void restride(std::vector<float>& v, size_t rays, int from, int to, float fill)
{
    std::vector<float> out(rays * to, fill);
    for (size_t r = 0; r < rays; r++) {
        std::copy_n(v.data() + r * from, (size_t)from, out.data() + r * to);
    }
    v.swap(out);
}

// ---------------------------------------------------------------------------------------------
// Shaders, GLSL 1.20

// The surface mesh, drawn into the geometry buffer: stock faces in the stock color, cut faces in
// the cut color.
const char* VertShaderDexelMesh = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute vec3 aNormal;
    layout(location = 2) attribute float aStock;

    uniform mat4 view;
    uniform mat4 projection;
    uniform vec3 stockColor;
    uniform vec3 cutColor;
    uniform vec3 lineColor;

    varying vec3 Position;
    varying vec3 Normal;
    varying vec3 Color;

    void main(void)
    {
        vec4 vp = view * vec4(aPosition, 1.0);
        Position = vp.xyz;
        // a fold line (stock flag 2) has no normal; it draws into the color target only
        Normal = aStock > 1.5 ? vec3(0.0, 0.0, 1.0) : mat3(view) * aNormal;
        Color = aStock > 1.5 ? lineColor : (aStock > 0.5 ? stockColor : cutColor);
        gl_Position = projection * vp;
    }
)";

const char* FragShaderDexelMesh = R"(
    #version 120

    varying vec3 Position;
    varying vec3 Normal;
    varying vec3 Color;

    void main()
    {
        gl_FragData[0] = vec4(Color, 1.0);
        gl_FragData[1] = vec4(Position, 0.0);
        gl_FragData[2] = vec4(normalize(Normal), 0.0);
    }
)";

// Point a sweep's shapes at the processor's cutter instead of drawing them.
void captureForCutter(void* context, const Shape& shape, const mat4x4& model, const mat4x4& normal)
{
    static_cast<DexelCutter*>(context)->Draw(shape, model, normal);
}

// Hand the shapes that draw draws to cutter rather than to the graphics card.
void drawIntoCutter(DexelCutter& cutter, const std::function<void()>& draw)
{
    Shape::sCapture = &captureForCutter;
    Shape::sCaptureContext = &cutter;
    draw();
    Shape::sCapture = nullptr;
    Shape::sCaptureContext = nullptr;
}

// The rays across each axis lie between the stock's two faces, never in one: rays in a face
// (an inch thick stock at 0.4 mm is 63.5 spacings) cross it at random and speckle it. That holds
// for the fine patches' rays too, which lie on the stock's rays and up to DexelMesher::MaxLevel
// halvings between them (an inch at 1.5875 mm is 16 spacings, its faces halfway between two
// rays, where the patches' rays run). Sets the position of the rays before the first along each
// axis, and how many there are.
void layOut(const vec3 lo, const vec3 hi, float res, vec3 origin, int dims[3])
{
    // the patches' rays repeat every this share of the spacing
    const float period = 1.f / (float)(1 << DexelMesher::MaxLevel);
    for (int c = 0; c < 3; c++) {
        const float spans = (hi[c] - lo[c]) / res;
        const float t = std::fmod(spans, period);
        // Where the low face sits above a ray, in spacings: both faces as far as can be from the
        // finest rays, about halfway between two of the stock's rays as before.
        float x = t < 0.5f * period ? 0.5f * (period - t) : period - 0.5f * t;
        x += period * std::round((0.5f - x) / period);
        origin[c] = lo[c] - (0.5f + x) * res;
        dims[c] = (int)std::ceil((hi[c] - origin[c]) / res) + 1;
    }
}

// Blocks along each axis for that many rays.
void blocksFor(const int dims[3], int blocks[3])
{
    for (int c = 0; c < 3; c++) {
        blocks[c] = std::max(1, (dims[c] - 1 + DexelMesher::Block - 1) / DexelMesher::Block);
    }
}

// Sets each block's level, X fastest: the finest of the boxes it overlaps. Returns the finest.
int markBlocks(
    const vec3 origin,
    const int blocks[3],
    float res,
    const std::vector<DexelRefine>& refine,
    std::vector<signed char>& blockLevel
)
{
    const float blockSize = DexelMesher::Block * res;
    int finest = 0;
    for (const DexelRefine& box : refine) {
        if (box.level <= 0) {
            continue;
        }
        int first[3];
        int last[3];
        bool misses = false;
        for (int c = 0; c < 3; c++) {
            const float start = origin[c] + 0.5f * res;  // the first node, where block 0 starts
            first[c] = std::max(0, (int)std::floor((box.lo[c] - start) / blockSize));
            last[c] = std::min(blocks[c] - 1, (int)std::floor((box.hi[c] - start) / blockSize));
            misses = misses || first[c] > last[c];
        }
        if (misses) {
            continue;
        }
        for (int z = first[2]; z <= last[2]; z++) {
            for (int y = first[1]; y <= last[1]; y++) {
                for (int x = first[0]; x <= last[0]; x++) {
                    signed char& level = blockLevel[((size_t)z * blocks[1] + y) * blocks[0] + x];
                    level = (signed char)std::max<int>(level, box.level);
                    finest = std::max(finest, box.level);
                }
            }
        }
    }
    return finest;
}

// The finest level the column of blocks along d at pa, pb needs, less drop.
int columnLevel(
    const std::vector<signed char>& blockLevel,
    const int blocks[3],
    int d,
    int pa,
    int pb,
    int drop
)
{
    int level = 0;
    int at[3];
    at[(d + 1) % 3] = pa;
    at[(d + 2) % 3] = pb;
    for (at[d] = 0; at[d] < blocks[d]; at[d]++) {
        level = std::max<int>(
            level,
            blockLevel[((size_t)at[2] * blocks[1] + at[1]) * blocks[0] + at[0]]
        );
    }
    return std::max(level - drop, 0);
}

// How many levels every block drops, all alike, for the patches to fit in FineRayBudget; their
// rays in rays. Each level quadruples a patch's rays.
int budgetDrop(const std::vector<signed char>& blockLevel, const int blocks[3], int finest, double& rays)
{
    int drop = 0;
    for (; drop <= finest; drop++) {
        rays = 0;
        for (int d = 0; d < 3; d++) {
            for (int pb = 0; pb < blocks[(d + 2) % 3]; pb++) {
                for (int pa = 0; pa < blocks[(d + 1) % 3]; pa++) {
                    const int level = columnLevel(blockLevel, blocks, d, pa, pb, drop);
                    if (level > 0) {
                        const double side = DexelMesher::Block * (1 << level) + 1;
                        rays += side * side;
                    }
                }
            }
        }
        if (rays <= FineRayBudget) {
            break;
        }
    }
    return std::min(drop, finest);
}

}  // namespace

DexelStock::~DexelStock()
{
    Free();
}

void DexelStock::Free()
{
    mGrids.clear();
    mBlockLevel.clear();
    mCoarsened = 0;
    for (std::vector<int>& patches : mPatchAt) {
        patches.clear();
    }
    mOccupied.clear();
    FreeSnapshots();
    mMesher.Free();
    mCutter.Setup(mOrigin, mRes, mDims);
    mMeshShader.Destroy();
    std::fill(std::begin(mCutAcross), std::end(mCutAcross), false);
    mValid = false;
}

bool DexelStock::Init(
    const std::vector<Vertex>& verts,
    const std::vector<unsigned int>& indices,
    float resolution,
    const std::vector<DexelRefine>& refine
)
{
    return InitFromMesh(verts, indices, resolution, refine);
}

bool DexelStock::InitFromMesh(
    const std::vector<Vertex>& verts,
    const std::vector<unsigned int>& indices,
    float resolution,
    const std::vector<DexelRefine>& refine
)
{
    Free();
    if (verts.empty() || indices.size() < 3 || resolution <= 0) {
        return false;
    }

    // the grids reach one cell beyond the stock on every side
    mRes = resolution;
    vec3 lo;
    vec3 hi;
    VertexBounds(verts, lo, hi);
    layOut(lo, hi, mRes, mOrigin, mDims);
    GLint maxTex = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
    if (std::max({mDims[0], mDims[1], mDims[2]}) > maxTex) {
        return false;
    }

    // the stock's grids, then the fine patches
    mGrids.assign(3, Grid {});
    for (int d = 0; d < 3; d++) {
        Grid& g = mGrids[d];
        g.axis = d;
        g.a = (d + 1) % 3;
        g.b = (d + 2) % 3;
        g.w = mDims[g.a];
        g.h = mDims[g.b];
        g.oa = mOrigin[g.a] + 0.5f * mRes;
        g.ob = mOrigin[g.b] + 0.5f * mRes;
        g.step = mRes;
    }
    blocksFor(mDims, mBlocks);
    mBlockLevel.assign((size_t)mBlocks[0] * mBlocks[1] * mBlocks[2], 0);
    if (!refine.empty()) {
        MakePatches(refine);
    }
    for (int d = 0; d < 3; d++) {
        std::vector<int> which = {d};
        for (int i = 3; i < (int)mGrids.size(); i++) {
            if (mGrids[i].axis == d) {
                which.push_back(i);
            }
        }
        InitRays(d, which, verts, indices);
    }
    MarkOccupied();

    // cutting on the processor needs only the mesh's shader; mesh the whole surface the first time
    // it is drawn
    if (mMeshShader.CompileShader("DexelMesh", VertShaderDexelMesh, FragShaderDexelMesh)
        == ShaderFailed) {
        Free();
        return false;
    }
    mCutter.Setup(mOrigin, mRes, mDims);
    mMesher.Setup(mOrigin, mRes, mDims, mBlockLevel, mPatchAt);
    mMesher.MarkAllDirty();
    mValid = true;
    return true;
}

void DexelStock::MakePatches(const std::vector<DexelRefine>& refine)
{
    // each block's level, then all of them coarser alike until the patches fit in FineRayBudget
    const int finest = markBlocks(mOrigin, mBlocks, mRes, refine, mBlockLevel);
    double rays = 0;
    mCoarsened = budgetDrop(mBlockLevel, mBlocks, finest, rays);
    if (mCoarsened > 0) {
        //: %1 is how many times, %2 and %3 spacings in millimeters
        Base::Console().warning(
            "CAM Simulator: {}\n",
            QCoreApplication::translate(
                "CAMSimulator",
                "the closer rays are %1 times farther apart than asked (the finest %2 mm rather "
                "than %3 mm), to keep within memory."
            )
                .arg(1 << mCoarsened)
                .arg(mRes / (float)(1 << (finest - mCoarsened)), 0, 'f', 3)
                .arg(mRes / (float)(1 << finest), 0, 'f', 3)
                .toStdString()
        );
    }
    for (signed char& level : mBlockLevel) {
        level = (signed char)std::max<int>(level - mCoarsened, 0);
    }

    // a fine patch for each column of blocks with a level above 0
    for (int d = 0; d < 3; d++) {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        mPatchAt[d].assign((size_t)mBlocks[a] * mBlocks[b], -1);
        for (int pb = 0; pb < mBlocks[b]; pb++) {
            for (int pa = 0; pa < mBlocks[a]; pa++) {
                const int level = columnLevel(mBlockLevel, mBlocks, d, pa, pb, 0);
                if (level <= 0) {
                    continue;
                }
                Grid g;
                g.axis = d;
                g.a = a;
                g.b = b;
                g.level = level;
                g.column[0] = pa;
                g.column[1] = pb;
                g.step = mRes / (float)(1 << level);
                g.w = g.h = DexelMesher::Block * (1 << level) + 1;
                g.oa = mOrigin[a] + (0.5f + (float)(DexelMesher::Block * pa)) * mRes;
                g.ob = mOrigin[b] + (0.5f + (float)(DexelMesher::Block * pb)) * mRes;
                mPatchAt[d][(size_t)pb * mBlocks[a] + pa] = (int)mGrids.size();
                mGrids.push_back(g);
            }
        }
    }
}

void DexelStock::CountRays(
    const vec3 lo,
    const vec3 hi,
    float resolution,
    const std::vector<DexelRefine>& refine,
    double& grid,
    double& fine
)
{
    vec3 origin;
    int dims[3];
    layOut(lo, hi, resolution, origin, dims);
    grid = 0;
    for (int d = 0; d < 3; d++) {
        grid += (double)dims[(d + 1) % 3] * dims[(d + 2) % 3];
    }
    fine = 0;
    // no fine patches: no blocks to lay out
    if (refine.empty()) {
        return;
    }
    int blocks[3];
    blocksFor(dims, blocks);
    std::vector<signed char> blockLevel((size_t)blocks[0] * blocks[1] * blocks[2], 0);
    budgetDrop(blockLevel, blocks, markBlocks(origin, blocks, resolution, refine, blockLevel), fine);
}

bool DexelStock::FitsCard(const vec3 lo, const vec3 hi, float resolution)
{
    vec3 origin;
    int dims[3];
    layOut(lo, hi, resolution, origin, dims);
    GLint maxTex = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
    return std::max({dims[0], dims[1], dims[2]}) <= maxTex;
}

void DexelStock::InitRays(
    int d,
    const std::vector<int>& which,
    const std::vector<Vertex>& verts,
    const std::vector<unsigned int>& indices
)
{
    // Each grid on its own thread: every ray's crossings of the stock's mesh, with normals.
    OSD_Parallel::For(0, (int)which.size(), [&](int k) {
        Grid& g = mGrids[which[k]];
        const size_t rays = (size_t)g.w * g.h;
        struct Hit
        {
            float t;
            float n[3];
            bool enter;
        };
        std::vector<std::vector<Hit>> hits(rays);
        for (size_t f = 0; f + 2 < indices.size(); f += 3) {
            const Vertex* v[3] = {&verts[indices[f]], &verts[indices[f + 1]], &verts[indices[f + 2]]};
            float pa[3], pb[3], pd[3];
            for (int i = 0; i < 3; i++) {
                const float p[3] = {v[i]->x, v[i]->y, v[i]->z};
                pa[i] = p[g.a];
                pb[i] = p[g.b];
                pd[i] = p[d];
            }
            const float minA = std::min({pa[0], pa[1], pa[2]});
            const float maxA = std::max({pa[0], pa[1], pa[2]});
            const float minB = std::min({pb[0], pb[1], pb[2]});
            const float maxB = std::max({pb[0], pb[1], pb[2]});
            // rays near the triangle's bounds; clamped before the casts, as a fine patch is far
            // from most triangles
            const auto rayAt = [&g](float x, float o, int n, bool up) {
                const float r = std::clamp((x - o) / g.step, -1.f, (float)n);
                return up ? std::min(n - 1, (int)std::ceil(r)) : std::max(0, (int)std::floor(r));
            };
            const int i0 = rayAt(minA, g.oa, g.w, false);
            const int i1 = rayAt(maxA, g.oa, g.w, true);
            const int j0 = rayAt(minB, g.ob, g.h, false);
            const int j1 = rayAt(maxB, g.ob, g.h, true);
            if (i0 > i1 || j0 > j1 || maxA < g.oa - g.step || maxB < g.ob - g.step) {
                continue;
            }
            const float area = (pa[1] - pa[0]) * (pb[2] - pb[0]) - (pb[1] - pb[0]) * (pa[2] - pa[0]);
            if (std::fabs(area) < EdgeOnArea) {
                continue;  // edge on to the rays
            }
            for (int j = j0; j <= j1; j++) {
                const float cb = g.ob + j * g.step;
                for (int i = i0; i <= i1; i++) {
                    const float ca = g.oa + i * g.step;
                    float w[3];
                    for (int e = 0; e < 3; e++) {
                        const int p = (e + 1) % 3;
                        const int q = (e + 2) % 3;
                        w[e] = ((pa[q] - pa[p]) * (cb - pb[p]) - (pb[q] - pb[p]) * (ca - pa[p]))
                            / area;
                    }
                    if (w[0] < 0 || w[1] < 0 || w[2] < 0) {
                        continue;
                    }
                    Hit hit;
                    hit.t = w[0] * pd[0] + w[1] * pd[1] + w[2] * pd[2];
                    hit.n[0] = w[0] * v[0]->nx + w[1] * v[1]->nx + w[2] * v[2]->nx;
                    hit.n[1] = w[0] * v[0]->ny + w[1] * v[1]->ny + w[2] * v[2]->ny;
                    hit.n[2] = w[0] * v[0]->nz + w[1] * v[1]->nz + w[2] * v[2]->nz;
                    hit.enter = hit.n[d] < 0;  // entering: the outward normal faces back up the ray
                    hits[(size_t)j * g.w + i].push_back(hit);
                }
            }
        }

        // The intervals between entering and leaving, per ray. Rays needing more ends than the
        // grid keeps lose their narrowest gaps, so solid stays solid and far intervals survive.
        std::vector<float> allT;
        std::vector<float> allN;
        std::vector<size_t> start(rays + 1, 0);
        size_t busiest = 0;
        std::vector<float> ts;
        std::vector<float> ns;
        for (size_t r = 0; r < rays; r++) {
            start[r] = allT.size();
            std::vector<Hit>& h = hits[r];
            std::sort(h.begin(), h.end(), [](const Hit& x, const Hit& y) { return x.t < y.t; });
            int depth = 0;
            float lastT = -1e30f;
            bool lastEnter = false;
            ts.clear();
            ns.clear();
            for (const Hit& hit : h) {
                // a ray through an edge meets both triangles there: count it once
                if (std::fabs(hit.t - lastT) < DuplicateHitTolerance * g.step
                    && hit.enter == lastEnter) {
                    continue;
                }
                lastT = hit.t;
                lastEnter = hit.enter;
                const int before = depth;
                depth += hit.enter ? 1 : -1;
                const bool opens = before <= 0 && depth > 0;
                const bool closes = before > 0 && depth <= 0;
                if (opens || closes) {
                    ts.push_back(hit.t);
                    ns.push_back(PackNormal(hit.n[0], hit.n[1], hit.n[2]));
                }
            }
            if (ts.size() % 2 != 0) {
                continue;  // an unclosed interval: the mesh leaks here, so leave the ray empty
            }
            busiest = std::max(busiest, ts.size());
            allT.insert(allT.end(), ts.begin(), ts.end());
            allN.insert(allN.end(), ns.begin(), ns.end());
        }
        start[rays] = allT.size();
        g.stride = std::clamp(((int)busiest + 1) / 2 * 2, (int)Ends, DexelCutter::MaxEnds);
        const size_t stride = (size_t)g.stride;
        g.initEnds.assign(rays * stride, NoEnd);
        g.initNormals.assign(rays * stride, 0.f);
        g.initLossy.assign(rays, 0);
        for (size_t r = 0; r < rays; r++) {
            ts.assign(allT.begin() + start[r], allT.begin() + start[r + 1]);
            ns.assign(allN.begin() + start[r], allN.begin() + start[r + 1]);
            if (ts.size() > stride) {
                g.initLossy[r] = 1;
            }
            while (ts.size() > stride) {
                size_t narrowest = 1;
                for (size_t k = 3; k + 1 < ts.size(); k += 2) {
                    if (ts[k + 1] - ts[k] < ts[narrowest + 1] - ts[narrowest]) {
                        narrowest = k;
                    }
                }
                ts.erase(ts.begin() + narrowest, ts.begin() + narrowest + 2);
                ns.erase(ns.begin() + narrowest, ns.begin() + narrowest + 2);
            }
            for (size_t k = 0; k < ts.size(); k++) {
                g.initEnds[r * stride + k] = ts[k];
                g.initNormals[r * stride + k] = ns[k];
            }
        }
        g.ends = g.initEnds;
        g.normals = g.initNormals;
        g.lossy = g.initLossy;
    });
}

void DexelStock::MarkOccupied()
{
    float extent = 0;
    for (int c = 0; c < 3; c++) {
        extent = std::max(extent, mDims[c] * mRes);
    }
    mOccupiedCell = std::max(OccupiedCellRays * mRes, extent / MaxOccupiedCells);
    for (int c = 0; c < 3; c++) {
        mOccupiedDims[c] = (int)std::ceil(mDims[c] * mRes / mOccupiedCell) + 1;
    }
    mOccupied.assign((size_t)mOccupiedDims[0] * mOccupiedDims[1] * mOccupiedDims[2], 0);
    auto cellOf = [this](float x, int c) {
        return std::clamp((int)std::floor((x - mOrigin[c]) / mOccupiedCell), 0, mOccupiedDims[c] - 1);
    };
    for (const Grid& g : mGrids) {
        for (int v = 0; v < g.h; v++) {
            const int cb = cellOf(g.ob + v * g.step, g.b);
            for (int u = 0; u < g.w; u++) {
                const int ca = cellOf(g.oa + u * g.step, g.a);
                const float* e = g.initEnds.data() + ((size_t)v * g.w + u) * g.stride;
                for (int k = 0; k + 1 < g.stride && e[k] < NoEnd; k += 2) {
                    int cell[3];
                    cell[g.a] = ca;
                    cell[g.b] = cb;
                    const int c1 = cellOf(e[k + 1], g.axis);
                    for (int c = cellOf(e[k], g.axis); c <= c1; c++) {
                        cell[g.axis] = c;
                        mOccupied[((size_t)cell[2] * mOccupiedDims[1] + cell[1]) * mOccupiedDims[0] + cell[0]]
                            = 1;
                    }
                }
            }
        }
    }
}

bool DexelStock::MissesMaterial(const vec3 lo, const vec3 hi) const
{
    // half a ray wider, so rounding at a cell's edge never drops material on it
    int c0[3];
    int c1[3];
    for (int c = 0; c < 3; c++) {
        if (hi[c] < mOrigin[c] || lo[c] > mOrigin[c] + mDims[c] * mRes) {
            return true;
        }
        const float slack = 0.5f * mRes;
        c0[c] = std::max(0, (int)std::floor((lo[c] - slack - mOrigin[c]) / mOccupiedCell));
        c1[c] = std::min(
            mOccupiedDims[c] - 1,
            (int)std::floor((hi[c] + slack - mOrigin[c]) / mOccupiedCell)
        );
    }
    if (mOccupied.empty()) {
        return false;
    }
    for (int z = c0[2]; z <= c1[2]; z++) {
        for (int y = c0[1]; y <= c1[1]; y++) {
            const unsigned char* row = mOccupied.data()
                + ((size_t)z * mOccupiedDims[1] + y) * mOccupiedDims[0];
            for (int x = c0[0]; x <= c1[0]; x++) {
                if (row[x]) {
                    return false;
                }
            }
        }
    }
    return true;
}

void DexelStock::Reset()
{
    if (!mValid) {
        return;
    }
    mCutter.Setup(mOrigin, mRes, mDims);
    for (Grid& g : mGrids) {
        g.ends = g.initEnds;
        g.normals = g.initNormals;
        g.lossy = g.initLossy;
    }
    std::fill(std::begin(mCutAcross), std::end(mCutAcross), false);
    mMesher.MarkAllDirty();
}

int DexelStock::SaveSnapshot()
{
    if (!mValid) {
        return -1;
    }
    Flush();
    CpuSnapshot snap;
    for (const Grid& g : mGrids) {
        const size_t rays = (size_t)g.w * g.h;
        const size_t stride = (size_t)g.stride;
        std::vector<std::uint8_t>& used = snap.used.emplace_back(rays);
        size_t total = 0;
        for (size_t r = 0; r < rays; r++) {
            const float* e = g.ends.data() + r * stride;
            const float* n = g.normals.data() + r * stride;
            size_t k = stride;
            while (k > 0 && e[k - 1] == NoEnd && n[k - 1] == 0.f) {
                k--;
            }
            used[r] = (std::uint8_t)k;
            total += k;
        }
        std::vector<float>& ends = snap.ends.emplace_back();
        std::vector<float>& normals = snap.normals.emplace_back();
        ends.reserve(total);
        normals.reserve(total);
        for (size_t r = 0; r < rays; r++) {
            const float* e = g.ends.data() + r * stride;
            const float* n = g.normals.data() + r * stride;
            ends.insert(ends.end(), e, e + used[r]);
            normals.insert(normals.end(), n, n + used[r]);
        }
        snap.lossy.push_back(g.lossy);
    }
    std::ranges::copy(mCutAcross, snap.cutAcross);
    mCpuSnapshots.push_back(std::move(snap));
    return (int)mCpuSnapshots.size() - 1;
}

void DexelStock::RestoreSnapshot(int index)
{
    if (!mValid || index < 0 || index >= (int)mCpuSnapshots.size()) {
        return;
    }
    mCutter.Setup(mOrigin, mRes, mDims);
    const CpuSnapshot& snap = mCpuSnapshots[index];
    for (size_t i = 0; i < mGrids.size(); i++) {
        Grid& g = mGrids[i];
        const size_t rays = (size_t)g.w * g.h;
        const size_t stride = (size_t)g.stride;
        // at the current stride, if the grid grew since
        g.ends.assign(rays * stride, NoEnd);
        g.normals.assign(rays * stride, 0.f);
        const float* e = snap.ends[i].data();
        const float* n = snap.normals[i].data();
        for (size_t r = 0; r < rays; r++) {
            const size_t used = snap.used[i][r];
            std::copy_n(e, used, g.ends.data() + r * stride);
            std::copy_n(n, used, g.normals.data() + r * stride);
            e += used;
            n += used;
        }
        g.lossy = snap.lossy[i];
    }
    std::ranges::copy(snap.cutAcross, mCutAcross);
    mMesher.MarkAllDirty();
}

void DexelStock::FreeSnapshots()
{
    mCpuSnapshots.clear();
}

bool DexelStock::Grow(int i)
{
    // growing keeps a busy ray (along a row of holes) from losing a hole
    Grid& g = mGrids[i];
    if (g.stride >= DexelCutter::MaxEnds) {
        return false;
    }
    const int to = std::min(2 * g.stride, (int)DexelCutter::MaxEnds);
    const size_t rays = (size_t)g.w * g.h;
    restride(g.ends, rays, g.stride, to, NoEnd);
    restride(g.normals, rays, g.stride, to, 0.f);
    restride(g.initEnds, rays, g.stride, to, NoEnd);
    restride(g.initNormals, rays, g.stride, to, 0.f);
    g.stride = to;
    return true;
}

void DexelStock::Flush()
{
    if (!mValid) {
        return;
    }
    // the cutter's view of a grid; remade after growing, as the buffers move
    auto cutterGrid = [](Grid& g) {
        DexelCutter::Grid c;
        static_cast<DexelCutter::GridLayout&>(c) = g;
        c.ends = g.ends.data();
        c.normals = g.normals.data();
        c.stride = g.stride;
        c.lossy = g.lossy.empty() ? nullptr : g.lossy.data();
        return c;
    };
    std::vector<DexelCutter::Grid> grids;
    for (Grid& g : mGrids) {
        grids.push_back(cutterGrid(g));
    }
    mCutter.Flush(grids, [this, &cutterGrid](int i, DexelCutter::Grid& g) {
        if (!Grow(i)) {
            return false;
        }
        g = cutterGrid(mGrids[i]);
        return true;
    });
    // the mesh around where the cuts removed material
    std::vector<float> changed;
    mCutter.TakeChanged(changed);
    for (size_t k = 0; k + 5 < changed.size(); k += 6) {
        mMesher.MarkDirty(&changed[k], &changed[k + 3]);
    }
}

void DexelStock::ForEachBand(const std::function<void()>& pass)
{
    // Tools that narrow and widen again are meshed in convex bands (see Shape::bands). A ray keeps
    // one entry and exit per sweep, so bands are cut one at a time to keep the gap between them.
    // The first pass draws band 0 and finds the band count.
    Shape::sBands = 1;
    for (int band = 0; band < Shape::sBands; band++) {
        Shape::sBand = band;
        pass();
    }
    Shape::sBand = -1;
}

void DexelStock::Cut(const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep, int along)
{
    if (!mValid) {
        return;
    }
    // a sweep that misses the stock (a rapid above it) cuts nothing
    if (MissesMaterial(lo, hi)) {
        return;
    }
    for (int d = 0; d < 3; d++) {
        mCutAcross[d] = mCutAcross[d] || along != d;
    }

    // Gather the sweep's triangles, one cut per band. Flush marks the mesh only where material
    // was removed, as a tall tool's box reaches far beyond its cut.
    ForEachBand([&] {
        mCutter.Begin(lo, hi, along);
        drawIntoCutter(mCutter, drawSweep);
        mCutter.End();
    });
}

bool DexelStock::Sync(double budgetMs)
{
    if (!mValid) {
        return true;
    }
    Flush();
    std::vector<DexelMesher::Grid> grids;
    for (const Grid& g : mGrids) {
        DexelMesher::Grid m;
        m.w = g.w;
        m.h = g.h;
        m.ends = g.ends.data();
        m.normals = g.normals.data();
        m.initEnds = g.initEnds.data();
        // where cuts are exact, a face cut this shallow is a cut face
        m.originalWithin = mCutAcross[g.axis] ? 0.25f * g.step : DexelCutter::AxisTolerance;
        m.stride = g.stride;
        m.lossy = g.lossy.empty() ? nullptr : g.lossy.data();
        m.level = g.level;
        grids.push_back(m);
    }
    return mMesher.Update(grids, budgetMs);
}

void DexelStock::Render(
    const mat4x4 view,
    const mat4x4 projection,
    const vec3 stockColor,
    const vec3 cutColor,
    bool foldLines,
    bool playing
)
{
    if (!mValid) {
        return;
    }
    // Faces wind counterclockwise from outside, so back faces are culled.
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glDisable(GL_BLEND);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    // the next Sync meshes each part as fine as it shows in this view
    GLint viewport[4] = {0, 0, 0, 0};
    glGetIntegerv(GL_VIEWPORT, viewport);
    mMesher.SetView(view, projection, viewport[3], playing);
    mMeshShader.Activate();
    mMeshShader.SetUniformMat("view", view);
    mMeshShader.SetUniformMat("projection", projection);
    mMeshShader.SetUniform3f("stockColor", stockColor);
    mMeshShader.SetUniform3f("cutColor", cutColor);
    vec3 lineColor;
    vec3_scale(lineColor, cutColor, FoldLineShade);
    mMeshShader.SetUniform3f("lineColor", lineColor);
    mMesher.Render(foldLines);
    glDisable(GL_CULL_FACE);
}

}  // namespace CAMSimulator
