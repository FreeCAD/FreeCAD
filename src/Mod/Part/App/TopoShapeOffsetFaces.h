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

#include <functional>
#include <iosfwd>
#include <memory>
#include <utility>
#include <vector>

#include <BRepTools_Modification.hxx>
#include <BRepTools_Modifier.hxx>
#include <Geom2d_Curve.hxx>
#include <GeomAbs_Shape.hxx>
#include <Geom_Curve.hxx>
#include <Geom_Surface.hxx>
#include <Standard_Handle.hxx>
#include <Standard_Type.hxx>
#include <TopLoc_Location.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Shape.hxx>
#include <TopoDS_Vertex.hxx>
#include <TopTools_ListOfShape.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>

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

/** Moves the expanded faces and recomputes the topology around them.
 *
 * Each step throws Base::CADKernelError with the message of its rule (see
 * docs/specs/part/offset-faces-operation). Distances are measured along the face normal with the
 * face orientation applied (+ is outward).
 */
class PartExport OffsetFacesModification: public BRepTools_Modification
{
public:
    /// Indexes the topology (edge and vertex ancestors, face surfaces) only. Nothing is computed.
    OffsetFacesModification(const TopoDS_Shape& source, const FaceDistances& expanded);

    /// Rule 3: rejects a move that reaches a curvature radius anywhere on the face.
    void checkCurvature(const TopoDS_Face& face, double distance) const;

    /// Rule 2: the offset surface of the face at the given distance. The face is moved to it.
    Handle(Geom_Surface) moveFace(const TopoDS_Face& face, double distance);

    /// Rule 4: s1 must equal s0 + offset * normal at the same parameters. The offset is along the
    /// normal of s0, the face orientation is already applied.
    void requireParamPreserved(
        const Handle(Geom_Surface) & s0,
        const Handle(Geom_Surface) & s1,
        const TopoDS_Face& face,
        double offset
    ) const;

    /// Rule 5: the curve of an edge between a moved and another face, or of an edge whose vertex
    /// moves.
    void computeEdge(const TopoDS_Edge& edge);

    /// Rules 5 and 6: the new position of a vertex adjacent to a moved face.
    void computeVertex(const TopoDS_Vertex& vertex);

    /// Rule 7: the parameter range of a recomputed edge between its new vertices.
    void computeParams(const TopoDS_Edge& edge);

    /// Rule 8: the curve of the (recomputed) edge on the current surface of the face.
    Handle(Geom2d_Curve) projectPCurve(const TopoDS_Edge& edge, const TopoDS_Face& face) const;

    /// Moves every face, then recomputes vertices, edges and parameter ranges.
    void build();

    bool NewSurface(
        const TopoDS_Face& face,
        Handle(Geom_Surface) & surface,
        TopLoc_Location& location,
        double& tolerance,
        bool& revWires,
        bool& revFace
    ) override;
    bool NewCurve(
        const TopoDS_Edge& edge,
        Handle(Geom_Curve) & curve,
        TopLoc_Location& location,
        double& tolerance
    ) override;
    bool NewPoint(const TopoDS_Vertex& vertex, gp_Pnt& point, double& tolerance) override;
    bool NewCurve2d(
        const TopoDS_Edge& edge,
        const TopoDS_Face& face,
        const TopoDS_Edge& newEdge,
        const TopoDS_Face& newFace,
        Handle(Geom2d_Curve) & curve,
        double& tolerance
    ) override;
    bool NewParameter(
        const TopoDS_Vertex& vertex,
        const TopoDS_Edge& edge,
        double& parameter,
        double& tolerance
    ) override;
    GeomAbs_Shape Continuity(
        const TopoDS_Edge& edge,
        const TopoDS_Face& face1,
        const TopoDS_Face& face2,
        const TopoDS_Edge& newEdge,
        const TopoDS_Face& newFace1,
        const TopoDS_Face& newFace2
    ) override;

