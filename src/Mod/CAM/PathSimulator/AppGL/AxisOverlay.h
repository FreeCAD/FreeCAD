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

#pragma once

#include "linmath.h"
#include <QColor>
#include <QPainterPath>
#include <QString>
#include <map>
#include <utility>
#include <vector>

class QPainter;

namespace CAMSimulator
{

// Axis indicators drawn flat in screen space over the simulation, in FreeCAD's axis colors:
// a machine triad in the corner, the work origin triad, the work plane triad, and rotary axes
// with an arrow for the positive turn. Each stroke has a dark outline so it reads on any stock.
// Per frame: Begin(), any shape methods, then Paint() once the frame is drawn.
class AxisOverlay
{
public:
    // colors in FreeCAD's preference format, 0xRRGGBBAA; the alpha is ignored
    void SetColors(unsigned long x, unsigned long y, unsigned long z, unsigned long origin);

    // start a frame; width and height in pixels, scale in pixels per screen point
    void Begin(int width, int height, float scale);

    // the machine axes in the upper right corner, oriented by rot, the view's rotation
    void CornerTriad(const mat4x4 rot);

    // a triad on frame's axes, each length long; local (a work plane) is lighter with primed letters
    void Triad(const mat4x4 clip, const mat4x4 frame, float length, bool local);

    // only the origin dot
    void Origin(const mat4x4 clip, const vec3 origin);

    // a rotary axis line through pivot along dir, with an arrowed arc at its positive end;
    // colorIndex (0 to 2) is the linear axis it turns about
    void Rotary(
        const mat4x4 clip,
        const vec3 pivot,
        const vec3 dir,
        float halfLength,
        float radius,
        int colorIndex,
        char name
    );

    // paint everything collected since Begin() over the drawn frame
    void Paint(QPainter& painter) const;

private:
    // a stroke (width in points) or a filled shape, in the widget's points
    struct Item
    {
        QPainterPath path;
        QColor color;
        float width;
        bool fill;
    };
    // project p to pixel coordinates; false when the point is behind the eye
    bool Project(const mat4x4 clip, const vec3 p, float out[2], float* depth = nullptr) const;
    // a point in pixels (GL's y up) in the widget's points (y down)
    QPointF ToWidget(const float p[2]) const;
    // shape helpers in pixels; each adds an item, drawn with a dark outline under it
    void Segment(const float a[2], const float b[2], float width, const float color[4]);
    void Arrow(const float from[2], const float to[2], float width, float head, const float color[4]);
    void Triangle(const float p0[2], const float p1[2], const float p2[2], const float color[4]);
    void Label(const QString& text, const float at[2], float size, const float color[4]);
    void Dot(const float at[2], float radius, const float color[4]);

    // RGBA for the X, Y and Z axes and the origin
    float mColors[4][4] = {};
    int mWidth = 1;
    int mHeight = 1;
    float mScale = 1;
    // what this frame paints, in order: outlines first, fills over them
    std::vector<Item> mItems;
    // each label's letters as laid out, centered on the origin, by text and pixel size
    std::map<std::pair<QString, int>, QPainterPath> mLabels;
};

}  // namespace CAMSimulator
