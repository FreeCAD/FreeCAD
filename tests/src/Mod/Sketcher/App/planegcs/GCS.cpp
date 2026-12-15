// SPDX-License-Identifier: LGPL-2.1-or-later

#include <algorithm>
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

TEST_F(GCSTest, diagnoseFullyConstrainedDenseAndSparseParity)  // NOLINT
{
    double x0 = 0.0, y0 = 0.0;
    double x1 = 20.0, y1 = 0.0;
    double x2 = 20.0, y2 = 10.0;
    double x3 = 0.0, y3 = 10.0;
    double zero = 0.0, width = 20.0, height = 10.0;

    GCS::Point p0 {&x0, &y0};
    GCS::Point p1 {&x1, &y1};
    GCS::Point p2 {&x2, &y2};
    GCS::Point p3 {&x3, &y3};

    GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3};
    System()->declareUnknowns(unknowns);
    System()->addConstraintCoordinateX(p0, &zero, 0);
    System()->addConstraintCoordinateY(p0, &zero, 0);
    System()->addConstraintHorizontal(p0, p1, 1);
    System()->addConstraintP2PDistance(p0, p1, &width, 2);
    System()->addConstraintVertical(p1, p2, 3);
    System()->addConstraintP2PDistance(p1, p2, &height, 4);
    System()->addConstraintHorizontal(p2, p3, 5);
    System()->addConstraintVertical(p3, p0, 6);

    System()->autoChooseAlgorithm = false;

    for (GCS::QRAlgorithm qrAlg : {GCS::EigenDenseQR, GCS::EigenSparseQR}) {
        System()->invalidatedDiagnosis();
        System()->qrAlgorithm = qrAlg;
        int dofs = System()->diagnose(GCS::DogLeg);

        GCS::VEC_pD depParams;
        GCS::VEC_I conflicting, redundant;
        System()->getDependentParams(depParams);
        System()->getConflicting(conflicting);
        System()->getRedundant(redundant);

        EXPECT_EQ(dofs, 0);
        EXPECT_TRUE(depParams.empty());
        EXPECT_TRUE(conflicting.empty());
        EXPECT_TRUE(redundant.empty());
    }
}

TEST_F(GCSTest, diagnoseUnderConstrainedDependentParamsParity)  // NOLINT
{
    double x0 = 0.0, y0 = 0.0;
    double x1 = 10.0, y1 = 0.0;
    double x2 = 15.0, y2 = 5.0;
    double zero = 0.0, len = 10.0;

    GCS::Point p0 {&x0, &y0};
    GCS::Point p1 {&x1, &y1};
    GCS::Point p2 {&x2, &y2};

    GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2};
    System()->declareUnknowns(unknowns);
    System()->addConstraintCoordinateX(p0, &zero, 0);
    System()->addConstraintCoordinateY(p0, &zero, 0);
    System()->addConstraintP2PDistance(p0, p1, &len, 1);
    // p1 retains 1 rotational DoF; p2 has 2 unconstrained DoFs -> total 3 DoFs.

    System()->autoChooseAlgorithm = false;

    System()->qrAlgorithm = GCS::EigenDenseQR;
    int denseDofs = System()->diagnose(GCS::DogLeg);
    GCS::VEC_pD denseDep;
    System()->getDependentParams(denseDep);
    std::sort(denseDep.begin(), denseDep.end());

    System()->invalidatedDiagnosis();
    System()->qrAlgorithm = GCS::EigenSparseQR;
    int sparseDofs = System()->diagnose(GCS::DogLeg);
    GCS::VEC_pD sparseDep;
    System()->getDependentParams(sparseDep);
    std::sort(sparseDep.begin(), sparseDep.end());

    EXPECT_EQ(denseDofs, 3);
    EXPECT_EQ(sparseDofs, denseDofs);
    EXPECT_EQ(sparseDep, denseDep);
}

