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

#include "MillPathSegment.h"

#include "GlUtils.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <numbers>

constexpr auto pi = std::numbers::pi_v<float>;

#define N_MILL_SLICES 8
#define MAX_SEG_DEG (pi / 4.0f)    // 45 deg
#define MIN_SEG_DEG (pi / 180.0f)  // 1 deg
#define SWEEP_ARC_PAD 1.05f
#define PX 0
#define PY 1
#define PZ 2

namespace CAMSimulator
{

bool IsVerticalMotion(const MillMotion& m1, const MillMotion& m2)
{
    return (m1.z != m2.z && EQ_FLOAT(m1.x, m2.x) && EQ_FLOAT(m1.y, m2.y));
}

bool IsArcMotion(const MillMotion& m)
{
    if (m.cmd != eRotateCCW && m.cmd != eRotateCW) {
        return false;
    }
    return fabs(m.i) > EPSILON || fabs(m.j) > EPSILON;
}

namespace
{

// an arc's pieces are at most this share of the tool's radius long at its outer edge
constexpr float TrailShare = 0.5f;

// the tool's largest radius and the height range of its outline, which includes the tip (0)
void ProfileReach(const EndMill& tool, float& maxR, float& zMin, float& zMax)
{
    maxR = zMin = zMax = 0;
    const std::vector<float>& prof = tool.profilePoints;
    for (size_t i = 0; i + 1 < prof.size(); i += 2) {
        maxR = std::max(maxR, std::fabs(prof[i]));
        zMin = std::min(zMin, prof[i + 1]);
        zMax = std::max(zMax, prof[i + 1]);
    }
}

}  // namespace

float MillPathSegment::mResolution = 1;

MillPathSegment::MillPathSegment(
    const EndMill& _endmill,
    const MillMotion& from,
    const MillMotion& to,
    const mat4x4 frame
)
{
    mat4x4_identity(mShearMat);
    mat4x4_dup(mFrame, frame);
    FrameRotation(mFrameRot, frame);
    MotionPosToVec(mStartPos, from);
    MotionPosToVec(mDiff, to);
    vec3_sub(mDiff, mDiff, mStartPos);
    mXYDistance = sqrtf(mDiff[PX] * mDiff[PX] + mDiff[PY] * mDiff[PY]);
    mZDistance = fabsf(mDiff[PY]);
    mXYZDistance = sqrtf(mXYDistance * mXYDistance + mDiff[PZ] * mDiff[PZ]);
    mXYAngle = atan2f(mDiff[PY], mDiff[PX]);
    endmill = &_endmill;
    mStartAngRad = mStepAngRad = 0;
    if (IsArcMotion(to)) {
        mMotionType = MTCurved;
        mRadius = sqrtf(to.j * to.j + to.i * to.i);
        mSmallRad = mRadius <= endmill->radius;

        // Pieces whose chords stay within cutTolerance of the arc: of the path for a tight arc, of
        // the tool's outer edge for a wide one. At most half the tool's radius long, so while
        // playing the tool hides the piece still to cut.
        const float reach = mSmallRad ? mRadius : mRadius + endmill->radius;
        const float ratio = std::min(endmill->cutTolerance / std::max(reach, EPSILON), 1.f);
        const float hidden = TrailShare * endmill->radius / std::max(reach, EPSILON);
        mStepAngRad = std::clamp(std::min(2.f * acosf(1.f - ratio), hidden), MIN_SEG_DEG, MAX_SEG_DEG);

        MotionPosToVec(mCenter, from);
        mCenter[PX] += to.i;
        mCenter[PY] += to.j;
        mArcDir = to.cmd == eRotateCCW ? -1.f : 1.f;
        mStartAngRad = atan2f(mCenter[PX] - from.x, from.y - mCenter[PY]);
        float endAng = atan2f(mCenter[PX] - to.x, to.y - mCenter[PY]);
        mSweepAng = (mStartAngRad - endAng) * mArcDir;
        if (mSweepAng < EPSILON) {
            mSweepAng += pi * 2;
        }
        numSimSteps = (int)(mSweepAng / mStepAngRad) + 1;
        mStepAngRad = mArcDir * mSweepAng / numSimSteps;
        // A tight arc is cut with the tool's own shapes (see render). It must not copy them into
        // mShape: that would share their buffers, which the destructor then frees.
        if (!mSmallRad) {
            endmill->GenerateArcSegmentDL(
                mRadius,
                mStepAngRad * SWEEP_ARC_PAD,
                mDiff[PZ] / numSimSteps,
                &mShape
            );
        }

        isMultyPart = true;
    }
    else {
        numSimSteps = (int)(mXYZDistance / mResolution);
        if (numSimSteps == 0) {
            numSimSteps = 1;
        }
        isMultyPart = false;
        mStepDistance = mXYDistance / numSimSteps;
        mStepLength[PX] = mDiff[PX];
        mStepLength[PY] = mDiff[PY];
        mStepLength[PZ] = mDiff[PZ];
        vec3_scale(mStepLength, mStepLength, 1.f / (float)numSimSteps);

        if (IsVerticalMotion(from, to)) {
            mMotionType = MTVertical;
        }
        else {
            mMotionType = MTHorizontal;
            mShearMat[0][2] = mDiff[PZ] / mXYDistance;
        }
    }

    assert(numSimSteps >= 0);
}

MillPathSegment::~MillPathSegment()
{
    mShape.FreeResources();
}

void MillPathSegment::AppendPathPoints(std::vector<MillPathPosition>& pointsBuffer)
{
    MillPathPosition mpPos;
    if (mMotionType == MTCurved) {
        float ang = mStartAngRad;
        float z = mStartPos[PZ];
        float zStep = mDiff[PZ] / numSimSteps;
        for (int i = 1; i <= numSimSteps; i++) {
            ang -= mStepAngRad;
            z += zStep;
            vec3 world;
            FramePosToWorld(
                world,
                mFrame,
                mCenter[PX] - sinf(ang) * mRadius,
                mCenter[PY] + cosf(ang) * mRadius,
                z
            );
            mpPos.X = world[PX];
            mpPos.Y = world[PY];
            mpPos.Z = world[PZ];
            mpPos.SegmentId = segmentIndex;
            pointsBuffer.push_back(mpPos);
        }
    }
    else {
        vec3 world;
        FramePosToWorld(
            world,
            mFrame,
            mStartPos[PX] + mDiff[PX],
            mStartPos[PY] + mDiff[PY],
            mStartPos[PZ] + mDiff[PZ]
        );
        mpPos.X = world[PX];
        mpPos.Y = world[PY];
        mpPos.Z = world[PZ];
        mpPos.SegmentId = segmentIndex;
        pointsBuffer.push_back(mpPos);
    }
}

void MillPathSegment::render(int step, int from, bool closed)
{
    mStepNumber = step;
    const Shape& path = closed ? endmill->closedPathShape : endmill->pathShape;
    mat4x4 mat, mat2, rmat;
    mat4x4_dup(mat, mFrame);
    mat4x4_dup(rmat, mFrameRot);
    if (mMotionType == MTCurved && mSmallRad) {
        // Tight arc (radius not larger than the tool's): sweep the tool along the chord from the
        // previous step to this one, like a straight move, and draw the whole tool only at the
        // arc start. Drawing the whole tool at every step left dimples between the steps.
        const float a0 = mStartAngRad - (step - 1) * mStepAngRad;
        const float a1 = a0 - mStepAngRad;
        const float dz = mDiff[PZ] / numSimSteps;
        const float z0 = mCenter[PZ] + dz * (step - 1);
        const float x0 = mCenter[PX] - sinf(a0) * mRadius;
        const float y0 = mCenter[PY] + cosf(a0) * mRadius;
        const float dx = mCenter[PX] - sinf(a1) * mRadius - x0;
        const float dy = mCenter[PY] + cosf(a1) * mRadius - y0;
        const float len = sqrtf(dx * dx + dy * dy);
        mat4x4_translate_in_place(mat, x0, y0, z0);
        if (step == 1 || len < EPSILON) {
            endmill->toolShape.Render(mat, rmat);
        }
        if (len >= EPSILON) {
            const float ang = atan2f(dy, dx);
            mat4x4_rotate_Z(mat, mat, ang);
            mat4x4_rotate_Z(rmat, rmat, ang);
            mat4x4 shear;
            mat4x4_identity(shear);
            shear[0][2] = dz / len;
            mat4x4_mul(mat2, mat, shear);
            mat4x4_scale_aniso(mat2, mat2, len, 1, 1);
            path.Render(mat2, rmat);
            mat4x4_translate_in_place(mat, len, 0, dz);
            endmill->halfToolShape.Render(mat, rmat);
        }
    }
    else if (mMotionType == MTCurved) {
        mat4x4_translate_in_place(
            mat,
            mCenter[PX],
            mCenter[PY],
            mCenter[PZ] + mDiff[PZ] * (step - 1) / numSimSteps
        );
        mat4x4_rotate_Z(mat, mat, mStartAngRad - (step - 1) * mStepAngRad);
        mat4x4_rotate_Z(rmat, rmat, mStartAngRad - (step - 1) * mStepAngRad);
        mShape.Render(mat, rmat);
        // the last piece ends in the whole tool
        if (step == numSimSteps) {
            mat4x4_rotate_Z(mat, mat, -mStepAngRad);
            mat4x4_rotate_Z(rmat, rmat, -mStepAngRad);
            mat4x4_translate_in_place(mat, 0, mRadius, mDiff[PZ] / numSimSteps);
            endmill->toolShape.Render(mat, rmat);
        }
    }
    else {
        if (mMotionType == MTVertical) {
            // the tool at the lowest point of its travel from step `from` to this step
            const int lowest = mStepLength[PZ] > 0 ? from : step;
            mat4x4_translate_in_place(
                mat,
                mStartPos[PX],
                mStartPos[PY],
                mStartPos[PZ] + lowest * mStepLength[PZ]
            );
            endmill->toolShape.Render(mat, rmat);
        }
        else {
            // Sweep from step `from` to this step. The end tool goes where the tool has got to,
            // at the depth reached so far, not the move's final depth.
            float renderDist = (step - from) * mStepDistance;
            mat4x4_translate_in_place_v(mat, mStartPos);
            mat4x4_rotate_Z(mat, mat, mXYAngle);
            mat4x4_rotate_Z(rmat, rmat, mXYAngle);
            mat4x4_translate_in_place(mat, from * mStepDistance, 0, from * mStepLength[PZ]);
            mat4x4_dup(mat2, mat);
            if (mDiff[PZ] != 0.0) {
                mat4x4_mul(mat2, mat2, mShearMat);
            }
            mat4x4_scale_aniso(mat2, mat2, renderDist, 1, 1);
            path.Render(mat2, rmat);
            mat4x4_translate_in_place(mat, renderDist, 0, (step - from) * mStepLength[PZ]);
            endmill->halfToolShape.Render(mat, rmat);
        }
    }
}

void MillPathSegment::GetHeadPosition(vec3 headPos)
{
    GetProgramPosition(mStepNumber, mHeadPos);
    FramePosToWorld(headPos, mFrame, mHeadPos[PX], mHeadPos[PY], mHeadPos[PZ]);
}

void MillPathSegment::GetProgramPosition(float step, vec3 pos) const
{
    if (mMotionType == MTCurved) {
        float angRad = mStartAngRad - step * mStepAngRad;
        vec3_set(pos, -mRadius * sinf(angRad), mRadius * cosf(angRad), mDiff[PZ] * step / numSimSteps);
        vec3_add(pos, pos, mCenter);
    }
    else {
        vec3 along;
        vec3_scale(along, mStepLength, step);
        vec3_add(pos, along, mStartPos);
    }
}

void MillPathSegment::GetToolRotation(mat4x4 rot) const
{
    mat4x4_dup(rot, mFrameRot);
}

int MillPathSegment::AlongAxis() const
{
    if (continuous) {
        return -1;
    }
    // the tool's axis is the turned Z; tilted less than about 0.03 degrees counts as along
    constexpr float alongCos = 0.9999999f;
    for (int c = 0; c < 3; c++) {
        if (std::fabs(mFrameRot[2][c]) > alongCos) {
            return c;
        }
    }
    return -1;
}

void MillPathSegment::BoundingBox(vec3 lo, vec3 hi) const
{
    // World box of the tool's sweep: the path's box in the segment frame, widened by the tool
    // profile, then taken through the frame.
    float maxR, zMin, zMax;
    ProfileReach(*endmill, maxR, zMin, zMax);
    vec3 pLo, pHi;
    for (int c = 0; c < 3; c++) {
        pLo[c] = std::min(mStartPos[c], mStartPos[c] + mDiff[c]);
        pHi[c] = std::max(mStartPos[c], mStartPos[c] + mDiff[c]);
    }
    if (mMotionType == MTCurved) {
        // use the whole circle, for simplicity
        for (int c = 0; c < 2; c++) {
            pLo[c] = std::min(pLo[c], mCenter[c] - mRadius);
            pHi[c] = std::max(pHi[c], mCenter[c] + mRadius);
        }
    }
    const float boxLo[3] = {pLo[0] - maxR, pLo[1] - maxR, pLo[2] + zMin};
    const float boxHi[3] = {pHi[0] + maxR, pHi[1] + maxR, pHi[2] + zMax};
    MovedBox(mFrame, boxLo, boxHi, lo, hi);
}

void MillPathSegment::SweptBox(float t0, float t1, float zPad, vec3 lo, vec3 hi, float height) const
{
    // the tool's reach about its tip, or that of the tool up to height
    float maxR, zMin, zMax;
    ProfileReach(*endmill, maxR, zMin, zMax);
    if (height > 0) {
        maxR = std::min(maxR, 0.5f * endmill->WidthAt(height));
        zMax = std::min(zMax, zMin + height);
    }
    // the tip at fraction t of the way along the segment, in the segment's frame
    auto tipAt = [this](float t, vec3 at) {
        if (mMotionType == MTCurved) {
            const float angle = mStartAngRad - t * mArcDir * mSweepAng;
            vec3_set(
                at,
                mCenter[PX] - sinf(angle) * mRadius,
                mCenter[PY] + cosf(angle) * mRadius,
                mStartPos[PZ] + t * mDiff[PZ]
            );
            return;
        }
        for (int c = 0; c < 3; c++) {
            at[c] = mStartPos[c] + t * mDiff[c];
        }
    };
    vec3 from;
    vec3 to;
    tipAt(t0, from);
    tipAt(t1, to);
    // an arc's piece bulges out of the box of its ends by at most its length
    const float bulge = mMotionType == MTCurved ? mRadius * mSweepAng * (t1 - t0) : 0.f;
    const float boxLo[3] = {
        std::min(from[PX], to[PX]) - maxR - bulge,
        std::min(from[PY], to[PY]) - maxR - bulge,
        std::min(from[PZ], to[PZ]) + zMin - zPad
    };
    const float boxHi[3] = {
        std::max(from[PX], to[PX]) + maxR + bulge,
        std::max(from[PY], to[PY]) + maxR + bulge,
        std::max(from[PZ], to[PZ]) + zMax + zPad
    };
    MovedBox(mFrame, boxLo, boxHi, lo, hi);
}

void MillPathSegment::StepBox(int fromStep, int toStep, vec3 lo, vec3 hi) const
{
    // The steps as fractions of the way along. A wide arc's pieces turn SWEEP_ARC_PAD steps'
    // worth, so their heights are padded by a step's rise.
    float t0 = 0;
    float t1 = 1;
    float zPad = 0;
    if (mMotionType == MTCurved) {
        const int pieces = std::max(1, numSimSteps);
        t0 = (float)fromStep / (float)pieces;
        t1 = ((float)toStep + (mSmallRad ? 0.f : SWEEP_ARC_PAD - 1.f)) / (float)pieces;
        zPad = std::fabs(mDiff[PZ]) / (float)pieces;
    }
    else if (numSimSteps > 0) {
        t0 = (float)fromStep / (float)numSimSteps;
        t1 = (float)toStep / (float)numSimSteps;
    }
    SweptBox(std::clamp(t0, 0.f, 1.f), std::clamp(t1, 0.f, 1.f), zPad, lo, hi);
}

void MillPathSegment::ForEachSweptBox(
    float pieceLength,
    float height,
    const std::function<void(const vec3, const vec3)>& fn
) const
{
    const int pieces = std::max(1, (int)std::ceil(Length() / std::max(pieceLength, EPSILON)));
    for (int k = 1; k <= pieces; k++) {
        vec3 lo;
        vec3 hi;
        SweptBox((float)(k - 1) / (float)pieces, (float)k / (float)pieces, 0.f, lo, hi, height);
        fn(lo, hi);
    }
}

float MillPathSegment::Length() const
{
    if (mMotionType == MTCurved) {
        // helix length: the unrolled arc length combined with the rise
        const float arc = mRadius * mSweepAng;
        return sqrtf(arc * arc + mDiff[PZ] * mDiff[PZ]);
    }
    return mXYZDistance;
}

void MillPathSegment::SetMinSimSteps(int steps)
{
    if (mMotionType == MTCurved || numSimSteps >= steps) {
        return;
    }
    numSimSteps = steps;
    mStepDistance = mXYDistance / numSimSteps;
    vec3_scale(mStepLength, mDiff, 1.f / (float)numSimSteps);
}

float MillPathSegment::SetQuality(float quality, float maxStockDimension)
{
    mResolution = maxStockDimension * 0.05 / quality;
    if (mResolution > 4) {
        mResolution = 4;
    }
    if (mResolution < 0.5) {
        mResolution = 0.5;
    }
    return mResolution;
}

}  // namespace CAMSimulator
