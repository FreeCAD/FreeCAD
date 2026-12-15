// SPDX-License-Identifier: LGPL-2.1-or-later

#include <cmath>
#include <functional>
#include <string>

#include <gtest/gtest.h>

#include <BRep_Tool.hxx>
#include <BRepAdaptor_Surface.hxx>
#include <BRepAlgoAPI_Fuse.hxx>
#include <BRepFilletAPI_MakeFillet.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <TopExp.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopoDS.hxx>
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

// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