TEST_F(GCSTest, diagnoseRedundantAndConflictingConstraintsParity)  // NOLINT
{
    for (double scale : {1e-4, 1e4}) {
        // Redundant 3-4-5 right triangle with an extra matching hypotenuse constraint.
        {
            GCS::System sys;
            double x0 = 0.0, y0 = 0.0;
            double x1 = 3.0 * scale, y1 = 0.0;
            double x2 = 0.0, y2 = 4.0 * scale;
            double zero = 0.0, d3 = 3.0 * scale, d4 = 4.0 * scale, d5 = 5.0 * scale;

            GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1}, p2 {&x2, &y2};
            GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2};
            sys.declareUnknowns(unknowns);
            sys.addConstraintCoordinateX(p0, &zero, 0);
            sys.addConstraintCoordinateY(p0, &zero, 0);
            sys.addConstraintCoordinateY(p1, &zero, 1);
            sys.addConstraintP2PDistance(p0, p1, &d3, 2);
            sys.addConstraintCoordinateX(p2, &zero, 3);
            sys.addConstraintP2PDistance(p0, p2, &d4, 4);
            sys.addConstraintP2PDistance(p1, p2, &d5, 5);  // redundant

            sys.autoChooseAlgorithm = false;
            sys.qrAlgorithm = GCS::EigenDenseQR;
            int denseDofs = sys.diagnose(GCS::DogLeg);
            GCS::VEC_I denseConf, denseRed;
            sys.getConflicting(denseConf);
            sys.getRedundant(denseRed);

            sys.invalidatedDiagnosis();
            sys.qrAlgorithm = GCS::EigenSparseQR;
            int sparseDofs = sys.diagnose(GCS::DogLeg);
            GCS::VEC_I sparseConf, sparseRed;
            sys.getConflicting(sparseConf);
            sys.getRedundant(sparseRed);

            EXPECT_EQ(denseDofs, 0);
            EXPECT_EQ(sparseDofs, 0);
            EXPECT_TRUE(denseConf.empty());
            EXPECT_TRUE(sparseConf.empty());
            EXPECT_EQ(denseRed.size(), 1u);
            EXPECT_EQ(sparseRed.size(), 1u);
        }

        // Conflicting distance constraint on fully pinned points.
        {
            GCS::System sys;
            double x0 = 0.0, y0 = 0.0, x1 = 10.0 * scale, y1 = 0.0;
            double zero = 0.0, targetX = 10.0 * scale, badDist = 15.0 * scale;

            GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1};
            GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1};
            sys.declareUnknowns(unknowns);
            sys.addConstraintCoordinateX(p0, &zero, 0);
            sys.addConstraintCoordinateY(p0, &zero, 0);
            sys.addConstraintCoordinateX(p1, &targetX, 1);
            sys.addConstraintCoordinateY(p1, &zero, 2);
            sys.addConstraintP2PDistance(p0, p1, &badDist, 3);

            sys.autoChooseAlgorithm = false;
            sys.qrAlgorithm = GCS::EigenDenseQR;
            sys.diagnose(GCS::DogLeg);
            GCS::VEC_I denseConf, denseRed;
            sys.getConflicting(denseConf);
            sys.getRedundant(denseRed);
            std::sort(denseConf.begin(), denseConf.end());

            sys.invalidatedDiagnosis();
            sys.qrAlgorithm = GCS::EigenSparseQR;
            sys.diagnose(GCS::DogLeg);
            GCS::VEC_I sparseConf, sparseRed;
            sys.getConflicting(sparseConf);
            sys.getRedundant(sparseRed);
            std::sort(sparseConf.begin(), sparseConf.end());

            EXPECT_TRUE(denseRed.empty());
            EXPECT_TRUE(sparseRed.empty());
            EXPECT_FALSE(denseConf.empty());
            EXPECT_EQ(sparseConf, denseConf);
        }
    }
}

TEST_F(GCSTest, sparseQRHonorsCustomPivotThreshold)  // NOLINT
{
    double x0 = 0.0, y0 = 0.0;
    double x1 = 10.0, y1 = 1e-5;
    double zero = 0.0, ten = 10.0;

    GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1};
    GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1};
    System()->declareUnknowns(unknowns);
    System()->addConstraintCoordinateX(p0, &zero, 0);
    System()->addConstraintCoordinateY(p0, &zero, 0);
    System()->addConstraintCoordinateX(p1, &ten, 1);
    System()->addConstraintP2PDistance(p0, p1, &ten, 2);

    System()->autoChooseAlgorithm = false;
    System()->qrAlgorithm = GCS::EigenSparseQR;

    // With strict relative threshold 1e-13, the 1e-6 orthogonal y1 component is full rank (DoF = 0).
    System()->qrpivotThreshold = 1e-13;
    int dofsStrict = System()->diagnose(GCS::DogLeg);
    EXPECT_EQ(dofsStrict, 0);

    // With coarse relative threshold 1e-4 (> 1e-6), SparseQR detects near-rank drop (DoF = 1).
    System()->invalidatedDiagnosis();
    System()->qrpivotThreshold = 1e-4;
    int dofsCoarse = System()->diagnose(GCS::DogLeg);
    EXPECT_EQ(dofsCoarse, 1);
}

