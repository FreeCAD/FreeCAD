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
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <exception>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include <BRepCheck_Analyzer.hxx>
#include <BRepLib.hxx>
#include <BRepLib_CheckCurveOnSurface.hxx>
#include <BRepLib_MakeEdge.hxx>
#include <BRepOffset.hxx>
#include <BRepOffset_Status.hxx>
#include <BRepTools.hxx>
#include <BRep_Builder.hxx>
#include <BRep_Tool.hxx>
#include <Geom2d_Line.hxx>
#include <GeomAPI.hxx>
#include <GeomAPI_IntCS.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <GeomAPI_ProjectPointOnSurf.hxx>
#include <GeomInt_IntSS.hxx>
#include <GeomProjLib.hxx>
#include <GeomLProp_SLProps.hxx>
#include <Geom_ConicalSurface.hxx>
#include <Geom_CylindricalSurface.hxx>
#include <Geom_Curve.hxx>
#include <Geom_OffsetSurface.hxx>
#include <Geom_Plane.hxx>
#include <Geom_RectangularTrimmedSurface.hxx>
#include <Geom_SphericalSurface.hxx>
#include <Geom_Surface.hxx>
#include <Geom_ToroidalSurface.hxx>
#include <Geom_TrimmedCurve.hxx>
#include <Precision.hxx>
#include <Standard_Failure.hxx>
#include <TopAbs.hxx>
#include <TopAbs_Orientation.hxx>
#include <TopExp.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <gp_Pnt2d.hxx>
#include <gp_Vec.hxx>
#include <gp_Vec2d.hxx>

#include <Base/Console.h>
#include <Base/Exception.h>

#include "TopoShape.h"
#include "TopoShapeOpCode.h"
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

// A moved vertex lies on the new curve of an edge when it is closer than this (or 10 times the edge
// tolerance, whichever is larger).
constexpr double vertexOnCurveTolerance = 1e-6;
// An edge whose new parameter range is shorter than this has collapsed.
constexpr double collapsedRange = 1e-9;
// A curve lies on a surface when its sample points are closer than this. This is also the largest
// edge tolerance the validation gate accepts.
constexpr double maxEdgeTolerance = 1e-4;
// Tangent normals of two faces at a vertex are one normal when they are parallel to this angle.
constexpr double parallelAngle = 1e-3;

Handle(Geom_Curve) basisCurve(const Handle(Geom_Curve) & curve)
{
    Handle(Geom_TrimmedCurve) trimmed = Handle(Geom_TrimmedCurve)::DownCast(curve);
    return trimmed.IsNull() ? curve : trimmed->BasisCurve();
}

bool isAnalytic(const Handle(Geom_Surface) & surface)
{
    Handle(Geom_Surface) basis = basisSurface(surface);
    return basis->IsKind(STANDARD_TYPE(Geom_Plane))
        || basis->IsKind(STANDARD_TYPE(Geom_CylindricalSurface))
        || basis->IsKind(STANDARD_TYPE(Geom_ConicalSurface))
        || basis->IsKind(STANDARD_TYPE(Geom_SphericalSurface))
        || basis->IsKind(STANDARD_TYPE(Geom_ToroidalSurface));
}

/// The displacement x of least norm with normals[i] . x == distances[i] (at most 3 independent
/// normals are used).
gp_Vec leastNormDisplacement(const std::vector<gp_Vec>& normals, const std::vector<double>& distances)
{
    if (normals.empty()) {
        return gp_Vec(0, 0, 0);
    }
    // Solve the Gram system G a = d by Gauss-Jordan elimination, then x = sum a_i N_i.
    const int n = static_cast<int>(std::min<std::size_t>(3, normals.size()));
    std::array<std::array<double, 3>, 3> gram {};
    std::array<double, 3> rhs {};
    for (int i = 0; i < n; ++i) {
        rhs[i] = distances[i];
        for (int j = 0; j < n; ++j) {
            gram[i][j] = normals[i].Dot(normals[j]);
        }
    }
    for (int c = 0; c < n; ++c) {
        int pivot = c;
        for (int r = c + 1; r < n; ++r) {
            if (std::abs(gram[r][c]) > std::abs(gram[pivot][c])) {
                pivot = r;
            }
        }
        if (std::abs(gram[pivot][c]) < 1e-12) {
            return normals[0] * distances[0];
        }
        std::swap(gram[c], gram[pivot]);
        std::swap(rhs[c], rhs[pivot]);
        for (int r = 0; r < n; ++r) {
            if (r == c) {
                continue;
            }
            double factor = gram[r][c] / gram[c][c];
            for (int j = 0; j < n; ++j) {
                gram[r][j] -= factor * gram[c][j];
            }
            rhs[r] -= factor * rhs[c];
        }
    }
    gp_Vec x(0, 0, 0);
    for (int i = 0; i < n; ++i) {
        x += normals[i] * (rhs[i] / gram[i][i]);
    }
    return x;
}

