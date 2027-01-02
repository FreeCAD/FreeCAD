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

#include "EndMill.h"
#include "MillMotion.h"
#include "MillPathLine.h"
#include "SimShapes.h"
#include "linmath.h"
#include <functional>

namespace CAMSimulator
{

enum MotionType
{
    MTVertical = 0,
    MTHorizontal,
    MTCurved
};

class MillPathSegment
{
public:
    /// <summary>
    /// Create a mill path segment primitive
    /// </summary>
    /// <param name="endmill">Mill object</param>
    /// <param name="from">Start point</param>
    /// <param name="to">End point</param>
    /// <param name="frame">Frame both points are given in; places the segment in the world</param>
    MillPathSegment(
        const EndMill& endmill,
        const MillMotion& from,
        const MillMotion& to,
        const mat4x4 frame
    );
    virtual ~MillPathSegment();

    virtual void AppendPathPoints(std::vector<MillPathPosition>& pointsBuffer);
    // Draws the tool's sweep up to substep; straight and vertical moves start it at step `from`.
    // closed: as one closed shape, which CSG needs (see EndMill::closedPathShape).
    virtual void render(int substep, int from = 0, bool closed = false);
    virtual void GetHeadPosition(vec3 headPos);
    // the tool tip at a step, in the coordinates the program gives it (its frame's)
    void GetProgramPosition(float step, vec3 pos) const;
    void GetToolRotation(mat4x4 rot) const;
    // The world axis (0, 1 or 2) the tool's axis runs along on this move, or -1 when it is tilted
    // off all of them or turns during the move.
    int AlongAxis() const;
    void SetMinSimSteps(int steps);
    float Length() const;
    void BoundingBox(vec3 lo, vec3 hi) const;
    // the world box of the tool's sweep over steps (fromStep, toStep], as render draws it
    void StepBox(int fromStep, int toStep, vec3 lo, vec3 hi) const;
    // Calls fn with the world box of the sweep over each piece no longer than pieceLength; with
    // height > 0, only the tool up to that height above its tip counts.
    void ForEachSweptBox(
        float pieceLength,
        float height,
        const std::function<void(const vec3, const vec3)>& fn
    ) const;
    // the step to place the tool at; between two steps on its way along the move
    void SetStepNumber(float step)
    {
        mStepNumber = step;
    }
    static float SetQuality(float quality, float maxStockDimension);  // 1 minimum, 10 maximum
    // how long a line's steps are, mm
    static float Resolution()
    {
        return mResolution;
    }

public:
    const EndMill* endmill = nullptr;
    bool isMultyPart;
    bool isCutting = true;  // false for a move that changes the tool axis between frames
    int frameFrom = 0;      // frame of the motion the segment starts from
    int frameTo = 0;        // frame the segment is given and drawn in
    float feed = 0;         // mm/s, 0 when not known
    float spindle = 0;      // rpm, 0 when stopped or not known
    bool isRapid = false;
    double duration = 0;   // seconds the machine takes for the segment
    double startTime = 0;  // seconds from program start to the segment's start
    int firstStep = 0;     // simulation step the segment starts at
    int op = -1;           // operation the segment's move belongs to
    float turn = 0;        // degrees between the two poses of an index segment; 0 for a normal move
    float axisTurn = 0;    // rotary travel over the index summed over the axes, degrees, if known
    float rotaryTime = 0;  // seconds of the segment's duration spent turning the rotaries
    bool index = false;    // rotaries turn between frames; the tool cuts nothing new
    // playback may pause before it: after an M00 or M01 (programStop), or for a new tool (newTool)
    bool programStop = false;
    bool newTool = false;
    // Its operation leaves stock for a later one, so its cuts near the model are not the finished
    // surface and get no closer rays there (a fine tool's own still apply).
    bool roughing = false;
    bool continuous = false;  // program turns the rotaries while cutting (XYZA moves and similar)
    std::vector<float> angFrom, angTo;  // rotary positions at the segment ends, degrees
    float machineLength = 0;            // continuous move: machine X, Y, Z travel
    float rotaryTravel = 0;             // continuous move: largest rotary travel, degrees
    vec3 machineFrom = {0, 0, 0};       // continuous move: end points in machine coordinates
    vec3 machineTo = {0, 0, 0};
    float indexTravel = -1;  // index: how far the machine's linear axes go, -1 until known
    int numSimSteps;
    int indexInArray = -1;
    int segmentIndex = -1;

protected:
    // the world box of the tool from fraction t0 to t1 of the way, its height padded by zPad
    void SweptBox(float t0, float t1, float zPad, vec3 lo, vec3 hi, float height = 0) const;

    mat4x4 mShearMat;
    mat4x4 mFrame;
    mat4x4 mFrameRot;
    Shape mShape;
    float mXYDistance;
    float mXYZDistance;
    float mZDistance;
    float mXYAngle;
    float mStartAngRad;
    float mStepAngRad;
    float mStepDistance = 0;
    float mSweepAng;
    float mRadius = 0;
    float mArcDir = 0;
    bool mSmallRad = false;
    float mStepNumber = 0;

    static float mResolution;

    vec3 mDiff;
    vec3 mStepLength = {0};
    vec3 mCenter = {0};
    vec3 mStartPos;
    vec3 mHeadPos = {0};
    MotionType mMotionType;
};

}  // namespace CAMSimulator