TEST_F(GCSTest, equalityReductionChainedUnionFind)  // NOLINT
{
    constexpr size_t chainLen = 100;
    std::vector<double> vars(chainLen, 1.0);
    double target = 42.5;

    GCS::VEC_pD unknowns;
    unknowns.reserve(chainLen);
    for (double& v : vars) {
        unknowns.push_back(&v);
    }

    System()->declareUnknowns(unknowns);
    System()->addConstraintEqual(&vars[0], &target, 0);
    for (size_t i = 1; i < chainLen; ++i) {
        System()->addConstraintEqual(&vars[i - 1], &vars[i], static_cast<int>(i));
    }

    System()->initSolution(GCS::DogLeg);
    GCS::SolveStatus status = System()->solve(GCS::DogLeg);
    ASSERT_EQ(status, GCS::SolveStatus::Success);
    System()->applySolution();

    for (size_t i = 0; i < chainLen; ++i) {
        EXPECT_NEAR(vars[i], target, 1e-10);
    }
}

TEST_F(GCSTest, diagnoseLargeUnderConstrainedSparseReach)  // NOLINT
{
    constexpr int trussPts = 40;
    constexpr int freePts = 400;
    constexpr int totalPts = trussPts + freePts;

    std::vector<double> coords(static_cast<size_t>(2 * totalPts), 0.0);
    std::vector<GCS::Point> pts(static_cast<size_t>(totalPts));
    GCS::VEC_pD unknowns;
    unknowns.reserve(coords.size());

    double len = 2.0;
    for (int i = 0; i < totalPts; ++i) {
        if (i < trussPts) {
            coords[2 * i] = 0.5 * len * i;
            coords[2 * i + 1] = (i % 2 == 0) ? 0.0 : (0.5 * std::sqrt(3.0) * len);
        }
        else {
            coords[2 * i] = 100.0 + i;
            coords[2 * i + 1] = -50.0 + i;
        }
        pts[i] = GCS::Point {&coords[2 * i], &coords[2 * i + 1]};
        unknowns.push_back(&coords[2 * i]);
        unknowns.push_back(&coords[2 * i + 1]);
    }

    System()->declareUnknowns(unknowns);
    double zero = 0.0, p1x = 1.0, p1y = 0.5 * std::sqrt(3.0) * len;
    System()->addConstraintCoordinateX(pts[0], &zero, 0);
    System()->addConstraintCoordinateY(pts[0], &zero, 0);
    System()->addConstraintCoordinateX(pts[1], &p1x, 0);
    System()->addConstraintCoordinateY(pts[1], &p1y, 0);
    for (int i = 2; i < trussPts; ++i) {
        System()->addConstraintP2PDistance(pts[i - 2], pts[i], &len, i);
        System()->addConstraintP2PDistance(pts[i - 1], pts[i], &len, i);
    }

    System()->autoChooseAlgorithm = false;
    System()->qrAlgorithm = GCS::EigenSparseQR;
    int dofsUnder = System()->diagnose(GCS::DogLeg);

    GCS::VEC_pD depParams;
    GCS::VEC_I conflicting, redundant;
    System()->getDependentParams(depParams);
    System()->getConflicting(conflicting);
    System()->getRedundant(redundant);

    EXPECT_EQ(dofsUnder, 2 * freePts);
    EXPECT_EQ(static_cast<int>(depParams.size()), 2 * freePts);
    EXPECT_TRUE(conflicting.empty());
    EXPECT_TRUE(redundant.empty());

    // Pin all free points and verify diagnose() clears previously recorded dependent parameters.
    std::vector<double> targets = coords;
    for (int i = trussPts; i < totalPts; ++i) {
        System()->addConstraintCoordinateX(pts[i], &targets[2 * i], i);
        System()->addConstraintCoordinateY(pts[i], &targets[2 * i + 1], i);
    }
    System()->invalidatedDiagnosis();
    int dofsFull = System()->diagnose(GCS::DogLeg);
    System()->getDependentParams(depParams);
    System()->getConflicting(conflicting);
    System()->getRedundant(redundant);

    EXPECT_EQ(dofsFull, 0);
    EXPECT_TRUE(depParams.empty());
    EXPECT_TRUE(conflicting.empty());
    EXPECT_TRUE(redundant.empty());
}

