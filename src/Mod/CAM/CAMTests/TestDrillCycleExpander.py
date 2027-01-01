# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 sliptonic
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

# -*- coding: utf-8 -*-

"""
Test suite for DrillCycleExpander class.
"""

import itertools

import unittest
import Path
from Path.Post.DrillCycleExpander import DrillCycleExpander
from Path.Base.MachineState import MachineState
import Constants


class TestDrillCycleExpander(unittest.TestCase):
    """Test the DrillCycleExpander class with Path.Command objects."""

    def test_00_error_r_less_than_z(self):
        """Test error condition when R < Z."""

        machine_state = MachineState(
            {"X": 0, "Y": 0, "Z": 10.0, "G0F": 200, "ReturnMode": "Z"}
        )  # G98
        expander = DrillCycleExpander(machine_state)

        # Invalid: retract height below drill depth
        cmd = Path.Command("G81", {"X": 5.0, "Y": 5.0, "Z": -3.0, "R": -5.0, "F": 100.0})
        expanded = expander.expand_command(cmd, strict=True)

        # Should return empty list for error condition
        self.assertEqual(len(expanded), 0)

    def test_01_modal_retract_mode(self):
        """Test that G98/G99 modal commands are processed and filtered out"""
        machine_state = MachineState({"Z": 10.0, "ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        # Test G99 processing
        cmd = Path.Command("G99", {})
        result = expander.expand_command(cmd)

        # Command should be filtered out (empty result)
        self.assertEqual(len(result), 0)

        # Expander should track the mode
        self.assertEqual(expander.machine_state.ReturnMode, "R")

        # Test G98 processing
        cmd = Path.Command("G98", {})
        result = expander.expand_command(cmd)

        # Command should be filtered out (empty result)
        self.assertEqual(len(result), 0)

        # Expander should track the mode
        self.assertEqual(expander.machine_state.ReturnMode, "Z")

    def test_modal_drill_retract_plane_is_preserved(self):
        """An omitted modal R reuses the previous drilling retract plane."""
        machine_state = MachineState({"Z": 10.0, "ReturnMode": "R"})

        machine_state.addCommand(Path.Command("G83", {"Z": -10.0, "R": 2.0}))
        self.assertEqual(machine_state.DrillR, 2.0)
        self.assertEqual(machine_state.Z, 2.0)

        # An arc's R is a radius, not the drilling retract plane.
        machine_state.addCommand(Path.Command("G2", {"X": 20.0, "Y": 20.0, "R": 50.0}))

        # Modal optimization may omit R when it has not changed.
        machine_state.addCommand(Path.Command("G83", {"Z": -12.0}))
        self.assertEqual(machine_state.DrillR, 2.0)
        self.assertEqual(machine_state.Z, 2.0)

    def test_02_position_tracking(self):
        """Test that position is tracked correctly"""
        machine_state = MachineState({"Z": 10.0, "ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        commands = [
            Path.Command("G0", {"X": 5.0, "Y": 10.0, "Z": 15.0, "F": 200}),
            Path.Command("G81", {"Z": -5.0, "R": 2.0, "F": 100.0}),  # No X/Y, should use current
        ]

        # Expand commands to update position tracking
        expander.expand_commands(commands)

        # Position should be final position, which is the G0 position
        self.assertEqual(expander.machine_state.X, 5.0)
        self.assertEqual(expander.machine_state.Y, 10.0)
        self.assertEqual(expander.machine_state.Z, 15.0)

    def test_03_expand_path_object(self):
        """Test expanding a complete Path object"""
        machine_state = MachineState({"Z": 10.0, "ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        commands = [
            Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 30.0, "F": 200}),
            Path.Command("G1", {"X": 10.0, "Y": 10.0, "Z": 10.0}),
            Path.Command("G81", {"X": 10.0, "Y": 10.0, "Z": -5.0, "R": 2.0, "F": 100.0}),
            Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 30.0}),
        ]

        path = Path.Path(commands)
        expanded_path = expander.expand_path(path)

        # Should have more commands than original (drill expanded)
        self.assertGreater(len(expanded_path.Commands), len(path.Commands))

        # Should not contain G81 anymore
        cmd_names = [c.Name for c in expanded_path.Commands]
        self.assertNotIn("G81", cmd_names)

        # Should contain basic movements
        self.assertIn("G0", cmd_names)
        self.assertIn("G1", cmd_names)

    def test_04_g81_with_g98(self):
        """Test 1: Basic G81 (simple drill) with G98 retract"""
        machine_state = MachineState({"X": 0, "Y": 0, "Z": 30.0, "G0F": 110})
        expander = DrillCycleExpander(machine_state)

        # Generated drill commands actually have annotation
        input_cmds = [
            Path.Command(
                "G81", {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 10, "F": 10.0}, {"RetractMode": "G98"}
            ),
        ]

        expected_cmds = [
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 30.0, "F": 110}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 30.0, "F": 110}),
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            self.assertEqual(res.Parameters, exp.Parameters, f"Command {i}: parameters mismatch")

    def test_05_g81_with_g99(self):
        """Test 2: G81 with G99 retract (retract to R instead of initial Z)"""
        machine_state = MachineState(
            {"X": 0, "Y": 0, "Z": 30.0, "ReturnMode": "R", "G0F": 110}
        )  # G99
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G81", {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 10, "F": 10.0}),
        ]

        expected_cmds = [
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 30.0, "F": 110}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}),
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}),
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            self.assertEqual(res.Parameters, exp.Parameters, f"Command {i}: parameters mismatch")

    def test_06_g82(self):
        """Test 3: G82 (drill with dwell)"""
        # Initialize expander with G98 retract mode
        machine_state = MachineState({"X": 0, "Y": 0, "ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G0", {"Z": 1.0, "F": 110}),
            Path.Command("G82", {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 0.1, "P": 1.5, "F": 10.0}),
            Path.Command("G80", {}),  # This should be filtered out
        ]

        expected_cmds = [
            Path.Command("G0", {"Z": 1.0, "F": 110}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0, "F": 110}),  # XY move at current Z
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1, "F": 110}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G4", {"P": 1.5}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0, "F": 110}),  # Retract to initial Z
            # G80 is filtered out
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            self.assertEqual(res.Parameters, exp.Parameters, f"Command {i}: parameters mismatch")

    def test_07_g83(self):
        """Test 4: G83 (peck drill) with 3 pecks"""
        # Initialize expander with G98 retract mode
        machine_state = MachineState({"ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G0", {"X": 0, "Y": 0, "Z": 1.0, "F": 1000}),
            Path.Command("G83", {"X": 1.0, "Y": 1.0, "Z": -0.6, "R": 0.1, "Q": 0.2, "F": 10.0}),
            Path.Command("G80", {}),
        ]

        expected_cmds = [
            Path.Command("G0", {"Z": 1.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0}),  # XY move at current Z
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.1, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.09}),
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.3, "F": 10.0}),  # drill
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),  # retract
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.29}),  # back to bottom
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),  # drill...
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.49}),
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.6, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0}),  # Retract to initial Z
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            # Allow small floating point differences
            for param in exp.Parameters:
                self.assertAlmostEqual(
                    res.Parameters.get(param, 0),
                    exp.Parameters[param],
                    places=5,
                    msg=f"Command {i}: parameter {param} mismatch",
                )

    def test_08_preliminary_moves(self):
        """Test preliminary motion according to LinuxCNC specification"""

        # we specifically test the full possible list, not DrillCycleExpander.EXPANDABLE_CYCLES
        # to catch any that we missed implementing
        for drill_code in Constants.EXPANDABLE_DRILL_CYCLES:
            machine_state = MachineState(
                {"X": 0, "Y": 0, "Z": 30, "ReturnMode": "Z", "G0F": 110}
            )  # G98
            expander = DrillCycleExpander(machine_state)

            # Same preliminary-move code for G81,G82,G73,G83,G85
            input_cmd = Path.Command(
                drill_code, {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 10, "F": 10.0}
            )

            # According to LinuxCNC spec:
            # 1. Since Z=30 > R=10, no preliminary Z move
            # 2. Move XY to position at current Z (30)
            # 3. Move Z to R position (10) since it's not already there
            # 4. Drill
            # 5. Retract to initial Z (30) for G98
            expected_cmds = [
                Path.Command(
                    "G0", {"X": 1.0, "Y": 1.0, "Z": 30.0, "F": 110}
                ),  # XY move at current Z
                Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}),  # Z to R position
                # then a G1 of the actual drill/bore
            ]
            expected_str = "\n".join(s.toGCode() for s in expected_cmds)

            result = expander.expand_commands([input_cmd])
            self.assertTrue(len(result) > 0, f"Expected some result for {input_cmd.toGCode()}")

            just_prelim = list(itertools.takewhile(lambda x: x.Name != "G1", result))
            self.assertTrue(
                len(just_prelim) > 1,
                f"Expected some commands before G1 for {input_cmd.toGCode()}:\n\t{result}",
            )

            result_str = "\n".join(s.toGCode() for s in just_prelim)

            self.assertEqual(result_str, expected_str, f"\nfor expansion of {input_cmd.toGCode()}")

    def test_09_preliminary_moves_z_below_r(self):
        """Test preliminary motion when Z starts below R"""
        # Below R=10
        machine_state = MachineState({"X": 0, "Y": 0, "Z": 5, "ReturnMode": "Z", "G0F": 110})  # G98
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G81", {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 10, "F": 10.0}),
        ]

        # According to LinuxCNC spec:
        # 1. Since Z=5 < R=10, preliminary Z move to R (once)
        # 2. Move XY to position at current Z (now 10)
        # 3. Z is already at R, no additional Z move
        # 4. Drill
        # 5. Retract to initial Z (5) for G98, but initial Z < R, so retract to R
        expected_cmds = [
            Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 10.0, "F": 110}),  # Preliminary Z to R
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}),  # XY move at R
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),  # Drill
            Path.Command(
                "G0", {"X": 1.0, "Y": 1.0, "Z": 10.0, "F": 110}
            ),  # Retract to R (max of initial Z=5 and R=10)
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            self.assertEqual(res.Parameters, exp.Parameters, f"Command {i}: parameters mismatch")

    def test_10_g73(self):
        """Test 6: G73 (chip breaking drill) with small retracts"""
        # Initialize expander with G98 retract mode
        machine_state = MachineState({"ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G0", {"X": 0, "Y": 0, "Z": 1.0, "F": 1000}),
            Path.Command("G73", {"X": 1.0, "Y": 1.0, "Z": -0.6, "R": 0.1, "Q": 0.2, "F": 10.0}),
            Path.Command("G80", {}),  # This should be filtered out
        ]

        expected_cmds = [
            Path.Command("G0", {"Z": 1.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0}),  # XY move at current Z
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.1, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.09}),  # Small retract (chip break)
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.3, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.29}),  # Small retract (chip break)
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": -0.49}),  # Small retract (chip break)
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.6, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1}),  # Final retract to R
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0}),  # Retract to initial Z
            # G80 is filtered out
        ]

        result = expander.expand_commands(input_cmds)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: name mismatch")
            # Allow small floating point differences
            for param in exp.Parameters:
                self.assertAlmostEqual(
                    res.Parameters.get(param, 0),
                    exp.Parameters[param],
                    places=5,
                    msg=f"Command {i}: parameter {param} mismatch",
                )

    def test_11_cycle_multiple_positions(self):
        """Test 5: Modal cycle with multiple positions (G81)"""
        # Initialize expander with G98 retract mode
        # Below R=10
        machine_state = MachineState({"ReturnMode": "Z"})  # G98
        expander = DrillCycleExpander(machine_state)

        input_cmds_explicit = [
            Path.Command("G0", {"X": 0, "Y": 0, "Z": 1.0, "F": 100}),
            Path.Command("G81", {"X": 1.0, "Y": 1.0, "Z": -0.5, "R": 0.1, "F": 10.0}),
            Path.Command("G81", {"X": 2.0, "Y": 2.0, "Z": -0.5, "R": 0.1, "F": 10.0}),
            Path.Command("G81", {"X": 3.0, "Y": 3.0, "Z": -0.5, "R": 0.1, "F": 10.0}),
            Path.Command("G80", {}),
        ]

        expected_cmds = [
            Path.Command("G0", {"X": 0, "Y": 0, "Z": 1.0, "F": 100}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0, "F": 100}),  # XY move at current Z
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.1, "F": 100}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0, "F": 100}),  # Retract to initial Z
            Path.Command("G0", {"X": 2.0, "Y": 2.0, "Z": 1.0, "F": 100}),  # XY move at current Z
            Path.Command("G0", {"X": 2.0, "Y": 2.0, "Z": 0.1, "F": 100}),  # Z to R position
            Path.Command("G1", {"X": 2.0, "Y": 2.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 2.0, "Y": 2.0, "Z": 1.0, "F": 100}),  # Retract to initial Z
            Path.Command("G0", {"X": 3.0, "Y": 3.0, "Z": 1.0, "F": 100}),  # XY move at current Z
            Path.Command("G0", {"X": 3.0, "Y": 3.0, "Z": 0.1, "F": 100}),  # Z to R position
            Path.Command("G1", {"X": 3.0, "Y": 3.0, "Z": -0.5, "F": 10.0}),
            Path.Command("G0", {"X": 3.0, "Y": 3.0, "Z": 1.0, "F": 100}),  # Retract to initial Z
            # G80 is filtered out
        ]

        result = expander.expand_commands(input_cmds_explicit)

        self.assertEqual(len(result), len(expected_cmds))
        for i, (res, exp) in enumerate(zip(result, expected_cmds)):
            self.assertEqual(res.Name, exp.Name, f"Command {i}: {exp} name mismatch")
            self.assertEqual(
                res.Parameters, exp.Parameters, f"Command {i} {exp}: parameters mismatch"
            )

    def test_g85(self):
        """G85 Boring"""

        machine_state = MachineState(None)
        expander = DrillCycleExpander(machine_state)

        input_cmds = [
            Path.Command("G98"),  # return mode z
            Path.Command("G0", {"X": 0, "Y": 0, "Z": 1.0, "F": 1000}),
            Path.Command("G85", {"X": 1.0, "Y": 1.0, "Z": 0.6, "R": 0.9, "F": 10.0}),
            Path.Command("G80", {}),
        ]

        f = 1000
        expected_cmds = [
            Path.Command(f"G0 X0 Y0 Z1 F{f}"),
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 1.0, "F": f}),  # XY move at current Z
            Path.Command("G0", {"X": 1.0, "Y": 1.0, "Z": 0.9, "F": f}),  # Z to R position
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": 0.6, "F": 10.0}),  # drill
            Path.Command("G1", {"X": 1.0, "Y": 1.0, "Z": 0.9, "F": 10}),  # retract
            Path.Command("G0", {"Z": 1.0, "F": f}),  # Retract to initial Z
        ]
        expected_str = "\n".join(g.toGCode() for g in expected_cmds) + "\n"

        result = expander.expand_commands(input_cmds)
        result_str = "\n".join(g.toGCode() for g in result) + "\n"

        self.maxDiff = 1e6
        self.assertEqual(expected_str, result_str)
