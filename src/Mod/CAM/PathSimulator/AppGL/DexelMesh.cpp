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

#include "DexelMesh.h"

#include "DexelCutter.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <thread>
#include <unordered_map>
#include <unordered_set>

#include <OSD_Parallel.hxx>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

namespace CAMSimulator
{

namespace
{

// floats per mesh vertex: position (3), normal (3), stock flag (1)
constexpr int VertexFloats = 7;

// Nodes added on each side of a uniform tile or block (BuildUniform): its quads reach the cells
// just before it, and their normals one cell further.
constexpr int Margin = 2;

// Lattice positions in fine units from the first node: Fine per level-0 cell, one per level-3 cell.
constexpr int Fine = 8;
constexpr int BlockUnits = DexelMesher::Block * Fine;
constexpr int TileBlocks = DexelMesher::Tile / DexelMesher::Block;

// How many cells a change reaches: vertices use the crossings around their cell, normals one
// cell further.
constexpr float DirtyCells = 2.5f;

// A tile is meshed at the level whose cells are at least this many pixels across, and less than
// twice that. It keeps its level until off by LodSlack levels, so small view changes do not remesh.
constexpr float LodCellPixels = 1.f;
constexpr float LodSlack = 0.25f;
// While playback runs, cells look this many pixels across, and tiles out of view keep their level.
constexpr float LodCellPixelsPlaying = 2.f;

// Vectors shorter than this count as zero length.
constexpr float ZeroLength = 1e-12f;

// Pulls the fitted vertex toward the crossings' average, so flat or straight sets solve uniquely.
constexpr double QefBias = 0.05;

// A face corner whose normal differs from its vertex's by more than this (cosine) is on a crease
// and gets its own normal.
constexpr float CreaseCos = 0.8f;
// A face is a sliver, left between vertices that nearly meet, when its height is under this share
// of its longest side.
constexpr float SliverHeight = 0.15f;

// A quad is flat, and can join flat neighbors into one rectangle, when its corners' normals are
// within this (cosine, about 0.8 degrees) of an axis and within FlatHeight ray spacings along it.
constexpr float FlatCos = 0.9999f;
constexpr float FlatHeight = 1e-3f;

// On X and Y rays, stretches and gaps shorter than this many ray spacings are crumbs, ignored.
constexpr float CrumbLength = 0.5f;

// Added to a node's vote from a ray that lost detail (see rayVotes).
constexpr unsigned char LostVote = 2;

// A tile meshed coarser than level 0 whose nodes miss a wall or web (a stretch between them, its
// ends facing along the ray within this cosine, about 45 degrees) stays at level 0, where it shows.
// A ray grazing a surface has ends facing across it: detail a coarse mesh may leave out.
constexpr float WallCos = 0.7f;

// A vertex is on a sharp fold (crest, root, pocket edge) when two crossing normals differ by more
// than this (cosine, about 35 degrees). Mesh edges along folds at both ends, within FoldAlignCos,
// are drawn as one line.
constexpr float FoldCos = 0.82f;
// A fold line started at a sharp fold runs on through vertices folded more than this (about 23
// degrees), so a fold close to FoldCos is drawn whole rather than as dashes.
constexpr float FoldWeakCos = 0.92f;
// Smoothing over a fold line's points, taking out the steps of the cells they sit in: pairs of
// passes, each moving a point toward the middle of its two neighbors by FoldSmoothShrink and then
// back by FoldSmoothInflate (Taubin, 1995), which takes out a zigzag whole but leaves a curve, an
// arc's edge, where it is: plain averaging pulled it inside the faces, off the edge it draws. A
// point where the line turns more than FoldCornerCos (about 45 degrees) is a corner and stays.
constexpr int FoldSmoothPairs = 2;
constexpr float FoldSmoothShrink = 0.5f;
constexpr float FoldSmoothInflate = -0.53f;
constexpr float FoldCornerCos = 0.7f;
constexpr float FoldAlignCos = 0.8f;
// the stock flag of a fold line's points, which have a zero normal
constexpr float LineFlag = 2.f;

// Units meshed per batch, per hardware thread.
constexpr int BatchUnitsPerThread = 2;

// Dual contouring's "Hermite data": where the surface crosses a lattice edge, and its normal.
struct Hermite
{
    float p[3] = {0, 0, 0};
    float n[3] = {0, 0, 0};
    bool stock = false;    // the surface here is an original face of the stock, not a cut one
    bool guessed = false;  // a stand-in: the edge's ray disagrees with the nodes' vote
};

// The (unnormalized) normal of triangle p0 p1 p2: (p1 - p0) x (p2 - p0).
void triangleNormal(const float* p0, const float* p1, const float* p2, float n[3])
{
    vec3 u;
    vec3 w;
    vec3_sub(u, p1, p0);
    vec3_sub(w, p2, p0);
    vec3_mul_cross(n, u, w);
}

double determinant3(const double m[3][3])
{
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
        - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
        + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

// Solves the quadratic error function: the point nearest the crossings' tangent planes, biased
// toward their average (see QefBias).
void solveQef(const std::vector<const Hermite*>& hs, float out[3])
{
    // normal equations AtA x = Atb, one row n . x = n . p per crossing
    double ata[3][3] = {};
    double atb[3] = {};
    double mass[3] = {};  // the crossings' average
    for (const Hermite* h : hs) {
        const double d = h->n[0] * h->p[0] + h->n[1] * h->p[1] + h->n[2] * h->p[2];
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                ata[r][c] += (double)h->n[r] * h->n[c];
            }
            atb[r] += h->n[r] * d;
            mass[r] += h->p[r];
        }
    }
    for (double& m : mass) {
        m /= (double)hs.size();
    }
    // solved for the offset dx from the average: (AtA + bias I) dx = Atb - AtA mass
    double m[3][3];
    double rhs[3];
    for (int r = 0; r < 3; r++) {
        rhs[r] = atb[r];
        for (int c = 0; c < 3; c++) {
            m[r][c] = ata[r][c] + (r == c ? QefBias : 0.0);
            rhs[r] -= ata[r][c] * mass[c];
        }
    }
    const double det = determinant3(m);
    if (std::fabs(det) < 1e-12) {
        for (int c = 0; c < 3; c++) {
            out[c] = (float)mass[c];
        }
        return;
    }
    // Cramer's rule
    double x[3];
    for (int c = 0; c < 3; c++) {
        double mc[3][3];
        for (int r = 0; r < 3; r++) {
            for (int k = 0; k < 3; k++) {
                mc[r][k] = k == c ? rhs[r] : m[r][k];
            }
        }
        x[c] = determinant3(mc) / det;
    }
    for (int c = 0; c < 3; c++) {
        out[c] = (float)(mass[c] + x[c]);
    }
}

// Whether a vertex is on a fold: two of its crossings' normals more than FoldWeakCos apart; sharp
// when more than FoldCos apart. The fold runs along dir.
bool foldOf(const std::vector<const Hermite*>& hs, float dir[3], bool& sharp)
{
    float least = FoldWeakCos;
    float l = 0.f;
    for (size_t i = 0; i < hs.size(); i++) {
        for (size_t j = i + 1; j < hs.size(); j++) {
            const float cos = vec3_mul_inner(hs[i]->n, hs[j]->n);
            if (cos >= least) {
                continue;
            }
            // opposite normals give no direction: another pair may
            vec3 cross;
            vec3_mul_cross(cross, hs[i]->n, hs[j]->n);
            const float cl = vec3_len(cross);
            if (cl > ZeroLength) {
                least = cos;
                vec3_dup(dir, cross);
                l = cl;
            }
        }
    }
    sharp = least < FoldCos;
    if (l <= ZeroLength) {
        sharp = false;
        return false;
    }
    for (int c = 0; c < 3; c++) {
        dir[c] /= l;
    }
    return true;
}

// Whether the mesh edge pa-pb runs along the folds at both ends, so it is part of the fold line.
bool alongFold(const float* pa, const float* pb, const float* fa, const float* fb)
{
    vec3 e;
    vec3_sub(e, pb, pa);
    const float l = vec3_len(e);
    if (l <= ZeroLength) {
        return false;
    }
    const float ca = std::fabs(vec3_mul_inner(e, fa)) / l;
    const float cb = std::fabs(vec3_mul_inner(e, fb)) / l;
    return ca >= FoldAlignCos && cb >= FoldAlignCos;
}

// The votes of ray number ray of g at n points along it, at[0] < at[1] < ..., into out[k * along]:
// 1 if the point lies inside one of its stretches, 0 if not; LostVote more when the ray lost
// detail, so it still votes with the stretches it kept. The stretches it passes over for one point
// it passes over for every point beyond, so the walk goes on from where it was.
void rayVotes(const DexelMesher::Grid& g, size_t ray, const float* at, int n, unsigned char* out, size_t along)
{
    const unsigned char lost = g.lossy && g.lossy[ray] ? LostVote : 0;
    const float* e = g.ends + ray * g.stride;
    int s = 0;
    for (int k = 0; k < n; k++) {
        const float t = at[k];
        while (s < g.stride && e[s] < NoEndLimit && e[s] <= t && e[s + 1] <= t) {
            s += 2;
        }
        const bool in = s < g.stride && e[s] < NoEndLimit && e[s] <= t && t < e[s + 1];
        out[k * along] = (unsigned char)(lost + (in ? 1 : 0));
    }
}

// Whether ray number ray of g, along d, has a wall the points at[lo .. hi] miss: a stretch between
// two of them that holds a level 0 node (the first at start, res apart), its ends facing along the
// ray (see WallCos). The points are spacing apart.
bool missesWall(
    const DexelMesher::Grid& g,
    size_t ray,
    int d,
    const float* at,
    int lo,
    int hi,
    float spacing,
    float start,
    float res
)
{
    if (g.lossy && g.lossy[ray]) {
        return false;
    }
    const float* e = g.ends + ray * g.stride;
    for (int s = 0; s + 1 < g.stride && e[s] < NoEndLimit; s += 2) {
        // the first point at or after the stretch's start, and the first level 0 node
        const int k = (int)std::ceil((e[s] - at[0]) / spacing);
        const float node = start + std::ceil((e[s] - start) / res) * res;
        if (k <= lo || k > hi || at[k] < e[s + 1] || node >= e[s + 1]
            || (d != 2 && e[s + 1] - e[s] < CrumbLength * res)) {
            continue;
        }
        float n0[3];
        float n1[3];
        UnpackNormal(g.normals[ray * g.stride + s], n0);
        UnpackNormal(g.normals[ray * g.stride + s + 1], n1);
        if (-n0[d] >= WallCos && n1[d] >= WallCos) {
            return true;
        }
    }
    return false;
}

// Whether a node is inside the material by majority vote of its Z, X and Y rays (1 inside, 0
// outside, LostVote more: lost detail, see rayVotes), so a ray grazing a wall is outvoted. A
// two-way tie goes to Z, then X. Lost rays vote only when no ray at the node is whole.
bool voteInside(int z, int x, int y)
{
    const int lost = z < LostVote || x < LostVote || y < LostVote ? 0 : LostVote;
    auto counts = [lost](int v) {
        return v >= lost && v < lost + LostVote;
    };
    int in = 0;
    int counted = 0;
    for (int v : {z, x, y}) {
        if (counts(v)) {
            in += v - lost;
            counted++;
        }
    }
    if (2 * in != counted) {
        return 2 * in > counted;
    }
    return (counts(z) ? z : x) - lost == 1;
}

// Where the surface crosses the lattice edge along d from p0 to t1, the node at p0 inside when in0.
// Uses the end on ray number ray of g nearest the edge's middle that matches the transition: a
// stop (odd) when material is behind, a start (even) when ahead. res is the stock's ray spacing.
Hermite crossing(const DexelMesher::Grid* g, size_t ray, int d, const float p0[3], float t1, bool in0, float res)
{
    Hermite h;
    vec3_dup(h.p, p0);
    const float t0 = p0[d];
    int best = -1;
    if (g) {
        const float step = res / (float)(1 << g->level);
        const float* e = g->ends + ray * g->stride;
        const float mid = 0.5f * (t0 + t1);
        // An end of a stretch or gap shorter than CrumbLength: facets of a curved wall that a side
        // ray runs along leave these. The other two rays outvote them.
        const float crumb = CrumbLength * step;
        auto isCrumbEnd = [&](int k) {
            return (k > 0 && e[k] - e[k - 1] < crumb)
                || (k + 1 < g->stride && e[k + 1] < NoEndLimit && e[k + 1] - e[k] < crumb);
        };
        float bestDist = 1e30f;
        const int kind = in0 ? 1 : 0;
        for (int k = 0; k < g->stride; k++) {
            if (e[k] >= NoEndLimit) {
                break;
            }
            if ((d == 2 || !isCrumbEnd(k)) && (k & 1) == kind && e[k] >= t0 && e[k] <= t1
                && std::fabs(e[k] - mid) < bestDist) {
                bestDist = std::fabs(e[k] - mid);
                best = k;
            }
        }
        if (best >= 0) {
            h.p[d] = e[best];
            UnpackNormal(g->normals[ray * g->stride + best], h.n);
            // an original stock face if the stock started with an end here (within originalWithin)
            const float* s = g->initEnds + ray * g->stride;
            for (int k = 0; k < g->stride && !h.stock; k++) {
                if (s[k] >= NoEndLimit) {
                    break;
                }
                h.stock = std::fabs(s[k] - e[best]) < g->originalWithin;
            }
        }
    }
    if (best < 0) {
        // the ray disagrees with the vote: use the edge's middle, normal out of the material
        h.p[d] = 0.5f * (t0 + t1);
        h.n[d] = in0 ? 1.f : -1.f;
        h.guessed = true;
    }
    return h;
}

// A cell's vertex: the point that best fits the crossings on the cell's edges.
struct CellVertex
{
    float p[3] = {0, 0, 0};
    float h[3] = {0, 0, 0};  // sum of the crossings' normals
    int nh = 0;              // number of crossings summed in h
    float f[3] = {0, 0, 0};  // sum of the surrounding faces' normals, weighted by area
    float n[3] = {0, 0, 0};  // the vertex normal, computed on first use
    bool stock = false;
    // the sums of its stock crossings' normals and of its cut ones', for coloring the faces on
    // each side of a vertex that has both
    float stockN[3] = {0, 0, 0};
    float cutN[3] = {0, 0, 0};
    bool hasNormal = false;
    int out = -1;        // its index in the unit's mesh, or -1 if not emitted yet
    bool fold = false;   // on a fold (see foldOf), along foldDir
    bool sharp = false;  // and that fold is sharp
    float foldDir[3] = {0, 0, 0};
};

// Fits v to the crossings around its cell, kept inside [lo, hi]. Guessed crossings are used only
// when there are no real ones; with none at all v.p stays. real is scratch space.
void fitVertex(
    const std::vector<const Hermite*>& all,
    std::vector<const Hermite*>& real,
    const float lo[3],
    const float hi[3],
    CellVertex& v
)
{
    real.clear();
    for (const Hermite* h : all) {
        if (!h->guessed) {
            real.push_back(h);
        }
    }
    const std::vector<const Hermite*>& use = real.empty() ? all : real;
    if (!use.empty()) {
        solveQef(use, v.p);
    }
    for (int c = 0; c < 3; c++) {
        v.p[c] = std::clamp(v.p[c], lo[c], hi[c]);
    }
    int nStock = 0;
    for (const Hermite* h : use) {
        float* side = h->stock ? v.stockN : v.cutN;
        for (int c = 0; c < 3; c++) {
            v.h[c] += h->n[c];
            side[c] += h->n[c];
        }
        nStock += h->stock ? 1 : 0;
    }
    v.nh = (int)use.size();
    v.stock = 2 * nStock > v.nh;  // most of its crossings are on stock faces
    v.fold = foldOf(use, v.foldDir, v.sharp);
}

// A vertex's normal: its crossings' average where they agree with each other and the faces around
// it (v.f), else the faces' average. They disagree where a ridge thinner than a cell cancels out.
const float* vertexNormal(CellVertex& v)
{
    if (v.hasNormal) {
        return v.n;
    }
    const float hl = vec3_len(v.h);
    const float fl = vec3_len(v.f);
    // They agree when their sum is longer than 0.9 times their count and within about 45 degrees
    // (cosine 0.7) of the faces' sum.
    const bool agree = hl > 0.9f * v.nh && fl > ZeroLength
        && vec3_mul_inner(v.h, v.f) > 0.7f * hl * fl;
    for (int c = 0; c < 3; c++) {
        v.n[c] = agree || fl <= ZeroLength ? v.h[c] / std::max(hl, ZeroLength) : v.f[c] / fl;
    }
    v.hasNormal = true;
    return v.n;
}

// How coplanar a quad's halves are, split from corner 0 to 2: the cosine between their normals.
float flatness(const float* p0, const float* p1, const float* p2, const float* p3)
{
    auto unitNormal = [](const float* a0, const float* a1, const float* a2, float n[3]) {
        triangleNormal(a0, a1, a2, n);
        const float l = vec3_len(n);
        for (int c = 0; c < 3; c++) {
            n[c] = l > ZeroLength ? n[c] / l : 0.f;
        }
    };
    float na[3];
    float nb[3];
    unitNormal(p0, p1, p2, na);
    unitNormal(p0, p2, p3, nb);
    return vec3_mul_inner(na, nb);
}

// Calls fn for the two triangles of quad q, split along the diagonal that keeps the halves closest
// to one plane (along a crease, if any).
template<typename Verts, typename Fn>
void splitQuad(const Verts& verts, const int q[4], Fn&& fn)
{
    auto p = [&](int k) {
        return verts[q[k]].p;
    };
    if (flatness(p(0), p(1), p(2), p(3)) >= flatness(p(1), p(2), p(3), p(0))) {
        fn(q[0], q[1], q[2]);
        fn(q[0], q[2], q[3]);
    }
    else {
        fn(q[1], q[2], q[3]);
        fn(q[1], q[3], q[0]);
    }
}

// Writes a unit's triangles of cell vertices (verts) into out. Each cell vertex has one smooth mesh
// vertex, plus copies at crease corners. normalOf(i) gives its normal and forEachFace(i, fn) the
// normal of each face around it. Fold line pieces among the edges go into out's lines once.
template<typename Verts, typename Out, typename NormalOf, typename ForEachFace>
class MeshWriter
{
public:
    MeshWriter(Verts& verts, Out& out, NormalOf normalOf, ForEachFace forEachFace)
        : verts(verts)
        , out(out)
        , normalOf(normalOf)
        , forEachFace(forEachFace)
    {}

