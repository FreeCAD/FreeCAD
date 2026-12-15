// SPDX-License-Identifier: LGPL-2.1-or-later

#include <cmath>
#include <memory>
#include <vector>

#include <gtest/gtest.h>

#include "Mod/Sketcher/App/planegcs/GCS.h"

class SystemTest: public GCS::System
{
public:
    size_t getNumberOfConstraints(int tagID = -1)
    {
        return _getNumberOfConstraints(tagID);
    }
};

class GCSTest: public ::testing::Test
{
protected:
    void SetUp() override
    {
        _system = std::make_unique<SystemTest>();
    }

    void TearDown() override
    {
        _system.reset();
    }

    SystemTest* System()
    {
        return _system.get();
    }

private:
    std::unique_ptr<SystemTest> _system;
};

TEST_F(GCSTest, clearConstraints)  // NOLINT
{
    // Arrange
    const size_t numConstraints {100};
    for (size_t i = 0; i < numConstraints; ++i) {
        System()->addConstraint(new GCS::Constraint());
    }
    ASSERT_EQ(numConstraints, System()->getNumberOfConstraints());

    // Act
    System()->clear();

    // Assert
    EXPECT_EQ(0, System()->getNumberOfConstraints());
}

TEST_F(GCSTest, solveDLNonlinearFourBarAllGaussModes)  // NOLINT
{
    for (GCS::DogLegGaussStep mode : {GCS::FullPivLU, GCS::LeastNormFullPivLU, GCS::LeastNormLdlt}) {
        GCS::System sys;
        sys.dogLegGaussStep = mode;

        double zero = 0.0, x1Target = 4.0, l1 = 2.0, l2 = 5.0, l3 = 4.5;
        double p2xTarget = 1.0, p2yTarget = std::sqrt(3.0);
        double x0 = 0.0, y0 = 0.0;
        double x1 = 4.0, y1 = 0.0;
        double x2 = 1.25, y2 = 1.5;
        double x3 = 4.5, y3 = 2.6;

        GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1}, p2 {&x2, &y2}, p3 {&x3, &y3};
        GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3};
        sys.declareUnknowns(unknowns);
        sys.addConstraintCoordinateX(p0, &zero, 0);
        sys.addConstraintCoordinateY(p0, &zero, 0);
        sys.addConstraintCoordinateX(p1, &x1Target, 1);
        sys.addConstraintCoordinateY(p1, &zero, 1);
        sys.addConstraintCoordinateX(p2, &p2xTarget, 2);
        sys.addConstraintP2PDistance(p0, p2, &l1, 3);
        sys.addConstraintP2PDistance(p2, p3, &l2, 4);
        sys.addConstraintP2PDistance(p1, p3, &l3, 5);

        sys.initSolution(GCS::DogLeg);
        ASSERT_EQ(sys.solve(GCS::DogLeg), GCS::SolveStatus::Success);
        sys.applySolution();

        EXPECT_NEAR(x2, p2xTarget, 1e-10);
        EXPECT_NEAR(y2, p2yTarget, 1e-10);
        EXPECT_NEAR(std::hypot(x2 - x0, y2 - y0), l1, 1e-10);
        EXPECT_NEAR(std::hypot(x3 - x2, y3 - y2), l2, 1e-10);
        EXPECT_NEAR(std::hypot(x3 - x1, y3 - y1), l3, 1e-10);
    }
}

