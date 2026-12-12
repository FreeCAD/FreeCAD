// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <Mod/Mesh/App/Core/MeshIO.h>
#include <Mod/Mesh/App/Core/MeshKernel.h>

namespace
{

constexpr float kTol = 1e-5F;

bool vectorsNear(const Base::Vector3f& actual, const Base::Vector3f& expected)
{
    return std::fabs(actual.x - expected.x) <= kTol && std::fabs(actual.y - expected.y) <= kTol
        && std::fabs(actual.z - expected.z) <= kTol;
}

void expectVectorNear(const Base::Vector3f& actual, const Base::Vector3f& expected)
{
    EXPECT_NEAR(actual.x, expected.x, kTol);
    EXPECT_NEAR(actual.y, expected.y, kTol);
    EXPECT_NEAR(actual.z, expected.z, kTol);
}

bool containsPoint(const MeshCore::MeshPointArray& points, const Base::Vector3f& target)
{
    return std::any_of(points.begin(), points.end(), [&](const MeshCore::MeshPoint& pt) {
        return vectorsNear(pt, target);
    });
}

void expectFacetIndicesValid(const MeshCore::MeshKernel& kernel, MeshCore::FacetIndex facetIdx)
{
    MeshCore::PointIndex p0 {};
    MeshCore::PointIndex p1 {};
    MeshCore::PointIndex p2 {};
    kernel.GetFacetPoints(facetIdx, p0, p1, p2);
    EXPECT_LT(p0, kernel.CountPoints());
    EXPECT_LT(p1, kernel.CountPoints());
    EXPECT_LT(p2, kernel.CountPoints());
}

}  // namespace

TEST(MeshIO, LoadAsciiSTLWithoutTrailingNewline)
{
    // Regression test for Issue #32928 -- the solid's name has to be at least 11 chars to trigger
    std::istringstream input(
        "solid ASCII_STL_WITH_A_LONG_NAME\n"
        "facet normal 0 0 1\n"
        "outer loop\n"
        "vertex 0 0 0\n"
        "vertex 1 0 0\n"
        "vertex 0 1 0\n"
        "endloop\n"
        "endfacet\n"
        "endsolid ASCII_STL_WIth_A_LONG_NAME"
    );
    MeshCore::MeshKernel kernel;
    MeshCore::MeshInput reader(kernel);

    EXPECT_TRUE(reader.LoadAsciiSTL(input));
    EXPECT_EQ(kernel.CountFacets(), 1);
}

TEST(MeshIO, LoadNastranSparseCTRIA3)
{
    std::istringstream input(
        "GRID    100     1.0     0.0     0.0\n"
        "GRID    200     0.0     2.0     0.0\n"
        "GRID    300     0.0     0.0     3.0\n"
        "CTRIA3  1       1       100     200     300\n"
        "ENDDATA\n"
    );
    MeshCore::MeshKernel kernel;
    MeshCore::MeshInput reader(kernel);

    ASSERT_TRUE(reader.LoadNastran(input));
    ASSERT_EQ(kernel.CountPoints(), 3UL);
    ASSERT_EQ(kernel.CountFacets(), 1UL);

    expectFacetIndicesValid(kernel, 0);

    const MeshCore::MeshGeomFacet facet = kernel.GetFacet(0);
    expectVectorNear(facet._aclPoints[0], Base::Vector3f(0.0F, 2.0F, 0.0F));
    expectVectorNear(facet._aclPoints[1], Base::Vector3f(1.0F, 0.0F, 0.0F));
    expectVectorNear(facet._aclPoints[2], Base::Vector3f(0.0F, 0.0F, 3.0F));
    expectVectorNear(facet.GetNormal(), Base::Vector3f(-6.0F / 7.0F, -3.0F / 7.0F, -2.0F / 7.0F));
}