    void operator()(int i0, int i1, int i2)
    {
        float fn[3];
        triangleNormal(verts[i0].p, verts[i1].p, verts[i2].p, fn);
        const float l = vec3_len(fn);
        if (l < ZeroLength) {
            return;  // degenerate: two corners in one place
        }
        for (float& x : fn) {
            x /= l;
        }
        if (out.verts.size() / VertexFloats + 3 >= MaxShortVertices) {
            return;
        }
        FoldLine(i0, i1);
        FoldLine(i1, i2);
        FoldLine(i2, i0);
        // A sliver between nearly meeting vertices gets a rounding-set normal unlike its corners'.
        // One matching none of its corners gets their smooth normals, not crease copies. A whole
        // face can match none too, every corner on a fold (a ledge one cell wide): it keeps its
        // own side's normals, or it is lit as if it leaned toward the walls beside it.
        float longest = 0;
        for (const auto& [a, b] : {std::pair {i0, i1}, std::pair {i1, i2}, std::pair {i2, i0}}) {
            vec3 edge;
            vec3_sub(edge, verts[b].p, verts[a].p);
            longest = std::max(longest, vec3_mul_inner(edge, edge));
        }
        const bool sliver = l < SliverHeight * longest;  // l is its height times its longest side
        auto matches = [&](int i) {
            return vec3_mul_inner(normalOf(i), fn) >= CreaseCos;
        };
        if (sliver && !matches(i0) && !matches(i1) && !matches(i2)) {
            out.indices.insert(
                out.indices.end(),
                {(unsigned short)Shared(i0), (unsigned short)Shared(i1), (unsigned short)Shared(i2)}
            );
            return;
        }
        // a face is stock colored when most of its corners are, seen from the face
        const bool faceStock = StockToward(i0, fn) + StockToward(i1, fn) + StockToward(i2, fn) >= 2;
        out.indices.insert(
            out.indices.end(),
            {(unsigned short)Corner(i0, fn, faceStock),
             (unsigned short)Corner(i1, fn, faceStock),
             (unsigned short)Corner(i2, fn, faceStock)}
        );
    }

private:
    // appends a mesh vertex and returns its index
    int Push(const float* p, const float* n, bool stock)
    {
        out.verts.insert(out.verts.end(), {p[0], p[1], p[2], n[0], n[1], n[2], stock ? 1.f : 0.f});
        return (int)(out.verts.size() / VertexFloats) - 1;
    }

    // Whether cell vertex i is stock colored seen from direction n. One with both stock and cut
    // crossings, on the edge between a stock face and a cut, takes the side whose crossings face
    // most nearly n, so the color changes along that edge instead of zigzagging across it.
    bool StockToward(int i, const float* n) const
    {
        const CellVertex& v = verts[i];
        const float sl = vec3_len(v.stockN);
        const float cl = vec3_len(v.cutN);
        if (sl <= ZeroLength || cl <= ZeroLength) {
            return v.stock;
        }
        return vec3_mul_inner(v.stockN, n) / sl >= vec3_mul_inner(v.cutN, n) / cl;
    }

    // the cell vertex's shared mesh vertex, emitted once
    int Shared(int i)
    {
        const float* n = normalOf(i);
        if (verts[i].out < 0) {
            verts[i].out = Push(verts[i].p, n, StockToward(i, n));
        }
        return verts[i].out;
    }