TEST_F(GCSTest, solveDLSparseSquareLargeTruss)  // NOLINT
{
    constexpr int nPts = 200;  // 400 unknowns >= 64 -> sparse DogLeg path
    constexpr double len = 2.0;
    std::vector<double> coords(static_cast<size_t>(2 * nPts), 0.0);
    std::vector<GCS::Point> pts(static_cast<size_t>(nPts));
    GCS::VEC_pD unknowns;
    unknowns.reserve(coords.size());

    for (int i = 0; i < nPts; ++i) {
        const double x = 0.5 * len * i;
        const double y = (i % 2 == 0) ? 0.0 : (0.5 * std::sqrt(3.0) * len);
        const double perturb = (i >= 2) ? 0.15 * std::sin(static_cast<double>(i)) : 0.0;
        coords[2 * i] = x + perturb;
        coords[2 * i + 1] = y - 0.5 * perturb;
        pts[i] = GCS::Point {&coords[2 * i], &coords[2 * i + 1]};
        unknowns.push_back(&coords[2 * i]);
        unknowns.push_back(&coords[2 * i + 1]);
    }

    System()->declareUnknowns(unknowns);
    double zero = 0.0, p1x = 0.5 * len, p1y = 0.5 * std::sqrt(3.0) * len, d = len;
    System()->addConstraintCoordinateX(pts[0], &zero, 0);
    System()->addConstraintCoordinateY(pts[0], &zero, 0);
    System()->addConstraintCoordinateX(pts[1], &p1x, 0);
    System()->addConstraintCoordinateY(pts[1], &p1y, 0);
    for (int i = 2; i < nPts; ++i) {
        System()->addConstraintP2PDistance(pts[i - 2], pts[i], &d, i);
        System()->addConstraintP2PDistance(pts[i - 1], pts[i], &d, i);
    }

    System()->initSolution(GCS::DogLeg);
    ASSERT_EQ(System()->solve(GCS::DogLeg), GCS::SolveStatus::Success);
    System()->applySolution();

    for (int i = 2; i < nPts; ++i) {
        EXPECT_NEAR(
            std::hypot(coords[2 * i] - coords[2 * (i - 2)], coords[2 * i + 1] - coords[2 * (i - 2) + 1]),
            d,
            1e-10
        );
        EXPECT_NEAR(
            std::hypot(coords[2 * i] - coords[2 * (i - 1)], coords[2 * i + 1] - coords[2 * (i - 1) + 1]),
            d,
            1e-10
        );
    }
}

TEST_F(GCSTest, solveDLSparseUnderConstrainedChain)  // NOLINT
{
    constexpr int nPts = 40;  // 80 unknowns, under-constrained (41 equations) -> sparse
                              // SimplicialLDLT J*J^T
    constexpr double segLen = 1.5;
    std::vector<double> coords(static_cast<size_t>(2 * nPts), 0.0);
    std::vector<GCS::Point> pts(static_cast<size_t>(nPts));
    GCS::VEC_pD unknowns;
    unknowns.reserve(coords.size());

    for (int i = 0; i < nPts; ++i) {
        coords[2 * i] = (i == 0) ? 0.0 : (segLen * i + 0.12 * std::cos(static_cast<double>(i)));
        coords[2 * i + 1] = (i == 0) ? 0.0 : (0.15 * std::sin(static_cast<double>(i)));
        pts[i] = GCS::Point {&coords[2 * i], &coords[2 * i + 1]};
        unknowns.push_back(&coords[2 * i]);
        unknowns.push_back(&coords[2 * i + 1]);
    }

    System()->declareUnknowns(unknowns);
    double zero = 0.0, d = segLen;
    System()->addConstraintCoordinateX(pts[0], &zero, 0);
    System()->addConstraintCoordinateY(pts[0], &zero, 0);
    for (int i = 1; i < nPts; ++i) {
        System()->addConstraintP2PDistance(pts[i - 1], pts[i], &d, i);
    }

    System()->initSolution(GCS::DogLeg);
    ASSERT_EQ(System()->solve(GCS::DogLeg), GCS::SolveStatus::Success);
    System()->applySolution();

    EXPECT_NEAR(coords[0], 0.0, 1e-10);
    EXPECT_NEAR(coords[1], 0.0, 1e-10);
    for (int i = 1; i < nPts; ++i) {
        EXPECT_NEAR(
            std::hypot(coords[2 * i] - coords[2 * (i - 1)], coords[2 * i + 1] - coords[2 * (i - 1) + 1]),
            d,
            1e-10
        );
    }
}

