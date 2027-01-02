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

// The capture's least depth range along a grid's axis, wider than any tool, so nothing is clipped.
constexpr float CaptureDepthRange = 1e4f;

// How many stale GL errors to clear before a snapshot, so a failed allocation can be told apart.
constexpr int MaxStaleGlErrors = 16;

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

// The capture: the sweep drawn along a grid's axis, one pixel per ray, storing where the ray meets
// it and the material normal there. One pass keeps the nearest fragment, a second the farthest.
const char* VertShaderDexelCapture = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute vec3 aNormal;

    uniform mat4 model;
    uniform mat4 normalRot;
    uniform mat4 view;
    uniform mat4 projection;
    uniform vec3 dirD;

    varying float vT;
    varying vec3 vN;

    void main(void)
    {
        vec4 wp = model * vec4(aPosition, 1.0);
        vT = dot(wp.xyz, dirD);
        vN = mat3(normalRot) * aNormal;
        gl_Position = projection * view * wp;
    }
)";

const char* FragShaderDexelCapture = R"(
    #version 120

    varying float vT;
    varying vec3 vN;

    // a unit vector packed into one float: octahedral, 12 bits per coordinate
    float packNormal(vec3 n)
    {
        n /= (abs(n.x) + abs(n.y) + abs(n.z));
        vec2 e = n.xy;
        if (n.z < 0.0) {
            e = (1.0 - abs(n.yx)) * vec2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
        }
        vec2 q = floor((e * 0.5 + 0.5) * 4095.0 + 0.5);
        return q.x * 4096.0 + q.y;
    }

    void main()
    {
        // the sweep's normals point out of the tool; the material faces into it
        gl_FragColor = vec4(vT, packNormal(-normalize(vN)), 0.0, 1.0);
    }
)";

