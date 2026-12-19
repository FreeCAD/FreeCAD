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
#include <array>
#include <chrono>
#include <cmath>
#include <memory>
#include <numbers>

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
// smallest tool's DexelRaysPerDiameter across it, closer only where a tool cuts (its level). Finer
// rays everywhere on a small stock only slow things down. Without tools, no closer than
// DexelMinSpacing mm / quality.
constexpr float DexelRaysPerSidePerQuality = 60.f;
constexpr float DexelMinSpacing = 4.f;
// A stock or soft jaws with shapes of their own are shown no coarser than this mm / quality,
// however big the tools: 1.6 mm at quality 10 shows a 1/8 in. wall cut by an earlier Job.
constexpr float DexelDetailSpacing = 16.f;
// Rays a tool needs across its narrowest tooth (EndMill::detail), or across its diameter when it
// has no teeth, at quality 10; fewer at lower quality, never closer than DexelFinestSpacing mm.
constexpr float DexelRaysPerDetail = 12.f;
constexpr float DexelRaysPerDiameter = 4.f;
constexpr float DexelFinestSpacing = 0.02f;
// A tool's rays are at most 2^DexelMaxLevel times closer than the stock's, and only closer at
// all when the stock's are more than DexelLevelSlack times too far apart.
constexpr int DexelMaxLevel = DexelMesher::MaxLevel;
constexpr float DexelLevelSlack = 1.25f;
// Where a move comes near the model's faces, so leaves its finished surface, rays come this close
// at quality 1 (closer at higher quality), mm, however big the stock, and no closer than this
// floor, give or take DexelLevelSlack. Roughing far from the model keeps the stock's spacing.
constexpr float DexelSurfaceSpacing = DexelMinSpacing;
// A piece of a move is near the model when its box, grown by this many stock spacings, meets a
// model face that is curved or slanted. A face square to the axes (its normal within about a
// degree of one) is exact on the stock's own rays already, and so are edges between such faces;
// only a round-tipped tool leaves a curve beside a square wall, in the band its round reaches.
constexpr float DexelSurfaceMargin = 2.f;
constexpr float DexelSquareCos = 0.9998f;
// a face whose normal is at most this far up or down (cosine) is a wall
constexpr float DexelWallCos = 0.5f;
// A pointed tool (V-bit, chamfer mill, tapered ball nose) is narrower than this share of its
// diameter just above its tip's round; its groove width depends on how deep it cuts.
constexpr float DexelPointedShare = 0.9f;
// A move cuts a groove when the cosine of its angle to the tool axis is below this.
constexpr float DexelAcrossCos = 0.7f;
// Cut depth is sampled at up to this many places, in rings of spokes out to the tool radius.
// The DexelDepthQuantile depth counts, or DexelMinCutDepth mm when none reach the model.
constexpr int DexelDepthSamples = 512;
constexpr int DexelDepthRings = 4;
constexpr int DexelDepthSpokes = 8;
constexpr float DexelDepthQuantile = 0.25f;
// The closer rays reach above this quantile of the depths.
constexpr float DexelDeepestQuantile = 0.95f;
constexpr float DexelMinCutDepth = 0.1f;
// The model's triangles are binned into at most this many cells across, looking along an axis.
constexpr int DexelDepthCells = 128;
// Crossings closer than this, mm, are one (a shared edge or corner).
constexpr float DexelSameCrossing = 1e-5f;
// Offset of the lines off the samples, mm, so they do not run exactly along model edges.
constexpr float DexelDepthJitter = 1e-4f;
// Tool axes closer than this (the cosine of their angle) share a sorting of the model.
constexpr float DexelSameAxisCos = 0.99999f;

// A fine patch's ray costs about this many of the stock grid's rays to cut and mesh (measured on
// the tray, pawn and thread mill jobs: one grid as close as the patches costs less where they
// cover much of the stock).
constexpr double DexelPatchRayCost = 2.0;

// The tool's cut shape is kept within this share of the ray spacing.
constexpr float DexelToleranceShare = 0.25f;
// Where rays come closer, a move is refined in pieces this many ray spacings long.
constexpr float DexelRefinePiece = 4.f;

// an RGBA float texel
constexpr double TexelBytes = 16;
// a pixel of the capture's depth buffer
constexpr double DepthPixelBytes = 4;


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

float NeededSpacing(float q, const EndMill* tool)
{
    return NeededSpacing(q, tool->detail, tool->toothed ? DexelRaysPerDetail : DexelRaysPerDiameter);
}

