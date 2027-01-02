// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileNotice: Part of the FreeCAD project.

#pragma once

#include <utility>
#include <vector>

namespace CAMSimulator
{

struct MillPathPosition
{
    float X, Y, Z;
    int SegmentId;
};

class MillPathLine
{
public:
    void GenerateModel();
    void SetupVertexAttibs();
    void Clear();
    void Render();
    // the line of operation op only; all of it for an operation not known
    void Render(int op);
    // the points appended between these belong to operation op
    void BeginOperationPoints(int op);
    void EndOperationPoints(int op);

public:
    std::vector<MillPathPosition> MillPathPointsBuffer;
    // each operation's first point and the point after its last, by operation; -1 for one with
    // none
    std::vector<std::pair<int, int>> OpRanges;

protected:
    unsigned int mVbo = 0;
    int mNumVerts;
};

}  // namespace CAMSimulator
