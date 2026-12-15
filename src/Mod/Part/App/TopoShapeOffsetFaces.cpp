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

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include <BRepOffset.hxx>
#include <BRepOffset_Status.hxx>
#include <BRepTools.hxx>
#include <BRep_Tool.hxx>
#include <GeomAPI_ProjectPointOnSurf.hxx>
#include <GeomLProp_SLProps.hxx>
#include <Geom_ConicalSurface.hxx>
#include <Geom_CylindricalSurface.hxx>
#include <Geom_Curve.hxx>
#include <Geom_OffsetSurface.hxx>
#include <Geom_RectangularTrimmedSurface.hxx>
#include <Geom_SphericalSurface.hxx>
#include <Geom_Surface.hxx>
#include <Geom_ToroidalSurface.hxx>
#include <Precision.hxx>
#include <TopExp.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>

#include <Base/Console.h>
#include <Base/Exception.h>

#include "TopoShape.h"
#include "TopoShapeOffsetFaces.h"

FC_LOG_LEVEL_INIT("TopoShape", true, true)  // NOLINT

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

// A move reaches a curvature radius where 1 - offset * curvature falls to this.
constexpr double curvatureLimit = 1e-6;
// The curvature test samples a (curvatureSamples + 1) x (curvatureSamples + 1) parameter grid.
constexpr int curvatureSamples = 24;
// Smallest tolerance given to a moved face, edge or vertex.
constexpr double minimumTolerance = 1e-7;
// A vertex this close to a cone apex is the apex.
constexpr double apexTolerance = 1e-6;
// A moved surface is the original plus offset * normal when the points differ by less than this.
constexpr double parametrisationTolerance = 1e-7;

const char* const radiusRemedy = "use a distance smaller in magnitude than the limiting radius";
const char* const retryRemedy = "use a different distance or select different faces";

Handle(Geom_Surface) basisSurface(const Handle(Geom_Surface) & surface)
{
    Handle(Geom_RectangularTrimmedSurface)
        trimmed = Handle(Geom_RectangularTrimmedSurface)::DownCast(surface);
    return trimmed.IsNull() ? surface : trimmed->BasisSurface();
}

/// The offset along the surface normal (D1U ^ D1V) that moves a face by distance along its
/// outward normal.
double surfaceOffset(const TopoDS_Face& face, double distance)
{
    return face.Orientation() == TopAbs_REVERSED ? -distance : distance;
}

bool containsConeApex(const TopoDS_Face& face, const Handle(Geom_ConicalSurface) & cone)
{
    for (TopExp_Explorer it(face, TopAbs_VERTEX); it.More(); it.Next()) {
        if (BRep_Tool::Pnt(TopoDS::Vertex(it.Current())).Distance(cone->Apex()) < apexTolerance) {
            return true;
        }
    }
    return false;
}

/// True if s1(u, v) == s0(u, v) + offset * N0(u, v) at sample points inside the face.
bool isParamPreserved(
    const Handle(Geom_Surface) & s0,
    const Handle(Geom_Surface) & s1,
    const TopoDS_Face& face,
    double offset
)
{
    double u0 {};
    double u1 {};
    double v0 {};
    double v1 {};
    BRepTools::UVBounds(face, u0, u1, v0, v1);
    for (int k = 1; k <= 3; ++k) {
        double u = u0 + (u1 - u0) * k / 4;
        double v = v0 + (v1 - v0) * (4 - k) / 4;
        GeomLProp_SLProps props(s0, u, v, 1, Precision::Confusion());
        if (!props.IsNormalDefined()) {
            continue;
        }
        gp_Pnt expected = s0->Value(u, v).Translated(gp_Vec(props.Normal()) * offset);
        if (s1->Value(u, v).Distance(expected) > parametrisationTolerance) {
            return false;
        }
    }
    return true;
}

