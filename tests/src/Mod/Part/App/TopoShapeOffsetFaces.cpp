// SPDX-License-Identifier: LGPL-2.1-or-later

#include <cmath>
#include <functional>
#include <string>

#include <gtest/gtest.h>
#include <BRep_TEdge.hxx>
#include <Geom2d_Line.hxx>
#include <gp_Vec2d.hxx>

#include <BRep_Builder.hxx>
#include <BRep_Tool.hxx>
#include <BRepAlgoAPI_Cut.hxx>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <Geom2d_Curve.hxx>
#include <Standard_Failure.hxx>
#include <BRepTools.hxx>
#include <BRepAdaptor_Surface.hxx>
#include <BRepAlgoAPI_Fuse.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCone.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakeSphere.hxx>
#include <BRepPrimAPI_MakeTorus.hxx>
#include <GeomLProp_SLProps.hxx>
#include <Geom_CylindricalSurface.hxx>
#include <Geom_Plane.hxx>
#include <Geom_SphericalSurface.hxx>
#include <Geom_ToroidalSurface.hxx>
#include <TopExp.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Vertex.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include "src/App/InitApplication.h"
#include <Base/Exception.h>
#include <Mod/Part/App/TopoShapeOffsetFaces.h>

#include "PartTestHelpers.h"

// NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)

using namespace Part;