// The subtraction: removes the sweep's [entry, exit] from each ray over the footprint; the new ends
// take the sweep's normals. A ray that lost detail (seven intervals do not fit) is flagged in its
// first normal: a packed normal n is never negative, and the flagged one is -n - 1.
const char* FragShaderDexelSubtract = R"(
    #version 120

    uniform sampler2D End0;
    uniform sampler2D End1;
    uniform sampler2D End2;
    uniform sampler2D Nrm0;
    uniform sampler2D Nrm1;
    uniform sampler2D Nrm2;
    uniform sampler2D CapIn;
    uniform sampler2D CapOut;
    uniform vec2 gridSize;
    uniform vec2 captureSize;
    uniform float sliver;  // a piece of an interval thinner than this, left by a cut, is removed

    void main()
    {
        // Rays that miss the sweep are left alone: read as little as possible, never written.
        vec2 uv = gl_FragCoord.xy / gridSize;
        vec2 cuv = gl_FragCoord.xy / captureSize;
        vec4 capIn = texture2D(CapIn, cuv);
        vec4 capOut = texture2D(CapOut, cuv);
        if (!(capIn.w > 0.5 && capOut.w > 0.5 && capIn.x < capOut.x)) {
            discard;
        }
        vec4 e0 = texture2D(End0, uv);
        vec4 e1 = texture2D(End1, uv);
        vec4 e2 = texture2D(End2, uv);
        vec4 n0 = texture2D(Nrm0, uv);
        vec4 n1 = texture2D(Nrm1, uv);
        vec4 n2 = texture2D(Nrm2, uv);

        float e[12];
        float n[12];
        e[0] = e0.x; e[1] = e0.y; e[2] = e0.z; e[3] = e0.w;
        e[4] = e1.x; e[5] = e1.y; e[6] = e1.z; e[7] = e1.w;
        e[8] = e2.x; e[9] = e2.y; e[10] = e2.z; e[11] = e2.w;
        n[0] = n0.x; n[1] = n0.y; n[2] = n0.z; n[3] = n0.w;
        n[4] = n1.x; n[5] = n1.y; n[6] = n1.z; n[7] = n1.w;
        n[8] = n2.x; n[9] = n2.y; n[10] = n2.z; n[11] = n2.w;
        bool lossy = n[0] < 0.0;
        if (lossy) {
            n[0] = -n[0] - 1.0;
        }

        // room for one interval more: a cut through the middle of one leaves two
        float o[14];
        float on[14];
        for (int i = 0; i < 14; i++) {
            o[i] = 1e30;
            on[i] = 0.0;
        }

        float t0 = capIn.x;
        float t1 = capOut.x;
        int c = 0;
        for (int k = 0; k < 6; k++) {
            float s = e[2 * k];
            float f = e[2 * k + 1];
            if (s > 1e29) {
                continue;
            }
            float ns = n[2 * k];
            float nf = n[2 * k + 1];
            // each interval yields up to two: before and after the sweep
            float a0 = s, a1 = f, an0 = ns, an1 = nf;
            float b0 = 1e30, b1 = 1e30, bn0 = 0.0, bn1 = 0.0;
            bool keepA = true;
            if (f > t0 && s < t1) {
                keepA = s < t0 - sliver;
                a1 = t0;
                an1 = capIn.y;
                if (f > t1 + sliver) {
                    b0 = t1;
                    b1 = f;
                    bn0 = capOut.y;
                    bn1 = nf;
                }
            }
            for (int i = 0; i < 14; i += 2) {
                if (keepA && i == c) {
                    o[i] = a0; o[i + 1] = a1; on[i] = an0; on[i + 1] = an1;
                }
                if (b0 < 1e29 && i == c + (keepA ? 2 : 0)) {
                    o[i] = b0; o[i + 1] = b1; on[i] = bn0; on[i + 1] = bn1;
                }
            }
            c += (keepA ? 2 : 0) + (b0 < 1e29 ? 2 : 0);
        }

        // Seven intervals do not fit: drop the thinnest interval or fill the narrowest gap, so
        // the ray keeps its true outer ends.
        int drop = 14;
        if (c > 12) {
            lossy = true;
            float best = 1e30;
            for (int k = 0; k < 7; k++) {
                float len = o[2 * k + 1] - o[2 * k];
                if (len < best) {
                    best = len;
                    drop = 2 * k;
                }
                if (k < 6) {
                    float gap = o[2 * k + 2] - o[2 * k + 1];
                    if (gap < best) {
                        best = gap;
                        drop = 2 * k + 1;
                    }
                }
            }
        }
        float r[12];
        float rn[12];
        for (int i = 0; i < 12; i++) {
            r[i] = i < drop ? o[i] : o[i + 2];
            rn[i] = i < drop ? on[i] : on[i + 2];
        }

        if (lossy) {
            rn[0] = -rn[0] - 1.0;
        }

        gl_FragData[0] = vec4(r[0], r[1], r[2], r[3]);
        gl_FragData[1] = vec4(r[4], r[5], r[6], r[7]);
        gl_FragData[2] = vec4(r[8], r[9], r[10], r[11]);
        gl_FragData[3] = vec4(rn[0], rn[1], rn[2], rn[3]);
        gl_FragData[4] = vec4(rn[4], rn[5], rn[6], rn[7]);
        gl_FragData[5] = vec4(rn[8], rn[9], rn[10], rn[11]);
    }
)";

// The copy back: copies set 1 into set 0 over the footprint, all six targets in one pass.
const char* FragShaderDexelCopy = R"(
    #version 120

    uniform sampler2D Src0;
    uniform sampler2D Src1;
    uniform sampler2D Src2;
    uniform sampler2D Src3;
    uniform sampler2D Src4;
    uniform sampler2D Src5;
    uniform sampler2D CapIn;
    uniform sampler2D CapOut;
    uniform vec2 gridSize;
    uniform vec2 captureSize;
    uniform float cutting;  // 1 when copying back a cut: copy only the rays its sweep covers

    void main()
    {
        vec2 uv = gl_FragCoord.xy / gridSize;
        if (cutting > 0.5) {
            // only the rays the subtraction wrote
            vec2 cuv = gl_FragCoord.xy / captureSize;
            vec4 capIn = texture2D(CapIn, cuv);
            vec4 capOut = texture2D(CapOut, cuv);
            if (!(capIn.w > 0.5 && capOut.w > 0.5 && capIn.x < capOut.x)) {
                discard;
            }
        }
        gl_FragData[0] = texture2D(Src0, uv);
        gl_FragData[1] = texture2D(Src1, uv);
        gl_FragData[2] = texture2D(Src2, uv);
        gl_FragData[3] = texture2D(Src3, uv);
        gl_FragData[4] = texture2D(Src4, uv);
        gl_FragData[5] = texture2D(Src5, uv);
    }
)";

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