/// The offset of a cylinder, sphere or torus that keeps the frame of the original surface (the
/// frame of BRepOffset::Surface may differ, e.g. an indirect torus): the same surface with the
/// radius changed by +- offset, whichever keeps the parametrisation. Null for other surfaces.
Handle(
    Geom_Surface
) sameFrameOffset(const Handle(Geom_Surface) & s0, const TopoDS_Face& face, double offset)
{
    for (double sign : {1.0, -1.0}) {
        Handle(Geom_Surface) copy = Handle(Geom_Surface)::DownCast(s0->Copy());
        if (Handle(Geom_CylindricalSurface)
                cylinder = Handle(Geom_CylindricalSurface)::DownCast(copy);
            !cylinder.IsNull()) {
            double radius = cylinder->Radius() + sign * offset;
            if (radius <= 0) {
                continue;
            }
            cylinder->SetRadius(radius);
        }
        else if (
            Handle(Geom_SphericalSurface) sphere = Handle(Geom_SphericalSurface)::DownCast(copy);
            !sphere.IsNull()
        ) {
            double radius = sphere->Radius() + sign * offset;
            if (radius <= 0) {
                continue;
            }
            sphere->SetRadius(radius);
        }
        else if (
            Handle(Geom_ToroidalSurface) torus = Handle(Geom_ToroidalSurface)::DownCast(copy);
            !torus.IsNull()
        ) {
            double radius = torus->MinorRadius() + sign * offset;
            if (radius <= 0 || radius >= torus->MajorRadius()) {
                continue;
            }
            torus->SetMinorRadius(radius);
        }
        else {
            return nullptr;
        }
        if (isParamPreserved(s0, copy, face, offset)) {
            return copy;
        }
    }
    return nullptr;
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

OffsetFacesModification::OffsetFacesModification(const TopoDS_Shape& source, const FaceDistances& expanded)
{
    TopExp::MapShapes(source, TopAbs_FACE, faceMap_);

    faces_.resize(faceMap_.Extent());
    for (int i = 1; i <= faceMap_.Extent(); ++i) {
        faces_[i - 1].surface = BRep_Tool::Surface(TopoDS::Face(faceMap_(i)));
    }
    for (const auto& [face, distance] : expanded) {
        FaceInfo& info = faces_[faceIndex(face)];
        info.distance = distance;
        info.moved = std::abs(distance) >= Precision::Confusion();
    }
}

int OffsetFacesModification::faceIndex(const TopoDS_Shape& face) const
{
    int index = faceMap_.FindIndex(face);
    if (index == 0) {
        FC_THROWM(Base::CADKernelError, "Offset faces: selected face is not part of the source shape");
    }
    return index - 1;
}

void OffsetFacesModification::checkCurvature(const TopoDS_Face& face, double distance) const
{
    Handle(Geom_Surface) surface = basisSurface(BRep_Tool::Surface(face));
    double offset = surfaceOffset(face, distance);

    // A cone face that contains its apex: the part near the apex is consumed by the moved apex,
    // which is handled exactly.
    Handle(Geom_ConicalSurface) cone = Handle(Geom_ConicalSurface)::DownCast(surface);
    if (!cone.IsNull() && containsConeApex(face, cone)) {
        return;
    }

    double u0 {};
    double u1 {};
    double v0 {};
    double v1 {};
    BRepTools::UVBounds(face, u0, u1, v0, v1);
    double worst = std::numeric_limits<double>::max();
    double radius = 0.0;
    GeomLProp_SLProps props(surface, 2, Precision::Confusion());
    for (int i = 0; i <= curvatureSamples; ++i) {
        for (int j = 0; j <= curvatureSamples; ++j) {
            props.SetParameters(
                u0 + (u1 - u0) * i / curvatureSamples,
                v0 + (v1 - v0) * j / curvatureSamples
            );
            if (!props.IsCurvatureDefined()) {
                continue;
            }
            for (double k : {props.MinCurvature(), props.MaxCurvature()}) {
                double factor = 1 - offset * k;
                if (factor < worst) {
                    worst = factor;
                    radius = std::abs(k) > Precision::Confusion()
                        ? 1 / std::abs(k)
                        : std::numeric_limits<double>::max();
                }
            }
        }
    }
    if (worst <= curvatureLimit) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(faceMap_, face, "Face") << ": distance "
                             << format(distance) << " reaches the curvature radius "
                             << format(radius) << "; " << radiusRemedy
        );
    }
}

Handle(Geom_Surface) OffsetFacesModification::moveFace(const TopoDS_Face& face, double distance)
{
    Handle(Geom_Surface) s0 = basisSurface(BRep_Tool::Surface(face));
    double offset = surfaceOffset(face, distance);

    BRepOffset_Status status = BRepOffset_Good;
    Handle(Geom_Surface) s1 = BRepOffset::Surface(s0, offset, status, true);
    if (s1.IsNull() || status != BRepOffset_Good) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(faceMap_, face, "Face")
                             << ": offset surface is invalid at distance " << format(distance)
                             << "; " << radiusRemedy
        );
    }
    if (!isParamPreserved(s0, s1, face, offset)) {
        s1 = sameFrameOffset(s0, face, offset);
        if (s1.IsNull()) {
            FC_LOG(
                "Offset faces: using a general offset surface for "
                << elementName(faceMap_, face, "Face")
            );
            s1 = new Geom_OffsetSurface(s0, offset, true);
        }
    }
    requireParamPreserved(s0, s1, face, offset);

    FaceInfo& info = faces_[faceIndex(face)];
    info.surface = s1;
    info.distance = distance;
    info.moved = true;
    return s1;
}

void OffsetFacesModification::requireParamPreserved(
    const Handle(Geom_Surface) & s0,
    const Handle(Geom_Surface) & s1,
    const TopoDS_Face& face,
    double offset
) const
{
    if (!isParamPreserved(s0, s1, face, offset)) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(faceMap_, face, "Face")
                             << ": the moved surface does not keep the face parametrisation; "
                             << retryRemedy
        );
    }
}

bool OffsetFacesModification::NewSurface(
    const TopoDS_Face& face,
    Handle(Geom_Surface) & surface,
    TopLoc_Location& location,
    double& tolerance,
    bool& revWires,
    bool& revFace
)
{
    const FaceInfo& info = faces_[faceIndex(face)];
    if (!info.moved) {
        return false;
    }
    surface = info.surface;
    location = TopLoc_Location();
    tolerance = std::max(BRep_Tool::Tolerance(face), minimumTolerance);
    revWires = false;
    revFace = false;
    return true;
}

bool OffsetFacesModification::NewCurve(const TopoDS_Edge&, Handle(Geom_Curve) &, TopLoc_Location&, double&)
{
    return false;
}

bool OffsetFacesModification::NewPoint(const TopoDS_Vertex&, gp_Pnt&, double&)
{
    return false;
}

bool OffsetFacesModification::NewCurve2d(
    const TopoDS_Edge&,
    const TopoDS_Face&,
    const TopoDS_Edge&,
    const TopoDS_Face&,
    Handle(Geom2d_Curve) &,
    double&
)
{
    return false;
}

bool OffsetFacesModification::NewParameter(const TopoDS_Vertex&, const TopoDS_Edge&, double&, double&)
{
    return false;
}

GeomAbs_Shape OffsetFacesModification::Continuity(
    const TopoDS_Edge& edge,
    const TopoDS_Face& face1,
    const TopoDS_Face& face2,
    const TopoDS_Edge&,
    const TopoDS_Face&,
    const TopoDS_Face&
)
{
    return BRep_Tool::Continuity(edge, face1, face2);
}


}  // namespace Part
