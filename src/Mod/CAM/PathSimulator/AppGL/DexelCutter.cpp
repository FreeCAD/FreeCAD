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

#include "DexelCutter.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <mutex>
#include <thread>

#include <OSD_Parallel.hxx>

namespace CAMSimulator
{

namespace
{

// A barycentric weight whose change along a row is below this is treated as constant.
constexpr float FlatWeightSlope = 1e-20f;
// Rays this close outside a triangle's edge count as inside, so shared edges are never missed.
constexpr float EdgeTolerance = 1e-6f;

// Row bands per thread when applying cuts; many narrow bands balance work, as cuts cluster at the
// tool. A band has at least BandRows rows.
constexpr int BandsPerThread = 8;
constexpr int BandRows = 4;

// Removes [t0, t1] from one ray of (start, stop) pairs, unused slots at NoEnd. New ends take the
// sweep's normals (nIn at t0, nOut at t1); leftovers no longer than sliver are dropped, as in the
// subtraction shader. [cutLo, cutHi] widens to take in the removed material.
// Returns false, ray unchanged, when the result needs more than capacity ends; with lossy set it
// drops the narrowest gap or stretch instead and sets lost.
bool subtractRay(
    float* ends,
    float* normals,
    int capacity,
    float t0,
    float t1,
    float nIn,
    float nOut,
    float sliver,
    bool lossy,
    bool& lost,
    float& cutLo,
    float& cutHi
)
{
    // a cut can split one stretch in two, so the result has at most one stretch more
    constexpr int MaxKept = DexelCutter::MaxEnds + 2;
    float kept[MaxKept];
    float keptNormals[MaxKept];
    int count = 0;
    bool changed = false;
    for (int k = 0; k < capacity / 2; k++) {
        const float start = ends[2 * k];
        const float stop = ends[2 * k + 1];
        if (start >= NoEndLimit) {
            continue;
        }
        // the part of the stretch before t0 ("front") and the part after t1 ("back")
        float frontStop = stop;
        float frontStopNormal = normals[2 * k + 1];
        bool keepFront = true;
        bool keepBack = false;
        float backStart = 0;
        float backStartNormal = 0;
        if (stop > t0 && start < t1) {
            changed = true;
            cutLo = std::min(cutLo, std::max(start, t0));
            cutHi = std::max(cutHi, std::min(stop, t1));
            keepFront = start < t0 - sliver;
            frontStop = t0;
            frontStopNormal = nIn;
            if (stop > t1 + sliver) {
                keepBack = true;
                backStart = t1;
                backStartNormal = nOut;
            }
        }
        if (keepFront) {
            kept[count] = start;
            keptNormals[count] = normals[2 * k];
            kept[count + 1] = frontStop;
            keptNormals[count + 1] = frontStopNormal;
            count += 2;
        }
        if (keepBack) {
            kept[count] = backStart;
            keptNormals[count] = backStartNormal;
            kept[count + 1] = stop;
            keptNormals[count + 1] = normals[2 * k + 1];
            count += 2;
        }
    }
    if (!changed) {
        return true;
    }
    if (count > capacity) {
        if (!lossy) {
            return false;
        }
        // One stretch too many: drop the narrowest; even dropAt removes a stretch, odd a gap.
        float narrowest = 1e30f;
        int dropAt = 0;
        for (int k = 0; 2 * k + 1 < count; k++) {
            const float length = kept[2 * k + 1] - kept[2 * k];
            if (length < narrowest) {
                narrowest = length;
                dropAt = 2 * k;
            }
            if (2 * k + 2 < count) {
                const float gap = kept[2 * k + 2] - kept[2 * k + 1];
                if (gap < narrowest) {
                    narrowest = gap;
                    dropAt = 2 * k + 1;
                }
            }
        }
        for (int i = dropAt; i + 2 < count; i++) {
            kept[i] = kept[i + 2];
            keptNormals[i] = keptNormals[i + 2];
        }
        count -= 2;
        lost = true;
    }
    for (int i = 0; i < capacity; i++) {
        ends[i] = i < count ? kept[i] : NoEnd;
        normals[i] = i < count ? keptNormals[i] : 0.f;
    }
    return true;
}

}  // namespace

float PackNormal(float x, float y, float z)
{
    const float sum = std::fabs(x) + std::fabs(y) + std::fabs(z);
    if (sum <= 0) {
        return 0;
    }
    x /= sum;
    y /= sum;
    z /= sum;
    float ex = x;
    float ey = y;
    if (z < 0) {
        ex = (1.f - std::fabs(y)) * (x >= 0 ? 1.f : -1.f);
        ey = (1.f - std::fabs(x)) * (y >= 0 ? 1.f : -1.f);
    }
    const float qx = std::floor((ex * 0.5f + 0.5f) * 4095.f + 0.5f);
    const float qy = std::floor((ey * 0.5f + 0.5f) * 4095.f + 0.5f);
    return qx * 4096.f + qy;
}

void UnpackNormal(float packed, float n[3])
{
    const float qx = std::floor(packed / 4096.f);
    const float qy = packed - qx * 4096.f;
    float x = qx / 4095.f * 2.f - 1.f;
    float y = qy / 4095.f * 2.f - 1.f;
    const float z = 1.f - std::fabs(x) - std::fabs(y);
    if (z < 0) {
        const float ox = x;
        x = (1.f - std::fabs(y)) * (ox >= 0 ? 1.f : -1.f);
        y = (1.f - std::fabs(ox)) * (y >= 0 ? 1.f : -1.f);
    }
    const float len = std::sqrt(x * x + y * y + z * z);
    n[0] = x / len;
    n[1] = y / len;
    n[2] = z / len;
}

void DexelCutter::Setup(const vec3 origin, float res, const int dims[3])
{
    vec3_dup(mOrigin, origin);
    mRes = res;
    for (int c = 0; c < 3; c++) {
        mFar[c] = origin[c] + dims[c] * res;
    }
    mCuts.clear();
    mDraws.clear();
}

void DexelCutter::Begin(const vec3 lo, const vec3 hi, int along)
{
    Cut cut;
    vec3_dup(cut.lo, lo);
    vec3_dup(cut.hi, hi);
    cut.first = mDraws.size();
    cut.along = along;
    mCuts.push_back(cut);
}

void DexelCutter::Draw(const Shape& shape, const mat4x4 model, const mat4x4 normalRot)
{
    if (mCuts.empty() || !shape.cpuVerts || !shape.cpuIndices) {
        return;
    }
    DrawCall call;
    if (!shape.BandRange(call.first, call.count)) {
        return;
    }
    call.verts = shape.cpuVerts;
    call.indices = shape.cpuIndices;
    call.count = std::min(call.count, (int)shape.cpuIndices->size() - call.first);
    mat4x4_dup(call.model, model);
    mat4x4_dup(call.normalRot, normalRot);
    mDraws.push_back(std::move(call));
}

void DexelCutter::CutTriangles(const Cut& cut, std::vector<float>& tris) const
{
    tris.clear();
    for (size_t d = cut.first; d < cut.first + cut.count; d++) {
        const DrawCall& call = mDraws[d];
        const float* verts = reinterpret_cast<const float*>(call.verts->data());
        const GLushort* indices = call.indices->data() + call.first;
        const int nIndices = call.count;
        const auto& model = call.model;
        const auto& normalRot = call.normalRot;
        for (int k = 0; k + 2 < nIndices; k += 3) {
            float tri[18];
            for (int corner = 0; corner < 3; corner++) {
                const float* v = verts + 6 * indices[k + corner];
                for (int r = 0; r < 3; r++) {
                    tri[corner * 3 + r] = model[0][r] * v[0] + model[1][r] * v[1]
                        + model[2][r] * v[2] + model[3][r];
                }
            }
            // A triangle outside the lattice along one axis can still bound that axis's rays (the
            // top of a facing sweep), but one outside along two or more axes reaches no ray.
            int beyond = 0;
            for (int c = 0; c < 3; c++) {
                beyond += std::max({tri[c], tri[3 + c], tri[6 + c]}) < mOrigin[c]
                        || std::min({tri[c], tri[3 + c], tri[6 + c]}) > mFar[c]
                    ? 1
                    : 0;
            }
            if (beyond >= 2) {
                continue;
            }
            for (int corner = 0; corner < 3; corner++) {
                const float* v = verts + 6 * indices[k + corner];
                for (int r = 0; r < 3; r++) {
                    tri[9 + corner * 3 + r] = normalRot[0][r] * v[3] + normalRot[1][r] * v[4]
                        + normalRot[2][r] * v[5];
                }
            }
            tris.insert(tris.end(), tri, tri + 18);
        }
    }
}

void DexelCutter::End()
{
    mCuts.back().count = mDraws.size() - mCuts.back().first;
}

bool DexelCutter::GridRect(const Grid& g, const vec3 lo, const vec3 hi, int rect[4]) const
{
    // the rays a box reaches plus one on each side; clamped before the casts, far boxes overflow
    auto at = [&g](float x, float o, bool up) {
        const float r = std::clamp((x - o) / g.step, -1e6f, 1e6f);
        return up ? (int)std::ceil(r) + 1 : (int)std::floor(r);
    };
    rect[0] = std::max(0, at(lo[g.a], g.oa, false));
    rect[1] = std::max(0, at(lo[g.b], g.ob, false));
    rect[2] = std::min(g.w, at(hi[g.a], g.oa, true));
    rect[3] = std::min(g.h, at(hi[g.b], g.ob, true));
    return rect[2] > rect[0] && rect[3] > rect[1];
}

void DexelCutter::CaptureCut(
    const Grid& g,
    const int rect[4],
    const std::vector<float>& tris,
    const std::vector<float>& bounds,
    Capture& cap
) const
{
    const float oa = g.oa;
    const float ob = g.ob;
    const float step = g.step;
    // The rays' centers a step beyond the rectangle on each side: a triangle wholly outside has
    // no ray center inside its bounds within the rectangle (see i0 .. j1 below).
    const float aLow = oa + (float)(rect[0] - 1) * step;
    const float aHigh = oa + (float)rect[2] * step;
    const float bLow = ob + (float)(rect[1] - 1) * step;
    const float bHigh = ob + (float)rect[3] * step;
    // First the triangles with ray centers inside their bounds, each with those rays (i0, i1,
    // j0, j1): no other ray changes, so the capture keeps only the rectangle around them. Most
    // sweep triangles are far from a small fine patch, and often none is near.
    thread_local std::vector<int> reached;
    reached.clear();
    cap.rect[0] = rect[2];
    cap.rect[1] = rect[3];
    cap.rect[2] = rect[0];
    cap.rect[3] = rect[1];
    for (size_t t = 0; t + 18 <= tris.size(); t += 18) {
        const float* box = &bounds[t / 18 * 6];
        if (box[3 + g.a] < aLow || box[g.a] > aHigh || box[3 + g.b] < bLow || box[g.b] > bHigh) {
            continue;
        }
        const int i0 = std::max(rect[0], (int)std::ceil((box[g.a] - oa) / step));
        const int i1 = std::min(rect[2] - 1, (int)std::floor((box[3 + g.a] - oa) / step));
        const int j0 = std::max(rect[1], (int)std::ceil((box[g.b] - ob) / step));
        const int j1 = std::min(rect[3] - 1, (int)std::floor((box[3 + g.b] - ob) / step));
        if (i0 > i1 || j0 > j1) {
            continue;
        }
        reached.insert(reached.end(), {(int)t, i0, i1, j0, j1});
        cap.rect[0] = std::min(cap.rect[0], i0);
        cap.rect[1] = std::min(cap.rect[1], j0);
        cap.rect[2] = std::max(cap.rect[2], i1 + 1);
        cap.rect[3] = std::max(cap.rect[3], j1 + 1);
    }
    if (reached.empty()) {
        cap.rect[0] = cap.rect[2] = 0;
        return;
    }
    const int rw = cap.rect[2] - cap.rect[0];
    const int rh = cap.rect[3] - cap.rect[1];
    cap.tIn.assign((size_t)rw * rh, NoEnd);
    cap.tOut.assign((size_t)rw * rh, -NoEnd);
    cap.nIn.resize((size_t)rw * rh);
    cap.nOut.resize((size_t)rw * rh);
    for (size_t k = 0; k < reached.size(); k += 5) {
        const float* tri = &tris[reached[k]];
        const int i0 = reached[k + 1];
        const int i1 = reached[k + 2];
        const int j0 = reached[k + 3];
        const int j1 = reached[k + 4];
        // the corners' coordinates along a, along b, and along the rays
        float pa[3], pb[3], pd[3];
        for (int i = 0; i < 3; i++) {
            pa[i] = tri[i * 3 + g.a];
            pb[i] = tri[i * 3 + g.b];
            pd[i] = tri[i * 3 + g.axis];
        }
        // Weights in double, about the first corner: in float, long thin triangles far from the
        // origin are off by more than EdgeTolerance, and rays along a shared edge miss both.
        const double a0 = pa[0];
        const double b0 = pb[0];
        double la[3], lb[3];
        for (int i = 0; i < 3; i++) {
            la[i] = pa[i] - a0;
            lb[i] = pb[i] - b0;
        }
        const double area = la[1] * lb[2] - lb[1] * la[2];
        if (std::fabs(area) < EdgeOnArea) {
            continue;
        }
        // Nearly edge-on triangles get large rounding errors, so t is clamped between the corners.
        const float minD = std::min({pd[0], pd[1], pd[2]});
        const float maxD = std::max({pd[0], pd[1], pd[2]});
        // Row by row: find the span of rays inside the triangle, then step the barycentric weights.
        // Ray centers are at (ca, cb); w[e] = A[e] * cb + B[e] * ca + C[e], divided by area.
        const double inv = 1.0 / area;
        double A[3], B[3], C[3];
        for (int e = 0; e < 3; e++) {
            const int p = (e + 1) % 3;
            const int q = (e + 2) % 3;
            A[e] = (la[q] - la[p]) * inv;
            B[e] = -(lb[q] - lb[p]) * inv;
            C[e] = (-(la[q] - la[p]) * lb[p] + (lb[q] - lb[p]) * la[p]) * inv;
        }
        for (int j = j0; j <= j1; j++) {
            // the row's ray centers, about the first corner
            const double cb = ((double)ob + j * (double)step) - b0;
            // Inside means every weight >= 0 (within EdgeTolerance); each weight bounds ca from one
            // side, or, when constant along the row, includes or excludes it all.
            double aLo = -1e30;
            double aHi = 1e30;
            bool empty = false;
            for (int e = 0; e < 3; e++) {
                const double rest = A[e] * cb + C[e];
                if (std::fabs(B[e]) < FlatWeightSlope) {
                    if (rest < -EdgeTolerance) {
                        empty = true;
                    }
                    continue;
                }
                const double bound = (-EdgeTolerance - rest) / B[e] + a0;
                if (B[e] > 0) {
                    aLo = std::max(aLo, bound);
                }
                else {
                    aHi = std::min(aHi, bound);
                }
            }
            if (empty || aLo > aHi) {
                continue;
            }
            // clamped before the cast: an open bound is out of range
            const int ia = (int)std::max<double>(i0, std::ceil((aLo - oa) / step));
            const int ib = (int)std::min<double>(i1, std::floor((aHi - oa) / step));
            if (ia > ib) {
                continue;
            }
            const double ca0 = ((double)oa + ia * (double)step) - a0;
            double w[3];
            for (int e = 0; e < 3; e++) {
                w[e] = A[e] * cb + B[e] * ca0 + C[e];
            }
            const double dw0 = B[0] * step;
            const double dw1 = B[1] * step;
            const double dw2 = B[2] * step;
            for (int i = ia; i <= ib; i++, w[0] += dw0, w[1] += dw1, w[2] += dw2) {
                const float t
                    = std::clamp((float)(w[0] * pd[0] + w[1] * pd[1] + w[2] * pd[2]), minD, maxD);
                const size_t r = (size_t)(j - cap.rect[1]) * rw + (i - cap.rect[0]);
                const bool in = t < cap.tIn[r];
                const bool out = t > cap.tOut[r];
                if (!in && !out) {
                    continue;
                }
                // the new surface faces into the tool: the sweep's normal reversed
                const auto n0 = (float)-(w[0] * tri[9] + w[1] * tri[12] + w[2] * tri[15]);
                const auto n1 = (float)-(w[0] * tri[10] + w[1] * tri[13] + w[2] * tri[16]);
                const auto n2 = (float)-(w[0] * tri[11] + w[1] * tri[14] + w[2] * tri[17]);
                const float packed = PackNormal(n0, n1, n2);
                if (in) {
                    cap.tIn[r] = t;
                    cap.nIn[r] = packed;
                }
                if (out) {
                    cap.tOut[r] = t;
                    cap.nOut[r] = packed;
                }
            }
        }
    }
}

void DexelCutter::ApplyRows(
    const Grid& g,
    const std::vector<Applied>& cuts,
    int row0,
    int row1,
    bool lossy,
    const std::vector<Stopped>* resume,
    std::vector<Stopped>& stopped
) const
{
    // Applies all queued cuts, in order, to rows [row0, row1) of the grid, or to the rays in
    // resume, each from the cut it stopped at.

    const float sliverAcross = SliverFraction * g.step;
    // boxes, in stock coordinates, where each cut removed material in these rows
    std::vector<float> changed;
    // A ray a cut overflows is left out of the rest of this pass, so it stays as the cuts
    // before that one left it: per ray of the rows, made on the first overflow; per resumed ray.
    std::vector<char> skip;
    std::vector<char> resumeSkip;
    size_t first = 0;
    if (resume) {
        resumeSkip.assign(resume->size(), 0);
        first = cuts.size();
        for (const Stopped& s : *resume) {
            first = std::min(first, s.from);
        }
    }
    for (size_t p = first; p < cuts.size(); p++) {
        const Applied& applied = cuts[p];
        int cu0 = INT_MAX;
        int cu1 = INT_MIN;
        int cv0 = INT_MAX;
        int cv1 = INT_MIN;
        float cutLo = 1e30f;
        float cutHi = -1e30f;
        const size_t c = (size_t)applied.cut;
        // along the tool's axis the ends are exact, so a thin skin stays
        const bool along = mCuts[c].along == g.axis;
        const float sliver = along ? AxisTolerance : sliverAcross;
        const Capture& cap = *applied.capture;
        const int rw = cap.rect[2] - cap.rect[0];
        if (rw <= 0) {
            continue;
        }
        // Applies the cut to ray (u, v); false, the ray unchanged, when the cut overflows it.
        auto apply = [&](int u, int v) {
            const size_t r = (size_t)(v - cap.rect[1]) * rw + (u - cap.rect[0]);
            const float t0 = cap.tIn[r];
            const float t1 = cap.tOut[r];
            if (!(t0 < t1)) {
                return true;  // the sweep misses this ray, or only grazes it
            }
            const size_t index = (size_t)v * g.w + u;
            const size_t ray = index * g.stride;
            bool lost = false;
            float rayLo = 1e30f;
            float rayHi = -1e30f;
            if (!subtractRay(
                    g.ends + ray,
                    g.normals + ray,
                    g.stride,
                    t0,
                    t1,
                    cap.nIn[r],
                    cap.nOut[r],
                    sliver,
                    lossy,
                    lost,
                    rayLo,
                    rayHi
                )) {
                return false;
            }
            if (lost && g.lossy) {
                g.lossy[index] = 1;
            }
            if (lost) {
                // the gap or stretch dropped may lie anywhere on the ray
                rayLo = mOrigin[g.axis];
                rayHi = mFar[g.axis];
            }
            if (rayLo <= rayHi) {
                cutLo = std::min(cutLo, rayLo);
                cutHi = std::max(cutHi, rayHi);
                cu0 = std::min(cu0, u);
                cu1 = std::max(cu1, u);
                cv0 = std::min(cv0, v);
                cv1 = std::max(cv1, v);
            }
            return true;
        };
        if (resume) {
            for (size_t i = 0; i < resume->size(); i++) {
                const Stopped& s = (*resume)[i];
                if (resumeSkip[i] || p < s.from || s.u < cap.rect[0] || s.u >= cap.rect[2]
                    || s.v < cap.rect[1] || s.v >= cap.rect[3]) {
                    continue;
                }
                if (!apply(s.u, s.v)) {
                    resumeSkip[i] = 1;
                    stopped.push_back({s.u, s.v, p});
                }
            }
        }
        else {
            const int v0 = std::max(row0, cap.rect[1]);
            const int v1 = std::min(row1, cap.rect[3]);
            for (int v = v0; v < v1; v++) {
                for (int u = cap.rect[0]; u < cap.rect[2]; u++) {
                    const size_t at = (size_t)(v - row0) * g.w + u;
                    if (!skip.empty() && skip[at]) {
                        continue;
                    }
                    if (!apply(u, v)) {
                        if (skip.empty()) {
                            skip.assign((size_t)(row1 - row0) * g.w, 0);
                        }
                        skip[at] = 1;
                        stopped.push_back({u, v, p});
                    }
                }
            }
        }
        if (cu0 <= cu1 && cutLo <= cutHi) {
            float lo[3];
            float hi[3];
            lo[g.a] = g.oa + (float)cu0 * g.step;
            hi[g.a] = g.oa + (float)cu1 * g.step;
            lo[g.b] = g.ob + (float)cv0 * g.step;
            hi[g.b] = g.ob + (float)cv1 * g.step;
            lo[g.axis] = cutLo;
            hi[g.axis] = cutHi;
            changed.insert(changed.end(), {lo[0], lo[1], lo[2], hi[0], hi[1], hi[2]});
        }
    }
    if (!changed.empty()) {
        std::lock_guard<std::mutex> lock(mChangedMutex);
        mChanged.insert(mChanged.end(), changed.begin(), changed.end());
    }
}

void DexelCutter::Flush(std::vector<Grid>& grids, const Grow& grow)
{
    if (mCuts.empty()) {
        return;
    }
    // Step 1: rasterize each cut's sweep over the grids it reaches, one cut per task.
    const int nGrids = (int)grids.size();
    mCaptures.resize(mCuts.size());
    OSD_Parallel::For(0, (int)mCuts.size(), [&](int c) {
        thread_local std::vector<float> tris;
        thread_local std::vector<float> bounds;
        CutTriangles(mCuts[c], tris);
        bounds.resize(tris.size() / 18 * 6);
        for (size_t t = 0; t + 18 <= tris.size(); t += 18) {
            float* box = &bounds[t / 18 * 6];
            for (int k = 0; k < 3; k++) {
                box[k] = std::min({tris[t + k], tris[t + 3 + k], tris[t + 6 + k]});
                box[3 + k] = std::max({tris[t + k], tris[t + 3 + k], tris[t + 6 + k]});
            }
        }
        std::vector<Capture>& caps = mCaptures[c];
        caps.clear();
        for (int g = 0; g < nGrids; g++) {
            int rect[4];
            if (!GridRect(grids[g], mCuts[c].lo, mCuts[c].hi, rect)) {
                continue;
            }
            caps.emplace_back();
            caps.back().grid = g;
            CaptureCut(grids[g], rect, tris, bounds, caps.back());
            // none of the sweep near the grid's rays: nothing to apply
            if (caps.back().rect[2] <= caps.back().rect[0]) {
                caps.pop_back();
            }
        }
    });
    // each grid's captures, in the cuts' order
    std::vector<std::vector<Applied>> perGrid(nGrids);
    for (size_t c = 0; c < mCuts.size(); c++) {
        for (const Capture& cap : mCaptures[c]) {
            perGrid[cap.grid].push_back({(int)c, &cap});
        }
    }
    // Step 2: apply the cuts in order, one band of rows of one grid per task. A ray a cut
    // overflows stops there, as the cuts before it left it. Its grid grows and the rest of the
    // batch is applied to the stopped rays alone, each from the cut it stopped at. A grid that
    // cannot grow is applied lossy from then on.
    const int threads = std::max(1, (int)std::thread::hardware_concurrency());
    struct Task
    {
        int grid;
        int row0;
        int row1;
    };
    std::vector<Task> tasks;
    for (int g = 0; g < nGrids; g++) {
        if (perGrid[g].empty()) {
            continue;
        }
        const int bands = std::clamp(grids[g].h / BandRows, 1, BandsPerThread * threads);
        for (int band = 0; band < bands; band++) {
            tasks.push_back(
                {g,
                 (int)((long long)grids[g].h * band / bands),
                 (int)((long long)grids[g].h * (band + 1) / bands)}
            );
        }
    }
    std::vector<char> atMost(nGrids, 0);
    // per task, the rays it stopped; a resumed task has the same band's rays
    std::vector<std::vector<Stopped>> stopped(tasks.size());
    std::vector<std::vector<Stopped>> resume;
    for (;;) {
        OSD_Parallel::For(0, (int)tasks.size(), [&](int i) {
            const Task& task = tasks[i];
            const Grid& g = grids[task.grid];
            const std::vector<Applied>& cuts = perGrid[task.grid];
            const bool lossy = atMost[task.grid] != 0;
            const std::vector<Stopped>* rays = resume.empty() ? nullptr : &resume[i];
            if (!rays || !rays->empty()) {
                ApplyRows(g, cuts, task.row0, task.row1, lossy, rays, stopped[i]);
            }
        });
        std::vector<char> overflowed(nGrids, 0);
        for (size_t i = 0; i < tasks.size(); i++) {
            if (!stopped[i].empty()) {
                overflowed[tasks[i].grid] = 1;
            }
        }
        for (int g = 0; g < nGrids; g++) {
            if (overflowed[g] && !grow(g, grids[g])) {
                atMost[g] = 1;
            }
        }
        if (std::find(overflowed.begin(), overflowed.end(), 1) == overflowed.end()) {
            break;
        }
        resume.swap(stopped);
        stopped.assign(tasks.size(), {});
    }
    mCuts.clear();
    mDraws.clear();
}

}  // namespace CAMSimulator