    // The mesh vertex for cell vertex i as a corner of a face with unit normal fn: the shared one
    // off a crease; on a crease a new one with the normal of the faces on this side (or fn) and the
    // face's stock flag, so the color boundary follows the crease. A vertex on a sharp fold is on
    // a crease for every face: its own normal leans between the fold's sides, and would light the
    // faces beside the fold as if they turned toward the other side.
    int Corner(int i, const float* fn, bool faceStock)
    {
        if (!verts[i].sharp && vec3_mul_inner(normalOf(i), fn) >= CreaseCos) {
            return Shared(i);
        }
        float side[3] = {0, 0, 0};
        forEachFace(i, [&](const float* f) {
            const float fl = vec3_len(f);
            if (fl > ZeroLength && vec3_mul_inner(f, fn) >= CreaseCos * fl) {
                vec3_add(side, side, f);
            }
        });
        const float sl = vec3_len(side);
        if (sl <= ZeroLength) {
            return Push(verts[i].p, fn, faceStock);
        }
        for (float& x : side) {
            x /= sl;
        }
        return Push(verts[i].p, side, faceStock);
    }

    void FoldLine(int a, int b)
    {
        const CellVertex& va = verts[a];
        const CellVertex& vb = verts[b];
        if (va.fold && vb.fold && alongFold(va.p, vb.p, va.foldDir, vb.foldDir)
            && lineSeen.insert(((uint64_t)std::min(a, b) << 32) | (uint64_t)std::max(a, b)).second) {
            lineEdges.emplace_back(a, b);
        }
    }

public:
    // Writes the fold lines into out once every triangle is in: only chains reaching a sharp fold,
    // smoothed (FoldSmoothPairs).
    void Lines()
    {
        std::unordered_map<int, std::vector<int>> next;
        for (auto [a, b] : lineEdges) {
            next[a].push_back(b);
            next[b].push_back(a);
        }
        std::unordered_set<int> keep;
        for (auto& [start, _] : next) {
            if (!verts[start].sharp || !keep.insert(start).second) {
                continue;
            }
            std::vector<int> stack {start};
            while (!stack.empty()) {
                const int i = stack.back();
                stack.pop_back();
                for (int j : next[i]) {
                    if (keep.insert(j).second) {
                        stack.push_back(j);
                    }
                }
            }
        }
        // each pass moves a point inside a chain toward the middle of its two neighbors, or back
        std::unordered_map<int, std::array<float, 3>> at;
        std::unordered_set<int> moves;
        for (int i : keep) {
            at[i] = {verts[i].p[0], verts[i].p[1], verts[i].p[2]};
            const std::vector<int>& n = next[i];
            if (n.size() != 2) {
                continue;  // an end or a branch stays
            }
            vec3 in;
            vec3 on;
            vec3_sub(in, verts[i].p, verts[n[0]].p);
            vec3_sub(on, verts[n[1]].p, verts[i].p);
            const float l = vec3_len(in) * vec3_len(on);
            if (l > ZeroLength && vec3_mul_inner(in, on) >= FoldCornerCos * l) {
                moves.insert(i);
            }
        }
        for (int pass = 0; pass < 2 * FoldSmoothPairs; pass++) {
            const float toward = pass % 2 == 0 ? FoldSmoothShrink : FoldSmoothInflate;
            auto was = at;
            for (int i : moves) {
                const std::vector<int>& n = next[i];
                for (int c = 0; c < 3; c++) {
                    const float middle = 0.5f * (was[n[0]][c] + was[n[1]][c]);
                    at[i][c] = was[i][c] + toward * (middle - was[i][c]);
                }
            }
        }
        for (auto [a, b] : lineEdges) {
            if (!keep.count(a)) {
                continue;
            }
            for (int i : {a, b}) {
                const std::array<float, 3>& q = at[i];
                out.lines.insert(out.lines.end(), {q[0], q[1], q[2], 0.f, 0.f, 0.f, LineFlag});
            }
        }
    }

private:
    Verts& verts;
    Out& out;
    NormalOf normalOf;
    ForEachFace forEachFace;
    std::unordered_set<uint64_t> lineSeen;
    std::vector<std::pair<int, int>> lineEdges;
};

// A quad across an edge, as the joining of flat areas sees it.
struct FlatQuad
{
    bool flat;
    bool used;
    bool stock;
    float sign;    // 1 facing toward +d, -1 toward -d
    float height;  // position along d
};

// Flat areas: quads facing straight along an axis at one height and of one color are joined into
// rectangles, drawn as a fan from an inner vertex to every border vertex, so they meet the quads
// around them without gaps. Layer joins the n by n quads along d of one layer: quadAt(i, j, q)
// gives a quad's corners (false if none), cellAt(ca, cb) a cell's vertex (the cell before node 0
// is -1), and joined(i, j) marks a quad as drawn.
template<typename Verts, typename NormalOf, typename Triangle>
class FlatJoiner
{
public:
    FlatJoiner(const Verts& verts, float tolerance, NormalOf& normalOf, Triangle& triangle)
        : verts(verts)
        , tolerance(tolerance)
        , normalOf(normalOf)
        , triangle(triangle)
    {}

    template<typename QuadAt, typename CellAt, typename Joined>
    void Layer(int d, int n, QuadAt&& quadAt, CellAt&& cellAt, Joined&& joined)
    {
        quads.resize((size_t)n * n);
        bool any = false;
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < n; i++) {
                FlatQuad& fq = quads[(size_t)j * n + i];
                fq = {};
                int q[4];
                if (!quadAt(i, j, q)) {
                    continue;
                }
                float fn[3];
                triangleNormal(verts[q[0]].p, verts[q[1]].p, verts[q[2]].p, fn);
                fq.sign = fn[d] > 0 ? 1.f : -1.f;
                fq.height = verts[q[0]].p[d];
                fq.stock = verts[q[0]].stock;
                fq.flat = true;
                for (int m = 0; m < 4 && fq.flat; m++) {
                    const float* nrm = normalOf(q[m]);
                    const CellVertex& v = verts[q[m]];
                    fq.flat = nrm[d] * fq.sign >= FlatCos
                        && std::fabs(v.p[d] - fq.height) <= tolerance && v.stock == fq.stock;
                }
                any = any || fq.flat;
            }
        }
        if (!any) {
            return;
        }
        auto joins = [&](const FlatQuad& first, int i, int j) {
            const FlatQuad& fq = quads[(size_t)j * n + i];
            return fq.flat && !fq.used && fq.sign == first.sign && fq.stock == first.stock
                && std::fabs(fq.height - first.height) <= tolerance;
        };
        for (int j0 = 0; j0 < n; j0++) {
            for (int i0 = 0; i0 < n; i0++) {
                const FlatQuad first = quads[(size_t)j0 * n + i0];
                if (!first.flat || first.used) {
                    continue;
                }
                // the longest run along a, then as many rows along b as long
                int i1 = i0 + 1;
                while (i1 < n && joins(first, i1, j0)) {
                    i1++;
                }
                int j1 = j0 + 1;
                for (; j1 < n; j1++) {
                    int i = i0;
                    while (i < i1 && joins(first, i, j1)) {
                        i++;
                    }
                    if (i < i1) {
                        break;
                    }
                }
                // The fan has 2 (w + h) triangles, the quads two each; this also leaves a vertex
                // strictly inside.
                const int w = i1 - i0;
                const int h = j1 - j0;
                if (w * h <= w + h) {
                    continue;
                }
                // The border's cells, counterclockwise seen from +d, reversed facing -d; they run
                // from one before the first node to the last node.
                const int ca0 = i0 - 1;
                const int ca1 = i1 - 1;
                const int cb0 = j0 - 1;
                const int cb1 = j1 - 1;
                ring.clear();
                for (int ca = ca0; ca < ca1; ca++) {
                    ring.push_back(cellAt(ca, cb0));
                }
                for (int cb = cb0; cb < cb1; cb++) {
                    ring.push_back(cellAt(ca1, cb));
                }
                for (int ca = ca1; ca > ca0; ca--) {
                    ring.push_back(cellAt(ca, cb1));
                }
                for (int cb = cb1; cb > cb0; cb--) {
                    ring.push_back(cellAt(ca0, cb));
                }
                if (first.sign < 0) {
                    std::reverse(ring.begin(), ring.end());
                }
                const int center = cellAt((ca0 + ca1) / 2, (cb0 + cb1) / 2);
                // every fan triangle must face the rectangle's way, or it stays quads
                bool fans = center >= 0;
                for (size_t k = 0; fans && k < ring.size(); k++) {
                    const int r0 = ring[k];
                    const int r1 = ring[(k + 1) % ring.size()];
                    float fn[3] = {0, 0, 0};
                    if (r0 >= 0 && r1 >= 0) {
                        triangleNormal(verts[center].p, verts[r0].p, verts[r1].p, fn);
                    }
                    fans = fn[d] * first.sign > 0;
                }
                if (!fans) {
                    continue;
                }
                for (size_t k = 0; k < ring.size(); k++) {
                    triangle(center, ring[k], ring[(k + 1) % ring.size()]);
                }
                for (int j = j0; j < j1; j++) {
                    for (int i = i0; i < i1; i++) {
                        quads[(size_t)j * n + i].used = true;
                        joined(i, j);
                    }
                }
            }
        }
    }

private:
    const Verts& verts;
    float tolerance;  // how far apart along d flat quads may lie
    NormalOf& normalOf;
    Triangle& triangle;
    std::vector<FlatQuad> quads;
    std::vector<int> ring;
};

// The coordinates of number i in a box of size items per axis, X fastest.
void indexCoords(int i, const int size[3], int c[3])
{
    c[0] = i % size[0];
    c[1] = (i / size[0]) % size[1];
    c[2] = i / (size[0] * size[1]);
}

// the side of a cell of this level, in fine units
int cellUnits(int level)
{
    return level >= 0 ? Fine >> level : Fine << -level;
}

// cells per side of a block, or of a tile, at this level
int cellsAcross(int cells, int level)
{
    return level >= 0 ? cells << level : cells >> -level;
}

// the coarsest level whose lattice holds this coordinate, in fine units
int levelOf(int x)
{
    return x % 8 == 0 ? 0 : x % 4 == 0 ? 1 : x % 2 == 0 ? 2 : 3;
}

int floorDiv(int a, int b)
{
    return a >= 0 ? a / b : -((-a + b - 1) / b);
}

// Keys for a lattice edge along d and for a cell: level (from LevelBase up) and lowest corner in
// fine units, 19 bits each.
constexpr int LevelBase = 4;

uint64_t edgeKey(int d, int level, const int x[3])
{
    return ((uint64_t)d << 60) | ((uint64_t)(level + LevelBase) << 57)
        | ((uint64_t)(uint32_t)x[0] << 38) | ((uint64_t)(uint32_t)x[1] << 19)
        | (uint64_t)(uint32_t)x[2];
}

void fromEdgeKey(uint64_t key, int& d, int& level, int x[3])
{
    d = (int)(key >> 60);
    level = (int)((key >> 57) & 7) - LevelBase;
    x[0] = (int)((key >> 38) & 0x7ffff);
    x[1] = (int)((key >> 19) & 0x7ffff);
    x[2] = (int)(key & 0x7ffff);
}

