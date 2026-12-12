// SPDX-License-Identifier: LGPL-2.1-or-later

#include <array>
#include <cmath>

#include <gtest/gtest.h>

#include "Mod/Sketcher/App/planegcs/Constraints.h"
#include "Mod/Sketcher/App/planegcs/GCS.h"
#include "Mod/Sketcher/App/planegcs/Geo.h"
#include "Mod/Sketcher/App/planegcs/SubSystem.h"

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

namespace
{

// Solve two coincident points p1 = (1, 2) and p2 = (5, 7), each at distance 10 from a fixed origin
// (the circle leaves one degree of freedom, so the result depends on the starting point). The
// coincidence is removed by the equality reduction, so p1 and p2 share one set of unknowns, which
// must start from the same member's value whatever the memory layout. The storage of both points
// lies in `buffer`; with `p1First` false p1 sits at the higher addresses.
std::array<double, 4> solveCoincidentPair(bool p1First)
{
    std::array<double, 4> buffer {};
    const size_t i1 = p1First ? 0 : 2;
    const size_t i2 = p1First ? 2 : 0;
    GCS::Point p1, p2, origin;
    p1.x = &buffer[i1];
    p1.y = &buffer[i1 + 1];
    p2.x = &buffer[i2];
    p2.y = &buffer[i2 + 1];
    *p1.x = 1.0;
    *p1.y = 2.0;
    *p2.x = 5.0;
    *p2.y = 7.0;
    double originX = 0.0, originY = 0.0, distance = 10.0;
    origin.x = &originX;
    origin.y = &originY;

    GCS::System system;
    system.addConstraintP2PCoincident(p1, p2);
    system.addConstraintP2PDistance(p1, origin, &distance);
    system.addConstraintP2PDistance(p2, origin, &distance);
    GCS::VEC_pD unknowns {p1.x, p1.y, p2.x, p2.y};  // same declaration order in both layouts
    system.declareUnknowns(unknowns);
    system.initSolution();
    EXPECT_EQ(system.solve(), GCS::SolveStatus::Success);
    system.applySolution();
    return {*p1.x, *p1.y, *p2.x, *p2.y};
}

}  // namespace

TEST_F(GCSTest, solutionIndependentOfParameterAddresses)  // NOLINT
{
    // Act
    const auto low = solveCoincidentPair(true);
    const auto high = solveCoincidentPair(false);

    // Assert: bit-identical results, both points coincident and on the circle
    EXPECT_EQ(low, high);
    EXPECT_EQ(low[0], low[2]);
    EXPECT_EQ(low[1], low[3]);
    EXPECT_NEAR(std::hypot(low[0], low[1]), 10.0, 1e-9);
}

TEST(SubSystemTest, unknownsKeepDeclarationOrder)  // NOLINT
{
    // Arrange: four parameters whose addresses run opposite to their declaration order
    std::array<double, 4> buffer {1.0, 2.0, 3.0, 4.0};
    GCS::VEC_pD params {&buffer[3], &buffer[2], &buffer[1], &buffer[0]};
    GCS::ConstraintEqual first(params[0], params[1]);
    GCS::ConstraintEqual second(params[2], params[3]);
    std::vector<GCS::Constraint*> constraints {&first, &second};

    // Act
    GCS::SubSystem subsystem(constraints, params);
    GCS::VEC_pD unknowns;
    subsystem.getParamList(unknowns);

    // Assert: the unknowns (the Jacobian columns) follow the declared order, not the addresses
    EXPECT_EQ(unknowns, params);
}