namespace
{

TopoDS_Shape makeBox(double dx, double dy, double dz, const gp_Pnt& corner = gp_Pnt(0, 0, 0))
{
    return BRepPrimAPI_MakeBox(corner, dx, dy, dz).Shape();
}

TopoDS_Shape fillet(
    const TopoDS_Shape& shape,
    double radius,
    const std::function<bool(const gp_Pnt&, const gp_Pnt&)>& selectEdge
)
{
    BRepFilletAPI_MakeFillet maker(shape);
    TopTools_IndexedMapOfShape edges;
    TopExp::MapShapes(shape, TopAbs_EDGE, edges);
    for (int i = 1; i <= edges.Extent(); ++i) {
        TopoDS_Vertex v1;
        TopoDS_Vertex v2;
        TopExp::Vertices(TopoDS::Edge(edges(i)), v1, v2);
        if (selectEdge(BRep_Tool::Pnt(v1), BRep_Tool::Pnt(v2))) {
            maker.Add(radius, TopoDS::Edge(edges(i)));
        }
    }
    maker.Build();
    return maker.Shape();
}

bool isVertical(const gp_Pnt& a, const gp_Pnt& b)
{
    return std::abs(a.X() - b.X()) < 1e-9 && std::abs(a.Y() - b.Y()) < 1e-9;
}

// box 40 x 30 x 10 with its 4 vertical edges filleted r = 3
TopoDS_Shape roundedBox()
{
    return fillet(makeBox(40, 30, 10), 3.0, isVertical);
}

// planar face whose outward normal is dir and whose plane passes through coordinate along dir
TopoDS_Face planeFace(const TopoDS_Shape& shape, const gp_Dir& outward, double coordinate)
{
    for (TopExp_Explorer it(shape, TopAbs_FACE); it.More(); it.Next()) {
        const TopoDS_Face& face = TopoDS::Face(it.Current());
        BRepAdaptor_Surface surface(face);
        if (surface.GetType() != GeomAbs_Plane) {
            continue;
        }
        gp_Dir normal = surface.Plane().Axis().Direction();
        if (face.Orientation() == TopAbs_REVERSED) {
            normal.Reverse();
        }
        double offset = gp_Vec(gp_Pnt(0, 0, 0), surface.Plane().Location()).Dot(gp_Vec(outward));
        if (normal.IsEqual(outward, 1e-9) && std::abs(offset - coordinate) < 1e-9) {
            return face;
        }
    }
    ADD_FAILURE() << "no planar face with the requested normal and position";
    return {};
}

// cylindrical face whose axis passes through (x, y)
TopoDS_Face cylinderFaceAt(const TopoDS_Shape& shape, double x, double y)
{
    for (TopExp_Explorer it(shape, TopAbs_FACE); it.More(); it.Next()) {
        const TopoDS_Face& face = TopoDS::Face(it.Current());
        BRepAdaptor_Surface surface(face);
        if (surface.GetType() != GeomAbs_Cylinder) {
            continue;
        }
        gp_Pnt location = surface.Cylinder().Location();
        if (std::abs(location.X() - x) < 1e-9 && std::abs(location.Y() - y) < 1e-9) {
            return face;
        }
    }
    ADD_FAILURE() << "no cylindrical face at the requested axis";
    return {};
}

// first face of the given surface type
TopoDS_Face faceOfType(const TopoDS_Shape& shape, GeomAbs_SurfaceType type)
{
    for (TopExp_Explorer it(shape, TopAbs_FACE); it.More(); it.Next()) {
        const TopoDS_Face& face = TopoDS::Face(it.Current());
        if (BRepAdaptor_Surface(face).GetType() == type) {
            return face;
        }
    }
    ADD_FAILURE() << "no face of the requested surface type";
    return {};
}

Handle(
    OffsetFacesModification
) modificationFor(const TopoDS_Shape& shape, const TopoDS_Face& face, double distance)
{
    return new OffsetFacesModification(shape, {{face, distance}});
}

// largest deviation of s1 from s0 + distance * (outward face normal) over a parameter grid
double offsetError(const TopoDS_Face& face, const Handle(Geom_Surface) & s1, double distance)
{
    Handle(Geom_Surface) s0 = BRep_Tool::Surface(face);
    double sign = face.Orientation() == TopAbs_REVERSED ? -1.0 : 1.0;
    double u0 {};
    double u1 {};
    double v0 {};
    double v1 {};
    BRepTools::UVBounds(face, u0, u1, v0, v1);
    double worst = 0;
    for (int i = 1; i < 5; ++i) {
        for (int j = 1; j < 5; ++j) {
            double u = u0 + (u1 - u0) * i / 5;
            double v = v0 + (v1 - v0) * j / 5;
            GeomLProp_SLProps props(s0, u, v, 1, 1e-9);
            gp_Pnt expected = s0->Value(u, v).Translated(gp_Vec(props.Normal()) * (sign * distance));
            worst = std::max(worst, expected.Distance(s1->Value(u, v)));
        }
    }
    return worst;
}

double volume(const TopoDS_Shape& shape)
{
    GProp_GProps props;
    BRepGProp::VolumeProperties(shape, props);
    return props.Mass();
}

double maxEdgeTolerance(const TopoDS_Shape& shape)
{
    double largest = 0.0;
    for (TopExp_Explorer it(shape, TopAbs_EDGE); it.More(); it.Next()) {
        largest = std::max(largest, BRep_Tool::Tolerance(TopoDS::Edge(it.Current())));
    }
    return largest;
}

TopoDS_Shape moveFaces(const TopoDS_Shape& source, const FaceDistances& selection)
{
    return applyOffsetFaces(source, expandSmoothGroups(source, selection)).shape;
}

int countFaces(const TopoDS_Shape& shape)
{
    TopTools_IndexedMapOfShape faces;
    TopExp::MapShapes(shape, TopAbs_FACE, faces);
    return faces.Extent();
}

std::string errorMessage(const std::function<void()>& call)
{
    try {
        call();
    }
    catch (const Base::CADKernelError& e) {
        return e.what();
    }
    ADD_FAILURE() << "expected Base::CADKernelError";
    return {};
}


}  // namespace

class TopoShapeOffsetFacesTest: public ::testing::Test, public PartTestHelpers::PartTestHelperClass
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
    }

    void SetUp() override
    {
        createTestDoc();
    }
};

TEST_F(TopoShapeOffsetFacesTest, GroupExpandsRoundedBox)
{
    // Arrange
    TopoDS_Shape shape = roundedBox();
    TopoDS_Face side = planeFace(shape, gp_Dir(1, 0, 0), 40);

    // Act
    FaceDistances expanded = expandSmoothGroups(shape, {{side, 1.0}});

    // Assert: 4 planar sides and 4 fillets, all at the one distance
    EXPECT_EQ(expanded.size(), 8U);
    for (const auto& [face, distance] : expanded) {
        EXPECT_DOUBLE_EQ(distance, 1.0);
    }
}