// The stock spacing this tool asks for, mm: its diameter DexelRaysPerDiameter rays across, or
// closer when its levels could not otherwise reach what its teeth need.
float GridSpacing(float q, const EndMill* tool)
{
    return std::min(
        NeededSpacing(q, 2 * tool->radius, DexelRaysPerDiameter),
        NeededSpacing(q, tool) * DexelLevelSlack * (float)(1 << DexelMaxLevel)
    );
}

// How many times the stock spacing halves to come within DexelLevelSlack of needs, mm.
int LevelFor(float spacing, float needs)
{
    int level = 0;
    while (level < DexelMaxLevel && spacing / (float)(1 << level) > DexelLevelSlack * needs) {
        level++;
    }
    return level;
}

// The level near the model's faces: none when surface is below 0; else the halving of the stock
// spacing nearest surface mm (DexelSurfaceSpacing / q when 0), never finer than that floor by more
// than DexelLevelSlack.
int SurfaceLevel(float q, float spacing, float surface)
{
    if (surface < 0) {
        return 0;
    }
    const float floor = DexelSurfaceSpacing / q;
    const float target = std::max(surface, floor);
    int level = 0;
    while (level < DexelMaxLevel
           && spacing / (float)(1 << level) > std::numbers::sqrt2_v<float> * target) {
        level++;
    }
    while (level > 0 && spacing / (float)(1 << level) < floor / DexelLevelSlack) {
        level--;
    }
    return level;
}

// The stock spacing near base, mm, that halves up to three times onto the spacing near the model
// (DexelSurfaceSpacing / q when surface is 0) rounded to a tenth of a mm, so a 0.6 mm step is
// 0.6 mm near the model, not the halving of base nearest it. At most DexelLevelSlack coarser than
// base and twice that finer; base when no halving fits, or none near the model.
float SnapToSurface(float q, float base, float surface)
{
    if (surface < 0) {
        return base;
    }
    const float target = std::round(std::max(surface, DexelSurfaceSpacing / q) * 10.f) / 10.f;
    for (int level = DexelMaxLevel; level >= 0; level--) {
        const float spacing = target * (float)(1 << level);
        if (spacing <= DexelLevelSlack * base) {
            return spacing >= base / (2 * DexelLevelSlack) ? spacing : base;
        }
    }
    return base;
}

// Sets the tool's level and cutTolerance for the stock spacing and the spacing it needs, mm. Its
// cuts are as fine as the finer of its level and the surface level (rays near the model).
void SetLevel(EndMill* tool, float spacing, float needs, int surfaceLevel)
{
    tool->level = LevelFor(spacing, needs);
    tool->needs = needs;
    const int finest = std::max(tool->level, surfaceLevel);
    tool->cutTolerance = DexelToleranceShare * spacing / (float)(1 << finest);
    // The meshes and swept paths sit inside the outline by up to the tolerance; within its growth
    // they never stop short of the tool, so no ray beside a wall it ran along is left standing
    // (stripes of stock on the model, however far apart the rays are). An arc's chords reach out
    // to it (EndMill::GenerateArcSegmentDL).
    if (tool->outlineGrow > 0) {
        tool->cutTolerance = std::min(tool->cutTolerance, tool->outlineGrow);
    }
}

// Triangles binned by their extent across a view on a grid of at most DexelDepthCells a side, to
// find those near a point or a box: Size sets the grid for the extent of them all, then Add bins
// each by its own.
struct TriangleBins2D
{
    void Size(const float from[2], const float to[2])
    {
        lo[0] = from[0];
        lo[1] = from[1];
        cell = std::max(
            {(to[0] - from[0]) / DexelDepthCells, (to[1] - from[1]) / DexelDepthCells, 1e-3f}
        );
        for (int c = 0; c < 2; c++) {
            cells[c] = std::min(DexelDepthCells, (int)((to[c] - from[c]) / cell) + 1);
        }
        bins.resize((size_t)cells[0] * cells[1]);
    }
    void Add(int k, const float from[2], const float to[2])
    {
        for (int y = CellOf(from[1], 1); y <= CellOf(to[1], 1); y++) {
            for (int x = CellOf(from[0], 0); x <= CellOf(to[0], 0); x++) {
                bins[(size_t)y * cells[0] + x].push_back(k);
            }
        }
    }
    // the column (k 0) or row (k 1) of x, clamped into the grid
    int CellOf(float x, int k) const
    {
        return std::clamp((int)((x - lo[k]) / cell), 0, cells[k] - 1);
    }

    std::vector<std::vector<int>> bins;  // the triangles in each cell, row by row
    float lo[2] = {0, 0};
    float cell = 1;
    int cells[2] = {0, 0};
};