uint64_t cellKey(int level, const int x[3])
{
    return edgeKey(0, level, x);
}

// An edge or cell key to int map, open addressed: a unit looks up thousands of each per
// millisecond, and std::unordered_map spends most of that in allocation and pointer chasing.
class KeyMap
{
public:
    // the value stored under key, or nullptr
    const int* Find(uint64_t key) const
    {
        if (key == Empty) {
            return hasEmptyKey ? &emptyKeyValue : nullptr;
        }
        if (keys.empty()) {
            return nullptr;
        }
        for (size_t i = slot(key);; i = (i + 1) & mask) {
            if (keys[i] == key) {
                return &values[i];
            }
            if (keys[i] == Empty) {
                return nullptr;
            }
        }
    }
    // Stores value under key, which is not yet stored.
    void Insert(uint64_t key, int value)
    {
        if (key == Empty) {
            hasEmptyKey = true;
            emptyKeyValue = value;
            return;
        }
        if (2 * (count + 1) > keys.size()) {
            grow();
        }
        size_t i = slot(key);
        while (keys[i] != Empty) {
            i = (i + 1) & mask;
        }
        keys[i] = key;
        values[i] = value;
        count++;
    }

private:
    static constexpr uint64_t Empty = ~(uint64_t)0;

    size_t slot(uint64_t key) const
    {
        // the SplitMix64 finalizer spreads the packed coordinates over the table
        key = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL;
        key = (key ^ (key >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(key ^ (key >> 31)) & mask;
    }
    void grow()
    {
        std::vector<uint64_t> oldKeys = std::move(keys);
        std::vector<int> oldValues = std::move(values);
        const size_t size = std::max<size_t>(1024, 2 * oldKeys.size());
        keys.assign(size, Empty);
        values.assign(size, 0);
        mask = size - 1;
        count = 0;
        for (size_t i = 0; i < oldKeys.size(); i++) {
            if (oldKeys[i] != Empty) {
                Insert(oldKeys[i], oldValues[i]);
            }
        }
    }

    std::vector<uint64_t> keys;
    std::vector<int> values;
    size_t mask = 0;
    size_t count = 0;
    bool hasEmptyKey = false;
    int emptyKeyValue = 0;
};

}  // namespace

// What a unit's mesh is built from: node signs, edge crossings and cell vertices, each worked out
// once when needed. Cells near a border come out the same in both units, read from the same rays.
class DexelMesher::Context
{
public:
    Context(const DexelMesher& mesher, const std::vector<Grid>& grids)
        : m(mesher)
        , grids(grids)
    {}

    // a cell: its level, lowest corner in fine units, and block
    struct Cell
    {
        int level = 0;
        int x[3] = {0, 0, 0};
        int block = -1;
    };
    // a cell's vertex, with what it takes to find the faces around it
    struct Vertex: CellVertex
    {
        std::vector<uint64_t> edges;  // the crossed edges around its cell, for its faces
        std::vector<float> faces;     // the normals of the faces around it, 3 floats each
    };

    const DexelMesher& m;
    const std::vector<Grid>& grids;
    std::vector<Hermite> hermites;
    std::vector<Vertex> verts;

    float Position(int c, int x) const
    {
        return m.mOrigin[c] + ((float)x * (1.f / Fine) + 0.5f) * m.mRes;
    }

    // The ray along d through lattice point (xa, xb), and its index in its grid. Level 0 points
    // read the stock's grid, finer ones the first fine-enough patch around them in a fixed order,
    // so every unit reads the same ray.
    const Grid* RayAt(int d, int xa, int xb, size_t& ray) const
    {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        if (xa < 0 || xb < 0) {
            return nullptr;
        }
        const int level = std::max(levelOf(xa), levelOf(xb));
        if (level == 0) {
            const Grid& g = grids[d];
            const int u = xa / Fine;
            const int v = xb / Fine;
            if (u >= g.w || v >= g.h) {
                return nullptr;
            }
            ray = (size_t)v * g.w + u;
            return &g;
        }
        const std::vector<int>& patches = m.mPatchAt[d];
        if (patches.empty()) {
            return nullptr;
        }
        for (int k = 0; k < 4; k++) {
            // the column holding the point, then those it borders on its low sides
            if (((k & 1) && xa % BlockUnits != 0) || ((k & 2) && xb % BlockUnits != 0)) {
                continue;
            }
            const int ca = xa / BlockUnits - (k & 1);
            const int cb = xb / BlockUnits - (k >> 1);
            if (ca < 0 || cb < 0 || ca >= m.mBlocks[a] || cb >= m.mBlocks[b]) {
                continue;
            }
            const int i = patches[(size_t)cb * m.mBlocks[a] + ca];
            if (i < 0 || grids[i].level < level) {
                continue;
            }
            const Grid& g = grids[i];
            const int step = cellUnits(g.level);
            const int u = (xa - ca * BlockUnits) / step;
            const int v = (xb - cb * BlockUnits) / step;
            ray = (size_t)v * g.w + u;
            return &g;
        }
        return nullptr;
    }

    // 1 inside, 0 outside, LostVote more: the ray along d through x lost detail (see rayVotes)
    int RayVote(int d, const int x[3]) const
    {
        size_t ray = 0;
        const Grid* g = RayAt(d, x[(d + 1) % 3], x[(d + 2) % 3], ray);
        if (!g) {
            return 0;
        }
        const float t = Position(d, x[d]);
        unsigned char vote = 0;
        rayVotes(*g, ray, &t, 1, &vote, 1);
        return vote;
    }

    // The node signs of a block, at its level, worked out when first asked for (all at once for
    // the unit's own blocks, by FillBlock).
    struct BlockNodes
    {
        int origin[3] = {0, 0, 0};
        int step = Fine;
        int n = 0;  // nodes per side
        std::vector<signed char> sign;
    };
    std::unordered_map<int, BlockNodes> blockNodes;
    // the block last looked up (elements of an unordered_map stay put)
    int lastBlock = -1;
    BlockNodes* lastNodes = nullptr;

    BlockNodes& NodesOf(int block)
    {
        if (block == lastBlock) {
            return *lastNodes;
        }
        auto it = blockNodes.find(block);
        if (it == blockNodes.end()) {
            BlockNodes nodes;
            int c[3];
            indexCoords(block, m.mBlocks, c);
            nodes.step = cellUnits(m.mLevel[block]);
            nodes.n = BlockUnits / nodes.step + 1;
            for (int k = 0; k < 3; k++) {
                nodes.origin[k] = c[k] * BlockUnits;
            }
            nodes.sign.assign((size_t)nodes.n * nodes.n * nodes.n, -1);
            it = blockNodes.emplace(block, std::move(nodes)).first;
        }
        lastBlock = block;
        lastNodes = &it->second;
        return it->second;
    }

    // Works out the signs of n nodes per side from origin, step apart, X fastest, finding each ray
    // once rather than once per node: the same votes as NodeInside, so the same signs. Coarser
    // than level 0, returns whether the nodes miss a wall (see missesWall), past the first and
    // last inner nodes on each side.
    bool NodeSigns(const int origin[3], int step, int n, std::vector<signed char>& sign, int inner = 0) const
    {
        std::vector<unsigned char> votes[3];
        std::vector<float> at(n);
        bool thin = false;
        const int last = n - 1 - inner;
        for (int d = 0; d < 3; d++) {
            const int a = (d + 1) % 3;
            const int b = (d + 2) % 3;
            votes[d].assign((size_t)n * n * n, 0);
            for (int k = 0; k < n; k++) {
                at[k] = Position(d, origin[d] + k * step);
            }
            const size_t along = d == 0 ? 1 : d == 1 ? (size_t)n : (size_t)n * n;
            int l[3];
            for (l[b] = 0; l[b] < n; l[b]++) {
                for (l[a] = 0; l[a] < n; l[a]++) {
                    size_t ray = 0;
                    const Grid* g = RayAt(d, origin[a] + l[a] * step, origin[b] + l[b] * step, ray);
                    if (!g) {
                        continue;
                    }
                    l[d] = 0;
                    rayVotes(*g, ray, at.data(), n, &votes[d][((size_t)l[2] * n + l[1]) * n + l[0]], along);
                    if (step > Fine && !thin && l[a] >= inner && l[a] <= last && l[b] >= inner
                        && l[b] <= last) {
                        const float spacing = m.mRes * (float)step / Fine;
                        thin = missesWall(*g, ray, d, at.data(), inner, last, spacing, Position(d, 0), m.mRes);
                    }
                }
            }
        }
        for (size_t i = 0; i < sign.size(); i++) {
            sign[i] = voteInside(votes[2][i], votes[0][i], votes[1][i]) ? 1 : 0;
        }
        return thin;
    }

    // Works out every node sign of a block at once. Returns whether they miss a wall.
    bool FillBlock(int block)
    {
        BlockNodes& nodes = NodesOf(block);
        return NodeSigns(nodes.origin, nodes.step, nodes.n, nodes.sign);
    }

    // Whether the nodes at l and the next along d, on the lattice of the block of nodes, filled
    // by FillBlock, lie on opposite sides of the surface.
    static bool Crossed(const BlockNodes& nodes, int d, const int l[3])
    {
        const int n = nodes.n;
        const size_t i = ((size_t)l[2] * n + l[1]) * n + l[0];
        const size_t along = d == 0 ? 1 : d == 1 ? (size_t)n : (size_t)n * n;
        return nodes.sign[i] != nodes.sign[i + along];
    }

    // Whether the node at x is inside, x on the lattice of block's level.
    bool NodeInside(int block, const int x[3])
    {
        BlockNodes& nodes = NodesOf(block);
        int l[3];
        for (int k = 0; k < 3; k++) {
            l[k] = (x[k] - nodes.origin[k]) / nodes.step;
        }
        signed char& sign = nodes.sign[((size_t)l[2] * nodes.n + l[1]) * nodes.n + l[0]];
        if (sign < 0) {
            sign = voteInside(RayVote(2, x), RayVote(0, x), RayVote(1, x)) ? 1 : 0;
        }
        return sign == 1;
    }

    // The finest cell around h, in half fine units (odd, never on a block border); false outside.
    bool CellAt(const int h[3], Cell& cell) const
    {
        int c[3];
        for (int k = 0; k < 3; k++) {
            c[k] = floorDiv(h[k], 2 * BlockUnits);
            if (c[k] < 0 || c[k] >= m.mBlocks[k]) {
                return false;
            }
        }
        cell.block = m.BlockIndex(c[0], c[1], c[2]);
        cell.level = m.mLevel[cell.block];
        const int side = cellUnits(cell.level);
        for (int k = 0; k < 3; k++) {
            cell.x[k] = c[k] * BlockUnits + floorDiv(h[k] - 2 * BlockUnits * c[k], 2 * side) * side;
        }
        return true;
    }