/// The curve of an edge on a moved face whose normal field the edge shares: the pcurve of the edge
/// mapped onto the new surface.
Handle(
    Geom_Curve
) mapPCurve(const TopoDS_Edge& edge, const TopoDS_Face& face, const Handle(Geom_Surface) & surface)
{
    double first {};
    double last {};
    Handle(Geom2d_Curve) pcurve = BRep_Tool::CurveOnSurface(edge, face, first, last);
    if (Handle(Geom_Plane) plane = Handle(Geom_Plane)::DownCast(basisSurface(surface));
        !plane.IsNull()) {
        return GeomAPI::To3d(pcurve, plane->Pln());
    }
    if (Handle(Geom2d_Line) line = Handle(Geom2d_Line)::DownCast(pcurve); !line.IsNull()) {
        // an iso curve of the surface
        constexpr double isoTolerance = 1e-12;
        if (std::abs(line->Direction().Y()) < isoTolerance) {
            return surface->VIso(line->Location().Y());
        }
        if (std::abs(line->Direction().X()) < isoTolerance) {
            return surface->UIso(line->Location().X());
        }
    }
    TopoDS_Edge approximated = BRepLib_MakeEdge(pcurve, surface, first, last);
    BRepLib::BuildCurves3d(approximated, minimumTolerance);
    double curveFirst {};
    double curveLast {};
    return BRep_Tool::Curve(approximated, curveFirst, curveLast);
}

