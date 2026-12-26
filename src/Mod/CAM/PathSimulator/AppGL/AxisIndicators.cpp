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

#include "AxisIndicators.h"

#include "MillPathSegment.h"
#include "SimDisplay.h"
#include "SimRotary.h"
#include "SimTimeline.h"
#include "StockObject.h"
#include <algorithm>
#include <cctype>

namespace CAMSimulator
{

namespace
{

// fractions of the longest stock side
constexpr float WorkTriadSize = 0.2f;    // work coordinate arrows
constexpr float FrameTriadSize = 0.16f;  // work plane arrows
constexpr float RotaryOverhang = 0.12f;  // how far a rotary axis line extends past the stock
constexpr float RotaryRadius = 0.06f;    // radius of the rotation arrow around an axis
// frames within this of each other, in each entry, are the same frame
constexpr float SameFrame = 1e-4f;

bool sameMatrix(const mat4x4 a, const mat4x4 b)
{
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 4; r++) {
            if (std::fabs(a[c][r] - b[c][r]) > SameFrame) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace

AxisIndicators::AxisIndicators(
    const SimDisplay& display,
    const SimRotary& rotary,
    const SimTimeline& timeline,
    const std::vector<MillFrame>& frames
)
    : mDisplay(display)
    , mRotary(rotary)
    , mTimeline(timeline)
    , mFrames(frames)
{}

void AxisIndicators::Draw(
    const StockObject& stock,
    const MillPathSegment* current,
    const std::vector<float>& angles,
    bool showAxes
)
{
    mat4x4 machineClip, partClip, cameraRot, scene;
    mDisplay.GetOverlayView(machineClip, partClip, cameraRot, scene);
    mOverlay.Begin(mDisplay.Width(), mDisplay.Height(), mPixelRatio);
    if (mShowCornerTriad) {
        mOverlay.CornerTriad(cameraRot);
    }

    if (showAxes) {
        const vec3& size = stock.size;
        const float maxDim = std::max({size[0], size[1], size[2], 1.f});
        // the work arrows would spin during an operation that turns while it cuts, so show only
        // the origin then
        if (current && mTimeline.TurnsWhileCutting(current->op)) {
            mOverlay.Origin(partClip, mWorkZero[3]);
        }
        else {
            mOverlay.Triad(partClip, mWorkZero, WorkTriadSize * maxDim, false);
        }

        // a work plane's own arrows; an operation on the Job's zero, as each of a three-axis
        // Job's is, has none, as they would sit on the work coordinates' arrows
        if (current && !current->continuous) {
            const mat4x4& f = mFrames[current->frameTo].mat;
            mat4x4 identity;
            mat4x4_identity(identity);
            if (!sameMatrix(f, identity) && !sameMatrix(f, mWorkZero)) {
                mOverlay.Triad(partClip, f, FrameTriadSize * maxDim, true);
            }
        }

        // each rotary axis in its current direction, turned by the axes after it in its chain
        const vec3& center = stock.center;
        for (size_t k = 0; k < mRotary.Axes().size(); k++) {
            const SimRotaryAxis& axis = mRotary.Axes()[k];
            quat rot;
            mRotary.AxesRotation(rot, angles, axis.head, k + 1);
            vec3 dir;
            quat_mul_vec3(dir, rot, axis.axis);
            // the color of the linear axis it turns around
            int color = 0;
            for (int c = 1; c < 3; c++) {
                if (std::fabs(axis.axis[c]) > std::fabs(axis.axis[color])) {
                    color = c;
                }
            }
            const char name = axis.name.empty() ? '?' : (char)std::toupper(axis.name[0]);
            const float radius = RotaryRadius * maxDim;
            // The axis is in machine coordinates; drawn on the part, where the table pose and the
            // machine's moves have taken it, it takes the scene off (the scene transposed).
            vec3 onPart;
            for (int r = 0; r < 3; r++) {
                onPart[r] = scene[r][0] * dir[0] + scene[r][1] * dir[1] + scene[r][2] * dir[2];
            }
            // through the stock center and past its ends, a head's axes too: there they stay
            // in view as the head moves about
            const float half = 0.5f
                    * (std::fabs(onPart[0]) * size[0] + std::fabs(onPart[1]) * size[1]
                       + std::fabs(onPart[2]) * size[2])
                + RotaryOverhang * maxDim;
            mOverlay.Rotary(partClip, center, onPart, half, radius, color, name);
        }
    }
}

}  // namespace CAMSimulator
