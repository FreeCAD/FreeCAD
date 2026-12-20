// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This library is free software; you can redistribute it and/or         *
 *   modify it under the terms of the GNU Library General Public           *
 *   License as published by the Free Software Foundation; either          *
 *   version 2 of the License, or (at your option) any later version.      *
 *                                                                         *
 *   This library  is distributed in the hope that it will be useful,      *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with this library; see the file COPYING.LIB. If not,    *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,         *
 *   Suite 330, Boston, MA  02111-1307, USA                                *
 *                                                                         *
 ***************************************************************************/

// Wireframe extraction from STEP (ISO 10303-21) text without a geometry
// kernel, used for the Explorer thumbnails of .step/.stp files.
//
// A STEP B-rep stores its topology explicitly: every EDGE_CURVE names its two
// VERTEX_POINTs and its curve, which is enough to draw the model's edges
// without evaluating any surface. Straight edges are the segment between the
// vertices, circles and ellipses are stepped between the vertex angles and
// B-spline edges are drawn through their control points. Assembly placements
// (NEXT_ASSEMBLY_USAGE_OCCURRENCE + ITEM_DEFINED_TRANSFORMATION, and
// MAPPED_ITEM) are resolved so occurrences do not pile up at the origin.
//
// The code is deliberately tolerant: malformed input produces fewer segments,
// never an exception, and every cross reference is looked up defensively. It
// has no Windows or FreeCAD dependency so it can be unit tested anywhere.

#pragma once

#include <array>
#include <string_view>
#include <vector>

namespace StepWireframe
{

using Point3 = std::array<double, 3>;

struct Segment
{
    Point3 a;
    Point3 b;
};

struct Segment2
{
    double x1, y1, x2, y2;
};

/// Wireframe of every product occurrence of the given STEP text, in world
/// coordinates of the file.
std::vector<Segment> extract(std::string_view text);

/// True when the FILE_NAME record names SolidWorks (SwSTEP), which writes
/// Y-up files. Only the first 4 KiB of the text is looked at.
bool isYUp(std::string_view text);

/// Turns Y-up segments upright: (x, y, z) -> (x, -z, y).
void yUpToZUp(std::vector<Segment>& segments);

/// Isometric projection with Z up as seen from the (+X, -Y, +Z) octant.
/// Coordinates are unscaled, Y points up.
std::vector<Segment2> projectIso(const std::vector<Segment>& segments);

/// Keeps at most `max` segments with an even spread.
std::vector<Segment> thin(const std::vector<Segment>& segments, size_t max);

}  // namespace StepWireframe