// The job's model faces that are not square to the axes, and its square walls, binned looking down
// Z, to find the boxes that come near one.
class ModelNear
{
public:
    ModelNear(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices)
    {
        float lo[2] = {1e30f, 1e30f};
        float hi[2] = {-1e30f, -1e30f};
        for (size_t k = 0; k + 2 < indices.size(); k += 3) {
            Face f;
            for (int i = 0; i < 3; i++) {
                const Vertex& v = verts[indices[k + i]];
                vec3_set(f.p[i], v.x, v.y, v.z);
            }
            vec3 u;
            vec3 w;
            vec3_sub(u, f.p[1], f.p[0]);
            vec3_sub(w, f.p[2], f.p[0]);
            vec3_mul_cross(f.n, u, w);
            if (vec3_len(f.n) < 1e-12f) {
                continue;
            }
            vec3_norm(f.n, f.n);
            f.square = std::max({std::fabs(f.n[0]), std::fabs(f.n[1]), std::fabs(f.n[2])})
                > DexelSquareCos;
            if (f.square && std::fabs(f.n[2]) > DexelWallCos) {
                continue;  // a square floor or top: never needs closer rays
            }
            for (int c = 0; c < 3; c++) {
                f.lo[c] = std::min({f.p[0][c], f.p[1][c], f.p[2][c]});
                f.hi[c] = std::max({f.p[0][c], f.p[1][c], f.p[2][c]});
            }
            for (int c = 0; c < 2; c++) {
                lo[c] = std::min(lo[c], f.lo[c]);
                hi[c] = std::max(hi[c], f.hi[c]);
            }
            mFaces.push_back(f);
        }
        if (mFaces.empty()) {
            return;
        }
        mBins.Size(lo, hi);
        for (int f = 0; f < (int)mFaces.size(); f++) {
            mBins.Add(f, mFaces[f].lo, mFaces[f].hi);
        }
    }

    // Whether a model face reaches into the box lo..hi: its bounds overlap the box's, and its
    // plane passes through the box. Curved or slanted faces, or with walls the square walls.
    // near grows to take in the part of the box each one covers.
    bool Meets(const vec3 lo, const vec3 hi, bool walls, vec3 nearLo, vec3 nearHi) const
    {
        if (mFaces.empty() || hi[0] < mBins.lo[0] || hi[1] < mBins.lo[1]) {
            return false;
        }
        vec3 middle;
        vec3 half;
        for (int c = 0; c < 3; c++) {
            middle[c] = 0.5f * (lo[c] + hi[c]);
            half[c] = 0.5f * (hi[c] - lo[c]);
        }
        bool met = false;
        for (int y = mBins.CellOf(lo[1], 1); y <= mBins.CellOf(hi[1], 1); y++) {
            for (int x = mBins.CellOf(lo[0], 0); x <= mBins.CellOf(hi[0], 0); x++) {
                for (const int k : mBins.bins[(size_t)y * mBins.cells[0] + x]) {
                    const Face& f = mFaces[k];
                    if (f.square != walls) {
                        continue;
                    }
                    bool overlaps = true;
                    for (int c = 0; c < 3; c++) {
                        overlaps = overlaps && f.lo[c] <= hi[c] && f.hi[c] >= lo[c];
                    }
                    vec3 d;
                    vec3_sub(d, middle, f.p[0]);
                    const float reach = std::fabs(f.n[0]) * half[0] + std::fabs(f.n[1]) * half[1]
                        + std::fabs(f.n[2]) * half[2];
                    if (overlaps && std::fabs(vec3_mul_inner(d, f.n)) <= reach) {
                        for (int c = 0; c < 3; c++) {
                            nearLo[c] = std::min(nearLo[c], std::max(f.lo[c], lo[c]));
                            nearHi[c] = std::max(nearHi[c], std::min(f.hi[c], hi[c]));
                        }
                        met = true;
                    }
                }
            }
        }
        return met;
    }

private:
    struct Face
    {
        vec3 p[3];
        vec3 n;
        vec3 lo;
        vec3 hi;
        bool square = false;  // a wall square to the axes
    };

    std::vector<Face> mFaces;
    TriangleBins2D mBins;
};

