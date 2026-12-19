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
using Points = std::vector<std::pair<int, PointPos>>;

struct QueryOptions
{
    bool includePointOnObject = false;
    bool includeTangencies = true;
    bool verticesOnly = false;
    bool ignoreMidPoint = false;
};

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

    void expectPointsBetween(
        int first,
        int second,
        const Points& fromFirst,
        const Points& fromSecond,
        QueryOptions options = {}
    )
    {
        const auto check = [&](int source, int target, Points expected) {
            SCOPED_TRACE(::testing::Message() << "Geometry " << source << " to " << target);
            std::vector<int> geoIds;
            std::vector<PointPos> positions;
            const int count = getObject()->getCommonCoincidentPoints(
                source,
                target,
                geoIds,
                positions,
                options.includePointOnObject,
                options.includeTangencies,
                options.verticesOnly,
                options.ignoreMidPoint
            );

            EXPECT_EQ(count, static_cast<int>(expected.size()));
            ASSERT_EQ(geoIds.size(), positions.size());
            Points actual;
            for (std::size_t index = 0; index < geoIds.size(); ++index) {
                actual.emplace_back(geoIds[index], positions[index]);
            }
            std::ranges::sort(actual);
            std::ranges::sort(expected);
            EXPECT_EQ(actual, expected);
        };
        check(first, second, fromFirst);
        check(second, first, fromSecond);
    }
};

TEST_F(SketchObjectCoincidenceTest, SingleCoincidence)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, start));

    expectGroups({{{0, end}, {1, start}}});
    expectPointsBetween(0, 1, {{0, end}}, {{1, start}});
    expectPointsBetween(0, 1, {{0, end}}, {{1, start}}, {.includeTangencies = false});
}

class EndpointTangencyTest: public SketchObjectCoincidenceTest,
                            public ::testing::WithParamInterface<std::pair<PointPos, PointPos>>
{
};

TEST_P(EndpointTangencyTest, ConnectsEndpointsWhenEnabled)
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
    expectPointsBetween(0, 1, {{0, firstPos}}, {{1, secondPos}});
    expectPointsBetween(0, 1, {}, {}, {.includeTangencies = false});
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
    expectPointsBetween(0, 2, {{0, end}}, {{2, start}});
}

TEST_F(SketchObjectCoincidenceTest, ChainThroughEndpointTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});
    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(1, start));
    addConstraint(Coincident, GeoElementId(1, start), GeoElementId(2, start));

    expectGroups({{{0, end}, {1, start}, {2, start}}});
    expectPointsBetween(0, 1, {{0, end}}, {{1, start}});
    expectPointsBetween(1, 2, {{1, start}}, {{2, start}});
    expectPointsBetween(0, 2, {{0, end}}, {{2, start}});

    expectPointsBetween(0, 1, {}, {}, {.includeTangencies = false});
    expectPointsBetween(1, 2, {{1, start}}, {{2, start}}, {.includeTangencies = false});
    expectPointsBetween(0, 2, {}, {}, {.includeTangencies = false});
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
    expectPointsBetween(1, 3, {}, {});

    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(2, start));

    expectGroups({{{0, end}, {1, start}, {2, start}, {3, start}}});
    expectPointsBetween(1, 3, {{1, start}}, {{3, start}});
    expectPointsBetween(1, 3, {}, {}, {.includeTangencies = false});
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
    expectPointsBetween(0, 1, {{0, start}, {0, end}}, {{1, start}, {1, end}});
}

TEST_F(SketchObjectCoincidenceTest, UnrelatedConstraints)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {20, 10, 0});
    addLine(Vector3d {20, 10, 0}, Vector3d {20, 20, 0});
    addConstraint(Coincident, GeoElementId(1, end), GeoElementId(2, start));

    expectGroups({{{1, end}, {2, start}}});
    expectPointsBetween(0, 1, {}, {});
    expectPointsBetween(0, 2, {}, {});
    expectPointsBetween(1, 2, {{1, end}}, {{2, start}});
}

TEST_F(SketchObjectCoincidenceTest, EdgeToEdgeTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {20, 10, 0});
    addCircle(Vector3d {10, 15, 0});
    addConstraint(Tangent, GeoElementId(0), GeoElementId(1));

    expectGroups({});
    expectPointsBetween(0, 1, {}, {});
}

TEST_F(SketchObjectCoincidenceTest, EndpointToEdgeTangency)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addCircle(Vector3d {10, 15, 0});
    addConstraint(Tangent, GeoElementId(0, end), GeoElementId(1));

    expectGroups({});
    expectPointsBetween(0, 1, {}, {});
}

TEST_F(SketchObjectCoincidenceTest, PointOnObject)
{
    addLine(Vector3d {5, 0, 0}, Vector3d {5, 10, 0});
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addConstraint(PointOnObject, GeoElementId(0, end), GeoElementId(1));

    expectGroups({});
    expectPointsBetween(0, 1, {}, {});
    expectPointsBetween(0, 1, {{0, end}}, {{1, none}}, {.includePointOnObject = true});
    expectPointsBetween(0, 1, {{0, end}}, {{0, end}}, {.includePointOnObject = true, .verticesOnly = true});
}

TEST_F(SketchObjectCoincidenceTest, IgnoreMidPoint)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addCircle(Vector3d {10, 10, 0});
    addConstraint(Coincident, GeoElementId(0, end), GeoElementId(1, mid));

    expectGroups({{{0, end}, {1, mid}}});
    expectPointsBetween(0, 1, {{0, end}}, {{1, mid}});
    expectPointsBetween(0, 1, {}, {}, {.ignoreMidPoint = true});
}

TEST_F(SketchObjectCoincidenceTest, UnconstrainedCoincidentEndpoints)
{
    addLine(Vector3d {0, 10, 0}, Vector3d {10, 10, 0});
    addLine(Vector3d {10, 10, 0}, Vector3d {10, 20, 0});

    expectGroups({});
    expectPointsBetween(0, 1, {}, {});
}

}  // namespace