TEST_F(TopoShapeOffsetFacesTest, GroupExpandsCoplanarSplit)
{
    // Arrange: two boxes fused without refine, the top face is split in two coplanar faces
    TopoDS_Shape fused
        = BRepAlgoAPI_Fuse(makeBox(5, 20, 30), makeBox(5, 20, 30, gp_Pnt(5, 0, 0))).Shape();
    TopTools_IndexedMapOfShape faces;
    TopExp::MapShapes(fused, TopAbs_FACE, faces);
    TopoDS_Face firstTop;
    int topFaces = 0;
    for (int i = 1; i <= faces.Extent(); ++i) {
        BRepAdaptor_Surface surface(TopoDS::Face(faces(i)));
        if (surface.GetType() == GeomAbs_Plane
            && std::abs(surface.Plane().Location().Z() - 30) < 1e-9) {
            if (topFaces++ == 0) {
                firstTop = TopoDS::Face(faces(i));
            }
        }
    }
    ASSERT_EQ(topFaces, 2);

    // Act
    FaceDistances expanded = expandSmoothGroups(fused, {{firstTop, 2.0}});

    // Assert
    EXPECT_EQ(expanded.size(), 2U);
}

TEST_F(TopoShapeOffsetFacesTest, ConflictingDistancesRejected)
{
    // Arrange
    TopoDS_Shape shape = roundedBox();
    TopoDS_Face side = planeFace(shape, gp_Dir(1, 0, 0), 40);
    TopoDS_Face corner = cylinderFaceAt(shape, 37, 3);

    // Act
    std::string message = errorMessage([&] {
        expandSmoothGroups(shape, {{side, 2.0}, {corner, 1.0}});
    });

    // Assert: names the faces, states the cause, ends with the remedy
    EXPECT_EQ(message.rfind("Offset faces: ", 0), 0U);
    EXPECT_NE(message.find("conflicting distances in one smooth face group"), std::string::npos);
    EXPECT_NE(message.find("Face"), std::string::npos);
    const std::string remedy
        = "give the faces of the group one distance, or select a single face of it";
    ASSERT_GE(message.size(), remedy.size());
    EXPECT_EQ(message.substr(message.size() - remedy.size()), remedy);
}

TEST_F(TopoShapeOffsetFacesTest, EqualDistancesInGroupAccepted)
{
    // Arrange
    TopoDS_Shape shape = roundedBox();
    TopoDS_Face side = planeFace(shape, gp_Dir(1, 0, 0), 40);
    TopoDS_Face corner = cylinderFaceAt(shape, 37, 3);

    // Act
    FaceDistances expanded = expandSmoothGroups(shape, {{side, 2.0}, {corner, 2.0}});

    // Assert
    EXPECT_EQ(expanded.size(), 8U);
    EXPECT_EQ(countFaces(shape), 10);
}

TEST_F(TopoShapeOffsetFacesTest, MoveFaceCylinderRadius)
{
    // Arrange
    TopoDS_Shape cylinder = BRepPrimAPI_MakeCylinder(5.0, 10.0).Shape();
    TopoDS_Face lateral = faceOfType(cylinder, GeomAbs_Cylinder);

    // Act
    Handle(Geom_Surface) moved = modificationFor(cylinder, lateral, 1.5)->moveFace(lateral, 1.5);

    // Assert
    Handle(Geom_CylindricalSurface) result = Handle(Geom_CylindricalSurface)::DownCast(moved);
    ASSERT_FALSE(result.IsNull());
    EXPECT_NEAR(result->Radius(), 6.5, 1e-9);
}