/// True if the pcurve, evaluated on the surface, follows the curve at sample points. (A nearest
/// point search on the surface is not used: it evaluates points that a general offset surface,
/// such as a torus whose minor radius exceeds its major radius, cannot evaluate.)
bool curveLiesOnSurface(
    const Handle(Geom_Curve) & curve,
    const Handle(Geom2d_Curve) & pcurve,
    double first,
    double last,
    const Handle(Geom_Surface) & surface
)
{
    constexpr int samples = 5;
    for (int k = 0; k < samples; ++k) {
        double t = first + (last - first) * (k + 0.5) / samples;
        gp_Pnt2d uv = pcurve->Value(t);
        if (surface->Value(uv.X(), uv.Y()).Distance(curve->Value(t)) > maxEdgeTolerance) {
            return false;
        }
    }
    return true;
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
    TopExp::MapShapes(source, TopAbs_EDGE, edgeMap_);
    TopExp::MapShapes(source, TopAbs_VERTEX, vertexMap_);
    TopExp::MapShapesAndUniqueAncestors(source, TopAbs_EDGE, TopAbs_FACE, edgeFaces_);
    TopExp::MapShapesAndUniqueAncestors(source, TopAbs_VERTEX, TopAbs_FACE, vertexFaces_);
    TopExp::MapShapesAndUniqueAncestors(source, TopAbs_VERTEX, TopAbs_EDGE, vertexEdges_);

    faces_.resize(faceMap_.Extent());
    for (int i = 1; i <= faceMap_.Extent(); ++i) {
        faces_[i - 1].surface = BRep_Tool::Surface(TopoDS::Face(faceMap_(i)));
    }
    edges_.resize(edgeMap_.Extent());
    for (int i = 1; i <= edgeMap_.Extent(); ++i) {
        edges_[i - 1].tolerance = BRep_Tool::Tolerance(TopoDS::Edge(edgeMap_(i)));
    }
    vertices_.resize(vertexMap_.Extent());
    for (int i = 1; i <= vertexMap_.Extent(); ++i) {
        vertices_[i - 1].point = BRep_Tool::Pnt(TopoDS::Vertex(vertexMap_(i)));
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

int OffsetFacesModification::edgeIndex(const TopoDS_Shape& edge) const
{
    int index = edgeMap_.FindIndex(edge);
    if (index == 0) {
        FC_THROWM(Base::CADKernelError, "Offset faces: edge is not part of the source shape");
    }
    return index - 1;
}

int OffsetFacesModification::vertexIndex(const TopoDS_Shape& vertex) const
{
    int index = vertexMap_.FindIndex(vertex);
    if (index == 0) {
        FC_THROWM(Base::CADKernelError, "Offset faces: vertex is not part of the source shape");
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

bool OffsetFacesModification::anyMoved(const TopTools_ListOfShape& faces) const
{
    return std::any_of(faces.begin(), faces.end(), [this](const TopoDS_Shape& face) {
        return faces_[faceIndex(face)].moved;
    });
}

Handle(Geom_Curve) OffsetFacesModification::curveOf(const TopoDS_Edge& edge) const
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    if (info.isNew) {
        return info.curve;
    }
    double first {};
    double last {};
    return BRep_Tool::Curve(edge, first, last);
}

gp_Vec OffsetFacesModification::guess(const gp_Pnt& point, const TopTools_ListOfShape& faces) const
{
    std::vector<gp_Vec> normals;
    std::vector<double> distances;
    for (const TopoDS_Shape& shape : faces) {
        gp_Dir normal;
        if (!faceNormalAt(TopoDS::Face(shape), point, normal)) {
            continue;
        }
        // tangent faces give one condition
        bool duplicate = std::any_of(normals.begin(), normals.end(), [&](const gp_Vec& other) {
            return other.IsParallel(gp_Vec(normal), parallelAngle);
        });
        if (!duplicate) {
            normals.emplace_back(normal);
            distances.push_back(faces_[faceIndex(shape)].distance);
        }
    }
    return leastNormDisplacement(normals, distances);
}

void OffsetFacesModification::computeEdge(const TopoDS_Edge& edge)
{
    EdgeInfo& info = edges_[edgeIndex(edge)];
    if (BRep_Tool::Degenerated(edge)) {
        info.degenerate = true;
        return;
    }
    double first {};
    double last {};
    Handle(Geom_Curve) original = BRep_Tool::Curve(edge, first, last);
    TopoDS_Vertex vertex1;
    TopoDS_Vertex vertex2;
    TopExp::Vertices(edge, vertex1, vertex2);
    bool vertexMoved = vertices_[vertexIndex(vertex1)].moved || vertices_[vertexIndex(vertex2)].moved;
    const TopTools_ListOfShape& faces = edgeFaces_.FindFromKey(edge);
    const TopoDS_Face& face1 = TopoDS::Face(faces.First());
    const TopoDS_Face& face2 = TopoDS::Face(faces.Last());
    bool seam = faces.Extent() == 1;
    const FaceInfo& data1 = faces_[faceIndex(face1)];
    const FaceInfo& data2 = faces_[faceIndex(face2)];

    if (!data1.moved && !data2.moved) {
        if (vertexMoved) {
            info.curve = basisCurve(original);
            info.isNew = true;
        }
        return;
    }
    if (seam
        || (data1.moved && data2.moved && std::abs(data1.distance - data2.distance) < sameDistance
            && isSmoothEdge(edge, face1, face2))) {
        // both sides have the same normal field: the edge is its pcurve mapped onto the new surface
        info.curve = mapPCurve(edge, face1, data1.surface);
        if (!info.curve.IsNull()) {
            // keep the direction of the edge (iso curves may run the other way)
            gp_Pnt middle;
            gp_Vec tangent;
            original->D1(0.5 * (first + last), middle, tangent);
            GeomAPI_ProjectPointOnCurve projection(middle, info.curve);
            if (projection.NbPoints() > 0) {
                gp_Pnt point;
                gp_Vec newTangent;
                info.curve->D1(projection.LowerDistanceParameter(), point, newTangent);
                if (newTangent.Dot(tangent) < 0) {
                    info.curve = info.curve->Reversed();
                }
            }
        }
    }
    else {
        info.curve = intersect(edge, info);
    }
    if (info.curve.IsNull()) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: "
                << elementName(edgeMap_, edge, "Edge")
                << ": cannot compute the new curve of the edge between the moved faces; " << retryRemedy
        );
    }
    info.isNew = true;
    info.tolerance = std::max(info.tolerance, minimumTolerance);
}

Handle(Geom_Curve) OffsetFacesModification::intersect(const TopoDS_Edge& edge, EdgeInfo& info) const
{
    const TopTools_ListOfShape& faces = edgeFaces_.FindFromKey(edge);
    const Handle(Geom_Surface) & surface1 = faces_[faceIndex(faces.First())].surface;
    const Handle(Geom_Surface) & surface2 = faces_[faceIndex(faces.Last())].surface;
    double first {};
    double last {};
    Handle(Geom_Curve) original = BRep_Tool::Curve(edge, first, last);
    gp_Pnt middle;
    gp_Vec tangent;
    original->D1(0.5 * (first + last), middle, tangent);
    gp_Pnt expected = middle.Translated(guess(middle, faces));

    // non-analytic surfaces: ask for the curves on both surfaces and use the reached tolerance, as
    // BRepOffset does
    bool analytic = isAnalytic(surface1) && isAnalytic(surface2);
    GeomInt_IntSS intersection(surface1, surface2, minimumTolerance, true, !analytic, !analytic);
    if (!intersection.IsDone() || intersection.NbLines() == 0) {
        return nullptr;
    }
    // the branch nearest to where the edge is expected
    Handle(Geom_Curve) best;
    double bestDistance = std::numeric_limits<double>::max();
    double bestParameter = 0.0;
    int bestLine = 0;
    for (int i = 1; i <= intersection.NbLines(); ++i) {
        GeomAPI_ProjectPointOnCurve projection(expected, intersection.Line(i));
        if (projection.NbPoints() > 0 && projection.LowerDistance() < bestDistance) {
            bestDistance = projection.LowerDistance();
            bestParameter = projection.LowerDistanceParameter();
            best = intersection.Line(i);
            bestLine = i;
        }
    }
    if (best.IsNull()) {
        return nullptr;
    }
    Handle(Geom2d_Curve) pcurve1;
    Handle(Geom2d_Curve) pcurve2;
    if (!analytic && intersection.HasLineOnS1(bestLine) && intersection.HasLineOnS2(bestLine)) {
        pcurve1 = intersection.LineOnS1(bestLine);
        pcurve2 = intersection.LineOnS2(bestLine);
    }
    best = basisCurve(best);
    gp_Pnt point;
    gp_Vec bestTangent;
    best->D1(bestParameter, point, bestTangent);
    if (bestTangent.Dot(tangent) < 0) {
        best = best->Reversed();
        if (!pcurve1.IsNull()) {
            pcurve1 = pcurve1->Reversed();
            pcurve2 = pcurve2->Reversed();
        }
    }
    if (!pcurve1.IsNull()) {
        info.face1 = faces.First();
        info.face2 = faces.Last();
        info.pcurve1 = pcurve1;
        info.pcurve2 = pcurve2;
        info.tolerance = std::max(info.tolerance, intersection.TolReached3d());
    }
    constexpr double farBranch = 1e-3;
    if (bestDistance > farBranch * (1 + middle.Distance(expected)) + farBranch) {
        FC_LOG(
            "Offset faces: " << elementName(edgeMap_, edge, "Edge")
                             << " intersection branch is far from the expected position: " << bestDistance
        );
    }
    return best;
}

void OffsetFacesModification::computeVertex(const TopoDS_Vertex& vertex)
{
    VertexInfo& info = vertices_[vertexIndex(vertex)];
    if (!info.moved) {
        return;
    }
    gp_Pnt original = BRep_Tool::Pnt(vertex);
    const TopTools_ListOfShape& faces = vertexFaces_.FindFromKey(vertex);

    // the apex of a moved cone
    for (const TopoDS_Shape& shape : faces) {
        const FaceInfo& data = faces_[faceIndex(shape)];
        Handle(Geom_ConicalSurface)
            moved = Handle(Geom_ConicalSurface)::DownCast(basisSurface(data.surface));
        Handle(Geom_ConicalSurface) before = Handle(Geom_ConicalSurface)::DownCast(
            basisSurface(BRep_Tool::Surface(TopoDS::Face(shape)))
        );
        if (data.moved && !moved.IsNull() && !before.IsNull()
            && original.Distance(before->Apex()) < apexTolerance) {
            info.point = moved->Apex();
            return;
        }
    }

    // a smooth point: all faces move by the same distance and share one normal
    bool smooth = true;
    bool first = true;
    gp_Dir firstNormal;
    double firstDistance = 0.0;
    for (const TopoDS_Shape& shape : faces) {
        const FaceInfo& data = faces_[faceIndex(shape)];
        gp_Dir normal;
        if (!data.moved || !faceNormalAt(TopoDS::Face(shape), original, normal)) {
            smooth = false;
            break;
        }
        if (first) {
            firstNormal = normal;
            firstDistance = data.distance;
            first = false;
        }
        else if (
            normal.Angle(firstNormal) > smoothAngle
            || std::abs(data.distance - firstDistance) > sameDistance
        ) {
            smooth = false;
            break;
        }
    }
    if (smooth && !first) {
        info.point = original.Translated(gp_Vec(firstNormal) * firstDistance);
        return;
    }

    // otherwise the intersection of an edge curve with a face surface, best conditioned pair, using
    // a face that does not contain the edge
    gp_Pnt expected = original.Translated(guess(original, faces));
    const TopTools_ListOfShape& edges = vertexEdges_.FindFromKey(vertex);
    double bestScore = -1.0;
    gp_Pnt bestPoint;
    for (const TopoDS_Shape& shape : edges) {
        const TopoDS_Edge& edge = TopoDS::Edge(shape);
        if (BRep_Tool::Degenerated(edge)) {
            continue;
        }
        double edgeFirst {};
        double edgeLast {};
        Handle(Geom_Curve) curve = BRep_Tool::Curve(edge, edgeFirst, edgeLast);
        gp_Pnt point;
        gp_Vec tangent;
        curve->D1(BRep_Tool::Parameter(vertex, edge), point, tangent);
        if (tangent.Magnitude() < 1e-12) {
            continue;
        }
        const TopTools_ListOfShape& edgeOfFaces = edgeFaces_.FindFromKey(edge);
        for (const TopoDS_Shape& faceShape : faces) {
            if (std::any_of(edgeOfFaces.begin(), edgeOfFaces.end(), [&](const TopoDS_Shape& other) {
                    return other.IsSame(faceShape);
                })) {
                continue;
            }
            gp_Dir normal;
            if (!faceNormalAt(TopoDS::Face(faceShape), original, normal)) {
                continue;
            }
            double score = std::abs(gp_Dir(tangent).Dot(normal));
            if (score <= bestScore) {
                continue;
            }
            GeomAPI_IntCS intersection(curveOf(edge), faces_[faceIndex(faceShape)].surface);
            if (!intersection.IsDone() || intersection.NbPoints() == 0) {
                continue;
            }
            double nearest = std::numeric_limits<double>::max();
            gp_Pnt nearestPoint;
            for (int i = 1; i <= intersection.NbPoints(); ++i) {
                if (intersection.Point(i).Distance(expected) < nearest) {
                    nearest = intersection.Point(i).Distance(expected);
                    nearestPoint = intersection.Point(i);
                }
            }
            bestScore = score;
            bestPoint = nearestPoint;
        }
    }
    constexpr double minimumScore = 0.05;
    if (bestScore > minimumScore) {
        info.point = bestPoint;
        return;
    }
    // fall back to the projection of the expected point on a new edge curve
    for (const TopoDS_Shape& shape : edges) {
        const TopoDS_Edge& edge = TopoDS::Edge(shape);
        if (BRep_Tool::Degenerated(edge) || !edges_[edgeIndex(edge)].isNew) {
            continue;
        }
        GeomAPI_ProjectPointOnCurve projection(expected, curveOf(edge));
        if (projection.NbPoints() > 0) {
            info.point = projection.NearestPoint();
            return;
        }
    }
    FC_THROWM(
        Base::CADKernelError,
        "Offset faces: " << elementName(vertexMap_, vertex, "Vertex")
                         << ": cannot compute the new position of the vertex; " << retryRemedy
    );
}

double OffsetFacesModification::projectParameter(const TopoDS_Edge& edge, const TopoDS_Vertex& vertex) const
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    GeomAPI_ProjectPointOnCurve projection(vertices_[vertexIndex(vertex)].point, info.curve);
    if (projection.NbPoints() == 0) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(edgeMap_, edge, "Edge")
                             << ": cannot compute the position of the moved vertex on the edge; "
                             << retryRemedy
        );
    }
    double distance = projection.LowerDistance();
    if (distance > std::max(vertexOnCurveTolerance, 10 * info.tolerance)) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(edgeMap_, edge, "Edge")
                             << ": moved vertex leaves an adjacent edge curve by "
                             << format(distance) << "; refine the base shape"
        );
    }
    return projection.LowerDistanceParameter();
}

