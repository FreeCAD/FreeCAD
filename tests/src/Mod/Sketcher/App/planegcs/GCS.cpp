// SPDX-License-Identifier: LGPL-2.1-or-later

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

TEST_F(GCSTest, coincidentFreePointPreservesPointOnCircle)
{
    double cx = 0, cy = 0, radius = 10;
    double targetX = 10, targetY = 0, freeX = -10, freeY = 0;
    GCS::Point center(&cx, &cy), target(&targetX, &targetY), freePoint(&freeX, &freeY);
    std::vector<double*> unknowns {&targetX, &targetY, &freeX, &freeY};
    System()->addConstraintP2PDistance(center, target, &radius);
    System()->addConstraintP2PCoincident(freePoint, target);

    ASSERT_EQ(System()->solve(unknowns), GCS::SolveStatus::Success);
    System()->applySolution();
    EXPECT_DOUBLE_EQ(targetX, 10);
    EXPECT_DOUBLE_EQ(freeX, targetX);
    EXPECT_DOUBLE_EQ(freeY, targetY);
}
