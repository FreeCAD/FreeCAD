// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileNotice: Part of the FreeCAD project.

#include "MillPathLine.h"

#include <algorithm>

#include "Shader.h"

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

namespace CAMSimulator
{

void MillPathLine::GenerateModel()
{
    mNumVerts = MillPathPointsBuffer.size();
    void* vbuffer = MillPathPointsBuffer.data();

    // vertex buffer
    glGenBuffers(1, &mVbo);
    glBindBuffer(GL_ARRAY_BUFFER, mVbo);
    glBufferData(GL_ARRAY_BUFFER, mNumVerts * sizeof(MillPathPosition), vbuffer, GL_STATIC_DRAW);

    // free
    MillPathPointsBuffer.clear();
}

void MillPathLine::SetupVertexAttibs()
{
    glBindBuffer(GL_ARRAY_BUFFER, mVbo);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(MillPathPosition),
        (void*)offsetof(MillPathPosition, X)
    );
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        1,
        GL_INT,
        GL_FALSE,
        sizeof(MillPathPosition),
        (void*)offsetof(MillPathPosition, SegmentId)
    );
}

void MillPathLine::Clear()
{
    MillPathPointsBuffer.clear();
    OpRanges.clear();
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    GLDELETE_BUFFER(mVbo);
}

void MillPathLine::Render()
{
    SetupVertexAttibs();
    glDrawArrays(GL_LINE_STRIP, 0, mNumVerts);
}

void MillPathLine::Render(int op)
{
    if (op < 0 || op >= (int)OpRanges.size()) {
        Render();
        return;
    }
    const auto [first, end] = OpRanges[op];
    if (first < 0 || end - first < 2) {
        return;
    }
    SetupVertexAttibs();
    glDrawArrays(GL_LINE_STRIP, first, std::min(end, mNumVerts) - first);
}

void MillPathLine::BeginOperationPoints(int op)
{
    if (op < 0) {
        return;
    }
    if ((int)OpRanges.size() <= op) {
        OpRanges.resize(op + 1, {-1, -1});
    }
    // the line starts at the point before, where the tool was when the operation began
    if (OpRanges[op].first < 0) {
        OpRanges[op].first = std::max(0, (int)MillPathPointsBuffer.size() - 1);
    }
}

void MillPathLine::EndOperationPoints(int op)
{
    if (op >= 0 && op < (int)OpRanges.size()) {
        OpRanges[op].second = (int)MillPathPointsBuffer.size();
    }
}

}  // namespace CAMSimulator