void OffsetFacesModification::computeParams(const TopoDS_Edge& edge)
{
    EdgeInfo& info = edges_[edgeIndex(edge)];
    if (!info.isNew) {
        return;
    }
    TopoDS_Vertex vertex1;
    TopoDS_Vertex vertex2;
    TopExp::Vertices(TopoDS::Edge(edge.Oriented(TopAbs_FORWARD)), vertex1, vertex2);
    double first = projectParameter(edge, vertex1);
    double last = projectParameter(edge, vertex2);
    if (info.curve->IsPeriodic()) {
        double period = info.curve->Period();
        if (vertex1.IsSame(vertex2)) {
            last = first + period;
        }
        else {
            while (last <= first) {
                last += period;
            }
            while (last - first > period) {
                last -= period;
            }
        }
    }
    else if (vertex1.IsSame(vertex2)) {
        first = info.curve->FirstParameter();
        last = info.curve->LastParameter();
    }
    else if (info.curve->IsClosed() && !(last > first)) {
        double curveFirst = info.curve->FirstParameter();
        double curveLast = info.curve->LastParameter();
        double eps = 1e-9 * (1 + curveLast - curveFirst);
        if (std::abs(first - curveLast) < eps) {
            first = curveFirst;
        }
        if (std::abs(last - curveFirst) < eps) {
            last = curveLast;
        }
    }
    if (!(last > first + collapsedRange)) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << elementName(edgeMap_, edge, "Edge")
                             << ": edge inverts or collapses; " << radiusRemedy
        );
    }
    info.first = first;
    info.last = last;
}