// The job's model seen along one axis, binned into cells, to find the material above a point.
class ModelAlongAxis
{
public:
    ModelAlongAxis(
        const std::vector<Vertex>& verts,
        const std::vector<std::uint32_t>& indices,
        const vec3 axis
    )
    {
        vec3_dup(mAxis, axis);
        // two directions across the axis
        vec3 any = {1, 0, 0};
        if (std::fabs(axis[0]) > 0.9f) {
            any[0] = 0;
            any[1] = 1;
        }
        vec3_mul_cross(mU, axis, any);
        vec3_norm(mU, mU);
        vec3_mul_cross(mV, axis, mU);
        float lo[2] = {1e30f, 1e30f};
        float hi[2] = {-1e30f, -1e30f};
        mCorners.reserve(indices.size() * 3);
        for (const std::uint32_t index : indices) {
            const Vertex& v = verts[index];
            const vec3 p = {v.x, v.y, v.z};
            const float u = vec3_mul_inner(p, mU);
            const float w = vec3_mul_inner(p, mV);
            mCorners.insert(mCorners.end(), {u, w, vec3_mul_inner(p, mAxis)});
            lo[0] = std::min(lo[0], u);
            lo[1] = std::min(lo[1], w);
            hi[0] = std::max(hi[0], u);
            hi[1] = std::max(hi[1], w);
        }
        if (mCorners.empty()) {
            return;
        }
        mTriangles.Size(lo, hi);
        for (size_t t = 0; t * 9 < mCorners.size(); t++) {
            const float* c = &mCorners[t * 9];
            const float triangleLo[2] = {std::min({c[0], c[3], c[6]}), std::min({c[1], c[4], c[7]})};
            const float triangleHi[2] = {std::max({c[0], c[3], c[6]}), std::max({c[1], c[4], c[7]})};
            mTriangles.Add((int)t, triangleLo, triangleHi);
        }
    }

    // How far above p, along the axis, the material ends; -1 when p is outside the model.
    float MaterialAbove(const vec3 p) const
    {
        const TriangleBins2D& grid = mTriangles;
        if (grid.bins.empty()) {
            return -1;
        }
        const float pu = vec3_mul_inner(p, mU) + DexelDepthJitter;
        const float pw = vec3_mul_inner(p, mV) + 0.618f * DexelDepthJitter;
        const float pa = vec3_mul_inner(p, mAxis);
        const float fu = (pu - grid.lo[0]) / grid.cell;
        const float fw = (pw - grid.lo[1]) / grid.cell;
        if (fu < 0 || fw < 0 || fu >= (float)grid.cells[0] || fw >= (float)grid.cells[1]) {
            return -1;
        }
        // where the line up the axis from p crosses the model
        std::vector<float> above;
        for (const int t : grid.bins[(size_t)(int)fw * grid.cells[0] + (int)fu]) {
            const float* c = &mCorners[(size_t)t * 9];
            const float area = (c[3] - c[0]) * (c[7] - c[1]) - (c[6] - c[0]) * (c[4] - c[1]);
            if (std::fabs(area) < 1e-12f) {
                continue;
            }
            const float b1 = ((pu - c[0]) * (c[7] - c[1]) - (c[6] - c[0]) * (pw - c[1])) / area;
            const float b2 = ((c[3] - c[0]) * (pw - c[1]) - (pu - c[0]) * (c[4] - c[1])) / area;
            if (b1 < 0 || b2 < 0 || b1 + b2 > 1) {
                continue;
            }
            const float a = c[2] + b1 * (c[5] - c[2]) + b2 * (c[8] - c[2]);
            if (a > pa) {
                above.push_back(a - pa);
            }
        }
        std::sort(above.begin(), above.end());
        int crossings = 0;
        for (size_t k = 0; k < above.size(); k++) {
            crossings += k == 0 || above[k] - above[k - 1] > DexelSameCrossing ? 1 : 0;
        }
        // inside when the line leaves the model once more than it enters it
        return crossings % 2 == 1 ? above.front() : -1;
    }

private:
    vec3 mAxis = {0, 0, 1};
    vec3 mU = {1, 0, 0};
    vec3 mV = {0, 1, 0};
    std::vector<float> mCorners;  // per triangle corner: across (2), along the axis
    TriangleBins2D mTriangles;
};

}  // namespace

void DexelSimulation::SetStock(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices)
{
    mStockVerts = verts;
    mStockIndices = indices;
}

void DexelSimulation::SetModel(const std::vector<Vertex>& verts, const std::vector<std::uint32_t>& indices)
{
    mModelVerts = verts;
    mModelIndices = indices;
    mRefineValid = false;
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
    float surface,
    bool detailed
)
{
    // Rays are spaced by stock size and quality, down to what the smallest tool needs, then put
    // where their halvings meet the spacing near the model; a tool needing closer rays gets them
    // where it cuts (its level), and every tool near the model. A stock with shapes of its own
    // (cut by an earlier Job, say) is shown no coarser than DexelDetailSpacing / quality (1.6 mm
    // at quality 10), however big the tools.
    const float q = ClampQuality(quality);
    float finest = tools.empty() ? DexelMinSpacing / q : 1e30f;
    for (const EndMill* tool : tools) {
        finest = std::min(finest, GridSpacing(q, tool));
    }
    if (detailed) {
        finest = std::min(finest, DexelDetailSpacing / q);
    }
    const float spacing = SnapToSurface(
        q,
        std::max(maxStockDimension / (DexelRaysPerSidePerQuality * q), finest),
        surface
    );
    PlanLevels(quality, spacing, tools, surface);
    return spacing;
}

