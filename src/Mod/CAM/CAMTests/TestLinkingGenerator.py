# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Brad Collette
# SPDX-FileNotice: Part of the FreeCAD project.

################################################################################
#                                                                              #
#   FreeCAD is free software: you can redistribute it and/or modify            #
#   it under the terms of the GNU Lesser General Public License as             #
#   published by the Free Software Foundation, either version 2.1              #
#   of the License, or (at your option) any later version.                     #
#                                                                              #
#   FreeCAD is distributed in the hope that it will be useful,                 #
#   but WITHOUT ANY WARRANTY; without even the implied warranty                #
#   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                    #
#   See the GNU Lesser General Public License for more details.                #
#                                                                              #
#   You should have received a copy of the GNU Lesser General Public           #
#   License along with FreeCAD. If not, see https://www.gnu.org/licenses       #
#                                                                              #
################################################################################

import FreeCAD
import Part
from CAMTests import PathTestUtils
import Path.Base.Generator.linking as generator
import unittest


class TestGetLinkingMoves(PathTestUtils.PathTestBase):
    def setUp(self):
        self.start = FreeCAD.Vector(0, 0, 0)
        self.target = FreeCAD.Vector(10, 0, 0)
        self.heights_clearance = (2.0, 5.0)
        self.tooldiameter = 2
        self.tool = Part.makeCylinder(self.tooldiameter / 2, 5)

    def test_00_simple_move(self):
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=self.target,
            heights_clearance=self.heights_clearance,
            solids=[],
        )
        self.assertGreater(len(cmds), 0)
        self.assertEqual(cmds[0].Name, "G0")

    def test_01_same_position_returns_empty(self):
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=self.start,
            heights_clearance=self.heights_clearance,
            solids=[],
        )
        self.assertEqual(len(cmds), 0)

    def test_02_negative_retract_offset_raises(self):
        with self.assertRaises(ValueError):
            generator.get_linking_moves(
                start_position=self.start,
                target_position=self.target,
                heights_clearance=self.heights_clearance,
                retract_height_offset=-1,
            )

    def test_03_path_blocked_by_solid(self):
        blocking_box = Part.makeBox(20, 20, 10)
        blocking_box.translate(FreeCAD.Vector(-5, -5, 0))
        with self.assertRaises(RuntimeError):
            generator.get_linking_moves(
                start_position=self.start,
                target_position=self.target,
                heights_clearance=self.heights_clearance,
                solids=[blocking_box],
                tool_diameter=0,
            )

    def test_04_path_blocked_by_solid_with_tolerance(self):
        blocking_box = Part.makeBox(1, 10, 10)
        blocking_box.translate(FreeCAD.Vector(5, -5, 0))
        with self.assertRaises(RuntimeError):
            generator.get_linking_moves(
                start_position=self.start,
                target_position=self.target,
                heights_clearance=(5, 11),
                collision_clearance=1.1,
                solids=[blocking_box],
                tool_diameter=0,
            )

    def test_05_plunge_to_zero_depth(self):
        """Test that plunge moves correctly go to Z=0 (regression test for depth==0 bug)"""
        start = FreeCAD.Vector(0, 0, 1)  # Start below clearance
        target = FreeCAD.Vector(10, 10, 0)  # Target depth is 0

        cmds = generator.get_linking_moves(
            start_position=start,
            target_position=target,
            heights_clearance=self.heights_clearance,
            solids=[],
        )
        # Verify we got commands
        self.assertGreater(len(cmds), 0)

        # All commands should have complete XYZ coordinates
        for cmd in cmds:
            self.assertIn("X", cmd.Parameters, "Command missing X coordinate")
            self.assertIn("Y", cmd.Parameters, "Command missing Y coordinate")
            self.assertIn("Z", cmd.Parameters, "Command missing Z coordinate")

        # The last command should be the plunge to target depth (Z=0)
        last_cmd = cmds[-1]
        self.assertAlmostEqual(last_cmd.Parameters["X"], target.x, places=5)
        self.assertAlmostEqual(last_cmd.Parameters["Y"], target.y, places=5)
        self.assertAlmostEqual(
            last_cmd.Parameters["Z"],
            target.z,
            places=5,
            msg="Final plunge should go to target Z=0, not clearance height",
        )

    def test_06_plunge_to_negative_depth(self):
        """Test that plunge moves correctly go to negative Z depths"""
        start = FreeCAD.Vector(0, 0, 1)  # Start below clearance
        target = FreeCAD.Vector(10, 10, -2)  # Target depth is negative

        cmds = generator.get_linking_moves(
            start_position=start,
            target_position=target,
            heights_clearance=self.heights_clearance,
            solids=[],
        )

        # The last command should be the plunge to target depth (Z=-2)
        last_cmd = cmds[-1]
        self.assertAlmostEqual(
            last_cmd.Parameters["Z"],
            target.z,
            places=5,
            msg="Final plunge should go to target Z=-2",
        )

    def test_07_path_collision_by_tooldiameter(self):
        """Test collision using tool diameter"""
        blocking_box1 = Part.makeBox(1, 10, 10)
        blocking_box2 = Part.makeBox(1, 10, 10)
        blocking_box1.translate(FreeCAD.Vector(5, -12, 0))
        blocking_box2.translate(FreeCAD.Vector(5, 2, 0))

        # Enough space for linking
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=self.target,
            heights_clearance=self.heights_clearance,
            tool_diameter=self.tooldiameter,
            collision_clearance=0.001,
            solids=[blocking_box1, blocking_box2],
        )
        self.assertGreater(len(cmds), 0)

        # Not enough space for linking
        blocking_box1.translate(FreeCAD.Vector(0, -1, 0))
        blocking_box2.translate(FreeCAD.Vector(0, -1, 0))
        with self.assertRaises(RuntimeError):
            generator.get_linking_moves(
                start_position=self.start,
                target_position=self.target,
                heights_clearance=self.heights_clearance,
                tool_diameter=self.tooldiameter,
                collision_clearance=0.001,
                solids=[blocking_box1, blocking_box2],
            )

    def test_08_path_collision_by_toolshape(self):
        """Test collision using tool shape"""
        blocking_box1 = Part.makeBox(1, 10, 10)
        blocking_box2 = Part.makeBox(1, 10, 10)
        blocking_box1.translate(FreeCAD.Vector(5, -12, 0))
        blocking_box2.translate(FreeCAD.Vector(5, 2, 0))

        # Enough space for linking
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=self.target,
            heights_clearance=self.heights_clearance,
            tool_diameter=self.tooldiameter,
            collision_clearance=0.001,
            solids=[blocking_box1, blocking_box2],
        )
        self.assertGreater(len(cmds), 0)

        # Not enough space for linking
        blocking_box1.translate(FreeCAD.Vector(0, -1, 0))
        blocking_box2.translate(FreeCAD.Vector(0, -1, 0))
        with self.assertRaises(RuntimeError):
            generator.get_linking_moves(
                start_position=self.start,
                target_position=self.target,
                heights_clearance=self.heights_clearance,
                tool_shape=self.tool,
                collision_clearance=0.001,
                solids=[blocking_box1, blocking_box2],
            )

    def test_09_null_toolshape(self):
        """Test toolshape method with null tool shape"""
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=self.target,
            heights_clearance=self.heights_clearance,
            tool_shape=Part.Shape(),
            collision_clearance=0.001,
            solids=[Part.Shape()],
        )
        self.assertGreater(len(cmds), 0)

    @unittest.skip("not yet implemented")
    def test_20_zero_retract_offset_uses_local_clearance(self):
        cmds = generator.get_linking_moves(
            start_position=self.start,
            target_position=FreeCAD.Vector(10, 0, 5),
            heights_clearance=self.heights_clearance,
            retract_height_offset=0,
        )
        self.assertTrue(any(cmd for cmd in cmds if cmd.Parameters.get("Z") == self.local_clearance))

    @unittest.skip("not yet implemented")
    def test_30_path_generated_without_local_safe(self):
        pass