Handle(
    Geom2d_Curve
) OffsetFacesModification::projectPCurve(const TopoDS_Edge& edge, const TopoDS_Face& face) const
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    const Handle(Geom_Surface) & surface = faces_[faceIndex(face)].surface;
    double first {};
    double last {};
    Handle(Geom2d_Curve) original = BRep_Tool::CurveOnSurface(edge, face, first, last);
    if (original.IsNull()) {
        BRep_Tool::Range(edge, first, last);
    }
    const double originalFirst = first;
    const double originalLast = last;
    if (info.isNew) {
        first = info.first;
        last = info.last;
    }

    Handle(Geom2d_Curve) result;
    if (info.isNew && !info.pcurve1.IsNull() && (face.IsSame(info.face1) || face.IsSame(info.face2))) {
        // the intersection computed the curves on both surfaces
        result = Handle(Geom2d_Curve)::DownCast(
            (face.IsSame(info.face1) ? info.pcurve1 : info.pcurve2)->Copy()
        );
    }
    else {
        Handle(Geom_Curve) curve = curveOf(edge);
        try {
            double tolerance = minimumTolerance;
            result = GeomProjLib::Curve2d(
                new Geom_TrimmedCurve(curve, first, last),
                first,
                last,
                surface,
                tolerance
            );
        }
        catch (const Standard_Failure&) {
            result.Nullify();
        }
        if (result.IsNull() || !curveLiesOnSurface(curve, result, first, last, surface)) {
            FC_THROWM(
                Base::CADKernelError,
                "Offset faces: " << elementName(edgeMap_, edge, "Edge")
                                 << ": cannot project the edge onto "
                                 << elementName(faceMap_, face, "Face") << "; " << retryRemedy
            );
        }
    }

    // put the curve in the period window of the original one
    if (!original.IsNull()) {
        Handle(Geom_Surface) basis = basisSurface(surface);
        gp_Pnt2d reference = original->Value(0.5 * (originalFirst + originalLast));
        gp_Pnt2d current = result->Value(0.5 * (first + last));
        double periodU = basis->IsUPeriodic() ? basis->UPeriod() : 0.0;
        double periodV = basis->IsVPeriodic() ? basis->VPeriod() : 0.0;
        double shiftU = 0.0;
        double shiftV = 0.0;
        double nearest = std::numeric_limits<double>::max();
        constexpr int windows = 2;
        for (int i = -windows; i <= windows; ++i) {
            for (int j = -windows; j <= windows; ++j) {
                if ((i != 0 && periodU == 0.0) || (j != 0 && periodV == 0.0)) {
                    continue;
                }
                gp_Pnt2d shifted(current.X() + i * periodU, current.Y() + j * periodV);
                if (shifted.Distance(reference) < nearest) {
                    nearest = shifted.Distance(reference);
                    shiftU = i * periodU;
                    shiftV = j * periodV;
                }
            }
        }
        if (shiftU != 0.0 || shiftV != 0.0) {
            result->Translate(gp_Vec2d(shiftU, shiftV));
        }
    }
    return result;
}

