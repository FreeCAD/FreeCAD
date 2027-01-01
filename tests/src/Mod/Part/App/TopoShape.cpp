// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>
#include "PartTestHelpers.h"
#include <Mod/Part/App/TopoShape.h>
#include "src/App/InitApplication.h"

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <Precision.hxx>
#include <TopLoc_Location.hxx>
#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Lin.hxx>
#include <gp_Parab.hxx>
#include <gp_Pln.hxx>
#include <gp_Trsf.hxx>

#include <string>
#include <vector>


class TopoShapeTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
    }

    void SetUp() override
    {
        Base::Interpreter().runString("import Part");
        _docName = App::GetApplication().getUniqueDocumentName("test");
        App::GetApplication().newDocument(_docName.c_str(), "testUser");
        _hasher = Base::Reference<App::StringHasher>(new App::StringHasher);
        ASSERT_EQ(_hasher.getRefCount(), 1);
    }

    void TearDown() override
    {
        App::GetApplication().closeDocument(_docName.c_str());
    }


private:
    std::string _docName;
    Data::ElementIDRefs _sid;
    App::StringHasherRef _hasher;
};

// clang-format off
TEST_F(TopoShapeTest, TestElementTypeFace1)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Face1"),
              std::make_pair(std::string("Face"), 1UL));
}

TEST_F(TopoShapeTest, TestElementTypeEdge12)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Edge12"),
              std::make_pair(std::string("Edge"), 12UL));
}

TEST_F(TopoShapeTest, TestElementTypeVertex3)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Vertex3"),
              std::make_pair(std::string("Vertex"), 3UL));
}

TEST_F(TopoShapeTest, TestElementTypeFacer)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Facer"),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestElementTypeVertex)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Vertex"),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestElementTypeEmpty)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex(""),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestElementTypeNull)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex(nullptr),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestElementTypeWithHash)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex(";#7:1;:G0;XTR;:H11a6:8,F.Face3"),
              std::make_pair(std::string("Face"), 3UL));
}

TEST_F(TopoShapeTest, TestElementTypeWithSubelements)
{
    EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex("Part.Body.Pad.Face3"),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestElementTypeNonMatching)
{
    for (std::array elements = {"Face0", "Face01", "XFace3", "Face3extra"};
         const auto& element : elements) {
        EXPECT_EQ(Part::TopoShape::getElementTypeAndIndex(element),
                  std::make_pair(std::string(), 0UL));
    }
}

TEST_F(TopoShapeTest, TestTypeFace1)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex("Face1"),
              std::make_pair(std::string("Face"), 1UL));
}

TEST_F(TopoShapeTest, TestTypeEdge12)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex("Edge12"),
              std::make_pair(std::string("Edge"), 12UL));
}

TEST_F(TopoShapeTest, TestTypeVertex3)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex("Vertex3"),
              std::make_pair(std::string("Vertex"), 3UL));
}

TEST_F(TopoShapeTest, TestTypeFacer)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex("Facer"),
              std::make_pair(std::string("Facer"), 0UL));
}

TEST_F(TopoShapeTest, TestTypeVertex)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex("Vertex"),
              std::make_pair(std::string("Vertex"), 0UL));
}

TEST_F(TopoShapeTest, TestTypeEmpty)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex(""),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestTypeNull)
{
    EXPECT_EQ(Part::TopoShape::getTypeAndIndex(nullptr),
              std::make_pair(std::string(), 0UL));
}

TEST_F(TopoShapeTest, TestGetSubshape)
{
    // Arrange
    auto [cube1, cube2] = PartTestHelpers::CreateTwoTopoShapeCubes();
    // Act
    auto face = cube1.getSubShape("Face2");
    auto vertex = cube2.getSubShape(TopAbs_VERTEX,2);
    auto silentFail = cube1.getSubShape("NotThere", true);
    // Assert
    EXPECT_EQ(face.ShapeType(), TopAbs_FACE);
    EXPECT_EQ(vertex.ShapeType(), TopAbs_VERTEX);
    EXPECT_TRUE(silentFail.IsNull());
    EXPECT_THROW(cube1.getSubShape("Face7"), Base::IndexError);          // Out of range
    EXPECT_THROW(cube1.getSubShape("WOOHOO", false), Base::ValueError);  // Invalid
}

// clang-format on

