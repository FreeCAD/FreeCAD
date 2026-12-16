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

#include <cmath>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include <BRep_Tool.hxx>
#include <GeomAPI_ProjectPointOnSurf.hxx>
#include <GeomLProp_SLProps.hxx>
#include <Geom_Curve.hxx>
#include <Geom_Surface.hxx>
#include <Precision.hxx>
#include <TopExp.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include <Base/Console.h>
#include <Base/Exception.h>

#include "TopoShapeOffsetFaces.h"

namespace Part
{

namespace
{

// Two surfaces are smooth along an edge when their normals differ by less than this (rad).
constexpr double smoothAngle = 1e-6;
// Two distances of one group are equal when they differ by less than this.
constexpr double sameDistance = 1e-12;

const char* const conflictRemedy
    = "give the faces of the group one distance, or select a single face of it";

std::string elementName(const TopTools_IndexedMapOfShape& map, const TopoDS_Shape& shape, const char* type)
{
    return std::string(type) + std::to_string(map.FindIndex(shape));
}

std::string format(double value)
{
    std::ostringstream str;
    str << value;
    return str.str();
}

/// Normal of the oriented face at the point of its surface nearest to p.
bool faceNormalAt(const TopoDS_Face& face, const gp_Pnt& p, gp_Dir& normal)
{
    Handle(Geom_Surface) surface = BRep_Tool::Surface(face);
    GeomAPI_ProjectPointOnSurf projection(p, surface);
    if (!projection.IsDone() || projection.NbPoints() == 0) {
        return false;
    }
    double u {};
    double v {};
    projection.LowerDistanceParameters(u, v);
    GeomLProp_SLProps props(surface, u, v, 1, Precision::Confusion());
    if (!props.IsNormalDefined()) {
        return false;
    }
    normal = props.Normal();
    if (face.Orientation() == TopAbs_REVERSED) {
        normal.Reverse();
    }
    return true;
}

/// True if both faces have the same normal along the whole edge (sampled at 5 points).
bool isSmoothEdge(const TopoDS_Edge& edge, const TopoDS_Face& face1, const TopoDS_Face& face2)
{
    constexpr int samples = 5;
    double first {};
    double last {};
    Handle(Geom_Curve) curve = BRep_Tool::Curve(edge, first, last);
    if (curve.IsNull()) {
        return false;
    }
    for (int k = 0; k < samples; ++k) {
        gp_Pnt p = curve->Value(first + (last - first) * (k + 0.5) / samples);
        gp_Dir n1;
        gp_Dir n2;
        if (!faceNormalAt(face1, p, n1) || !faceNormalAt(face2, p, n2)) {
            return false;
        }
        if (n1.Angle(n2) > smoothAngle) {
            return false;
        }
    }
    return true;
}

int findRoot(std::vector<int>& parent, int i)
{
    while (parent[i] != i) {
        parent[i] = parent[parent[i]];
        i = parent[i];
    }
    return i;
}

}  // namespace

FaceDistances expandSmoothGroups(const TopoDS_Shape& source, const FaceDistances& selection)
{
    TopTools_IndexedMapOfShape faces;
    TopExp::MapShapes(source, TopAbs_FACE, faces);
    TopTools_IndexedDataMapOfShapeListOfShape edgeFaces;
    TopExp::MapShapesAndUniqueAncestors(source, TopAbs_EDGE, TopAbs_FACE, edgeFaces);

    // union-find over faces joined by smooth edges
    std::vector<int> parent(faces.Extent() + 1);
    std::iota(parent.begin(), parent.end(), 0);
    for (int i = 1; i <= edgeFaces.Extent(); ++i) {
        const TopTools_ListOfShape& adjacent = edgeFaces(i);
        if (adjacent.Extent() != 2) {
            continue;  // seam edge or free edge
        }
        const TopoDS_Face& face1 = TopoDS::Face(adjacent.First());
        const TopoDS_Face& face2 = TopoDS::Face(adjacent.Last());
        if (isSmoothEdge(TopoDS::Edge(edgeFaces.FindKey(i)), face1, face2)) {
            parent[findRoot(parent, faces.FindIndex(face1))] = findRoot(parent, faces.FindIndex(face2));
        }
    }

    // one distance per group
    std::vector<bool> hasDistance(faces.Extent() + 1, false);
    std::vector<double> groupDistance(faces.Extent() + 1, 0.0);
    std::vector<int> groupFace(faces.Extent() + 1, 0);
    for (const auto& [face, distance] : selection) {
        int index = faces.FindIndex(face);
        if (index == 0) {
            FC_THROWM(
                Base::CADKernelError,
                "Offset faces: selected face is not part of the source shape"
            );
        }
        int root = findRoot(parent, index);
        if (!hasDistance[root]) {
            hasDistance[root] = true;
            groupDistance[root] = distance;
            groupFace[root] = index;
        }
        else if (std::abs(groupDistance[root] - distance) > sameDistance) {
            FC_THROWM(
                Base::CADKernelError,
                "Offset faces: " << elementName(faces, faces(groupFace[root]), "Face") << " at "
                                 << format(groupDistance[root]) << " and "
                                 << elementName(faces, faces(index), "Face") << " at "
                                 << format(distance)
                                 << ": conflicting distances in one smooth face group; "
                                 << conflictRemedy
            );
        }
    }

    FaceDistances expanded;
    for (int i = 1; i <= faces.Extent(); ++i) {
        int root = findRoot(parent, i);
        if (hasDistance[root]) {
            expanded.emplace_back(TopoDS::Face(faces(i)), groupDistance[root]);
        }
    }
    return expanded;
}


}  // namespace Part