void OffsetFacesModification::build()
{
    for (int i = 1; i <= faceMap_.Extent(); ++i) {
        if (faces_[i - 1].moved) {
            const TopoDS_Face& face = TopoDS::Face(faceMap_(i));
            double distance = faces_[i - 1].distance;
            checkCurvature(face, distance);
            moveFace(face, distance);
        }
    }
    for (int i = 1; i <= vertexMap_.Extent(); ++i) {
        vertices_[i - 1].moved = anyMoved(vertexFaces_.FindFromKey(vertexMap_(i)));
    }
    for (int i = 1; i <= edgeMap_.Extent(); ++i) {
        computeEdge(TopoDS::Edge(edgeMap_(i)));
    }
    for (int i = 1; i <= vertexMap_.Extent(); ++i) {
        computeVertex(TopoDS::Vertex(vertexMap_(i)));
    }
    for (int i = 1; i <= edgeMap_.Extent(); ++i) {
        computeParams(TopoDS::Edge(edgeMap_(i)));
    }
}

bool OffsetFacesModification::NewCurve(
    const TopoDS_Edge& edge,
    Handle(Geom_Curve) & curve,
    TopLoc_Location& location,
    double& tolerance
)
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    if (!info.isNew) {
        return false;
    }
    curve = info.curve;
    location = TopLoc_Location();
    tolerance = info.tolerance;
    return true;
}

bool OffsetFacesModification::NewPoint(const TopoDS_Vertex& vertex, gp_Pnt& point, double& tolerance)
{
    const VertexInfo& info = vertices_[vertexIndex(vertex)];
    if (!info.moved) {
        return false;
    }
    point = info.point;
    tolerance = std::max(BRep_Tool::Tolerance(vertex), minimumTolerance);
    return true;
}

bool OffsetFacesModification::NewCurve2d(
    const TopoDS_Edge& edge,
    const TopoDS_Face& face,
    const TopoDS_Edge&,
    const TopoDS_Face&,
    Handle(Geom2d_Curve) & curve,
    double& tolerance
)
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    const FaceInfo& data = faces_[faceIndex(face)];
    tolerance = std::max(info.tolerance, minimumTolerance);
    if (info.degenerate) {
        if (!data.moved) {
            return false;
        }
        double first {};
        double last {};
        curve = BRep_Tool::CurveOnSurface(edge, face, first, last);
        // the degenerated edge of a moved cone stays at its apex: v such that R + v sin(a) = 0
        Handle(Geom_ConicalSurface)
            cone = Handle(Geom_ConicalSurface)::DownCast(basisSurface(data.surface));
        Handle(Geom2d_Line) line = Handle(Geom2d_Line)::DownCast(curve);
        if (!cone.IsNull() && !line.IsNull()) {
            double apexV = -cone->RefRadius() / std::sin(cone->SemiAngle());
            curve = new Geom2d_Line(gp_Pnt2d(line->Location().X(), apexV), line->Direction());
        }
        return true;
    }
    if (!info.isNew) {
        return false;
    }
    curve = projectPCurve(edge, face);
    return true;
}