TEST_F(TopoShapeTest, findPlaneWithInfiniteEdges)
{
    const auto segment = [](const gp_Pnt& from, const gp_Pnt& to) {
        return BRepBuilderAPI_MakeEdge(from, to).Edge();
    };
    const auto infinite = [](const gp_Pnt& through, const gp_Dir& direction) {
        return BRepBuilderAPI_MakeEdge(gp_Lin(through, direction)).Edge();
    };
    const gp_Pnt origin(0, 0, 0);
    const gp_Dir slope(2, 1, 0);
    const auto lower = segment(gp_Pnt(-5, -5, 0), gp_Pnt(5, -5, 0));
    const auto upper = segment(gp_Pnt(-5, 5, 0), gp_Pnt(5, 5, 0));
    const auto rayFrom = [](const gp_Pnt& start, const gp_Dir& direction) {
        return BRepBuilderAPI_MakeEdge(gp_Lin(start, direction), 0, Precision::Infinite()).Edge();
    };
    const auto backwardRay
        = BRepBuilderAPI_MakeEdge(gp_Lin(origin, slope), -Precision::Infinite(), 0).Edge();
    const auto parabola = BRepBuilderAPI_MakeEdge(gp_Parab(gp_Ax2(origin, gp_Dir(0, 0, 1)), 1)).Edge();

    struct Case
    {
        std::string name;
        std::vector<TopoDS_Edge> edges;
        bool planar;
    };
    // The plane of every planar case is z = 0.
    const std::vector<Case> cases {
        {"axis between lines", {lower, upper, infinite(origin, slope)}, true},
        {"ray between lines", {lower, upper, rayFrom(origin, slope)}, true},
        {"backward ray between lines", {lower, upper, backwardRay}, true},
        {"axis and one line", {lower, infinite(origin, slope)}, true},
        {"parabola alone", {parabola}, true},
        {"parabola between lines", {lower, upper, parabola}, true},
        {"axis alone", {infinite(origin, slope)}, false},
        {"two axes", {infinite(origin, slope), infinite(origin, gp_Dir(0, 1, 0))}, true},
        {"axis from a point 1e6 away", {lower, upper, infinite(gp_Pnt(2e6, 1e6, 0), slope)}, true},
        {"ray from a point 1e6 away", {lower, upper, rayFrom(gp_Pnt(-2e6, -1e6, 0), slope)}, true},
        {"axis and a line of 1e6",
         {segment(gp_Pnt(-5e5, -5, 0), gp_Pnt(5e5, -5, 0)), infinite(origin, slope)},
         true},
        {"axis above lines", {lower, upper, infinite(gp_Pnt(0, 0, 20), slope)}, false},
        // Within 1e-7 of the plane near the origin, but 3e-5 off it at the ends of the lines.
        {"axis leaving the plane slowly",
         {segment(gp_Pnt(-1e3, -1e3, 0), gp_Pnt(1e3, -1e3, 0)),
          segment(gp_Pnt(-1e3, 1e3, 0), gp_Pnt(1e3, 1e3, 0)),
          infinite(origin, gp_Dir(1, 0, 3e-8))},
         false},
        {"axis leaving the plane", {lower, upper, infinite(origin, gp_Dir(0, 1, 1))}, false},
    };

    gp_Trsf tilt;
    tilt.SetRotation(gp_Ax1(gp_Pnt(1, 2, 3), gp_Dir(1, 2, 3)), 0.7);

    for (const auto& placement : {gp_Trsf(), tilt}) {
        for (const auto& [name, edges, planar] : cases) {
            SCOPED_TRACE(name + (placement.Form() == gp_Identity ? ", in place" : ", tilted"));
            std::vector<Part::TopoShape> shapes;
            for (const auto& edge : edges) {
                shapes.emplace_back(edge.Moved(TopLoc_Location(placement)));
            }

            gp_Pln plane;
            const bool found = Part::TopoShape().makeElementCompound(shapes).findPlane(plane);
            EXPECT_EQ(found, planar);
            if (found && planar) {
                const gp_Pln expected = gp_Pln(origin, gp_Dir(0, 0, 1)).Transformed(placement);
                EXPECT_TRUE(plane.Axis().Direction().IsParallel(expected.Axis().Direction(), 1e-9));
                EXPECT_NEAR(plane.Distance(expected.Location()), 0, 1e-9);
                // The origin is among the edges, not somewhere along an infinite one.
                EXPECT_LT(plane.Location().Distance(expected.Location()), 1e6);
            }
        }
    }
}