void DexelSimulation::PlanLevels(
    float quality,
    float spacing,
    const std::vector<EndMill*>& tools,
    float surface
)
{
    const float q = ClampQuality(quality);
    for (EndMill* tool : tools) {
        SetLevel(tool, spacing, NeededSpacing(q, tool), SurfaceLevel(q, spacing, surface));
        tool->refineHeight = 0;
    }
}

float DexelSimulation::PlanUniform(
    float quality,
    float spacing,
    const std::vector<EndMill*>& tools,
    const std::vector<MillPathSegment*>& segments,
    const std::vector<Vertex>& stockVerts,
    float surface
) const
{
    // A patch is a column of blocks through the whole stock, so where the closer rays reach much
    // of it (finishing all over a small part, a thread mill in a small stock), one grid as close
    // has fewer rays to cut and mesh than the stock's grid and the patches together.
    mRefineValid = false;  // a new program's moves
    const std::vector<DexelRefine>& refine
        = RefineBoxes(segments, quality, spacing, surface, stockVerts);
    int finest = 0;
    for (const DexelRefine& box : refine) {
        finest = std::max(finest, box.level);
    }
    if (finest == 0 || stockVerts.empty()) {
        return spacing;
    }
    vec3 lo;
    vec3 hi;
    VertexBounds(stockVerts, lo, hi);
    double grid = 0;
    double fine = 0;
    DexelStock::CountRays(lo, hi, spacing, refine, grid, fine);
    // The one grid is as close as needed, not as the halvings came: the spacing near the model,
    // and what each fine tool needs (a halving can overshoot that by up to DexelLevelSlack).
    const int surfaceLevel = SurfaceLevel(ClampQuality(quality), spacing, surface);
    float closer = surfaceLevel > 0 ? spacing / (float)(1 << surfaceLevel) : spacing;
    for (const EndMill* tool : tools) {
        if (tool->level > 0) {
            closer = std::min(closer, tool->needs);
        }
    }
    double uniform = 0;
    double none = 0;
    DexelStock::CountRays(lo, hi, closer, {}, uniform, none);
    return uniform < grid + DexelPatchRayCost * fine && DexelStock::FitsCard(lo, hi, closer)
        ? closer
        : spacing;
}