bool OffsetFacesModification::NewParameter(
    const TopoDS_Vertex& vertex,
    const TopoDS_Edge& edge,
    double& parameter,
    double& tolerance
)
{
    const EdgeInfo& info = edges_[edgeIndex(edge)];
    if (!info.isNew) {
        return false;
    }
    TopAbs_Orientation orientation = vertex.Orientation();
    if (edge.Orientation() == TopAbs_REVERSED) {
        orientation = TopAbs::Reverse(orientation);
    }
    parameter = orientation == TopAbs_REVERSED ? info.last : info.first;
    tolerance = std::max(BRep_Tool::Tolerance(vertex), minimumTolerance);
    return true;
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

namespace
{

/// Raises the tolerance of every edge to its measured deviation from its faces. Throws for an edge
/// that cannot be evaluated.
void measureEdgeTolerances(const TopoDS_Shape& result)
{
    TopTools_IndexedMapOfShape edgeMap;
    TopExp::MapShapes(result, TopAbs_EDGE, edgeMap);
    TopTools_IndexedMapOfShape faceMap;
    TopExp::MapShapes(result, TopAbs_FACE, faceMap);
    TopTools_IndexedDataMapOfShapeListOfShape edgeFaces;
    TopExp::MapShapesAndUniqueAncestors(result, TopAbs_EDGE, TopAbs_FACE, edgeFaces);
    BRep_Builder builder;
    for (int i = 1; i <= edgeFaces.Extent(); ++i) {
        const TopoDS_Edge& edge = TopoDS::Edge(edgeFaces.FindKey(i));
        if (BRep_Tool::Degenerated(edge)) {
            continue;
        }
        double deviation = 0.0;
        for (const TopoDS_Shape& face : edgeFaces.FindFromIndex(i)) {
            bool done = false;
            double distance = 0.0;
            try {
                BRepLib_CheckCurveOnSurface check(edge, TopoDS::Face(face));
                check.Perform();
                done = check.IsDone();
                distance = check.MaxDistance();
            }
            catch (const Standard_Failure&) {
                done = false;  // an edge without its curve on the face raises
            }
            if (!done) {
                throw std::runtime_error(
                    elementName(edgeMap, edge, "Edge") + " cannot be checked against "
                    + elementName(faceMap, face, "Face")
                );
            }
            deviation = std::max(deviation, distance);
        }
        if (deviation > BRep_Tool::Tolerance(edge)) {
            builder.UpdateEdge(edge, deviation * 1.05);
        }
    }
}

/// The largest edge tolerance of the result.
double largestEdgeTolerance(const TopoDS_Shape& result)
{
    double largest = 0.0;
    for (TopExp_Explorer it(result, TopAbs_EDGE); it.More(); it.Next()) {
        largest = std::max(largest, BRep_Tool::Tolerance(TopoDS::Edge(it.Current())));
    }
    return largest;
}

/// Names of the faces and edges BRepCheck reports invalid.
std::string invalidElements(const TopoDS_Shape& result)
{
    BRepCheck_Analyzer analyzer(result);
    std::string names;
    for (TopAbs_ShapeEnum type : {TopAbs_FACE, TopAbs_EDGE}) {
        TopTools_IndexedMapOfShape map;
        TopExp::MapShapes(result, type, map);
        for (int i = 1; i <= map.Extent(); ++i) {
            if (!analyzer.IsValid(map(i))) {
                names += (names.empty() ? "" : ", ")
                    + elementName(map, map(i), type == TopAbs_FACE ? "Face" : "Edge");
            }
        }
    }
    return names;
}

/// The cause of the first fault of the result, empty if it passes.
std::string firstFault(const TopoDS_Shape& result, const OffsetFacesHooks& hooks)
{
    BRepLib::SameParameter(result, parametrisationTolerance, true);
    measureEdgeTolerances(result);
    BRepLib::UpdateTolerances(result);
    double largest = largestEdgeTolerance(result);

    bool valid = hooks.brepCheck ? hooks.brepCheck(result) : BRepCheck_Analyzer(result).IsValid();
    if (!valid) {
        std::string names = hooks.brepCheck ? std::string() : invalidElements(result);
        return "the result is not a valid shape"
            + (names.empty() ? std::string() : " (" + names + ")");
    }
    if (largest > maxEdgeTolerance) {
        return "an edge needs the tolerance " + format(largest) + ", above the limit "
            + format(maxEdgeTolerance);
    }
    std::ostringstream report;
    // BRepCheck has already passed above; bopCheck is only the BOP part of analyze(true)
    bool passed = hooks.bopCheck ? hooks.bopCheck(result, report)
                                 : TopoShape(result).bopCheck(report);
    if (!passed) {
        std::string text = report.str();
        std::replace(text.begin(), text.end(), '\n', ' ');
        return "the result self-intersects, breaks through a wall or is invalid: " + text;
    }
    return {};
}

}  // namespace

void validateOffsetResult(const TopoDS_Shape& result, const OffsetFacesHooks& hooks)
{
    std::string cause;
    try {
        cause = firstFault(result, hooks);
    }
    catch (const std::exception& e) {
        // OCCT exceptions (Standard_Failure) are std::exception; some carry no message
        cause = *e.what() ? e.what() : "the check raised an exception without a message";
    }
    if (!cause.empty()) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: result check failed: " << cause << "; " << retryRemedy
        );
    }
}