unsigned int makeFloatTexture(int w, int h, const float* data)
{
    unsigned int tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, w, h, 0, GL_RGBA, GL_FLOAT, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return tex;
}

const unsigned int ColorAttachments[6] = {
    GL_COLOR_ATTACHMENT0,
    GL_COLOR_ATTACHMENT1,
    GL_COLOR_ATTACHMENT2,
    GL_COLOR_ATTACHMENT3,
    GL_COLOR_ATTACHMENT4,
    GL_COLOR_ATTACHMENT5,
};

// The full-target quad drawn by the subtraction and copy passes: two triangles.
constexpr int QuadVertices = 6;

// the copy pass's samplers: a texture set, then the capture
const char* const CopyNames[8] = {"Src0", "Src1", "Src2", "Src3", "Src4", "Src5", "CapIn", "CapOut"};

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

// Grow [boxLo, boxHi] to take in [lo, hi], or set it when not yet valid.
void extendBox(bool& valid, vec3 boxLo, vec3 boxHi, const vec3 lo, const vec3 hi)
{
    for (int c = 0; c < 3; c++) {
        boxLo[c] = valid ? std::min(boxLo[c], lo[c]) : lo[c];
        boxHi[c] = valid ? std::max(boxHi[c], hi[c]) : hi[c];
    }
    valid = true;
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
    for (Grid& g : mGrids) {
        for (int set = 0; set < 2; set++) {
            for (unsigned int& t : g.tex[set]) {
                GLDELETE_TEXTURE(t);
            }
            GLDELETE_FRAMEBUFFER(g.fbo[set]);
        }
    }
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
    mCopyShader.Destroy();
    mPending = false;
    mOverflowed = false;
    GLDELETE_FRAMEBUFFER(mCaptureFbo);
    GLDELETE_TEXTURE(mCaptureTex[0]);
    GLDELETE_TEXTURE(mCaptureTex[1]);
    GLDELETE_RENDERBUFFER(mCaptureDepth);
    GLDELETE_BUFFER(mQuadVbo);
    mCaptureShader.Destroy();
    mSubtractShader.Destroy();
    std::fill(std::begin(mCutAcross), std::end(mCutAcross), false);
    mValid = false;
}

bool DexelStock::Init(
    const std::vector<Vertex>& verts,
    const std::vector<unsigned int>& indices,
    float resolution,
    bool cpu,
    const std::vector<DexelRefine>& refine
)
{
    // Fine patches, or a card that cannot cut, leave cutting to the processor.
    cpu = cpu || !refine.empty();
    return InitFromMesh(verts, indices, resolution, cpu, refine)
        || (!cpu && InitFromMesh(verts, indices, resolution, true, refine));
}