TEST_F(TopoShapeOffsetFacesTest, MoveFaceConeApexExempt)
{
    // Arrange: cone with its apex on the lateral face
    TopoDS_Shape cone = BRepPrimAPI_MakeCone(10.0, 0.0, 20.0).Shape();
    TopoDS_Face lateral = faceOfType(cone, GeomAbs_Cone);
    Handle(OffsetFacesModification) modification = modificationFor(cone, lateral, -1.0);

    // Act and assert: the guard exempts the apex, the move is still exact
    EXPECT_NO_THROW(modification->checkCurvature(lateral, -1.0));
    Handle(Geom_Surface) moved = modification->moveFace(lateral, -1.0);
    EXPECT_LT(offsetError(lateral, moved, -1.0), 1e-7);

    // a truncated cone has no apex on the face: the same inward move past its small radius throws
    TopoDS_Shape truncated = BRepPrimAPI_MakeCone(10.0, 5.0, 20.0).Shape();
    TopoDS_Face truncatedFace = faceOfType(truncated, GeomAbs_Cone);
    Handle(OffsetFacesModification) other = modificationFor(truncated, truncatedFace, -10.0);
    EXPECT_THROW(other->checkCurvature(truncatedFace, -10.0), Base::CADKernelError);
}

TEST_F(TopoShapeOffsetFacesTest, MoveFaceInvalidRadiusRejected)
{
    // Arrange
    TopoDS_Shape cylinder = BRepPrimAPI_MakeCylinder(5.0, 10.0).Shape();
    TopoDS_Face lateral = faceOfType(cylinder, GeomAbs_Cylinder);
    Handle(OffsetFacesModification) modification = modificationFor(cylinder, lateral, -5.0);

    // Act
    std::string message = errorMessage([&] { modification->moveFace(lateral, -5.0); });

    // Assert
    EXPECT_NE(message.find("offset surface is invalid"), std::string::npos) << message;
    EXPECT_EQ(message.rfind("Offset faces: Face", 0), 0U) << message;
    EXPECT_NE(
        message.find("use a distance smaller in magnitude than the limiting radius"),
        std::string::npos
    );
}

TEST_F(TopoShapeOffsetFacesTest, AnalyticMovesExact)
{
    // Arrange
    TopoDS_Shape cylinder = BRepPrimAPI_MakeCylinder(5.0, 10.0).Shape();
    TopoDS_Shape cone = BRepPrimAPI_MakeCone(10.0, 5.0, 20.0).Shape();
    TopoDS_Shape sphere = BRepPrimAPI_MakeSphere(10.0).Shape();
    TopoDS_Shape torus = BRepPrimAPI_MakeTorus(10.0, 3.0).Shape();
    struct Case
    {
        TopoDS_Shape shape;
        GeomAbs_SurfaceType type;
        double distance;
    };

    // Act and assert: every moved surface is the original plus distance along the normal
    for (const Case& c :
         {Case {cylinder, GeomAbs_Cylinder, 1.5},
          Case {cone, GeomAbs_Cone, 1.0},
          Case {sphere, GeomAbs_Sphere, 2.0},
          Case {torus, GeomAbs_Torus, 1.0}}) {
        TopoDS_Face face = faceOfType(c.shape, c.type);
        Handle(Geom_Surface)
            moved = modificationFor(c.shape, face, c.distance)->moveFace(face, c.distance);
        EXPECT_LT(offsetError(face, moved, c.distance), 1e-7) << "surface type " << c.type;
    }

    // and the analytic radii
    TopoDS_Face sphereFace = faceOfType(sphere, GeomAbs_Sphere);
    Handle(Geom_SphericalSurface) movedSphere = Handle(Geom_SphericalSurface)::DownCast(
        modificationFor(sphere, sphereFace, 2.0)->moveFace(sphereFace, 2.0)
    );
    ASSERT_FALSE(movedSphere.IsNull());
    EXPECT_NEAR(movedSphere->Radius(), 12.0, 1e-7);
    TopoDS_Face torusFace = faceOfType(torus, GeomAbs_Torus);
    Handle(Geom_ToroidalSurface) movedTorus = Handle(Geom_ToroidalSurface)::DownCast(
        modificationFor(torus, torusFace, 1.0)->moveFace(torusFace, 1.0)
    );
    ASSERT_FALSE(movedTorus.IsNull());
    EXPECT_NEAR(movedTorus->MajorRadius(), 10.0, 1e-7);
    EXPECT_NEAR(movedTorus->MinorRadius(), 4.0, 1e-7);
}