OffsetFacesResult applyOffsetFaces(
    const TopoDS_Shape& source,
    const FaceDistances& expanded,
    const OffsetFacesHooks& hooks
)
{
    OffsetFacesResult built;
    try {
        Handle(OffsetFacesModification) modification = new OffsetFacesModification(source, expanded);
        modification->build();
        built.modifier = hooks.modify ? hooks.modify(source, modification)
                                      : std::make_shared<BRepTools_Modifier>(source, modification);
        if (!built.modifier || !built.modifier->IsDone()) {
            FC_THROWM(Base::CADKernelError, "Offset faces: the shape modifier failed; " << retryRemedy);
        }
        built.shape = built.modifier->ModifiedShape(source);
        if (built.shape.IsNull()) {
            FC_THROWM(
                Base::CADKernelError,
                "Offset faces: the shape modifier gave no shape; " << retryRemedy
            );
        }
    }
    catch (const Standard_Failure& e) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << (*e.what() ? e.what() : "the shape modifier raised an exception")
        );
    }
    validateOffsetResult(built.shape, hooks);
    return built;
}

namespace
{

/// Names the elements of the result by the history of the modifier: an element of the result is
/// the modified shape of the source element of the same type.
struct OffsetFacesMapper: TopoShape::Mapper
{
    std::shared_ptr<BRepTools_Modifier> modifier;

    explicit OffsetFacesMapper(std::shared_ptr<BRepTools_Modifier> modifier)
        : modifier(std::move(modifier))
    {}

    const std::vector<TopoDS_Shape>& modified(const TopoDS_Shape& shape) const override
    {
        _res.clear();
        TopoDS_Shape result = modifier->ModifiedShape(shape);
        if (!result.IsNull() && !result.IsSame(shape)) {
            _res.push_back(result);
        }
        return _res;
    }
};

}  // namespace

TopoShape& TopoShape::makeElementOffsetFaces(
    const TopoShape& source,
    const std::vector<TopoShape>& faces,
    double distance,
    const char* op
)
{
    if (!std::isfinite(distance)) {
        FC_THROWM(Base::CADKernelError, "Offset faces: distance is not finite");
    }
    std::vector<std::pair<TopoShape, double>> faceDistances;
    faceDistances.reserve(faces.size());
    for (const TopoShape& face : faces) {
        faceDistances.emplace_back(face, distance);
    }
    return makeElementOffsetFaces(source, faceDistances, op);
}

TopoShape& TopoShape::makeElementOffsetFaces(
    const TopoShape& source,
    const std::vector<std::pair<TopoShape, double>>& faceDistances,
    const char* op,
    const OffsetFacesHooks* testHooks
)
{
    const OffsetFacesHooks hooks = testHooks ? *testHooks : OffsetFacesHooks {};
    for (const auto& entry : faceDistances) {
        if (!std::isfinite(entry.second)) {
            FC_THROWM(Base::CADKernelError, "Offset faces: distance is not finite");
        }
    }
    if (source.isNull()) {
        FC_THROWM(Base::CADKernelError, "Offset faces: source shape is null");
    }
    if (faceDistances.empty()) {
        FC_THROWM(Base::CADKernelError, "Offset faces: no faces selected");
    }
    int solids = 0;
    for (TopExp_Explorer it(source.getShape(), TopAbs_SOLID); it.More(); it.Next()) {
        ++solids;
    }
    if (solids != 1) {
        FC_THROWM(Base::CADKernelError, "Offset faces: source is not a single solid");
    }
    try {
        FaceDistances selection;
        selection.reserve(faceDistances.size());
        for (const auto& [face, distance] : faceDistances) {
            if (face.isNull() || face.getShape().ShapeType() != TopAbs_FACE) {
                FC_THROWM(Base::CADKernelError, "Offset faces: selection contains a non-face element");
            }
            selection.emplace_back(TopoDS::Face(face.getShape()), distance);
        }

        OffsetFacesResult built = applyOffsetFaces(
            source.getShape(),
            hooks.expand ? hooks.expand(source.getShape(), selection)
                         : expandSmoothGroups(source.getShape(), selection),
            hooks
        );
        if (hooks.elementMap) {
            hooks.elementMap(built.shape);
        }

        // assigned only when the element map succeeded too, so that `*this` is unchanged on a throw
        TopoShape result(Tag, Hasher ? Hasher : source.Hasher);
        result.makeShapeWithElementMap(
            built.shape,
            OffsetFacesMapper(built.modifier),
            {source},
            op ? op : Part::OpCodes::OffsetFaces
        );
        *this = result;
    }
    catch (const Standard_Failure& e) {
        FC_THROWM(
            Base::CADKernelError,
            "Offset faces: " << (*e.what() ? e.what() : "an OCCT operation raised an exception")
        );
    }
    return *this;
}

}  // namespace Part