bool DexelStock::InitFromMesh(
    const std::vector<Vertex>& verts,
    const std::vector<unsigned int>& indices,
    float resolution,
    bool cpu,
    const std::vector<DexelRefine>& refine
)
{
    Free();
    if (verts.empty() || indices.size() < 3 || resolution <= 0) {
        return false;
    }
    mCpu = cpu;

    // the subtraction on the graphics card writes six float color targets at once
    GLint maxDrawBuffers = 0;
    glGetIntegerv(GL_MAX_DRAW_BUFFERS, &maxDrawBuffers);
    if (!mCpu && maxDrawBuffers < SetTextures) {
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
    if (mCpu && !refine.empty()) {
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
    // a stock with rays the card cannot hold is cut on the processor
    for (const Grid& g : mGrids) {
        if (!mCpu && std::ranges::find(g.initLossy, 1) != g.initLossy.end()) {
            Free();
            return false;
        }
    }
    // two texture sets per grid on the graphics card, each with a framebuffer
    for (int d = 0; d < 3 && !mCpu; d++) {
        Grid& g = mGrids[d];
        for (int set = 0; set < 2; set++) {
            for (unsigned int& t : g.tex[set]) {
                t = makeFloatTexture(g.w, g.h, nullptr);
            }
            UploadInitialRays(g, set);
            glGenFramebuffers(1, &g.fbo[set]);
            glBindFramebuffer(GL_FRAMEBUFFER, g.fbo[set]);
            AttachSet(g.tex[set]);
            glDrawBuffers(SetTextures, ColorAttachments);
            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
                Free();
                return false;
            }
        }
    }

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
    if (mCpu) {
        mValid = true;
        return true;
    }

    // the sweep's entry and exit capture, as big as the largest grid
    mCaptureW = std::max({mGrids[0].w, mGrids[1].w, mGrids[2].w});
    mCaptureH = std::max({mGrids[0].h, mGrids[1].h, mGrids[2].h});
    mCaptureTex[0] = makeFloatTexture(mCaptureW, mCaptureH, nullptr);
    mCaptureTex[1] = makeFloatTexture(mCaptureW, mCaptureH, nullptr);
    glGenFramebuffers(1, &mCaptureFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, mCaptureFbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mCaptureTex[0], 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mCaptureTex[1], 0);
    glGenRenderbuffers(1, &mCaptureDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, mCaptureDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mCaptureW, mCaptureH);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, mCaptureDepth);
    glDrawBuffers(1, ColorAttachments);
    const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (!complete) {
        Free();
        return false;
    }

    // a quad over the whole target, for the subtraction and copy passes
    const float quad[] = {
        -1, -1, 0, 0, 1, -1, 1, 0, 1, 1, 1, 1, -1, -1, 0, 0, 1, 1, 1, 1, -1, 1, 0, 1,
    };
    glGenBuffers(1, &mQuadVbo);
    glBindBuffer(GL_ARRAY_BUFFER, mQuadVbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    if (mCaptureShader.CompileShader("DexelCapture", VertShaderDexelCapture, FragShaderDexelCapture)
            == ShaderFailed
        || mSubtractShader.CompileShader("DexelSubtract", VertShader2DFbo, FragShaderDexelSubtract)
            == ShaderFailed
        || mCopyShader.CompileShader("DexelCopy", VertShader2DFbo, FragShaderDexelCopy)
            == ShaderFailed) {
        Free();
        return false;
    }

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

double DexelStock::CapturePixels(const vec3 lo, const vec3 hi, float resolution)
{
    vec3 origin;
    int dims[3];
    layOut(lo, hi, resolution, origin, dims);
    // each axis is some grid's width and another's height
    const double most = std::max({dims[0], dims[1], dims[2]});
    return most * most;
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
        g.stride = mCpu ? std::clamp(((int)busiest + 1) / 2 * 2, (int)Ends, DexelCutter::MaxEnds)
                        : (int)Ends;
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

void DexelStock::UploadInitialRays(Grid& g, int set)
{
    // the ends as set up, then their normals, four per texel
    const size_t rays = (size_t)g.w * g.h;
    std::vector<float> data(rays * 4);
    for (int part = 0; part < SetTextures; part++) {
        const std::vector<float>& src = part < 3 ? g.initEnds : g.initNormals;
        const int offset = (part % 3) * 4;
        for (size_t r = 0; r < rays; r++) {
            for (int c = 0; c < 4; c++) {
                data[r * 4 + c] = src[r * Ends + offset + c];
            }
            // the first normal flags a ray that lost detail (see FragShaderDexelSubtract)
            if (part == 3 && g.initLossy[r]) {
                data[r * 4] = -data[r * 4] - 1.f;
            }
        }
        glBindTexture(GL_TEXTURE_2D, g.tex[set][part]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, g.w, g.h, 0, GL_RGBA, GL_FLOAT, data.data());
    }
}

void DexelStock::AttachSet(const unsigned int tex[SetTextures])
{
    for (int i = 0; i < SetTextures; i++) {
        glFramebufferTexture2D(GL_FRAMEBUFFER, ColorAttachments[i], GL_TEXTURE_2D, tex[i], 0);
    }
}

void DexelStock::StartPass(
    Shader& shader,
    const Grid& g,
    const char* const names[],
    const unsigned int* set,
    int count,
    bool capture
) const
{
    shader.Activate();
    for (int i = 0; i < count + (capture ? 2 : 0); i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, i < count ? set[i] : mCaptureTex[i - count]);
        shader.SetUniform1i(names[i], i);
    }
    shader.SetUniform2f("gridSize", (float)g.w, (float)g.h);
    if (capture) {
        shader.SetUniform2f("captureSize", (float)mCaptureW, (float)mCaptureH);
    }
}

void DexelStock::BindQuad() const
{
    glBindBuffer(GL_ARRAY_BUFFER, mQuadVbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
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
        if (!mCpu) {
            UploadInitialRays(g, 0);
            UploadInitialRays(g, 1);
        }
        g.ends = g.initEnds;
        g.normals = g.initNormals;
        g.lossy = g.initLossy;
    }
    std::fill(std::begin(mCutAcross), std::end(mCutAcross), false);
    mPending = false;
    mOverflowed = false;
    mMesher.MarkAllDirty();
}

void DexelStock::CopyGrid(const Grid& g, const unsigned int src[SetTextures], unsigned int dstFbo)
{
    // copy a set of a grid's textures into another framebuffer's, in one pass
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_SCISSOR_TEST);
    glDepthMask(GL_FALSE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glBindFramebuffer(GL_FRAMEBUFFER, dstFbo);
    glDrawBuffers(SetTextures, ColorAttachments);
    glViewport(0, 0, g.w, g.h);
    StartPass(mCopyShader, g, CopyNames, src, SetTextures, false);
    mCopyShader.SetUniform1f("cutting", 0.f);
    BindQuad();
    glDrawArrays(GL_TRIANGLES, 0, QuadVertices);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glActiveTexture(GL_TEXTURE0);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}

int DexelStock::SaveSnapshot()
{
    if (!mValid) {
        return -1;
    }
    if (mCpu) {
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
    GpuSnapshot snap;
    for (int i = 0; i < MaxStaleGlErrors && glGetError() != GL_NO_ERROR; i++) {
        // clear errors raised earlier, so a failed allocation below can be told apart
    }
    for (int d = 0; d < 3; d++) {
        const Grid& g = mGrids[d];
        for (unsigned int& t : snap.tex[d]) {
            t = makeFloatTexture(g.w, g.h, nullptr);
        }
        bool made = glGetError() != GL_OUT_OF_MEMORY;
        if (made) {
            glGenFramebuffers(1, &snap.fbo[d]);
            glBindFramebuffer(GL_FRAMEBUFFER, snap.fbo[d]);
            AttachSet(snap.tex[d]);
            made = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
        }
        if (!made) {
            // no room on the card: no snapshot, so stepping back cuts from an earlier one
            mGpuSnapshots.push_back(snap);
            FreeLastGpuSnapshot();
            return -1;
        }
        CopyGrid(g, g.tex[0], snap.fbo[d]);
    }
    std::ranges::copy(mCutAcross, snap.cutAcross);
    mGpuSnapshots.push_back(snap);
    return (int)mGpuSnapshots.size() - 1;
}

void DexelStock::RestoreSnapshot(int index)
{
    if (mCpu) {
        if (mValid && index >= 0 && index < (int)mCpuSnapshots.size()) {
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
        return;
    }
    if (!mValid || index < 0 || index >= (int)mGpuSnapshots.size()) {
        return;
    }
    // the read-back flags it again if the snapshot overflowed
    mOverflowed = false;
    for (int d = 0; d < 3; d++) {
        Grid& g = mGrids[d];
        CopyGrid(g, mGpuSnapshots[index].tex[d], g.fbo[0]);
        // and read it all back into the processor's copy
        const int rect[4] = {0, 0, g.w, g.h};
        ReadBack(g, rect);
    }
    std::ranges::copy(mGpuSnapshots[index].cutAcross, mCutAcross);
    mPending = false;
    mMesher.MarkAllDirty();
}

void DexelStock::FreeLastGpuSnapshot()
{
    GpuSnapshot& snap = mGpuSnapshots.back();
    for (int d = 0; d < 3; d++) {
        for (unsigned int& t : snap.tex[d]) {
            GLDELETE_TEXTURE(t);
        }
        GLDELETE_FRAMEBUFFER(snap.fbo[d]);
    }
    mGpuSnapshots.pop_back();
}

void DexelStock::FreeSnapshots()
{
    mCpuSnapshots.clear();
    while (!mGpuSnapshots.empty()) {
        FreeLastGpuSnapshot();
    }
}

bool DexelStock::GridRect(const Grid& g, const vec3 lo, const vec3 hi, int rect[4]) const
{
    // the grid's columns and rows a box covers, as [x0, y0, x1, y1); false if none
    rect[0] = std::max(0, (int)std::floor((lo[g.a] - mOrigin[g.a]) / mRes));
    rect[1] = std::max(0, (int)std::floor((lo[g.b] - mOrigin[g.b]) / mRes));
    rect[2] = std::min(g.w, (int)std::ceil((hi[g.a] - mOrigin[g.a]) / mRes) + 1);
    rect[3] = std::min(g.h, (int)std::ceil((hi[g.b] - mOrigin[g.b]) / mRes) + 1);
    return rect[2] > rect[0] && rect[3] > rect[1];
}

void DexelStock::SetupCapture(const Grid& g)
{
    // Orthographic, looking along the grid's axis: one pixel per ray, depth over CaptureDepthRange
    // or twice the grid's extent along its axis, whichever is larger.
    const float depthRange = std::max(CaptureDepthRange, 2.f * (float)mDims[g.axis] * mRes);
    mat4x4 proj = {};
    proj[g.a][0] = 2.f / (g.w * mRes);
    proj[3][0] = -2.f * mOrigin[g.a] / (g.w * mRes) - 1.f;
    proj[g.b][1] = 2.f / (g.h * mRes);
    proj[3][1] = -2.f * mOrigin[g.b] / (g.h * mRes) - 1.f;
    proj[g.axis][2] = 1.f / depthRange;
    proj[3][2] = -mOrigin[g.axis] / depthRange;
    proj[3][3] = 1.f;
    mat4x4 view;
    mat4x4_identity(view);
    vec3 dir = {0, 0, 0};
    dir[g.axis] = 1;

    mCaptureShader.Activate();
    mCaptureShader.SetUniformMat("projection", proj);
    mCaptureShader.SetUniformMat("view", view);
    mCaptureShader.SetUniform3f("dirD", dir);
}

void DexelStock::CaptureSweep(const Grid& g, const int rect[4], const std::function<void()>& draw)
{
    glBindFramebuffer(GL_FRAMEBUFFER, mCaptureFbo);
    glViewport(0, 0, g.w, g.h);
    glScissor(rect[0], rect[1], rect[2] - rect[0], rect[3] - rect[1]);
    SetupCapture(g);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);

    glDrawBuffers(1, &ColorAttachments[0]);
    glClearColor(0, 0, 0, 0);
    glClearDepthf(1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDepthFunc(GL_LESS);
    draw();  // nearest entry into texture 0

    glDrawBuffers(1, &ColorAttachments[1]);
    glClearDepthf(0.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDepthFunc(GL_GREATER);
    draw();  // farthest exit into texture 1
    glClearDepthf(1.f);
    glDepthFunc(GL_LESS);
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
    if (!mValid || !mCpu) {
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

    if (mCpu) {
        // Gather the sweep's triangles, one cut per band. Flush marks the mesh only where material
        // was removed, as a tall tool's box reaches far beyond its cut.
        ForEachBand([&] {
            mCutter.Begin(lo, hi, along);
            drawIntoCutter(mCutter, drawSweep);
            mCutter.End();
        });
        return;
    }

    // the rays to read back for the mesh, and the mesh to make again
    extendBox(mPending, mPendingLo, mPendingHi, lo, hi);
    mMesher.MarkDirty(lo, hi);
    ForEachBand([&] { CutOnCard(lo, hi, drawSweep, along); });
}

void DexelStock::ForEachCapture(
    const vec3 lo,
    const vec3 hi,
    const std::function<void()>& draw,
    const std::function<void(Grid&)>& pass
)
{
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_SCISSOR_TEST);
    for (Grid& g : mGrids) {
        int rect[4];
        if (GridRect(g, lo, hi, rect)) {
            CaptureSweep(g, rect, draw);
            glDisable(GL_DEPTH_TEST);
            glDepthMask(GL_FALSE);
            pass(g);
        }
    }
    glDisable(GL_SCISSOR_TEST);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
    glActiveTexture(GL_TEXTURE0);
}

void DexelStock::CutOnCard(const vec3 lo, const vec3 hi, const std::function<void()>& drawSweep, int along)
{
    // the sweep's capture, then the subtraction and copy back, on each grid it reaches
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    ForEachCapture(lo, hi, drawSweep, [&](Grid& g) {
        // subtract the sweep from each ray, from set 0 into set 1
        glBindFramebuffer(GL_FRAMEBUFFER, g.fbo[1]);
        glDrawBuffers(SetTextures, ColorAttachments);
        const char* names[8] = {"End0", "End1", "End2", "Nrm0", "Nrm1", "Nrm2", "CapIn", "CapOut"};
        StartPass(mSubtractShader, g, names, g.tex[0], SetTextures, true);
        const float sliver = g.axis == along ? DexelCutter::AxisTolerance
                                             : DexelCutter::SliverFraction * mRes;
        mSubtractShader.SetUniform1f("sliver", sliver);
        BindQuad();
        glDrawArrays(GL_TRIANGLES, 0, QuadVertices);

        // and copy back into set 0, only the rays the sweep covers
        glBindFramebuffer(GL_FRAMEBUFFER, g.fbo[0]);
        glDrawBuffers(SetTextures, ColorAttachments);
        StartPass(mCopyShader, g, CopyNames, g.tex[1], SetTextures, true);
        mCopyShader.SetUniform1f("cutting", 1.f);
        glDrawArrays(GL_TRIANGLES, 0, QuadVertices);
    });
}

void DexelStock::ReadBack(Grid& g, const int rect[4])
{
    // read the rays in rect from set 0 into the processor's copy
    const int rw = rect[2] - rect[0];
    const int rh = rect[3] - rect[1];
    std::vector<float> data((size_t)rw * rh * 4);
    glBindFramebuffer(GL_FRAMEBUFFER, g.fbo[0]);
    for (int part = 0; part < SetTextures; part++) {
        glReadBuffer(ColorAttachments[part]);
        glReadPixels(rect[0], rect[1], rw, rh, GL_RGBA, GL_FLOAT, data.data());
        std::vector<float>& dst = part < 3 ? g.ends : g.normals;
        const int offset = (part % 3) * 4;
        for (int y = 0; y < rh; y++) {
            for (int x = 0; x < rw; x++) {
                const size_t r = (size_t)(rect[1] + y) * g.w + rect[0] + x;
                const float* src = &data[((size_t)y * rw + x) * 4];
                for (int c = 0; c < 4; c++) {
                    dst[r * Ends + offset + c] = src[c];
                }
                // the first normal flags a ray that lost detail (see FragShaderDexelSubtract)
                if (part == 3 && src[0] < 0) {
                    dst[r * Ends] = -src[0] - 1.f;
                    mOverflowed = true;
                }
            }
        }
    }
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DexelStock::CatchUpCpuCopy()
{
    // Bring the processor's copy up to date: run the queued cuts, or read back the card's.
    Flush();
    if (mPending) {
        for (Grid& g : mGrids) {
            int rect[4];
            if (GridRect(g, mPendingLo, mPendingHi, rect)) {
                ReadBack(g, rect);
            }
        }
        mPending = false;
    }
}

bool DexelStock::Overflowed()
{
    CatchUpCpuCopy();
    return mOverflowed;
}

bool DexelStock::Sync(double budgetMs)
{
    if (!mValid) {
        return true;
    }
    if (Overflowed()) {
        return false;
    }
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
        // the card's flags are for its probes: its mesh takes each ray as it is
        m.lossy = mCpu && !g.lossy.empty() ? g.lossy.data() : nullptr;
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
