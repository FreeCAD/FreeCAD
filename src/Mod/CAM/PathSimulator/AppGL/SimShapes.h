// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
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

#pragma once

#include <QOpenGLFunctions>
#include <algorithm>
#include <memory>
#include <utility>
#include <vector>
#include "linmath.h"

#define SET_DUAL(var, idx, y, z) \
    { \
        var[idx++] = y; \
        var[idx++] = z; \
    }
#define SET_TRIPLE(var, idx, x, y, z) \
    { \
        var[idx++] = x; \
        var[idx++] = y; \
        var[idx++] = z; \
    }

#define SET_TRIPLE_OFFS(var, idx, offs, x, y, z) \
    { \
        var[idx++] = x + offs; \
        var[idx++] = y + offs; \
        var[idx++] = z + offs; \
    }

namespace CAMSimulator
{
typedef unsigned int uint;

// vertices a mesh can index with 16-bit (GLushort) indices
constexpr int MaxShortVertices = 65536;

struct Vertex
{
    Vertex()
        : Vertex(0, 0, 0)
    {}
    Vertex(float _x, float _y, float _z, float _nx = 0, float _ny = 0, float _nz = 0)
    {
        x = _x;
        y = _y;
        z = _z;
        nx = _nx;
        ny = _ny;
        nz = _nz;
    }
    float x, y, z;
    float nx, ny, nz;
};

// The box of verts, its low and its high corner; low above high without any.
inline void VertexBounds(const std::vector<Vertex>& verts, float lo[3], float hi[3])
{
    for (int c = 0; c < 3; c++) {
        lo[c] = 1e30f;
        hi[c] = -1e30f;
    }
    for (const Vertex& v : verts) {
        const float p[3] = {v.x, v.y, v.z};
        for (int c = 0; c < 3; c++) {
            lo[c] = std::min(lo[c], p[c]);
            hi[c] = std::max(hi[c], p[c]);
        }
    }
}

class Shape
{
public:
    Shape()
    {}
    ~Shape();

public:
    uint vbo = 0;
    uint ibo = 0;
    int numIndices = 0;

    // CPU copy of the triangles, for the CPU dexel cutter's rays
    std::shared_ptr<const std::vector<Vertex>> cpuVerts;
    std::shared_ptr<const std::vector<GLushort>> cpuIndices;

    // While set, Render(model, normal) passes the shape to this callback instead of drawing it
    using Capture
        = void (*)(void* context, const Shape& shape, const mat4x4& model, const mat4x4& normal);
    static Capture sCapture;
    static void* sCaptureContext;

    // A tool that narrows and widens again is meshed as convex bands: bands[k] is band k's index
    // range (first, count); without bands the whole mesh is band 0. While sBand >= 0,
    // Render(model, normal) draws only that band and raises sBands to the shape's band count.
    std::vector<std::pair<int, int>> bands;
    static int sBand;
    static int sBands;
    // The indices of the band sBand selects; false if the shape has no such band.
    bool BandRange(int& first, int& count) const;

public:
    void Render() const;
    void Render(const mat4x4& modelMat, const mat4x4& normallMat) const;
    void FreeResources();
    void SetModelData(const std::vector<Vertex>& vbuffer, const std::vector<GLushort>& ibuffer);
    // Takes the meshes of parts as its bands, in order, and frees the parts.
    void SetBands(std::vector<Shape>& parts);
    void RotateProfile(
        const float* profPoints,
        int nPoints,
        float distance,
        float deltaHeight,
        int nSlices,
        bool isHalfTurn
    );
    void ExtrudeProfileRadial(
        const float* profPoints,
        int nPoints,
        float radius,
        float angleRad,
        float deltaHeight,
        bool capStart,
        bool capEnd
    );
    void ExtrudeProfileLinear(
        const float* profPoints,
        int nPoints,
        float fromX,
        float toX,
        float fromZ,
        float toZ,
        bool capStart,
        bool capEnd
    );

    static void GenerateSinTable(int nSlices);
    static std::vector<float> sinTable;
    static std::vector<float> cosTable;
    static int lastNumSlices;

protected:
    void GenerateModel(const float* vbuffer, const GLushort* ibuffer, int numVerts, int numIndices);
    void SetupVertexAttribs() const;
    void CalculateExtrudeBufferSizes(
        int nProfilePoints,
        bool capStart,
        bool capEnd,
        int* numVerts,
        int* numIndices,
        int* vc1idx,
        int* vc2idx,
        int* ic1idx,
        int* ic2idx
    );
};

}  // namespace CAMSimulator