TEST_F(TopoShapeOffsetFacesTest, ParamNotPreservedRejected)
{
    // Arrange: a plane and its parallel planes at z = 1 (the offset) and z = 5 (not)
    Handle(Geom_Plane) plane = new Geom_Plane(gp_Pnt(0, 0, 0), gp_Dir(0, 0, 1));
    Handle(Geom_Plane) offset = new Geom_Plane(gp_Pnt(0, 0, 1), gp_Dir(0, 0, 1));
    Handle(Geom_Plane) unrelated = new Geom_Plane(gp_Pnt(0, 0, 5), gp_Dir(0, 0, 1));
    TopoDS_Face face = BRepBuilderAPI_MakeFace(plane, -1.0, 1.0, -1.0, 1.0, 1e-7).Face();
    Handle(OffsetFacesModification) modification = new OffsetFacesModification(face, {});

    // Act and assert
    EXPECT_NO_THROW(modification->requireParamPreserved(plane, offset, face, 1.0));
    std::string message = errorMessage([&] {
        modification->requireParamPreserved(plane, unrelated, face, 1.0);
    });
    EXPECT_NE(message.find("does not keep the face parametrisation"), std::string::npos) << message;
}

TEST_F(TopoShapeOffsetFacesTest, PCurveProjectionRejected)
{
    // Arrange: an edge of the top face and the bottom face, which the edge does not lie on
    TopoDS_Shape box = makeBox(10, 20, 30);
    TopoDS_Face top = planeFace(box, gp_Dir(0, 0, 1), 30);
    TopoDS_Face bottom = planeFace(box, gp_Dir(0, 0, -1), 0);
    TopExp_Explorer edges(top, TopAbs_EDGE);
    TopoDS_Edge edge = TopoDS::Edge(edges.Current());
    Handle(OffsetFacesModification) modification = modificationFor(box, top, 2.0);

    // Act
    std::string message = errorMessage([&] { modification->projectPCurve(edge, bottom); });

    // Assert
    EXPECT_NE(message.find("cannot project the edge"), std::string::npos) << message;
    EXPECT_EQ(message.rfind("Offset faces: Edge", 0), 0U) << message;
    EXPECT_NE(message.find("Face"), std::string::npos);

    // the edge does project onto a face it lies on
    EXPECT_FALSE(modification->projectPCurve(edge, top).IsNull());
}

TEST_F(TopoShapeOffsetFacesTest, RejectsEdgeCollapse)
{
    // Arrange
    TopoDS_Shape box = makeBox(10, 20, 30);
    TopoDS_Face top = planeFace(box, gp_Dir(0, 0, 1), 30);

    // Act and assert: the top reaching the bottom is rejected, one unit short of it is not
    std::string message = errorMessage([&] { moveFaces(box, {{top, -30.0}}); });
    EXPECT_EQ(message.rfind("Offset faces: ", 0), 0U) << message;
    EXPECT_NEAR(volume(moveFaces(box, {{top, -29.0}})), 200.0, 1e-6);
}

TEST_F(TopoShapeOffsetFacesTest, RejectsBreakthrough)
{
    // Arrange: a plate with a hole that grows through its side walls
    TopoDS_Shape plate = makeBox(30, 30, 10);
    TopoDS_Shape pin
        = BRepPrimAPI_MakeCylinder(gp_Ax2(gp_Pnt(15, 15, -1), gp_Dir(0, 0, 1)), 5.0, 12.0).Shape();
    TopoDS_Shape drilled = BRepAlgoAPI_Cut(plate, pin).Shape();
    TopoDS_Face hole = faceOfType(drilled, GeomAbs_Cylinder);

    // Act
    std::string message = errorMessage([&] { moveFaces(drilled, {{hole, -12.0}}); });

    // Assert
    EXPECT_EQ(message.rfind("Offset faces: result check failed", 0), 0U) << message;
    EXPECT_TRUE(message.find("Face") != std::string::npos || message.find("Edge") != std::string::npos)
        << message;
    EXPECT_NE(message.find("; use a different distance"), std::string::npos) << message;
    // the same hole moved by an amount that stays inside the plate is fine
    EXPECT_GT(volume(moveFaces(drilled, {{hole, -3.0}})), 0.0);
}