const std::vector<DexelRefine>& DexelSimulation::RefineBoxes(
    const std::vector<MillPathSegment*>& segments,
    float quality,
    float spacing,
    float surface,
    const std::vector<Vertex>& stockVerts
) const
{
    // Planning the stock asks for them, then setting it up does, for the same moves and stock
    // when the plan kept the spacing: made once. A new model, or other moves, makes them again.
    vec3 stockLo = {0, 0, 0};
    vec3 stockHi = {0, 0, 0};
    if (!stockVerts.empty()) {
        VertexBounds(stockVerts, stockLo, stockHi);
    }
    const RefineKey key {
        segments.data(),
        segments.size(),
        quality,
        spacing,
        surface,
        {stockLo[0], stockLo[1], stockLo[2], stockHi[0], stockHi[1], stockHi[2]}
    };
    if (mRefineValid && key == mRefineKey) {
        return mRefine;
    }
    mRefineKey = key;
    mRefineValid = true;
    std::vector<DexelRefine>& refine = mRefine;
    refine.clear();
    // Boxes along each fine tool's sweeps (see EndMill::level), and along every piece of a
    // finishing move that comes near the model's curved or slanted faces at the surface level. A
    // model with no faces (a 2D drawing) shows no walls to come near, so every finishing move gets
    // the surface level.
    const int surfaceLevel = SurfaceLevel(ClampQuality(quality), spacing, surface);
    std::unique_ptr<ModelNear> model;
    if (surfaceLevel > 0 && !mModelIndices.empty()) {
        model = std::make_unique<ModelNear>(mModelVerts, mModelIndices);
    }
    const bool drawing = surfaceLevel > 0 && mModelIndices.empty();
    const float margin = DexelSurfaceMargin * spacing;
    // A move passing a corner of the stock's box may leave a sliver there thinner than the
    // stock's rays, which one corner's rays happen to catch and the next one's miss: within a
    // spacing of each corner a cutting move reaches, the rays come as close as near the model,
    // from the lowest such move to the stock's top.
    const int cornerLevel = SurfaceLevel(ClampQuality(quality), spacing, 0.f);
    const bool corners = cornerLevel > 0 && !stockVerts.empty();
    float cornerFloor[4] = {1e30f, 1e30f, 1e30f, 1e30f};
    const auto cornerAt = [&stockLo, &stockHi](int i, int c) {
        return (i >> c & 1) != 0 ? stockHi[c] : stockLo[c];
    };
    // the boxes along a sweep, up to height above the tip (0 for all of it), at level
    const auto addSweep = [&refine, spacing](const MillPathSegment* p, float height, int level) {
        p->ForEachSweptBox(DexelRefinePiece * spacing, height, [&](const vec3 lo, const vec3 hi) {
            DexelRefine box;
            vec3_dup(box.lo, lo);
            vec3_dup(box.hi, hi);
            box.level = level;
            refine.push_back(box);
        });
    };
    for (const MillPathSegment* p : segments) {
        const int level = p->endmill->level;
        // a roughing operation's cuts near the model are not its finished surface
        const bool nearModel = (model || drawing) && !p->roughing;
        if (!p->isCutting || p->isRapid) {
            continue;
        }
        if (corners && cornerLevel > level) {
            p->ForEachSweptBox(DexelRefinePiece * spacing, 0.f, [&](const vec3 lo, const vec3 hi) {
                for (int i = 0; i < 4; i++) {
                    const float x = cornerAt(i, 0);
                    const float y = cornerAt(i, 1);
                    if (lo[0] <= x + spacing && hi[0] >= x - spacing && lo[1] <= y + spacing
                        && hi[1] >= y - spacing && lo[2] < stockHi[2]) {
                        cornerFloor[i] = std::min(cornerFloor[i], lo[2]);
                    }
                }
            });
        }
        if (level <= 0 && !nearModel) {
            continue;
        }
        if (nearModel && drawing) {
            if (surfaceLevel > level) {
                addSweep(p, 0.f, surfaceLevel);
            }
        }
        else if (nearModel) {
            // Only the part of the sweep near those faces, so flat areas beside them stay coarse;
            // a round tip's band beside square walls, as wide and high as its round.
            const float round = p->endmill->tipHeight;
            p->ForEachSweptBox(DexelRefinePiece * spacing, 0.f, [&](const vec3 lo, const vec3 hi) {
                for (const bool walls : {false, true}) {
                    if (walls && round <= 0) {
                        break;
                    }
                    // a round leaves its curve out to its own width from the wall, and may stop
                    // short of the wall by about as much (material left for a later tool)
                    const float grow = walls ? margin + round : margin;
                    vec3 grownLo;
                    vec3 grownHi;
                    DexelRefine box;
                    for (int c = 0; c < 3; c++) {
                        grownLo[c] = lo[c] - grow;
                        grownHi[c] = hi[c] + grow;
                        box.lo[c] = 1e30f;
                        box.hi[c] = -1e30f;
                    }
                    if (!model->Meets(grownLo, grownHi, walls, box.lo, box.hi)) {
                        continue;
                    }
                    // a round's curve beside a wall lasts only on the pass near the wall's foot;
                    // higher up, the deeper passes cut it away
                    if (walls && box.lo[2] <= grownLo[2] + 1e-4f) {
                        continue;
                    }
                    for (int c = 0; c < 3; c++) {
                        box.lo[c] = std::max(box.lo[c] - grow, lo[c]);
                        box.hi[c] = std::min(box.hi[c] + grow, hi[c]);
                    }
                    if (walls) {
                        box.hi[2] = std::min(box.hi[2], lo[2] + round + margin);
                        // the wall starts above the round's band: nothing to refine
                        if (box.lo[2] > box.hi[2]) {
                            continue;
                        }
                    }
                    box.level = surfaceLevel;
                    refine.push_back(box);
                }
            });
        }
        if (level > 0) {
            addSweep(p, p->endmill->refineHeight, level);
        }
    }
    for (int i = 0; i < 4; i++) {
        if (cornerFloor[i] >= stockHi[2]) {
            continue;
        }
        DexelRefine box;
        box.lo[0] = cornerAt(i, 0) - spacing;
        box.lo[1] = cornerAt(i, 1) - spacing;
        box.lo[2] = std::max(cornerFloor[i], stockLo[2]);
        box.hi[0] = cornerAt(i, 0) + spacing;
        box.hi[1] = cornerAt(i, 1) + spacing;
        box.hi[2] = stockHi[2];
        box.level = cornerLevel;
        refine.push_back(box);
    }
    return refine;
}

