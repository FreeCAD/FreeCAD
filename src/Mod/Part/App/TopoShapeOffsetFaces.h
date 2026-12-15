// SPDX-License-Identifier: LGPL-2.1-or-later
/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 The FreeCAD Project Association                     *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

// Internal steps of TopoShape::makeElementOffsetFaces. The public entry point is in TopoShape.h;
// this header exists so that every step can be tested on its own.

#ifndef PART_TOPOSHAPEOFFSETFACES_H
#define PART_TOPOSHAPEOFFSETFACES_H

#include <utility>
#include <vector>

#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>

#include <Mod/Part/PartGlobal.h>

namespace Part
{

/// A face of the source shape and the signed distance it moves along its normal.
using FaceDistances = std::vector<std::pair<TopoDS_Face, double>>;

/** Expand a selection to whole smooth groups.
 *
 * A face joined to a selected face across an edge where both surfaces are tangent or coplanar
 * joins the group, transitively. Every face of a group gets the group's distance. The result is
 * ordered by face index in the source.
 *
 * @throw Base::CADKernelError if a group has faces with different distances
 */
PartExport FaceDistances expandSmoothGroups(const TopoDS_Shape& source, const FaceDistances& selection);

}  // namespace Part

#endif  // PART_TOPOSHAPEOFFSETFACES_H