TEST_F(GCSTest, solveDLSparseOverConstrainedAndRedundantFallback)  // NOLINT
{
    constexpr int nPts = 35;  // 70 unknowns
    constexpr double len = 2.0;
    std::vector<double> coords(static_cast<size_t>(2 * nPts), 0.0);
    std::vector<GCS::Point> pts(static_cast<size_t>(nPts));
    GCS::VEC_pD unknowns;
    unknowns.reserve(coords.size());

    for (int i = 0; i < nPts; ++i) {
        const double x = 0.5 * len * i;
        const double y = (i % 2 == 0) ? 0.0 : (0.5 * std::sqrt(3.0) * len);
        const double d = (i >= 2) ? 0.08 * std::sin(static_cast<double>(i)) : 0.0;
        coords[2 * i] = x + d;
        coords[2 * i + 1] = y + 0.5 * d;
        pts[i] = GCS::Point {&coords[2 * i], &coords[2 * i + 1]};
        unknowns.push_back(&coords[2 * i]);
        unknowns.push_back(&coords[2 * i + 1]);
    }

    // 1. Over-constrained consistent SubSystem (csize=73 > xsize=70, full column rank -> sparse LDLT)
    double zero = 0.0, p1x = 0.5 * len, p1y = 0.5 * std::sqrt(3.0) * len, d = len;
    {
        std::vector<std::unique_ptr<GCS::Constraint>> owned;
        std::vector<GCS::Constraint*> clist;
        auto add = [&](std::unique_ptr<GCS::Constraint> c) {
            clist.push_back(c.get());
            owned.push_back(std::move(c));
        };
        add(std::make_unique<GCS::ConstraintEqual>(pts[0].x, &zero));
        add(std::make_unique<GCS::ConstraintEqual>(pts[0].y, &zero));
        add(std::make_unique<GCS::ConstraintEqual>(pts[1].x, &p1x));
        add(std::make_unique<GCS::ConstraintEqual>(pts[1].y, &p1y));
        for (int i = 2; i < nPts; ++i) {
            add(std::make_unique<GCS::ConstraintP2PDistance>(pts[i - 2], pts[i], &d));
            add(std::make_unique<GCS::ConstraintP2PDistance>(pts[i - 1], pts[i], &d));
        }
        // Redundant consistent constraints keeping csize > xsize directly in solve_DL.
        add(std::make_unique<GCS::ConstraintEqual>(pts[0].y, pts[2].y));
        add(std::make_unique<GCS::ConstraintEqual>(pts[2].y, pts[4].y));
        add(std::make_unique<GCS::ConstraintP2PDistance>(pts[0], pts[2], &d));

        GCS::SubSystem subsys(clist, unknowns);
        ASSERT_EQ(System()->solve(&subsys, GCS::DogLeg), GCS::SolveStatus::Success);
        subsys.applySolution();

        for (int i = 2; i < nPts; ++i) {
            EXPECT_NEAR(
                std::hypot(
                    coords[2 * i] - coords[2 * (i - 2)],
                    coords[2 * i + 1] - coords[2 * (i - 2) + 1]
                ),
                d,
                1e-10
            );
            EXPECT_NEAR(
                std::hypot(
                    coords[2 * i] - coords[2 * (i - 1)],
                    coords[2 * i + 1] - coords[2 * (i - 1) + 1]
                ),
                d,
                1e-10
            );
        }
    }

    // 2. Over-constrained + rank-deficient normal matrix -> sparse LDLT safely falls back to dense QR
    {
        std::vector<double> cRankDef = coords;
        for (int i = 2; i < nPts; ++i) {
            cRankDef[2 * i] += 0.05 * std::cos(static_cast<double>(i));
        }
        std::vector<GCS::Point> ptsDef(static_cast<size_t>(nPts));
        GCS::VEC_pD unkDef;
        for (int i = 0; i < nPts; ++i) {
            ptsDef[i] = GCS::Point {&cRankDef[2 * i], &cRankDef[2 * i + 1]};
            unkDef.push_back(&cRankDef[2 * i]);
            unkDef.push_back(&cRankDef[2 * i + 1]);
        }
        std::vector<std::unique_ptr<GCS::Constraint>> owned;
        std::vector<GCS::Constraint*> clist;
        auto add = [&](std::unique_ptr<GCS::Constraint> c) {
            clist.push_back(c.get());
            owned.push_back(std::move(c));
        };
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[0].x, &zero));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[0].y, &zero));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[1].x, &p1x));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[1].y, &p1y));
        for (int i = 2; i < nPts - 1; ++i) {
            add(std::make_unique<GCS::ConstraintP2PDistance>(ptsDef[i - 2], ptsDef[i], &d));
            add(std::make_unique<GCS::ConstraintP2PDistance>(ptsDef[i - 1], ptsDef[i], &d));
        }
        // Leave ptsDef[nPts - 1].x unconstrained while duplicating constraints so csize > xsize & N
        // is singular.
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[nPts - 2].y, ptsDef[nPts - 1].y));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[0].y, ptsDef[2].y));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[2].y, ptsDef[4].y));
        add(std::make_unique<GCS::ConstraintEqual>(ptsDef[4].y, ptsDef[6].y));
        add(std::make_unique<GCS::ConstraintP2PDistance>(ptsDef[0], ptsDef[2], &d));
        add(std::make_unique<GCS::ConstraintP2PDistance>(ptsDef[2], ptsDef[4], &d));

        GCS::SubSystem subsys(clist, unkDef);
        ASSERT_EQ(System()->solve(&subsys, GCS::DogLeg), GCS::SolveStatus::Success);
        subsys.applySolution();
        EXPECT_NEAR(cRankDef[2 * (nPts - 1) + 1], cRankDef[2 * (nPts - 2) + 1], 1e-10);
    }
}