bool DexelSimulation::PlanCutDepths(
    float quality,
    float spacing,
    const std::vector<EndMill*>& tools,
    const std::vector<MillPathSegment*>& segments,
    float surface
) const
{
    // A pointed tool's groove is as wide as the tool at its depth below the model, so its rays
    // come as close as for a tooth that wide; a tapered ball nose no farther than its ball needs.
    const float q = ClampQuality(quality);
    bool changed = false;
    std::vector<std::unique_ptr<ModelAlongAxis>> models;
    std::vector<std::array<float, 3>> modelAxes;
    for (EndMill* tool : tools) {
        const float round = std::max(tool->tipHeight, DexelMinCutDepth);
        if (tool->WidthAt(round) >= DexelPointedShare * 2 * tool->radius) {
            continue;
        }
        // Sample places, spread evenly over the steps of moves across the tool axis (not plunges,
        // drill feeds or continuous rotary moves).
        std::vector<MillPathSegment*> cuts;
        for (MillPathSegment* p : segments) {
            if (p->endmill != tool || !p->isCutting || p->isRapid || p->continuous) {
                continue;
            }
            vec3 from, to, move;
            mat4x4 rot;
            p->SetStepNumber(0);
            p->GetHeadPosition(from);
            p->GetToolRotation(rot);
            p->SetStepNumber(p->numSimSteps);
            p->GetHeadPosition(to);
            vec3_sub(move, to, from);
            const float length = vec3_len(move);
            const vec3 axis = {rot[2][0], rot[2][1], rot[2][2]};
            if (length > 0 && std::fabs(vec3_mul_inner(move, axis)) < DexelAcrossCos * length) {
                cuts.push_back(p);
            }
        }
        std::vector<std::pair<MillPathSegment*, int>> places;
        long steps = 0;
        for (const MillPathSegment* p : cuts) {
            steps += p->numSimSteps + 1;
        }
        const long every = std::max(1L, (steps + DexelDepthSamples - 1) / DexelDepthSamples);
        long counted = 0;
        for (MillPathSegment* p : cuts) {
            for (int k = 0; k <= p->numSimSteps; k++, counted++) {
                if (counted % every == 0) {
                    places.emplace_back(p, k);
                }
            }
        }
        if (places.empty()) {
            continue;
        }
        std::vector<float> depths;
        for (const auto& [p, k] : places) {
            vec3 tip;
            mat4x4 rot;
            p->SetStepNumber(k);
            p->GetHeadPosition(tip);
            p->GetToolRotation(rot);
            const std::array<float, 3> axis = {rot[2][0], rot[2][1], rot[2][2]};
            size_t m = 0;
            while (m < modelAxes.size()
                   && axis[0] * modelAxes[m][0] + axis[1] * modelAxes[m][1] + axis[2] * modelAxes[m][2]
                       < DexelSameAxisCos) {
                m++;
            }
            if (m == modelAxes.size()) {
                modelAxes.push_back(axis);
                models.push_back(
                    std::make_unique<ModelAlongAxis>(mModelVerts, mModelIndices, axis.data())
                );
            }
            // Off the axis, material counts where the tool at that height is wide enough to reach.
            const vec3 across = {rot[0][0], rot[0][1], rot[0][2]};
            const vec3 across2 = {rot[1][0], rot[1][1], rot[1][2]};
            float depth = models[m]->MaterialAbove(tip);
            for (int ring = 1; ring <= DexelDepthRings; ring++) {
                const float out = tool->radius * (float)ring / DexelDepthRings;
                for (int spoke = 0; spoke < DexelDepthSpokes; spoke++) {
                    const float angle = 2.f * std::numbers::pi_v<float>
                        * (float)spoke / DexelDepthSpokes;
                    vec3 at;
                    for (int c = 0; c < 3; c++) {
                        at[c] = tip[c]
                            + out * (std::cos(angle) * across[c] + std::sin(angle) * across2[c]);
                    }
                    const float up = models[m]->MaterialAbove(at);
                    if (up > depth && 0.5f * tool->WidthAt(up) >= out) {
                        depth = up;
                    }
                }
            }
            if (depth > 0) {
                depths.push_back(depth);
            }
        }
        // no model under its cuts: the level PlanLevels gave it stands
        if (depths.empty()) {
            continue;
        }
        std::sort(depths.begin(), depths.end());
        const float depth = std::max(
            DexelMinCutDepth,
            depths[(size_t)(DexelDepthQuantile * (float)(depths.size() - 1))]
        );
        const float deepest = std::max(
            DexelMinCutDepth,
            depths[(size_t)(DexelDeepestQuantile * (float)(depths.size() - 1))]
        );
        const float groove = tool->WidthAt(std::max(depth, tool->tipHeight));
        const float across = tool->tipHeight > 0 ? DexelRaysPerDiameter : DexelRaysPerDetail;
        const float needs = std::min(NeededSpacing(q, tool), NeededSpacing(q, groove, across));
        const int level = tool->level;
        SetLevel(tool, spacing, needs, SurfaceLevel(q, spacing, surface));
        // closer rays reach one spacing above the deepest groove or the tip's round
        tool->refineHeight = std::max(deepest, tool->tipHeight) + spacing;
        changed = changed || tool->level != level;
    }
    return changed;
}