class _Value:
    def __init__(self, value):
        self.Value = value


def _linkingOp(strategy, clearance, diameter=5.0):
    tool = type("Tool", (), {"Diameter": _Value(diameter)})()
    tc = type("TC", (), {"Tool": tool})()
    return type(
        "Op",
        (),
        {
            "CollisionAvoidanceStrategy": strategy,
            "CollisionClearance": _Value(clearance),
            "SafeHeight": _Value(5),
            "ClearanceHeight": _Value(10),
            "ToolController": tc,
        },
    )()


class TestGetLinkingArgs(PathTestUtils.PathTestBase):
    """Tests for get_linking_args()"""

    def test_00_no_linking_properties(self):
        """Objects without linking properties give no arguments"""
        self.assertIsNone(generator.get_linking_args(object(), None))

    def test_01_line_of_sight(self):
        """Line of Sight uses the collision clearance for the check and the retract offset"""
        args = generator.get_linking_args(_linkingOp("Line of Sight", 1), None)
        self.assertRoughly(args["collision_clearance"], 1)
        self.assertRoughly(args["retract_height_offset"], 1)
        self.assertIsNone(args["tool_diameter"])
        self.assertIsNone(args["tool_shape"])

    def test_02_heights(self):
        """Retract Height uses both heights, Clearance Height only the clearance height"""
        args = generator.get_linking_args(_linkingOp("Retract Height", 1), None)
        self.assertEqual(args["heights_clearance"], (5, 10))
        self.assertIsNone(args["retract_height_offset"])

        args = generator.get_linking_args(_linkingOp("Clearance Height", 1), None)
        self.assertEqual(args["heights_clearance"], 10)