TEST_F(GCSTest, solveDLImpossibleAndZeroJacobianGuards)  // NOLINT
{
    // Case A: impossible triangle (10, 1, 1) -> must fail cleanly with finite parameters
    {
        GCS::System sys;
        double zero = 0.0, ten = 10.0, one = 1.0;
        double x0 = 0.0, y0 = 0.0, x1 = 10.0, y1 = 0.0, x2 = 5.0, y2 = 0.5;
        GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1}, p2 {&x2, &y2};
        GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2};
        sys.declareUnknowns(unknowns);
        sys.addConstraintCoordinateX(p0, &zero, 0);
        sys.addConstraintCoordinateY(p0, &zero, 0);
        sys.addConstraintCoordinateX(p1, &ten, 1);
        sys.addConstraintCoordinateY(p1, &zero, 1);
        sys.addConstraintP2PDistance(p0, p2, &one, 2);
        sys.addConstraintP2PDistance(p1, p2, &one, 3);

        sys.initSolution(GCS::DogLeg);
        EXPECT_EQ(sys.solve(GCS::DogLeg), GCS::SolveStatus::Failed);
        sys.applySolution();
        EXPECT_TRUE(std::isfinite(x2));
        EXPECT_TRUE(std::isfinite(y2));
    }

    // Case B: coincident points under P2PDistance -> zero gradient Jacobian (Jg_sq == 0) without NaN
    {
        GCS::System sysZeroJac;
        double px = 1.0, py = 2.0, x2 = 1.0, y2 = 2.0, targetDist = 5.0;
        GCS::Point q0 {&px, &py}, q1 {&x2, &y2};
        GCS::VEC_pD u2 {&x2, &y2};
        sysZeroJac.declareUnknowns(u2);
        sysZeroJac.addConstraintP2PDistance(q0, q1, &targetDist, 0);
        sysZeroJac.initSolution(GCS::DogLeg);
        EXPECT_EQ(sysZeroJac.solve(GCS::DogLeg), GCS::SolveStatus::Failed);
        sysZeroJac.applySolution();
        EXPECT_TRUE(std::isfinite(x2));
        EXPECT_TRUE(std::isfinite(y2));
    }
}