void DexelSimulation::Restart(float quality, float spacing, float surface)
{
    mQuality = quality;
    mSpacing = spacing;
    mSurface = surface;
    mSeg = 0;
    mSub = 0;
    mOffCard = false;
}

bool DexelSimulation::Planned(float& spacing, float& closest, int& coarsened) const
{
    if (!mDexel.IsValid()) {
        return false;
    }
    spacing = mDexel.Resolution();
    const int level = SurfaceLevel(ClampQuality(mQuality), spacing, mSurface);
    // only the halvings the spacing near the model lost
    coarsened = std::min(mDexel.Coarsened(), level);
    closest = spacing / (float)(1 << (level - coarsened));
    return true;
}

bool DexelSimulation::Behind() const
{
    // also when the view asked for mesh detail changes
    return mBehind || (mDexel.IsValid() && mDexel.MeshPending());
}

bool DexelSimulation::Prepare(const std::vector<MillPathSegment*>& segments, const StockObject& stock)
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
    const float resolution = mSpacing > 0 ? mSpacing : PlanSpacing(mQuality, maxDim, {}, mSurface);
    mSeg = 0;
    mSub = 0;
    mSnaps.clear();
    // where the rays come closer; these are cut on the processor
    const std::vector<DexelRefine>& refine
        = RefineBoxes(segments, mQuality, resolution, mSurface, mStockVerts);
    DexelJob job = JobOf(segments, stock, resolution);
    job.patches = !refine.empty();
    const bool cpu = mOffCard || RunOnProcessor(job);
    if (!mDexel.Init(mStockVerts, mStockIndices, resolution, cpu, refine)) {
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
    NoteAutoPick(mDexel.OnProcessor());
    return true;
}

DexelJob DexelSimulation::JobOf(
    const std::vector<MillPathSegment*>& segments,
    const StockObject& stock,
    float resolution
) const
{
    // The program's dexel workload: cuts, swept area and graphics memory. Each ray of the three
    // grids takes two sets of six 16-byte texels, 16 bytes more, and six texels per snapshot; the
    // capture targets take two texels and a depth value per pixel.
    DexelJob job;
    for (const MillPathSegment* p : segments) {
        if (!p->isCutting) {
            continue;
        }
        job.cuts += p->isMultyPart ? p->numSimSteps : 1;
        job.sweptArea += p->Length() * 2.0 * p->endmill->radius;
    }
    // the rays DexelStock lays out for this stock
    const vec3 lo = {0, 0, 0};
    double rays = 0;
    double fine = 0;
    DexelStock::CountRays(lo, stock.size, resolution, {}, rays, fine);
    const double snapshots = segments.size() >= DexelSnapshotMinSegments ? DexelSnapshots : 0;
    const double texels = DexelStock::Intervals * TexelBytes;
    job.cardBytes = rays * (2 * texels + TexelBytes + snapshots * texels)
        + DexelStock::CapturePixels(lo, stock.size, resolution) * (2 * TexelBytes + DepthPixelBytes);
    return job;
}

bool DexelSimulation::Update(
    const std::vector<MillPathSegment*>& segments,
    const StockObject& stock,
    int pathStep,
    int subStep
)
{
    if (!Prepare(segments, stock)) {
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
        else if (LeaveCard()) {
            return Update(segments, stock, pathStep, subStep);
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

bool DexelSimulation::LeaveCard()
{
    if (!mDexel.Overflowed()) {
        return false;
    }
    Base::Console().message(
        "CAM Simulator: {}\n",
        QCoreApplication::translate(
            "CAMSimulator",
            "this stock is cut into more pieces than the graphics card holds, so it is cut on "
            "the processor."
        )
            .toStdString()
    );
    Free();
    mOffCard = true;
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
    mDexel.Render(view, projection, stockColor, cutColor, display.edges, display.playing);
}

}  // namespace CAMSimulator