    DEFINE_STANDARD_RTTI_INLINE(OffsetFacesModification, BRepTools_Modification)

private:
    struct FaceInfo
    {
        Handle(Geom_Surface) surface;
        double distance = 0.0;
        bool moved = false;
    };

    struct EdgeInfo
    {
        Handle(Geom_Curve) curve;  // the new curve, if isNew
        bool isNew = false;
        double tolerance = 0.0;
        bool degenerate = false;
        double first = 0.0;  // parameter range of the new curve
        double last = 0.0;
        TopoDS_Shape face1;  // faces whose curves on surface the intersection computed
        TopoDS_Shape face2;
        Handle(Geom2d_Curve) pcurve1;
        Handle(Geom2d_Curve) pcurve2;
    };

    struct VertexInfo
    {
        gp_Pnt point;
        bool moved = false;
    };

    int faceIndex(const TopoDS_Shape& face) const;
    int edgeIndex(const TopoDS_Shape& edge) const;
    int vertexIndex(const TopoDS_Shape& vertex) const;
    bool anyMoved(const TopTools_ListOfShape& faces) const;
    Handle(Geom_Curve) curveOf(const TopoDS_Edge& edge) const;
    gp_Vec guess(const gp_Pnt& point, const TopTools_ListOfShape& faces) const;
    Handle(Geom_Curve) intersect(const TopoDS_Edge& edge, EdgeInfo& info) const;
    double projectParameter(const TopoDS_Edge& edge, const TopoDS_Vertex& vertex) const;

    TopTools_IndexedMapOfShape faceMap_;
    TopTools_IndexedMapOfShape edgeMap_;
    TopTools_IndexedMapOfShape vertexMap_;
    TopTools_IndexedDataMapOfShapeListOfShape edgeFaces_;
    TopTools_IndexedDataMapOfShapeListOfShape vertexFaces_;
    TopTools_IndexedDataMapOfShapeListOfShape vertexEdges_;
    std::vector<FaceInfo> faces_;
    std::vector<EdgeInfo> edges_;
    std::vector<VertexInfo> vertices_;
};

/// The built shape and the modifier that produced it (the element map reads its history).
struct OffsetFacesResult
{
    TopoDS_Shape shape;
    std::shared_ptr<BRepTools_Modifier> modifier;
};

/// Test injection: an empty function means the real step runs.
struct OffsetFacesHooks
{
    /// Replaces the construction of the BRepTools_Modifier.
    std::function<
        std::shared_ptr<BRepTools_Modifier>(const TopoDS_Shape&, const Handle(BRepTools_Modification) &)>
        modify;
    /// Replaces BRepCheck_Analyzer::IsValid.
    std::function<bool(const TopoDS_Shape&)> brepCheck;
    /// Replaces TopoShape::analyze(true, os).
    std::function<bool(const TopoDS_Shape&, std::ostream&)> bopCheck;
    /// Replaces expandSmoothGroups in TopoShape::makeElementOffsetFaces.
    std::function<FaceDistances(const TopoDS_Shape&, const FaceDistances&)> expand;
    /// Called with the offset shape just before TopoShape::makeElementOffsetFaces assigns its
    /// result.
    std::function<void(const TopoDS_Shape&)> elementMap;
};

/** Builds the offset shape: moves the expanded faces (build), applies the modification and
 * validates the result.
 *
 * @throw Base::CADKernelError "Offset faces: ..." on every failure, including OCCT exceptions
 */
PartExport OffsetFacesResult applyOffsetFaces(
    const TopoDS_Shape& source,
    const FaceDistances& expanded,
    const OffsetFacesHooks& hooks = {}
);

/** Rule 9: the whole result solid must be valid, have edge tolerances of at most 1e-4 and pass the
 * BOP check of Check Geometry. A check that cannot be evaluated is a fault.
 *
 * @throw Base::CADKernelError "Offset faces: result check failed: <cause>; <remedy>"
 */
PartExport void validateOffsetResult(const TopoDS_Shape& result, const OffsetFacesHooks& hooks = {});

}  // namespace Part

#endif  // PART_TOPOSHAPEOFFSETFACES_H