    // The cells around the edge along d from x, units long: (-a, -b), (+a, -b), (+a, +b), (-a, +b).
    // finest is their finest level and owner the highest numbered block of it, which meshes the
    // edge. False if a cell is outside the blocks.
    bool AroundEdge(int d, const int x[3], int units, Cell cells[4], int& finest, int& owner) const
    {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        const int da[4] = {-1, 1, 1, -1};
        const int db[4] = {-1, -1, 1, 1};
        finest = MinLevel - 1;
        owner = -1;
        for (int k = 0; k < 4; k++) {
            int h[3];
            h[d] = 2 * x[d] + units;
            h[a] = 2 * x[a] + da[k];
            h[b] = 2 * x[b] + db[k];
            if (!CellAt(h, cells[k])) {
                return false;
            }
            if (cells[k].level > finest || (cells[k].level == finest && cells[k].block > owner)) {
                finest = cells[k].level;
                owner = cells[k].block;
            }
        }
        return true;
    }

    // The crossing on the edge along d from x at level, read through block: its index in hermites,
    // or -1 when both ends are on the same side.
    KeyMap edgeHermite;
    int EdgeHermite(int d, int level, const int x[3], int block)
    {
        const uint64_t key = edgeKey(d, level, x);
        if (const int* id = edgeHermite.Find(key)) {
            return *id;
        }
        int x1[3] = {x[0], x[1], x[2]};
        x1[d] += cellUnits(level);
        const bool in0 = NodeInside(block, x);
        const bool in1 = NodeInside(block, x1);
        int id = -1;
        if (in0 != in1) {
            id = (int)hermites.size();
            size_t ray = 0;
            const Grid* g = RayAt(d, x[(d + 1) % 3], x[(d + 2) % 3], ray);
            const float p0[3] = {Position(0, x[0]), Position(1, x[1]), Position(2, x[2])};
            hermites.push_back(crossing(g, ray, d, p0, Position(d, x1[d]), in0, m.mRes));
        }
        edgeHermite.Insert(key, id);
        return id;
    }

    // A cell's crossed edges, finer ones first: its twelve edges or the finer ones along them, plus
    // finer neighbors' edges across its faces. Calls fn(d, level, x, block) for each.
    template<typename Fn>
    void ForEachEdgeAround(const Cell& cell, Fn&& fn) const
    {
        const int side = cellUnits(cell.level);
        Cell around[4];
        for (int d = 0; d < 3; d++) {
            const int a = (d + 1) % 3;
            const int b = (d + 2) % 3;
            for (int j = 0; j < 2; j++) {
                for (int k = 0; k < 2; k++) {
                    int x[3] = {cell.x[0], cell.x[1], cell.x[2]};
                    x[a] += j * side;
                    x[b] += k * side;
                    int finest = cell.level;
                    int owner = cell.block;
                    if (!AroundEdge(d, x, side, around, finest, owner) || finest <= cell.level) {
                        fn(d, cell.level, x, cell.block);
                        continue;
                    }
                    const int sub = cellUnits(finest);
                    for (int t = 0; t < side / sub; t++) {
                        int xs[3] = {x[0], x[1], x[2]};
                        xs[d] += t * sub;
                        fn(d, finest, xs, owner);
                    }
                }
            }
        }
        for (int c = 0; c < 3; c++) {
            const int p = (c + 1) % 3;
            const int q = (c + 2) % 3;
            for (int end = 0; end < 2; end++) {
                // the cell across the face's middle
                int h[3];
                h[c] = 2 * (cell.x[c] + end * side) + (end ? 1 : -1);
                h[p] = 2 * cell.x[p] + side;
                h[q] = 2 * cell.x[q] + side;
                Cell next;
                if (!CellAt(h, next) || next.level <= cell.level) {
                    continue;
                }
                const int sub = cellUnits(next.level);
                const int n = side / sub;
                for (int j = 1; j < n; j++) {
                    for (int t = 0; t < n; t++) {
                        int x[3] = {cell.x[0], cell.x[1], cell.x[2]};
                        x[c] += end * side;
                        x[q] += j * sub;
                        x[p] += t * sub;
                        fn(p, next.level, x, next.block);
                        int y[3] = {cell.x[0], cell.x[1], cell.x[2]};
                        y[c] += end * side;
                        y[p] += j * sub;
                        y[q] += t * sub;
                        fn(q, next.level, y, next.block);
                    }
                }
            }
        }
    }

    // The vertex of a cell: the point that best fits the crossings around it.
    KeyMap cellVertex;
    // VertexOf's working lists, kept to save allocating them for every vertex
    std::vector<int> ids;
    std::vector<const Hermite*> all;
    std::vector<const Hermite*> real;
    int VertexOf(const Cell& cell)
    {
        const uint64_t key = cellKey(cell.level, cell.x);
        if (const int* index = cellVertex.Find(key)) {
            return *index;
        }
        ids.clear();
        std::vector<uint64_t> edges;
        ForEachEdgeAround(cell, [&](int d, int level, const int x[3], int block) {
            const int id = EdgeHermite(d, level, x, block);
            if (id >= 0) {
                ids.push_back(id);
                edges.push_back(edgeKey(d, level, x));
            }
        });
        all.clear();
        for (int id : ids) {
            all.push_back(&hermites[id]);
        }
        Vertex v;
        const int side = cellUnits(cell.level);
        float lo[3];
        float hi[3];
        for (int c = 0; c < 3; c++) {
            v.p[c] = Position(c, cell.x[c]) + 0.5f * side * m.mRes / Fine;  // when uncrossed
            lo[c] = Position(c, cell.x[c]);
            hi[c] = Position(c, cell.x[c] + side);
        }
        fitVertex(all, real, lo, hi, v);
        v.edges = std::move(edges);
        const int index = (int)verts.size();
        verts.push_back(std::move(v));
        cellVertex.Insert(key, index);
        return index;
    }

    // The quad across the crossed edge along d from x at level, wound to face out of the material,
    // dropping a corner where a bigger cell borders smaller ones. Returns 4, 3, or 0 corners.
    int Quad(int d, int level, const int x[3], int q[4])
    {
        // asked for each edge by the flat pass, by its corners' normals and by the drawing pass
        const uint64_t key = edgeKey(d, level, x);
        if (const int* at = edgeQuad.Find(key)) {
            const QuadCorners& corners = quads[*at];
            std::copy(corners.q, corners.q + 4, q);
            return corners.n;
        }
        QuadCorners corners;
        corners.n = MakeQuad(d, level, x, corners.q);
        std::copy(corners.q, corners.q + 4, q);
        edgeQuad.Insert(key, (int)quads.size());
        quads.push_back(corners);
        return corners.n;
    }
    struct QuadCorners
    {
        int n = 0;
        int q[4] = {0, 0, 0, 0};
    };
    KeyMap edgeQuad;
    std::vector<QuadCorners> quads;

    int MakeQuad(int d, int level, const int x[3], int q[4])
    {
        Cell cells[4];
        int finest = 0;
        int owner = 0;
        if (!AroundEdge(d, x, cellUnits(level), cells, finest, owner)) {
            return 0;
        }
        int ids[4];
        for (int k = 0; k < 4; k++) {
            ids[k] = VertexOf(cells[k]);
        }
        if (!NodeInside(owner, x)) {
            std::swap(ids[1], ids[3]);
        }
        int n = 0;
        for (int k = 0; k < 4; k++) {
            if (n == 0 || ids[k] != q[n - 1]) {
                q[n++] = ids[k];
            }
        }
        if (n > 1 && q[n - 1] == q[0]) {
            n--;
        }
        return n >= 3 ? n : 0;
    }

    // Calls fn for the triangles of the quad across the edge (see splitQuad).
    template<typename Fn>
    void QuadTriangles(int d, int level, const int x[3], Fn&& fn)
    {
        int q[4];
        const int n = Quad(d, level, x, q);
        if (n == 3) {
            fn(q[0], q[1], q[2]);
        }
        else if (n == 4) {
            splitQuad(verts, q, fn);
        }
    }

    // The faces around vertex i, from the quads across its cell's crossed edges, summed into f.
    void GatherFaces(int i)
    {
        std::vector<float> faces;
        float f[3] = {0, 0, 0};
        // by index: the quads may add vertices, moving verts
        for (size_t k = 0; k < verts[i].edges.size(); k++) {
            int d = 0;
            int level = 0;
            int x[3];
            fromEdgeKey(verts[i].edges[k], d, level, x);
            QuadTriangles(d, level, x, [&](int i0, int i1, int i2) {
                if (i0 != i && i1 != i && i2 != i) {
                    return;
                }
                float n[3];
                triangleNormal(verts[i0].p, verts[i1].p, verts[i2].p, n);
                vec3_add(f, f, n);
                faces.insert(faces.end(), {n[0], n[1], n[2]});
            });
        }
        Vertex& v = verts[i];
        vec3_dup(v.f, f);
        v.faces = std::move(faces);
    }