TEST(MeshIO, LoadNastranGappedCTRIA3)
{
    std::istringstream input(
        "GRID    1       0.0     0.0     0.0\n"
        "GRID    2       1.0     0.0     0.0\n"
        "GRID    4       0.0     1.0     0.0\n"
        "GRID    5       9.0     9.0     9.0\n"
        "CTRIA3  1       1       1       2       4\n"
        "ENDDATA\n"
    );
    MeshCore::MeshKernel kernel;
    MeshCore::MeshInput reader(kernel);

    ASSERT_TRUE(reader.LoadNastran(input));
    ASSERT_EQ(kernel.CountPoints(), 3UL);
    ASSERT_EQ(kernel.CountFacets(), 1UL);

    expectFacetIndicesValid(kernel, 0);

    const MeshCore::MeshPointArray& points = kernel.GetPoints();
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(0.0F, 0.0F, 0.0F)));
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(1.0F, 0.0F, 0.0F)));
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(0.0F, 1.0F, 0.0F)));
    EXPECT_FALSE(containsPoint(points, Base::Vector3f(9.0F, 9.0F, 9.0F)));

    const MeshCore::MeshGeomFacet facet = kernel.GetFacet(0);
    expectVectorNear(facet._aclPoints[0], Base::Vector3f(1.0F, 0.0F, 0.0F));
    expectVectorNear(facet._aclPoints[1], Base::Vector3f(0.0F, 0.0F, 0.0F));
    expectVectorNear(facet._aclPoints[2], Base::Vector3f(0.0F, 1.0F, 0.0F));
}

TEST(MeshIO, LoadNastranSparseCQUAD4)
{
    std::istringstream input(
        "GRID    10      0.0     0.0     0.0\n"
        "GRID    20      1.0     0.0     0.0\n"
        "GRID    30      1.0     1.0     0.0\n"
        "GRID    40      0.0     1.0     0.0\n"
        "CQUAD4  1       1       10      20      30      40\n"
        "ENDDATA\n"
    );
    MeshCore::MeshKernel kernel;
    MeshCore::MeshInput reader(kernel);

    ASSERT_TRUE(reader.LoadNastran(input));
    ASSERT_EQ(kernel.CountPoints(), 4UL);
    ASSERT_EQ(kernel.CountFacets(), 2UL);

    const MeshCore::MeshPointArray& points = kernel.GetPoints();
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(0.0F, 0.0F, 0.0F)));
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(1.0F, 0.0F, 0.0F)));
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(1.0F, 1.0F, 0.0F)));
    EXPECT_TRUE(containsPoint(points, Base::Vector3f(0.0F, 1.0F, 0.0F)));

    for (MeshCore::FacetIndex i = 0; i < kernel.CountFacets(); ++i) {
        expectFacetIndicesValid(kernel, i);
        const MeshCore::MeshGeomFacet facet = kernel.GetFacet(i);
        expectVectorNear(facet.GetNormal(), Base::Vector3f(0.0F, 0.0F, -1.0F));
    }

    const MeshCore::MeshGeomFacet facet0 = kernel.GetFacet(0);
    expectVectorNear(facet0._aclPoints[0], Base::Vector3f(1.0F, 0.0F, 0.0F));
    expectVectorNear(facet0._aclPoints[1], Base::Vector3f(0.0F, 0.0F, 0.0F));
    expectVectorNear(facet0._aclPoints[2], Base::Vector3f(0.0F, 1.0F, 0.0F));

    const MeshCore::MeshGeomFacet facet1 = kernel.GetFacet(1);
    expectVectorNear(facet1._aclPoints[0], Base::Vector3f(1.0F, 1.0F, 0.0F));
    expectVectorNear(facet1._aclPoints[1], Base::Vector3f(1.0F, 0.0F, 0.0F));
    expectVectorNear(facet1._aclPoints[2], Base::Vector3f(0.0F, 1.0F, 0.0F));
}

TEST(MeshIO, LoadNastranMissingNodeReturnsFalse)
{
    std::istringstream input(
        "GRID    1       0.0     0.0     0.0\n"
        "GRID    2       1.0     0.0     0.0\n"
        "CTRIA3  1       1       1       2       999\n"
        "ENDDATA\n"
    );
    MeshCore::MeshKernel kernel;
    MeshCore::MeshInput reader(kernel);

    EXPECT_FALSE(reader.LoadNastran(input));
    EXPECT_EQ(kernel.CountPoints(), 0UL);
    EXPECT_EQ(kernel.CountFacets(), 0UL);
}