TEST_F(TopoShapeOffsetFacesTest, ModifierFailureMapped)
{
    // Arrange
    TopoDS_Shape box = makeBox(10, 20, 30);
    FaceDistances expanded = expandSmoothGroups(box, {{planeFace(box, gp_Dir(0, 0, 1), 30), 2.0}});
    OffsetFacesHooks throwing;
    throwing.modify =
        [](const TopoDS_Shape&,
           const Handle(BRepTools_Modification) &) -> std::shared_ptr<BRepTools_Modifier> {
        throw Standard_Failure("modifier exploded");
    };
    OffsetFacesHooks notDone;
    notDone.modify = [](const TopoDS_Shape&, const Handle(BRepTools_Modification) &) {
        return std::make_shared<BRepTools_Modifier>();
    };

    // Act
    std::string thrown = errorMessage([&] { applyOffsetFaces(box, expanded, throwing); });
    std::string failed = errorMessage([&] { applyOffsetFaces(box, expanded, notDone); });

    // Assert
    EXPECT_EQ(thrown, "Offset faces: modifier exploded");
    EXPECT_EQ(failed.rfind("Offset faces: ", 0), 0U) << failed;
    EXPECT_NE(failed.find("modifier failed"), std::string::npos) << failed;
}

// A box whose first edge has its curve on the first face displaced by the given distance, so that
// the measured deviation of the edge from its face is that distance.
TopoDS_Shape boxWithDisplacedPCurve(double displacement)
{
    TopoDS_Shape box = makeBox(10, 20, 30);
    TopoDS_Face face = TopoDS::Face(TopExp_Explorer(box, TopAbs_FACE).Current());
    TopoDS_Edge edge = TopoDS::Edge(TopExp_Explorer(face, TopAbs_EDGE).Current());
    double first {};
    double last {};
    Handle(Geom2d_Curve) curve = BRep_Tool::CurveOnSurface(edge, face, first, last);
    Handle(Geom2d_Line) line = Handle(Geom2d_Line)::DownCast(curve);
    gp_Vec2d normal(-line->Direction().Y(), line->Direction().X());
    BRep_Builder().UpdateEdge(
        edge,
        Handle(Geom2d_Curve)::DownCast(curve->Translated(normal * displacement)),
        face,
        1e-7
    );
    return box;
}

TEST_F(TopoShapeOffsetFacesTest, GateBoundaryTolerance)
{
    // Arrange: the gate measures the deviation of every edge from its faces and gives the edge
    // 1.05 times that tolerance, so these edges end at 1e-4 and at 1.1025e-4
    TopoDS_Shape atLimit = boxWithDisplacedPCurve(1e-4 / 1.05);
    TopoDS_Shape aboveLimit = boxWithDisplacedPCurve(1.05e-4);

    // Act
    std::string message = errorMessage([&] { validateOffsetResult(aboveLimit); });

    // Assert: the limit itself passes, above it throws with the measured tolerance
    EXPECT_NO_THROW(validateOffsetResult(atLimit));
    double largest = 0.0;
    for (TopExp_Explorer it(atLimit, TopAbs_EDGE); it.More(); it.Next()) {
        largest = std::max(largest, BRep_Tool::Tolerance(TopoDS::Edge(it.Current())));
    }
    EXPECT_NEAR(largest, 1e-4, 1e-8);
    EXPECT_EQ(message.rfind("Offset faces: result check failed: ", 0), 0U) << message;
    EXPECT_NE(message.find("tolerance 0.00011025"), std::string::npos) << message;
}

