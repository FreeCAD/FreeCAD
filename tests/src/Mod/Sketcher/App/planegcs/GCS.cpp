// SPDX-License-Identifier: LGPL-2.1-or-later

#include <cmath>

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

TEST_F(GCSTest, dogLegPreservesEqualAxisAlignedLineDirections)  // NOLINT
{
    for (bool vertical : {false, true}) {
        double zero = 0.0;
        double offset = 10.0;
        double length = 9.5;
        double start = 0.0;
        double end = length;
        double destination = 200.0;

        GCS::Line reference;
        reference.p1 = vertical ? GCS::Point(&offset, &zero) : GCS::Point(&zero, &offset);
        reference.p2 = vertical ? GCS::Point(&offset, &length) : GCS::Point(&length, &offset);
        GCS::Line moving;
        moving.p1 = vertical ? GCS::Point(&zero, &start) : GCS::Point(&start, &zero);
        moving.p2 = vertical ? GCS::Point(&zero, &end) : GCS::Point(&end, &zero);

        SystemTest system;
        system.addConstraintEqualLength(reference, moving, 1);
        system.addConstraintDifference(&zero, &start, &destination, 2);
        GCS::VEC_pD unknowns {&start, &end};
        system.declareUnknowns(unknowns);
        system.initSolution();

        ASSERT_EQ(system.solve(GCS::DogLeg), GCS::SolveStatus::Success);
        system.applySolution();
        EXPECT_NEAR(start, destination, 1e-8);
        EXPECT_NEAR(end - start, length, 1e-8);
    }
}

TEST_F(GCSTest, dogLegAllowsRequiredEqualLineReversal)  // NOLINT
{
    double zero = 0.0;
    double offset = 10.0;
    double length = 9.5;
    double end = length;
    double pointY = 1.0;
    double centerX = -20.0;
    double radius = 11.0;

    GCS::Line reference;
    reference.p1 = GCS::Point(&zero, &offset);
    reference.p2 = GCS::Point(&length, &offset);
    GCS::Line moving;
    moving.p1 = GCS::Point(&zero, &zero);
    moving.p2 = GCS::Point(&end, &zero);
    GCS::ConstraintEqualLineLength equalLength(reference, moving);

    // The circle can only be reached when the moving line points left.
    GCS::Point point(&end, &pointY);
    GCS::Point center(&centerX, &zero);
    GCS::ConstraintP2PDistance pointOnCircle(point, center, &radius);
    std::vector<GCS::Constraint*> constraints {&equalLength, &pointOnCircle};
    GCS::VEC_pD unknowns {&end, &pointY};
    GCS::SubSystem subsystem(constraints, unknowns);

    ASSERT_EQ(System()->solve(&subsystem, GCS::DogLeg), GCS::SolveStatus::Success);
    subsystem.applySolution();
    EXPECT_NEAR(end, -length, 1e-8);
    EXPECT_NEAR(std::hypot(end - centerX, pointY), radius, 1e-8);
}
