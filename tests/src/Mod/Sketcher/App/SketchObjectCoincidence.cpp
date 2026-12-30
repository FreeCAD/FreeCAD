// SPDX-License-Identifier: LGPL-2.1-or-later

#include <algorithm>
#include <map>
#include <numbers>
#include <utility>
#include <vector>

#include "SketcherTestHelpers.h"

namespace
{

using Base::Vector3d;
using Sketcher::Constraint;
using Sketcher::ConstraintType;
using Sketcher::GeoElementId;
using Sketcher::PointPos;
using enum Sketcher::ConstraintType;
using enum Sketcher::PointPos;

using CoincidenceGroup = std::map<int, PointPos>;

class SketchObjectCoincidenceTest: public SketchObjectTest
{
protected:
    void addLine(const Base::Vector3d& from, const Base::Vector3d& to)
    {
        Part::GeomLineSegment line;
        line.setPoints(from, to);
        ASSERT_GE(getObject()->addGeometry(&line), 0);
    }

    void addCircle(const Base::Vector3d& center)
    {
        Part::GeomCircle circle;
        circle.setCenter(center);
        circle.setRadius(5);
        ASSERT_GE(getObject()->addGeometry(&circle), 0);
    }

    void addConstraint(ConstraintType type, GeoElementId first, GeoElementId second)
    {
        Constraint constraint;
        constraint.Type = type;
        constraint.setElement(0, first);
        constraint.setElement(1, second);
        ASSERT_GE(getObject()->addConstraint(&constraint), 0);
    }

    void expectGroups(std::vector<CoincidenceGroup> expected)
    {
        auto actual = getObject()->getCoincidenceGroups();
        std::ranges::sort(actual);
        std::ranges::sort(expected);
        EXPECT_EQ(actual, expected);
    }
};

TEST_F(SketchObjectCoincidenceTest, SingleCoincidence)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, start));

    expectGroups({{{0, end}, {1, start}}});
}

class EndpointTangencyTest: public SketchObjectCoincidenceTest,
                            public ::testing::WithParamInterface<std::pair<PointPos, PointPos>>
{
};

TEST_P(EndpointTangencyTest, ConnectsEndpoints)
{
    const auto [firstPos, secondPos] = GetParam();
    const Base::Vector3d joint(10, 10, 0);
    const Base::Vector3d left(0, 10, 0);
    const Base::Vector3d right(20, 10, 0);
    addLine(firstPos == start ? joint : left, firstPos == start ? left : joint);
    addLine(secondPos == start ? joint : right, secondPos == start ? right : joint);
    addConstraint(Tangent, GeoElementId(0, firstPos), GeoElementId(1, secondPos));

    ASSERT_EQ(getObject()->solve(), Sketcher::SketchSolveStatus::Success);
    expectGroups({{{0, firstPos}, {1, secondPos}}});
}

INSTANTIATE_TEST_SUITE_P(
    EndpointCombinations,
    EndpointTangencyTest,
    ::testing::Values(
        std::pair {start, start},
        std::pair {start, end},
        std::pair {end, start},
        std::pair {end, end}
    )
);

TEST_F(SketchObjectCoincidenceTest, ChainedCoincidences)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, start));
    addConstraint(Coincident, GeoElementId(1, start), GeoElementId(2, start));

    expectGroups({{{0, end}, {1, start}, {2, start}}});
}

TEST_F(SketchObjectCoincidenceTest, ChainThroughEndpointTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(1, start));
    addConstraint(Coincident, GeoElementId(1, start), GeoElementId(2, start));

    expectGroups({{{0, end}, {1, start}, {2, start}}});
}

TEST_F(SketchObjectCoincidenceTest, MergeCoincidenceGroups)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 0, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, start));
    addConstraint(Coincident, GeoElementId(2, start), GeoElementId(3, start));

    expectGroups({{{0, end}, {1, start}}, {{2, start}, {3, start}}});

    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(2, start));

    expectGroups({{{0, end}, {1, start}, {2, start}, {3, start}}});
}

TEST_F(SketchObjectCoincidenceTest, MultipleCoincidencePoints)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    Part::GeomArcOfCircle arc;
    arc.setCenter(Vector3d {5, 10, 0});
    arc.setRadius(5);
    arc.setRange(std::numbers::pi, 2 * std::numbers::pi, true);
    ASSERT_EQ(getObject()->addGeometry(&arc), 1);
    addConstraint(Coincident, GeoElementId(0, start), GeoElementId(1, start));
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, end));

    expectGroups({{{0, start}, {1, start}}, {{0, end}, {1, end}}});
}

TEST_F(SketchObjectCoincidenceTest, UnrelatedConstraints)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {20, 10, 0}, Vector3d {20, 20, 0});
    addConstraint(Coincident, GeoElementId(1, end), GeoElementId(2, start));

    expectGroups({{{1, end}, {2, start}}});
}

TEST_F(SketchObjectCoincidenceTest, EdgeToEdgeTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {20, 10, 0});
    addCircle(Vector3d {10, 15, 0});
    addConstraint(Tangent, GeoElementId(0), GeoElementId(1));

    expectGroups({});
}

TEST_F(SketchObjectCoincidenceTest, EndpointToEdgeTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addCircle(Vector3d {10, 15, 0});
    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(1));

    expectGroups({});
}

TEST_F(SketchObjectCoincidenceTest, PointOnObject)
{
    addLine(Vector3d {5, 0, 0}, Vector3d {5, 10, 0});
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addConstraint(PointOnObject, GeoElementId(0, end), GeoElementId(1));

    expectGroups({});
}

TEST_F(SketchObjectCoincidenceTest, CoincidenceWithCircleCenter)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addCircle(Vector3d {10, 10, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, mid));

    expectGroups({{{0, end}, {1, mid}}});
}

TEST_F(SketchObjectCoincidenceTest, UnconstrainedCoincidentEndpoints)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});

    expectGroups({});
}

}  // namespace