    // the normal of vertex i (see vertexNormal), from the faces around it
    const float* NormalOf(int i)
    {
        if (!verts[i].hasNormal) {
            GatherFaces(i);
        }
        return vertexNormal(verts[i]);
    }
};

DexelMesher::~DexelMesher()
{
    Free();
}

void DexelMesher::Setup(
    const vec3 origin,
    float res,
    const int dims[3],
    const std::vector<signed char>& levels,
    const std::vector<int> patches[3]
)
{
    Free();
    vec3_dup(mOrigin, origin);
    mRes = res;
    for (int c = 0; c < 3; c++) {
        mDims[c] = dims[c];
        mBlocks[c] = std::max(1, (dims[c] - 1 + Block - 1) / Block);
        mTiles[c] = (mBlocks[c] + TileBlocks - 1) / TileBlocks;
        mPatchAt[c] = patches[c];
    }
    const size_t blocks = (size_t)mBlocks[0] * mBlocks[1] * mBlocks[2];
    mRefine = levels;
    mRefine.resize(blocks, 0);
    mLevel = mRefine;
    mLod.assign(TileCount(), MaxLevel);
    mKeepFine.assign(TileCount(), 0);
    mCoarsest = 0;
    mDirtyFlag.assign(TileCount() + blocks, 0);
    mStageFlag.assign(TileCount() + blocks, 0);
}

void DexelMesher::Free()
{
    for (auto* meshes : {&mMeshes, &mStaged}) {
        for (auto& [key, mesh] : *meshes) {
            GLDELETE_BUFFER(mesh.vbo);
            GLDELETE_BUFFER(mesh.ibo);
            GLDELETE_BUFFER(mesh.lineVbo);
        }
        meshes->clear();
    }
    mStagePending = 0;
    mDirty.clear();
    std::fill(mDirtyFlag.begin(), mDirtyFlag.end(), 0);
    std::fill(mStageFlag.begin(), mStageFlag.end(), 0);
}

int DexelMesher::BlockTile(const int c[3]) const
{
    return ((c[2] / TileBlocks) * mTiles[1] + c[1] / TileBlocks) * mTiles[0] + c[0] / TileBlocks;
}

int DexelMesher::UnitOf(int block) const
{
    if (mLevel[block] > 0) {
        return TileCount() + block;
    }
    int c[3];
    indexCoords(block, mBlocks, c);
    return BlockTile(c);
}

void DexelMesher::TileRange(int key, int lo[3], int hi[3]) const
{
    indexCoords(key, mTiles, lo);
    for (int c = 0; c < 3; c++) {
        lo[c] *= TileBlocks;
        hi[c] = std::min(mBlocks[c], lo[c] + TileBlocks);
    }
}

void DexelMesher::MarkUnit(int key)
{
    if (!mDirtyFlag[key]) {
        mDirtyFlag[key] = 1;
        mDirty.push_back(key);
        mStagePending += mStageFlag[key];
    }
}

void DexelMesher::StageUnit(int key)
{
    if (!mStageFlag[key]) {
        mStageFlag[key] = 1;
        mStagePending += mDirtyFlag[key];
    }
    MarkUnit(key);
}

bool DexelMesher::TileInView(const int tc[3], const mat4x4 clip) const
{
    // outside when all eight corners of its box are beyond one side of the view
    int outside[6] = {0, 0, 0, 0, 0, 0};
    for (int k = 0; k < 8; k++) {
        vec4 corner = {0, 0, 0, 1};
        for (int c = 0; c < 3; c++) {
            const int cells = std::min((tc[c] + ((k >> c) & 1)) * Tile, mDims[c] - 1);
            corner[c] = mOrigin[c] + (0.5f + (float)cells) * mRes;
        }
        vec4 at;
        mat4x4_mul_vec4(at, clip, corner);
        for (int c = 0; c < 3; c++) {
            outside[2 * c] += at[c] < -at[3] ? 1 : 0;
            outside[2 * c + 1] += at[c] > at[3] ? 1 : 0;
        }
    }
    return std::find(std::begin(outside), std::end(outside), 8) == std::end(outside);
}

void DexelMesher::SetView(const mat4x4 view, const mat4x4 projection, int viewportHeight, bool playing)
{
    if (mLod.empty() || viewportHeight <= 0) {
        return;
    }
    // pixels per mm at a point: projection scale over depth (1 in orthographic), times view scale
    mat4x4 clip;
    mat4x4_mul(clip, projection, view);
    const float pixelsPerUnit = 0.5f * (float)viewportHeight * projection[1][1] * vec3_len(view[0]);
    std::vector<int> changed;
    for (int t = 0; t < TileCount(); t++) {
        int tc[3];
        indexCoords(t, mTiles, tc);
        vec4 center = {0, 0, 0, 1};
        for (int c = 0; c < 3; c++) {
            const float cells
                = std::min((tc[c] + 0.5f) * Tile, 0.5f * (float)(tc[c] * Tile + mDims[c] - 1));
            center[c] = mOrigin[c] + (0.5f + cells) * mRes;
        }
        vec4 at;
        mat4x4_mul_vec4(at, clip, center);
        const float w = std::max(std::fabs(at[3]), 1e-6f);
        const float cellPixels = mRes * pixelsPerUnit / w;
        float wanted = std::log2(
            std::max(cellPixels, 1e-6f) / (playing ? LodCellPixelsPlaying : LodCellPixels)
        );
        // out of view while playing: left as it is, as meshing it again would show nothing
        if (playing && !TileInView(tc, clip)) {
            continue;
        }
        const int lod = mLod[t];
        if (wanted >= lod - LodSlack && wanted < lod + 1 + LodSlack) {
            continue;
        }
        const int coarsest = mKeepFine[t] ? 0 : (int)MinLevel;
        const int now = std::clamp((int)std::floor(wanted), coarsest, (int)MaxLevel);
        if (now != lod) {
            SetTileLod(t, now, changed);
        }
    }
    Relevel(changed);
}

void DexelMesher::SetTileLod(int t, int lod, std::vector<int>& changed)
{
    mLod[t] = (signed char)lod;
    int lo[3];
    int hi[3];
    TileRange(t, lo, hi);
    for (int z = lo[2]; z < hi[2]; z++) {
        for (int y = lo[1]; y < hi[1]; y++) {
            for (int x = lo[0]; x < hi[0]; x++) {
                const int block = BlockIndex(x, y, z);
                if (std::min<int>(mRefine[block], lod) != mLevel[block]) {
                    changed.push_back(block);
                }
            }
        }
    }
}

void DexelMesher::Relevel(const std::vector<int>& changed)
{
    if (changed.empty()) {
        return;
    }
    // The units the changed blocks were and are now in, and their neighbors', which take in finer
    // edges.
    for (int block : changed) {
        StageUnit(UnitOf(block));
    }
    for (int block : changed) {
        int c[3];
        indexCoords(block, mBlocks, c);
        mLevel[block] = (signed char)std::min<int>(mRefine[block], mLod[BlockTile(c)]);
    }
    for (int block : changed) {
        int c[3];
        indexCoords(block, mBlocks, c);
        for (int z = std::max(0, c[2] - 1); z <= std::min(mBlocks[2] - 1, c[2] + 1); z++) {
            for (int y = std::max(0, c[1] - 1); y <= std::min(mBlocks[1] - 1, c[1] + 1); y++) {
                for (int x = std::max(0, c[0] - 1); x <= std::min(mBlocks[0] - 1, c[0] + 1); x++) {
                    StageUnit(UnitOf(BlockIndex(x, y, z)));
                }
            }
        }
    }
    mCoarsest = std::min<int>(0, *std::min_element(mLevel.begin(), mLevel.end()));
}

void DexelMesher::MarkDirty(const vec3 lo, const vec3 hi)
{
    // the blocks within DirtyCells cells of the change, at the coarsest level meshed
    int b0[3];
    int b1[3];
    for (int c = 0; c < 3; c++) {
        const float start = mOrigin[c] + 0.5f * mRes;  // the first node, where block 0 starts
        const float margin = DirtyCells * mRes * (float)cellUnits(mCoarsest) / Fine;
        b0[c] = std::clamp((int)std::floor((lo[c] - margin - start) / (Block * mRes)), 0, mBlocks[c] - 1);
        b1[c] = std::clamp((int)std::floor((hi[c] + margin - start) / (Block * mRes)), 0, mBlocks[c] - 1);
    }
    for (int z = b0[2]; z <= b1[2]; z++) {
        for (int y = b0[1]; y <= b1[1]; y++) {
            for (int x = b0[0]; x <= b1[0]; x++) {
                MarkUnit(UnitOf(BlockIndex(x, y, z)));
            }
        }
    }
}

void DexelMesher::MarkAllDirty()
{
    for (int block = 0; block < (int)mLevel.size(); block++) {
        MarkUnit(UnitOf(block));
    }
}

bool DexelMesher::IsUniformTile(int key, int& level) const
{
    // the tile's blocks and the ring of blocks around it all at one level, 0 or coarser
    int lo[3];
    int hi[3];
    TileRange(key, lo, hi);
    for (int c = 0; c < 3; c++) {
        lo[c] = std::max(0, lo[c] - 1);
        hi[c] = std::min(mBlocks[c] - 1, hi[c]);
    }
    level = mLevel[BlockIndex(lo[0], lo[1], lo[2])];
    if (level > 0) {
        return false;
    }
    for (int z = lo[2]; z <= hi[2]; z++) {
        for (int y = lo[1]; y <= hi[1]; y++) {
            for (int x = lo[0]; x <= hi[0]; x++) {
                if (mLevel[BlockIndex(x, y, z)] != level) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool DexelMesher::IsUniformBlock(int block) const
{
    // a finer block meshed as its own unit, and the ring of blocks around it all at its level
    if (block >= (int)mLevel.size() || mLevel[block] <= 0 || UnitOf(block) != TileCount() + block) {
        return false;
    }
    int c[3];
    indexCoords(block, mBlocks, c);
    for (int z = std::max(0, c[2] - 1); z <= std::min(mBlocks[2] - 1, c[2] + 1); z++) {
        for (int y = std::max(0, c[1] - 1); y <= std::min(mBlocks[1] - 1, c[1] + 1); y++) {
            for (int x = std::max(0, c[0] - 1); x <= std::min(mBlocks[0] - 1, c[0] + 1); x++) {
                if (mLevel[BlockIndex(x, y, z)] != mLevel[block]) {
                    return false;
                }
            }
        }
    }
    return true;
}

void DexelMesher::BuildUnit(int key, const std::vector<Grid>& grids, Built& out) const
{
    out.key = key;
    out.verts.clear();
    out.indices.clear();
    out.lines.clear();
    out.thin = false;
    int uniform = 0;
    if (key < TileCount() && IsUniformTile(key, uniform)) {
        int t[3];
        indexCoords(key, mTiles, t);
        const int across = cellsAcross(Tile, uniform);
        const int first[3] = {t[0] * across, t[1] * across, t[2] * across};
        BuildUniform(first, across, uniform, grids, out);
        return;
    }
    if (key >= TileCount() && IsUniformBlock(key - TileCount())) {
        const int block = key - TileCount();
        int c[3];
        indexCoords(block, mBlocks, c);
        const int across = cellsAcross(Block, mLevel[block]);
        const int first[3] = {c[0] * across, c[1] * across, c[2] * across};
        BuildUniform(first, across, mLevel[block], grids, out);
        return;
    }

    // the unit's blocks, level and lattice: n cells per side, side fine units each, from origin
    std::vector<int> blocks;
    int origin[3];
    int level = 0;
    int n = 0;
    if (key < TileCount()) {
        int lo[3];
        int hi[3];
        TileRange(key, lo, hi);
        for (int z = lo[2]; z < hi[2]; z++) {
            for (int y = lo[1]; y < hi[1]; y++) {
                for (int x = lo[0]; x < hi[0]; x++) {
                    if (UnitOf(BlockIndex(x, y, z)) == key) {
                        blocks.push_back(BlockIndex(x, y, z));
                    }
                }
            }
        }
        for (int c = 0; c < 3; c++) {
            origin[c] = lo[c] * BlockUnits;
        }
        level = std::min(0, (int)mLod[key]);
        n = cellsAcross(Tile, level);
    }
    else {
        const int block = key - TileCount();
        if (block < (int)mLevel.size() && UnitOf(block) == key) {
            blocks.push_back(block);
            level = mLevel[block];
            int c[3];
            indexCoords(block, mBlocks, c);
            for (int k = 0; k < 3; k++) {
                origin[k] = c[k] * BlockUnits;
            }
            n = cellsAcross(Block, level);
        }
    }
    if (blocks.empty()) {
        return;
    }
    const int side = cellUnits(level);

    Context ctx(*this, grids);
    for (int block : blocks) {
        if (ctx.FillBlock(block)) {
            out.thin = true;
        }
    }
    using Cell = Context::Cell;
    auto& verts = ctx.verts;
    auto normalOf = [&](int i) {
        return ctx.NormalOf(i);
    };
    MeshWriter triangle(verts, out, normalOf, [&](int i, auto&& fn) {
        // the faces gathered first, as a sharp vertex's normal may not be yet; gathering can add
        // vertices, moving verts
        ctx.NormalOf(i);
        const std::vector<float>& faces = verts[i].faces;
        for (size_t k = 0; k + 2 < faces.size(); k += 3) {
            fn(&faces[k]);
        }
    });

    // Whether the unit meshes the edge along d from x: crossed, an edge of the smallest cells
    // around it, and owned by a block in this unit. allLevel tells whether those cells share the
    // block's level.
    auto meshes = [&](int block, int d, const int x[3], bool& allLevel) {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        const int blockLevel = mLevel[block];
        const int units = cellUnits(blockLevel);
        int x1[3] = {x[0], x[1], x[2]};
        x1[d] += units;
        if (ctx.NodeInside(block, x) == ctx.NodeInside(block, x1)) {
            return false;
        }
        allLevel = true;
        if (x[a] % BlockUnits != 0 && x[b] % BlockUnits != 0) {
            return true;
        }
        Cell cells[4];
        int finest = 0;
        int owner = 0;
        if (!ctx.AroundEdge(d, x, units, cells, finest, owner)) {
            return false;
        }
        for (const Cell& cell : cells) {
            allLevel = allLevel && cell.level == blockLevel;
        }
        return finest == blockLevel && owner == block;
    };

    // joined[(d * n + layer) * n * n + j * n + i]: that quad is drawn in a flat rectangle
    std::vector<unsigned char> joined;
    auto joinedAt = [&](int d, const int x[3]) -> unsigned char* {
        if (joined.empty()) {
            return nullptr;
        }
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        const int layer = (x[d] - origin[d]) / side;
        const int i = (x[a] - origin[a]) / side;
        const int j = (x[b] - origin[b]) / side;
        if (layer < 0 || layer >= n || i < 0 || i >= n || j < 0 || j >= n) {
            return nullptr;
        }
        return &joined[(((size_t)d * n + layer) * n + j) * n + i];
    };
    auto blockOf = [&](const int x[3]) {
        return BlockIndex(x[0] / BlockUnits, x[1] / BlockUnits, x[2] / BlockUnits);
    };

    // A block unit's node signs, its lattice the unit's, to pass over uncrossed edges quickly.
    const Context::BlockNodes* own = key >= TileCount() ? &ctx.NodesOf(blocks[0]) : nullptr;

    // Flat areas (see FlatJoiner), only among cells of the unit's level.
    FlatJoiner joiner(verts, FlatHeight * mRes * (float)cellUnits(level) / Fine, normalOf, triangle);
    for (int d = 0; d < 3; d++) {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        for (int layer = 0; layer < n; layer++) {
            auto nodeOf = [&](int i, int j, int x[3]) {
                x[d] = origin[d] + layer * side;
                x[a] = origin[a] + i * side;
                x[b] = origin[b] + j * side;
            };
            auto quadAt = [&](int i, int j, int q[4]) {
                if (own) {
                    int l[3];
                    l[d] = layer;
                    l[a] = i;
                    l[b] = j;
                    if (!Context::Crossed(*own, d, l)) {
                        return false;
                    }
                }
                int x[3];
                nodeOf(i, j, x);
                const int block = blockOf(x);
                bool allLevel = false;
                return x[0] < mBlocks[0] * BlockUnits && x[1] < mBlocks[1] * BlockUnits
                    && x[2] < mBlocks[2] * BlockUnits && UnitOf(block) == key
                    && mLevel[block] == level && meshes(block, d, x, allLevel) && allLevel
                    && ctx.Quad(d, level, x, q) == 4;
            };
            auto cellAt = [&](int ca, int cb) {
                Cell cell;
                cell.level = level;
                nodeOf(ca, cb, cell.x);
                cell.block = blockOf(cell.x);
                return ctx.VertexOf(cell);
            };
            auto markJoined = [&](int i, int j) {
                if (joined.empty()) {
                    joined.assign((size_t)3 * n * n * n, 0);
                }
                int x[3];
                nodeOf(i, j, x);
                *joinedAt(d, x) = 1;
            };
            joiner.Layer(d, n, quadAt, cellAt, markJoined);
        }
    }

    // The unit's quads: every crossed edge its blocks mesh, except the joined ones.
    for (int block : blocks) {
        const int blockLevel = mLevel[block];
        const int units = cellUnits(blockLevel);
        const int cells = cellsAcross(Block, blockLevel);
        int o[3];
        indexCoords(block, mBlocks, o);
        for (int& c : o) {
            c *= BlockUnits;
        }
        const Context::BlockNodes& nodes = ctx.NodesOf(block);
        for (int d = 0; d < 3; d++) {
            const int a = (d + 1) % 3;
            const int b = (d + 2) % 3;
            int l[3];
            for (l[b] = 0; l[b] <= cells; l[b]++) {
                for (l[a] = 0; l[a] <= cells; l[a]++) {
                    for (l[d] = 0; l[d] < cells; l[d]++) {
                        if (!Context::Crossed(nodes, d, l)) {
                            continue;
                        }
                        const int x[3]
                            = {o[0] + l[0] * units, o[1] + l[1] * units, o[2] + l[2] * units};
                        bool allLevel = false;
                        if (!meshes(block, d, x, allLevel)) {
                            continue;
                        }
                        const unsigned char* isJoined = joinedAt(d, x);
                        if (isJoined && *isJoined) {
                            continue;
                        }
                        ctx.QuadTriangles(d, blockLevel, x, triangle);
                    }
                }
            }
        }
    }
    triangle.Lines();
}

void DexelMesher::BuildUniform(
    const int first[3],
    int across,
    int level,
    const std::vector<Grid>& grids,
    Built& out
) const
{
    // A tile or block meshed at one level, with its neighbors: the same cells and edges as
    // BuildUnit, so they meet without gaps, but with arrays instead of lookups. Its lattice is
    // the level's, its nodes plus Margin on each side.
    const int units = cellUnits(level);
    const int Nodes = across + 2 * Margin;
    const int Cells = Nodes - 1;

    // global node index of the unit's local node 0
    const int base[3] = {first[0] - Margin, first[1] - Margin, first[2] - Margin};
    // position of global node n along axis c, as Context::Position places it
    auto nodeAt = [&](int c, int n) {
        return mOrigin[c] + ((float)(n * units) * (1.f / Fine) + 0.5f) * mRes;
    };
    auto nidx = [Nodes](int l0, int l1, int l2) {
        return (l2 * Nodes + l1) * Nodes + l0;
    };
    // the rays, read as BuildUnit reads them: the stock's grids, or the fine patches
    const Context rays(*this, grids);

    // Step 1: which nodes are inside the material (see voteInside).
    const int from[3] = {base[0] * units, base[1] * units, base[2] * units};
    std::vector<signed char> inside(Nodes * Nodes * Nodes, 0);
    out.thin = rays.NodeSigns(from, units, Nodes, inside, Margin);
    const int insideCount = (int)std::count(inside.begin(), inside.end(), 1);
    if (insideCount == 0 || insideCount == Nodes * Nodes * Nodes) {
        return;  // all outside or all inside: no surface in this tile
    }

    // Step 2: a crossing on every edge whose nodes differ, from the edge's ray. edgeId[d][node]:
    // the crossing on the edge from node along d, or -1; edges[d]: those nodes, in index order.
    // crossed[cell]: an edge of the cell is.
    std::vector<Hermite> hermites;
    std::vector<int> edgeId[3];
    std::vector<int> edges[3];
    std::vector<unsigned char> crossed(Cells * Cells * Cells, 0);
    for (int d = 0; d < 3; d++) {
        edgeId[d].assign(Nodes * Nodes * Nodes, -1);
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        // along each line of nodes, where the side changes
        const int along = d == 0 ? 1 : d == 1 ? Nodes : Nodes * Nodes;
        int l[3];
        for (l[b] = 0; l[b] < Nodes; l[b]++) {
            for (l[a] = 0; l[a] < Nodes; l[a]++) {
                l[d] = 0;
                const signed char* side = &inside[nidx(l[0], l[1], l[2])];
                for (int k = 0; k + 1 < Nodes; k++) {
                    if (side[k * along] != side[(k + 1) * along]) {
                        edges[d].push_back(nidx(l[0], l[1], l[2]) + k * along);
                    }
                }
            }
        }
        std::sort(edges[d].begin(), edges[d].end());
        for (const int i0 : edges[d]) {
            l[0] = i0 % Nodes;
            l[1] = i0 / Nodes % Nodes;
            l[2] = i0 / (Nodes * Nodes);
            const int gn[3] = {base[0] + l[0], base[1] + l[1], base[2] + l[2]};
            const float p0[3] = {nodeAt(0, gn[0]), nodeAt(1, gn[1]), nodeAt(2, gn[2])};
            size_t ray = 0;
            const Grid* g = rays.RayAt(d, gn[a] * units, gn[b] * units, ray);
            edgeId[d][i0] = (int)hermites.size();
            hermites.push_back(crossing(g, ray, d, p0, nodeAt(d, gn[d] + 1), inside[i0], mRes));
            // the four cells around the edge
            for (int j = -1; j <= 0; j++) {
                for (int k = -1; k <= 0; k++) {
                    int c[3] = {l[0], l[1], l[2]};
                    c[a] += j;
                    c[b] += k;
                    if (c[a] >= 0 && c[a] < Cells && c[b] >= 0 && c[b] < Cells) {
                        crossed[(c[2] * Cells + c[1]) * Cells + c[0]] = 1;
                    }
                }
            }
        }
    }

    // Step 3: one vertex in every cell with a crossed edge.
    std::vector<CellVertex> verts;
    std::vector<int> cellVertex(Cells * Cells * Cells, -1);
    auto cidx = [Cells](int c0, int c1, int c2) {
        return (c2 * Cells + c1) * Cells + c0;
    };
    std::vector<const Hermite*> hs;
    std::vector<const Hermite*> real;
    hs.reserve(12);
    real.reserve(12);
    for (int c2 = 0; c2 < Cells; c2++) {
        for (int c1 = 0; c1 < Cells; c1++) {
            for (int c0 = 0; c0 < Cells; c0++) {
                if (!crossed[cidx(c0, c1, c2)]) {
                    continue;
                }
                hs.clear();
                for (int d = 0; d < 3; d++) {
                    const int a = (d + 1) % 3;
                    const int b = (d + 2) % 3;
                    for (int j = 0; j < 2; j++) {
                        for (int k = 0; k < 2; k++) {
                            int l[3] = {c0, c1, c2};
                            l[a] += j;
                            l[b] += k;
                            const int id = edgeId[d][nidx(l[0], l[1], l[2])];
                            if (id >= 0) {
                                hs.push_back(&hermites[id]);
                            }
                        }
                    }
                }
                if (hs.empty()) {
                    continue;
                }
                const int cg[3] = {base[0] + c0, base[1] + c1, base[2] + c2};
                const float lo[3] = {nodeAt(0, cg[0]), nodeAt(1, cg[1]), nodeAt(2, cg[2])};
                const float hi[3] = {nodeAt(0, cg[0] + 1), nodeAt(1, cg[1] + 1), nodeAt(2, cg[2] + 1)};
                CellVertex v;
                fitVertex(hs, real, lo, hi, v);
                cellVertex[cidx(c0, c1, c2)] = (int)verts.size();
                verts.push_back(v);
            }
        }
    }

    // The quad across the crossed edge at local node l along d, wound to face out of the material.
    // False if a cell has no vertex.
    auto quad = [&](int d, const int l[3], int q[4]) {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        const int da[4] = {-1, 0, 0, -1};
        const int db[4] = {-1, -1, 0, 0};
        for (int m = 0; m < 4; m++) {
            int c[3] = {l[0], l[1], l[2]};
            c[a] += da[m];
            c[b] += db[m];
            q[m] = cellVertex[cidx(c[0], c[1], c[2])];
            if (q[m] < 0) {
                return false;
            }
        }
        if (!inside[nidx(l[0], l[1], l[2])]) {
            std::swap(q[1], q[3]);
        }
        return true;
    };
    // joined[d][node]: that quad is drawn in a flat rectangle (Step 5)
    std::vector<unsigned char> joined[3];
    // Calls triangleFn for both triangles of each quad at local nodes [from, to), except joined.
    auto forEachQuadTriangle = [&](int from, int to, auto&& triangleFn) {
        for (int d = 0; d < 3; d++) {
            for (const int i : edges[d]) {
                const int l[3] = {i % Nodes, i / Nodes % Nodes, i / (Nodes * Nodes)};
                if (l[0] < from || l[0] >= to || l[1] < from || l[1] >= to || l[2] < from
                    || l[2] >= to) {
                    continue;
                }
                int q[4];
                if ((joined[d].empty() || !joined[d][i]) && quad(d, l, q)) {
                    splitQuad(verts, q, triangleFn);
                }
            }
        }
    };

    // Step 4: the faces around every vertex from all quads of the extended tile, so normals and
    // creases near the border match the neighbor's.
    struct Face
    {
        int v[3];
        float n[3];  // unnormalized, so its length weights by area
    };
    std::vector<Face> faces;
    forEachQuadTriangle(1, Cells, [&](int i0, int i1, int i2) {
        Face f {{i0, i1, i2}, {}};
        triangleNormal(verts[i0].p, verts[i1].p, verts[i2].p, f.n);
        for (int i : {i0, i1, i2}) {
            vec3_add(verts[i].f, verts[i].f, f.n);
        }
        faces.push_back(f);
    });

    // faceOf[faceStart[i] .. faceStart[i + 1]) lists the faces around vertex i
    std::vector<int> faceStart(verts.size() + 1, 0);
    for (const Face& f : faces) {
        for (int i : f.v) {
            faceStart[i + 1]++;
        }
    }
    for (size_t i = 0; i < verts.size(); i++) {
        faceStart[i + 1] += faceStart[i];
    }
    std::vector<int> faceOf(faceStart.back());
    {
        std::vector<int> fill(faceStart.begin(), faceStart.end() - 1);
        for (int k = 0; k < (int)faces.size(); k++) {
            for (int i : faces[k].v) {
                faceOf[fill[i]++] = k;
            }
        }
    }

    // Step 5: the tile's own triangles: flat areas (see FlatJoiner), then the remaining quads.
    auto normalOf = [&](int i) {
        return vertexNormal(verts[i]);
    };
    MeshWriter triangle(verts, out, normalOf, [&](int i, auto&& fn) {
        for (int k = faceStart[i]; k < faceStart[i + 1]; k++) {
            fn(faces[faceOf[k]].n);
        }
    });
    FlatJoiner joiner(verts, FlatHeight * mRes * (float)units / Fine, normalOf, triangle);
    for (int d = 0; d < 3; d++) {
        const int a = (d + 1) % 3;
        const int b = (d + 2) % 3;
        // the layers with a crossed edge along d; the rest have no quads to join
        std::vector<unsigned char> layerCrossed(Nodes, 0);
        for (const int i : edges[d]) {
            layerCrossed[d == 0 ? i % Nodes : d == 1 ? i / Nodes % Nodes : i / (Nodes * Nodes)] = 1;
        }
        for (int ld = Margin; ld < Margin + across; ld++) {
            if (!layerCrossed[ld]) {
                continue;
            }
            // quad (i, j) is at local node Margin + i along a and Margin + j along b
            auto local = [&](int i, int j, int l[3]) {
                l[d] = ld;
                l[a] = Margin + i;
                l[b] = Margin + j;
            };
            auto quadAt = [&](int i, int j, int q[4]) {
                int l[3];
                local(i, j, l);
                return edgeId[d][nidx(l[0], l[1], l[2])] >= 0 && quad(d, l, q);
            };
            auto cellAt = [&](int ca, int cb) {
                int c[3];
                local(ca, cb, c);
                return cellVertex[cidx(c[0], c[1], c[2])];
            };
            auto markJoined = [&](int i, int j) {
                if (joined[d].empty()) {
                    joined[d].assign(Nodes * Nodes * Nodes, 0);
                }
                int l[3];
                local(i, j, l);
                joined[d][nidx(l[0], l[1], l[2])] = 1;
            };
            joiner.Layer(d, across, quadAt, cellAt, markJoined);
        }
    }
    forEachQuadTriangle(Margin, Margin + across, triangle);
    triangle.Lines();
}

void DexelMesher::Upload(Built& built)
{
    const bool staged = mStageFlag[built.key];
    auto& meshes = staged ? mStaged : mMeshes;
    UnitMesh& mesh = meshes[built.key];
    if (built.indices.empty()) {
        GLDELETE_BUFFER(mesh.vbo);
        GLDELETE_BUFFER(mesh.ibo);
        GLDELETE_BUFFER(mesh.lineVbo);
        if (!staged) {
            meshes.erase(built.key);
        }
        return;
    }
    if (mesh.vbo == 0) {
        glGenBuffers(1, &mesh.vbo);
        glGenBuffers(1, &mesh.ibo);
    }
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, built.verts.size() * sizeof(float), built.verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ibo);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        built.indices.size() * sizeof(unsigned short),
        built.indices.data(),
        GL_STATIC_DRAW
    );
    mesh.nIndices = (int)built.indices.size();
    mesh.nLinePoints = (int)(built.lines.size() / VertexFloats);
    if (mesh.nLinePoints == 0) {
        GLDELETE_BUFFER(mesh.lineVbo);
        return;
    }
    if (mesh.lineVbo == 0) {
        glGenBuffers(1, &mesh.lineVbo);
    }
    glBindBuffer(GL_ARRAY_BUFFER, mesh.lineVbo);
    glBufferData(GL_ARRAY_BUFFER, built.lines.size() * sizeof(float), built.lines.data(), GL_STATIC_DRAW);
}

bool DexelMesher::Update(const std::vector<Grid>& grids, double budgetMs)
{
    using clock = std::chrono::steady_clock;
    const auto start = clock::now();
    const int threads = (int)std::max(1u, std::thread::hardware_concurrency());

    // Mesh dirty units in batches on the thread pool until done, or until another batch as long
    // as the last would go over budget; a batch always finishes.
    while (!mDirty.empty()) {
        const auto batchStart = clock::now();
        const int n = std::min((int)mDirty.size(), BatchUnitsPerThread * threads);
        std::vector<Built> built(n);
        OSD_Parallel::For(0, n, [&](int i) {
            BuildUnit(mDirty[mDirty.size() - 1 - i], grids, built[i]);
        });
        for (Built& b : built) {
            Upload(b);
            mDirtyFlag[b.key] = 0;
            mStagePending -= mStageFlag[b.key];
        }
        mDirty.resize(mDirty.size() - n);
        // a coarse tile whose nodes missed a wall is meshed again at level 0, and stays there
        std::vector<int> changed;
        for (const Built& b : built) {
            if (b.thin && b.key < TileCount() && !mKeepFine[b.key]) {
                mKeepFine[b.key] = 1;
                SetTileLod(b.key, std::max<int>(0, mLod[b.key]), changed);
            }
        }
        Relevel(changed);
        const auto now = clock::now();
        const double batchMs = std::chrono::duration<double, std::milli>(now - batchStart).count();
        const double ms = std::chrono::duration<double, std::milli>(now - start).count();
        if (ms + batchMs > budgetMs) {
            break;
        }
    }
    if (mStagePending == 0 && !mStaged.empty()) {
        // every unit of the new detail is in: shown in place of the old all at once
        for (auto& [key, staged] : mStaged) {
            auto it = mMeshes.find(key);
            if (it != mMeshes.end()) {
                GLDELETE_BUFFER(it->second.vbo);
                GLDELETE_BUFFER(it->second.ibo);
                GLDELETE_BUFFER(it->second.lineVbo);
                mMeshes.erase(it);
            }
            if (staged.vbo != 0) {
                mMeshes[key] = staged;
            }
            mStageFlag[key] = 0;
        }
        mStaged.clear();
    }
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    return mDirty.empty();
}

void DexelMesher::Render(bool lines) const
{
    auto attributes = [] {
        const int sizes[3] = {3, 3, 1};  // position, normal, stock flag
        for (int i = 0, offset = 0; i < 3; offset += sizes[i++]) {
            glEnableVertexAttribArray(i);
            glVertexAttribPointer(
                i,
                sizes[i],
                GL_FLOAT,
                GL_FALSE,
                VertexFloats * sizeof(float),
                (void*)(offset * sizeof(float))
            );
        }
    };
    // faces pushed back a little in depth so fold lines draw over them
    if (lines) {
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.f, 1.f);
    }
    for (const auto& [key, mesh] : mMeshes) {
        glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ibo);
        attributes();
        glDrawElements(GL_TRIANGLES, mesh.nIndices, GL_UNSIGNED_SHORT, nullptr);
    }
    if (lines) {
        glDisable(GL_POLYGON_OFFSET_FILL);
        // One pixel wide, into the color target only, as the toolpath's lines are: in the
        // position and normal targets too, the outlines took each line for a surface and drew a
        // dark border along both its sides.
        GLint buffers[3] = {GL_NONE, GL_NONE, GL_NONE};
        for (int i = 0; i < 3; i++) {
            glGetIntegerv(GL_DRAW_BUFFER0 + i, &buffers[i]);
        }
        const GLenum color = (GLenum)buffers[0];
        glDrawBuffers(1, &color);
        glDepthMask(GL_FALSE);
        glLineWidth(1.f);
        for (const auto& [key, mesh] : mMeshes) {
            if (mesh.nLinePoints == 0) {
                continue;
            }
            glBindBuffer(GL_ARRAY_BUFFER, mesh.lineVbo);
            attributes();
            glDrawArrays(GL_LINES, 0, mesh.nLinePoints);
        }
        glDepthMask(GL_TRUE);
        const GLenum restore[3] = {(GLenum)buffers[0], (GLenum)buffers[1], (GLenum)buffers[2]};
        glDrawBuffers(3, restore);
    }
    glDisableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

}  // namespace CAMSimulator
