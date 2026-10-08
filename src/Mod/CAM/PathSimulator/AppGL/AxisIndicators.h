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

#pragma once

#include "AxisOverlay.h"
#include "MillMotion.h"
#include "linmath.h"
#include <vector>

namespace CAMSimulator
{

class MillPathSegment;
class SimDisplay;
class SimRotary;
class SimTimeline;
class StockObject;

/** Picks which axis indicators to draw each frame and where, and hands them to AxisOverlay. */
class AxisIndicators
{
public:
    AxisIndicators(
        const SimDisplay& display,
        const SimRotary& rotary,
        const SimTimeline& timeline,
        const std::vector<MillFrame>& frames
    );

    // FreeCAD's X, Y, Z axis colors and origin color, as 0xRRGGBBAA
    void SetColors(unsigned long x, unsigned long y, unsigned long z, unsigned long origin)
    {
        mOverlay.SetColors(x, y, z, origin);
    }
    // device pixels per screen point, used to size the indicators
    void SetPixelRatio(float ratio)
    {
        mPixelRatio = ratio;
    }
    // whether to draw the machine axes in the view corner (hidden when the NaviCube shows them)
    void ShowCornerTriad(bool b)
    {
        mShowCornerTriad = b;
    }
    // where the tool was drawn, in part coordinates, and its rotation; head axes are drawn there
    void SetTool(const vec3 pos, const mat4x4 rot);
    void HideTool()
    {
        mToolShown = false;
    }
    // the Job's zero, in part coordinates: where the work coordinates are drawn
    void SetWorkZero(const mat4x4 zero)
    {
        mat4x4_dup(mWorkZero, zero);
    }

    // Lays out the indicators; showAxes false lays out only the corner triad. current is
    // nullptr before a program is loaded; angles are the rotary positions to draw the axes at.
    void Draw(
        const StockObject& stock,
        const MillPathSegment* current,
        const std::vector<float>& angles,
        bool showAxes
    );
    // paints what Draw() laid out over the drawn frame
    void Paint(QPainter& painter) const
    {
        mOverlay.Paint(painter);
    }

private:
    const SimDisplay& mDisplay;
    const SimRotary& mRotary;
    const SimTimeline& mTimeline;
    const std::vector<MillFrame>& mFrames;
    AxisOverlay mOverlay;
    float mPixelRatio = 1;
    bool mShowCornerTriad = true;
    bool mToolShown = false;
    vec3 mToolPos = {0, 0, 0};
    mat4x4 mToolRot = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    mat4x4 mWorkZero = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
};

}  // namespace CAMSimulator