TEST_F(GCSTest, diagnoseMixedScaleDependencyInvariance)  // NOLINT
{
    double zero = 0.0, bigX = 1e4, tinyX = 1e-3, yLevel = 1.0;
    double x0 = 0.0, y0 = 0.0, x1 = 1e4, y1 = 0.0;
    double x2 = 0.0, y2 = 1.0, x3 = 1e-3, y3 = 1.0;

    GCS::Point p0 {&x0, &y0}, p1 {&x1, &y1}, p2 {&x2, &y2}, p3 {&x3, &y3};
    GCS::Line lLong;
    lLong.p1 = p0;
    lLong.p2 = p1;
    GCS::Line lTiny;
    lTiny.p1 = p2;
    lTiny.p2 = p3;
    GCS::VEC_pD unknowns {&x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3};

    System()->declareUnknowns(unknowns);
    System()->addConstraintCoordinateX(p0, &zero, 0);
    System()->addConstraintCoordinateY(p0, &zero, 0);
    System()->addConstraintCoordinateX(p1, &bigX, 1);
    System()->addConstraintCoordinateY(p1, &zero, 2);
    System()->addConstraintCoordinateX(p2, &zero, 3);
    System()->addConstraintCoordinateY(p2, &yLevel, 4);
    System()->addConstraintCoordinateX(p3, &tinyX, 5);
    System()->addConstraintParallel(lLong, lTiny, 6);
    System()->addConstraintHorizontal(p2, p3, 7);  // redundant across 1e7 Jacobian column ratio

    System()->autoChooseAlgorithm = false;

    System()->qrAlgorithm = GCS::EigenDenseQR;
    int denseDofs = System()->diagnose(GCS::DogLeg);
    GCS::VEC_I denseConf, denseRed;
    System()->getConflicting(denseConf);
    System()->getRedundant(denseRed);

    System()->invalidatedDiagnosis();
    System()->qrAlgorithm = GCS::EigenSparseQR;
    int sparseDofs = System()->diagnose(GCS::DogLeg);
    GCS::VEC_I sparseConf, sparseRed;
    System()->getConflicting(sparseConf);
    System()->getRedundant(sparseRed);

    EXPECT_EQ(denseDofs, 0);
    EXPECT_EQ(sparseDofs, 0);
    EXPECT_TRUE(denseConf.empty());
    EXPECT_TRUE(sparseConf.empty());
    EXPECT_EQ(denseRed.size(), 1u);
    EXPECT_EQ(sparseRed.size(), 1u);
}

TEST_F(GCSTest, equalityReductionReverseAdversarialChain)  // NOLINT
{
    constexpr size_t chainLen = 200;
    std::vector<double> vars(chainLen, -7.0);
    double target = 19.25;

    GCS::VEC_pD unknowns;
    unknowns.reserve(chainLen);
    for (double& v : vars) {
        unknowns.push_back(&v);
    }

    System()->declareUnknowns(unknowns);
    for (size_t i = chainLen - 1; i >= 1; --i) {
        System()->addConstraintEqual(&vars[i - 1], &vars[i], static_cast<int>(i));
    }
    System()->addConstraintEqual(&vars[0], &target, 0);

    System()->initSolution(GCS::DogLeg);
    GCS::SolveStatus status = System()->solve(GCS::DogLeg);
    ASSERT_EQ(status, GCS::SolveStatus::Success);
    System()->applySolution();

    for (size_t i = 0; i < chainLen; ++i) {
        EXPECT_NEAR(vars[i], target, 1e-10);
    }
}