TEST_F(TopoShapeOffsetFacesTest, GateUnevaluablePCurveRemoved)
{
    // Arrange: the circle edge of a cylinder without its curve on the lateral face (a planar face
    // would recompute the curve)
    TopoDS_Shape cylinder = BRepPrimAPI_MakeCylinder(5.0, 10.0).Shape();
    TopoDS_Face lateral = faceOfType(cylinder, GeomAbs_Cylinder);
    TopoDS_Edge circle;
    for (TopExp_Explorer it(lateral, TopAbs_EDGE); it.More(); it.Next()) {
        TopoDS_Edge candidate = TopoDS::Edge(it.Current());
        if (!BRep_Tool::IsClosed(candidate, lateral) && !BRep_Tool::Degenerated(candidate)) {
            circle = candidate;
            break;
        }
    }
    ASSERT_FALSE(circle.IsNull());
    TopLoc_Location location;
    Handle(Geom_Surface) surface = BRep_Tool::Surface(lateral, location);
    auto& representations = Handle(BRep_TEdge)::DownCast(circle.TShape())->ChangeCurves();
    for (auto it = std::decay_t<decltype(representations)>::Iterator(representations); it.More();
         it.Next()) {
        if (it.Value()->IsCurveOnSurface(surface, location)) {
            representations.Remove(it);
            break;
        }
    }
    double first {};
    double last {};
    ASSERT_TRUE(BRep_Tool::CurveOnSurface(circle, lateral, first, last).IsNull());

    // Act
    std::string message = errorMessage([&] { validateOffsetResult(cylinder); });

    // Assert
    EXPECT_EQ(message.rfind("Offset faces: result check failed: ", 0), 0U) << message;
    EXPECT_NE(message.find("cannot be checked against Face"), std::string::npos) << message;
}

TEST_F(TopoShapeOffsetFacesTest, GateAnalyzerThrows)
{
    // Arrange
    TopoDS_Shape box = makeBox(10, 20, 30);
    OffsetFacesHooks brep;
    brep.brepCheck = [](const TopoDS_Shape&) -> bool {
        throw std::runtime_error("brep check exploded");
    };
    OffsetFacesHooks bop;
    bop.bopCheck = [](const TopoDS_Shape&, std::ostream&) -> bool {
        throw Standard_Failure("bop check exploded");
    };
    OffsetFacesHooks rejecting;
    rejecting.bopCheck = [](const TopoDS_Shape&, std::ostream& os) {
        os << "Error in Face: Self-intersection\n";
        return false;
    };

    // Act
    std::string brepMessage = errorMessage([&] { validateOffsetResult(box, brep); });
    std::string bopMessage = errorMessage([&] { validateOffsetResult(box, bop); });
    std::string rejected = errorMessage([&] { validateOffsetResult(box, rejecting); });

    // Assert: an exception is a fault with its cause, never a pass
    EXPECT_EQ(brepMessage.rfind("Offset faces: result check failed: brep check exploded", 0), 0U)
        << brepMessage;
    EXPECT_EQ(bopMessage.rfind("Offset faces: result check failed: bop check exploded", 0), 0U)
        << bopMessage;
    EXPECT_NE(rejected.find("Error in Face: Self-intersection"), std::string::npos) << rejected;
}

TEST_F(TopoShapeOffsetFacesTest, GateRejectsFaceToleranceAboveLimit)
{
    // Arrange: a face with the tolerance 5e-4 on a box whose edges have 1e-7; the edges of that
    // face take the tolerance of their face (BRepLib::SameParameter, BRepLib::UpdateTolerances)
    TopoDS_Shape box = makeBox(10, 20, 30);
    BRep_Builder().UpdateFace(planeFace(box, gp_Dir(0, 0, 1), 30), 5e-4);
    ASSERT_LE(maxEdgeTolerance(box), 1e-7);

    // Act
    std::string message = errorMessage([&] { validateOffsetResult(box); });

    // Assert
    EXPECT_EQ(
        message.rfind("Offset faces: result check failed: an edge needs the tolerance 0.0005", 0),
        0U
    ) << message;
}

// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
