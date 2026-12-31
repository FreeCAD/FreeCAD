# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2024 FreeCAD Developers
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

import re

import FreeCAD
import Constants
import Path
import unittest
from Path.Post.Processor import PostProcessor
from Machine.models.machine import Machine
from CAMTests.PostTestMocks import MockJob
import Path.Tool.Controller as PathToolController
from Path.Tool.toolbit import ToolBit
import Path.Main.Job as PathJob


class TestToolLengthOffset(unittest.TestCase):
    """Test tool length offset (G43) suppression functionality."""

    def setUp(self):
        """Set up test environment."""
        self.doc = FreeCAD.newDocument("TestToolLengthOffset")

    def tearDown(self):
        """Clean up test environment."""
        FreeCAD.closeDocument("TestToolLengthOffset")

    def test_g43_suppression_disabled(self):
        """Test that G43 commands are suppressed when output_tool_length_offset is False."""
        # Create machine config with G43 disabled
        machine = Machine("Test Machine")
        machine.output.output_tool_length_offset = False

        # Create post processor
        processor = PostProcessor(None, tooltip=None, tooltipargs=None, units=None)
        processor._machine = machine
        processor.values["OUTPUT_TOOL_LENGTH_OFFSET"] = False
        processor.values["OUTPUT_DUPLICATE_COMMANDS"] = True
        processor.values["FILTER_INEFFICIENT_MOVES"] = False
        processor.values["OUTPUT_LINE_NUMBERS"] = False
        processor.values["IGNORED_COMMANDS"] = ""

        # Create a simple path with G43 command
        commands = [Path.Command("G43", {"H": 1})]
        sections = [("test", [processor._make_postable("g43", commands, {"optimizable": True})])]

        # Convert G43 command
        processor._expand_tool_change(sections)
        result = processor._convert_job_sections(sections)[0][1]

        extant_g43 = [l for l in result.split("\n") if l.startswith("G43")]

        # Should return None (suppressed)
        self.assertEqual(
            extant_g43,
            [],
            f"G43 command should be suppressed when output_tool_length_offset is False, saw\n{extant_g43}\nin---\n{result}\n---",
        )

    def test_g43_output_enabled(self):
        """Test that G43 commands are output when output_tool_length_offset is True."""
        # Create machine config with G43 enabled
        machine = Machine("Test Machine")
        machine.output.output_tool_length_offset = True

        # Create post processor
        processor = PostProcessor(None, tooltip=None, tooltipargs=None, units=None)
        processor._machine = machine
        processor.values["OUTPUT_TOOL_LENGTH_OFFSET"] = True
        processor.values["OUTPUT_DUPLICATE_COMMANDS"] = True
        processor.values["FILTER_INEFFICIENT_MOVES"] = False
        processor.values["OUTPUT_LINE_NUMBERS"] = False
        processor.values["IGNORED_COMMANDS"] = ""

        # Create a simple path with G43 command
        commands = [Path.Command("G43", {"H": 1})]
        sections = [("test", [processor._make_postable("g43", commands, {"optimizable": True})])]

        # Convert G43 command
        processor._expand_tool_change(sections)
        result = processor._convert_job_sections(sections)[0][1]

        extant_g43 = [l for l in result.split("\n") if l.startswith("G43")]

        # Should return None (suppressed)
        self.assertNotEqual(
            extant_g43,
            [],
            f"G43 command when output_tool_length_offset is True in---\n{result}\n---",
        )

        self.assertIn("H1", result, "Result should contain H parameter")


class TestToolProcessing(unittest.TestCase):
    """Test tool processing functionality including early tool prep."""

    def setUp(self):
        """Set up test environment."""
        self.doc = FreeCAD.newDocument("TestToolProcessing")

        # Create a basic job and tool controller for testing
        # Create base geometry for the job
        import Part

        box = Part.makeBox(100, 100, 20)
        base_obj = self.doc.addObject("Part::Feature", "BaseBox")
        base_obj.Shape = box

        # Create a test tool
        tool_attrs = {
            "name": "TestTool1",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 6.0},
            "attribute": {},
        }
        toolbit1 = ToolBit.from_dict(tool_attrs)
        tool1 = toolbit1.attach_to_doc(doc=self.doc)
        tool1.Label = "6mm_Endmill"

        # Create tool controller
        self.tc1 = PathToolController.Create("TC_Test_Tool1", tool1, 1)
        self.tc1.Label = "TC: 6mm Endmill"
        self.tc1.SpindleSpeed = 1000.0

        # Create job
        self.job = PathJob.Create("TestJob", [base_obj], None)
        self.job.Label = "TestJob"

        # Add tool controller to job
        self.job.Tools.Group = [self.tc1]

        # Create a basic operation
        profile_op = self.doc.addObject("Path::FeaturePython", "TestProfile")
        profile_op.Label = "TestProfile"
        profile_op.addProperty("App::PropertyLink", "ToolController", "Base", "Tool controller")
        profile_op.ToolController = self.tc1
        profile_op.Path = Path.Path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                Path.Command("G1", {"X": 10.0, "Y": 0.0, "Z": -5.0, "F": 100.0}),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        )
        self.job.Operations.addObject(profile_op)

    def tearDown(self):
        """Clean up test environment."""
        FreeCAD.closeDocument("TestToolProcessing")

    def _get_full_machine_config(self):
        """Get a full machine configuration for testing."""
        return {
            "freecad_version": "26.3.0",
            "machine": {
                "name": "Test Machine",
                "description": "Test machine for unit tests",
                "manufacturer": "Test",
                "units": "metric",
                "axes": {
                    "X": {"type": "linear", "joint": [[0, 0, 0], [1, 0, 0]], "max_velocity": 1000},
                    "Y": {"type": "linear", "joint": [[0, 0, 0], [0, 1, 0]], "max_velocity": 1000},
                    "Z": {"type": "linear", "joint": [[0, 0, 0], [0, 0, 1]], "max_velocity": 1000},
                },
                "toolheads": [
                    {
                        "id": "spindle1",
                        "name": "Spindle 1",
                        "max_power_kw": 2.0,
                        "max_rpm": 24000,
                        "min_rpm": 6000,
                        "tool_change": "manual",
                    }
                ],
            },
            "output": {
                "units": "metric",
                "output_tool_length_offset": True,
                "header": {
                    "output_header": True,
                    "include_date": True,
                    "include_description": True,
                    "include_document_name": True,
                    "include_machine_name": True,
                    "include_project_file": True,
                    "include_units": True,
                    "include_tool_list": True,
                    "include_fixture_list": True,
                },
                "comments": {
                    "enabled": True,
                    "symbol": "(",
                    "include_operation_labels": True,
                    "include_blank_lines": True,
                    "output_bcnc_comments": False,
                },
                "formatting": {
                    "line_numbers": False,
                    "line_number_start": 100,
                    "line_number_prefix": "N",
                    "line_increment": 10,
                    "command_space": " ",
                    "end_of_line_chars": "\n",
                },
                "precision": {"axis": 3, "feed": 3, "spindle": 0},
                "duplicates": {"commands": True, "parameters": True},
            },
            "postprocessor": {
                "file_name": "generic",
                "properties": {
                    "preamble": "G17 G54 G40 G49 G80 G90",
                    "postamble": "M05\nG17 G54 G90 G80 G40\nM2",
                    "supported_commands": Constants.GCODE_SUPPORTED
                    + Constants.GCODE_FIXTURES
                    + Constants.MCODE_SUPPORTED
                    + Constants.GCODE_NON_CONFORMING,
                },
            },
            "processing": {"tool_change": True, "early_tool_prep": False},
            "version": 1,
        }

    def _run_export2(self, machine):
        """Run export2 with the given machine configuration."""
        processor = PostProcessor(self.job, tooltip=None, tooltipargs=None, units=None)
        processor._machine = machine
        return processor.export2()

    def _get_all_gcode(self, results):
        """Extract all G-code from export results."""
        if not results:
            return ""

        all_output = ""
        for section_name, gcode in results:
            all_output += f"\n{gcode}"

        return all_output

    def test_XY_before_Z_after_tool_change(self):
        """
        Test that xy_before_z_after_tool_change decomposes first move after tool change.

        Expected behavior when enabled:
            BEFORE: M6 T2
                    G0 X50.0 Y60.0 Z10.0

            AFTER:  M6 T2
                    G0 X50.0 Y60.0
                    G0 Z10.0
        """
        # Create a second tool controller for testing tool changes
        tool_attrs = {
            "name": "TestTool2",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 3.0},
            "attribute": {},
        }
        toolbit2 = ToolBit.from_dict(tool_attrs)
        tool2 = toolbit2.attach_to_doc(doc=self.doc)
        tool2.Label = "3mm_Endmill"

        tc2 = PathToolController.Create("TC_Test_Tool2", tool2, 2)
        tc2.Label = "TC: 3mm Endmill"
        self.job.Proxy.addToolController(tc2)

        # Create a second operation using the second tool
        # First move after tool change has X, Y, and Z components
        profile_op2 = self.doc.addObject("Path::FeaturePython", "TestProfile2")
        profile_op2.Label = "TestProfile2"
        profile_op2.addProperty("App::PropertyLink", "ToolController", "Base", "Tool controller")
        profile_op2.ToolController = tc2
        profile_op2.Path = Path.Path(
            [
                Path.Command("G0", {"X": 50.0, "Y": 60.0, "Z": 10.0}),  # First move with X, Y, Z
                Path.Command("G1", {"X": 55.0, "Y": 65.0, "Z": -5.0, "F": 100.0}),
            ]
        )
        self.job.Operations.addObject(profile_op2)

        # Test with feature ENABLED
        config = self._get_full_machine_config()
        config["processing"]["xy_before_z_after_tool_change"] = True
        machine = Machine.from_dict(config)

        try:
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            # Find the tool change to T2
            m6_index = None
            for i, line in enumerate(lines):
                if "M6" in line and "T2" in line:
                    m6_index = i
                    break

            self.assertIsNotNone(m6_index, "Should have M6 T2 tool change")

            # Get the next two move commands after M6
            moves = []
            for i in range(m6_index + 1, min(m6_index + 10, len(lines))):
                if lines[i].startswith("G0") or lines[i].startswith("G1"):
                    moves.append(lines[i])
                    if len(moves) == 2:
                        break

            self.assertEqual(len(moves), 2, "Should have 2 moves after tool change (XY then Z)")

            # First move should have X and Y but NOT Z
            self.assertIn("X", moves[0], "First move should have X")
            self.assertIn("Y", moves[0], "First move should have Y")
            self.assertNotIn("Z", moves[0], "First move should NOT have Z")

            # Second move should have Z but NOT X or Y
            self.assertIn("Z", moves[1], "Second move should have Z")
            self.assertNotIn("X", moves[1], "Second move should NOT have X")
            self.assertNotIn("Y", moves[1], "Second move should NOT have Y")

        finally:
            # Clean up
            self.job.Operations.removeObject(profile_op2)
            self.job.removeObject(tc2)
            self.doc.removeObject(profile_op2.Name)
            self.doc.removeObject(tc2.Name)
            self.doc.removeObject(tool2.Name)

    def test_early_tool_prep(self):
        """Test that early_tool_prep inserts tool prep commands after M6."""
        # Create a second tool controller for testing tool changes
        tool_attrs = {
            "name": "TestTool2",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 3.0},
            "attribute": {},
        }
        toolbit2 = ToolBit.from_dict(tool_attrs)
        tool2 = toolbit2.attach_to_doc(doc=self.doc)
        tool2.Label = "3mm_Endmill"

        tc2 = PathToolController.Create("TC_Test_Tool2", tool2, 2)
        tc2.Label = "TC: 3mm Endmill"
        self.job.Proxy.addToolController(tc2)

        # Create a second operation using the second tool
        profile_op2 = self.doc.addObject("Path::FeaturePython", "TestProfile2")
        profile_op2.addProperty("App::PropertyLink", "ToolController", "Base", "Tool controller")
        profile_op2.ToolController = tc2
        profile_op2.Label = "TestProfile2"
        profile_op2.Path = Path.Path(
            [
                Path.Command("G0", {"X": 50.0, "Y": 50.0, "Z": 5.0}),
                Path.Command("G1", {"X": 60.0, "Y": 50.0, "Z": -5.0, "F": 100.0}),
                Path.Command("G0", {"X": 50.0, "Y": 50.0, "Z": 5.0}),
                Path.Command("(END)"),  # to find end of relevant gcode
            ]
        )
        self.job.Operations.addObject(profile_op2)

        # Create machine with early_tool_prep enabled
        config_with_prep = self._get_full_machine_config()
        config_with_prep["processing"]["early_tool_prep"] = True
        machine_with_prep = Machine.from_dict(config_with_prep)

        # Create machine without early_tool_prep
        config_no_prep = self._get_full_machine_config()
        config_no_prep["processing"]["early_tool_prep"] = False
        machine_no_prep = Machine.from_dict(config_no_prep)

        try:
            # Test with early_tool_prep enabled
            results_with = self._run_export2(machine_with_prep)
            gcode_with = self._get_all_gcode(results_with)
            # remove pre/post stuff that we don't care about
            starting_with_toolcontroller = re.search(
                r"\(TC: 6mm Endmill\).+\(END\)", gcode_with, re.DOTALL
            ).group(0)

            # Note the "bare" T2
            expected = """(TC: 6mm Endmill)
M6 T1
G43 H1
M3 S1000
T2
G0 X0.000 Y0.000 Z5.000
G1 X10.000 Y0.000 Z-5.000 F6000.000
G0 X0.000 Y0.000 Z5.000
(TC: 3mm Endmill)
M6 T2
G43 H2
G0 X50.000 Y50.000 Z5.000
G1 X60.000 Y50.000 Z-5.000 F6000.000
G0 X50.000 Y50.000 Z5.000
(END)"""
            self.assertEqual(expected, starting_with_toolcontroller)

            # Test without early_tool_prep
            results_without = self._run_export2(machine_no_prep)
            gcode_with = self._get_all_gcode(results_without)
            starting_with_toolcontroller = re.search(
                r"\(TC: 6mm Endmill\).+\(END\)", gcode_with, re.DOTALL
            ).group(0)

            # remove the T2 line, otherwise the same
            expected = re.sub(r"\nT2\n", "\n", expected)
            self.assertEqual(expected, starting_with_toolcontroller)

        finally:
            # Clean up the second tool controller and operation
            self.job.Operations.removeObject(profile_op2)
            self.job.removeObject(tc2)
            self.doc.removeObject(profile_op2.Name)
            self.doc.removeObject(tc2.Name)
            self.doc.removeObject(tool2.Name)

    def test_tool_change_blocks_insertion(self):
        """Test that pre/post tool change blocks are inserted around tool changes."""
        machine_config = self._get_full_machine_config()
        # Add pre/post tool change blocks to postprocessor properties
        machine_config["postprocessor"]["properties"]["pre_tool_change"] = "(pretoolchange)"
        machine_config["postprocessor"]["properties"][
            "post_tool_change"
        ] = "(posttoolchange)\n(ptc2)"
        machine_config["postprocessor"]["properties"]["tool_return"] = "(toolreturn)"
        machine = Machine.from_dict(machine_config)

        # Add a second tool controller to trigger tool changes
        tool_attrs = {
            "name": "SecondTool",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 3.0},
            "attribute": {},
        }
        toolbit = ToolBit.from_dict(tool_attrs)
        tool = toolbit.attach_to_doc(doc=self.doc)
        tool.Label = "3mm_Endmill"

        tc2 = PathToolController.Create("TC_Second_Tool", tool, 2)
        tc2.Label = "TC: 3mm Endmill"
        self.job.Proxy.addToolController(tc2)

        # Create a second operation using the second tool
        profile_op2 = self.doc.addObject("Path::FeaturePython", "TestProfile2")
        profile_op2.Label = "TestProfile2"
        profile_op2.addProperty("App::PropertyLink", "ToolController", "Base", "Tool controller")
        profile_op2.ToolController = tc2
        profile_op2.Path = Path.Path(
            [
                Path.Command("G0", {"X": 50.0, "Y": 50.0, "Z": 5.0}),
                Path.Command("G1", {"X": 60.0, "Y": 50.0, "Z": -5.0, "F": 100.0}),
            ]
        )
        self.job.Operations.addObject(profile_op2)

        try:
            self.doc.recompute()
            results = self._run_export2(machine)
            all_output = self._get_all_gcode(results)

            # Should have some output
            self.assertIsNotNone(all_output, "Should generate some output")
            self.assertGreater(len(all_output), 0, "Should have non-empty output")

            self.assertIn(
                "(pretoolchange)", all_output, "Pre-tool-change block should appear in output"
            )
            self.assertIn(
                "(posttoolchange)", all_output, "Post-tool-change block should appear in output"
            )

            # Count occurrences - should have blocks for tool changes
            pretool_count = all_output.count("(pretoolchange)")
            posttool_count = all_output.count("(posttoolchange)")

            # Should have at least 2 tool changes (initial tool + change to second tool)
            self.assertGreaterEqual(
                pretool_count, 1, "Should have at least 1 pre-tool-change block"
            )
            self.assertGreaterEqual(
                posttool_count, 1, "Should have at least 1 post-tool-change block"
            )

            # Verify ordering: pre-tool-change should come before post-tool-change
            lines = all_output.split("\n")
            pretool_indices = [i for i, line in enumerate(lines) if "(pretoolchange)" in line]
            posttool_indices = [i for i, line in enumerate(lines) if "(posttoolchange)" in line]

            for pre_idx, post_idx in zip(pretool_indices, posttool_indices):
                self.assertLess(
                    pre_idx,
                    post_idx,
                    f"Pre-tool-change should come before post-tool-change in---\n{all_output}\n--",
                )

            # POST_TOOL_CHANGE immediately after M6
            m6_indices = [i for i, line in enumerate(lines) if line.startswith("M6")]
            for pre_idx, post_idx in zip(m6_indices, posttool_indices):
                self.assertEqual(
                    post_idx - pre_idx,
                    1,
                    f"M6 immediately before post-tool-change in---\n{all_output}\n--",
                )

            # TOOL_RETURN after G43
            m3_indices = [i for i, line in enumerate(lines) if line.startswith("M3")]
            toolreturn_indices = [i for i, line in enumerate(lines) if "(toolreturn)" in line]
            for pre_idx, post_idx in zip(m3_indices, toolreturn_indices):
                self.assertEqual(
                    post_idx - pre_idx,
                    1,
                    f"toolreturn immediately after G43 in---\n{all_output}\n--",
                )

            # Verify tool change commands (M6) are present
            self.assertIn("M6", all_output, "Tool change command M6 should be present")

        finally:
            # Clean up - remove the second tool controller and operation
            self.job.Operations.removeObject(profile_op2)
            self.job.removeObject(tc2)
            self.doc.removeObject(profile_op2.Name)
            self.doc.removeObject(tc2.Name)
            self.doc.recompute()

    def test_list_tools_in_header_option(self):
        """Test that list_tools_in_header option includes tool list in header."""
        # Test with tool list enabled
        machine_with_tools = self._get_full_machine_config()
        machine_with_tools["output"]["list_tools_in_header"] = True
        machine_with_tools = Machine.from_dict(machine_with_tools)

        # Test with tool list disabled
        machine_no_tools = self._get_full_machine_config()
        machine_no_tools["output"]["list_tools_in_header"] = False
        machine_no_tools = Machine.from_dict(machine_no_tools)

        results_with = self._run_export2(machine_with_tools)
        gcode_with = self._get_all_gcode(results_with)

        results_without = self._run_export2(machine_no_tools)
        gcode_without = self._get_all_gcode(results_without)

        # With tool list enabled, header should contain tool information in comments
        # Look for specific tool listing format: (T<number>=toolname)

        tool_pattern = re.compile(r"\(T\d+=.*?\)")

        lines_with = gcode_with.split("\n")
        tool_comments_with = [line for line in lines_with if tool_pattern.search(line)]

        lines_without = gcode_without.split("\n")
        tool_comments_without = [line for line in lines_without if tool_pattern.search(line)]

        # Should have more tool-related comments when enabled
        self.assertGreaterEqual(
            len(tool_comments_with),
            len(tool_comments_without),
            "Should have more tool comments when list_tools_in_header=True",
        )

    def _export_lines_with_tool_label(self, label, symbol="("):
        """Name the tool controller, export, and return the lines of G-code."""
        self.tc1.Label = label
        # The tool change comment is in the tool controller's Path: rebuild it
        self.tc1.Proxy.execute(self.tc1)

        config = self._get_full_machine_config()
        config["output"]["comments"]["symbol"] = symbol
        results = self._run_export2(Machine.from_dict(config))
        return self._get_all_gcode(results).splitlines()

    def test_tool_label_line_break_in_middle(self):
        """A line break inside a tool name does not split its comments."""
        for line_break in ("\n", "\r", "\r\n"):
            with self.subTest(line_break=line_break):
                lines = self._export_lines_with_tool_label(f"TC: 14mm{line_break}flat")

                self.assertIn("(T1=TC: 14mm flat)", lines)
                self.assertIn("(TC: 14mm flat)", lines)
                self.assertNotIn("flat)", lines)

    def test_tool_label_line_break_at_end(self):
        """A line break at the end of a tool name leaves no space before the )."""
        for line_break in ("\n", "\r", "\r\n"):
            with self.subTest(line_break=line_break):
                lines = self._export_lines_with_tool_label(f"TC: 14mm flat{line_break}")

                self.assertIn("(T1=TC: 14mm flat)", lines)
                self.assertIn("(TC: 14mm flat)", lines)

    def test_tool_label_without_line_break(self):
        """A normal tool name is written unchanged."""
        lines = self._export_lines_with_tool_label("TC: 14mm flat")

        self.assertIn("(T1=TC: 14mm flat)", lines)
        self.assertIn("(TC: 14mm flat)", lines)

    def test_tool_label_line_break_semicolon_comments(self):
        """With ; comments, text after a line break never becomes its own line."""
        lines = self._export_lines_with_tool_label("TC: 14mm (flat)\nG0 Z-50\n", symbol=";")

        self.assertIn("; T1=TC: 14mm [flat] G0 Z-50", lines)
        self.assertFalse(
            [line for line in lines if line.startswith("G0 Z-50")],
            "Text after the line break must not become a G-code line",
        )

        # The tool change comment keeps its round brackets. The opening one is
        # lost in Path.Command, so only the closing one can be checked.
        tool_change = [line for line in lines if line.startswith("; TC: 14mm")]
        self.assertEqual(len(tool_change), 1)
        self.assertIn("flat) G0 Z-50", tool_change[0])
        self.assertNotIn("[", tool_change[0])
        self.assertNotIn("]", tool_change[0])


class TestEmptyMoveSuppression(unittest.TestCase):
    """Test that move commands with no parameters after formatting are suppressed.

    This covers the case where axis parameters are excluded from parameter_order
    (e.g., Z suppression for wire EDM), leaving bare G0/G1/G2/G3 commands that
    should be filtered out.
    """

    def setUp(self):
        """Set up a PostProcessor with Z excluded from parameter_order."""
        self.processor = PostProcessor(MockJob(), tooltip=None, tooltipargs=None, units=None)
        self.processor._machine = Machine.create_3axis_config()
        self.processor.apply_configuration_bundle()
        machine_state = self.processor.use_machine_state()
        machine_state.__enter__()
        self.addCleanup(machine_state.__exit__, None, None, None)
        # Exclude Z from parameter order (wire EDM scenario)
        self.processor.values["PARAMETER_ORDER"] = [
            "X",
            "Y",
            "A",
            "B",
            "C",
            "I",
            "J",
            "F",
            "S",
            "T",
            "Q",
            "R",
            "L",
            "H",
            "D",
            "P",
        ]
        self.processor.values["OUTPUT_DOUBLES"] = True

    def test_z_only_rapid_suppressed(self):
        """A G0 with only Z parameter should be suppressed when Z is not in parameter_order."""
        cmd = Path.Command("G0", {"Z": 5.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNone(result, "G0 with only Z should be suppressed")

    def test_z_only_linear_suppressed(self):
        """A G1 with only Z parameter should be suppressed when Z is not in parameter_order."""
        cmd = Path.Command("G1", {"Z": -2.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNone(result, "G1 with only Z should be suppressed")

    def test_z_only_arc_suppressed(self):
        """A G2 with only Z parameter should be suppressed."""
        cmd = Path.Command("G2", {"Z": 3.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNone(result, "G2 with only Z should be suppressed")

    def test_z_only_g3_suppressed(self):
        """A G3 with only Z parameter should be suppressed."""
        cmd = Path.Command("G3", {"Z": 3.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNone(result, "G3 with only Z should be suppressed")

    def test_xy_move_preserved(self):
        """A G1 with X and Y parameters should still be output."""
        cmd = Path.Command("G1", {"X": 10.0, "Y": 20.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNotNone(result, "G1 with XY should be output")
        self.assertIn("X", result)
        self.assertIn("Y", result)

    def test_xyz_move_outputs_xy_only(self):
        """A G1 with X, Y, and Z should output only X and Y when Z is excluded."""
        cmd = Path.Command("G1", {"X": 10.0, "Y": 20.0, "Z": -1.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNotNone(result, "G1 with XYZ should output XY")
        self.assertIn("X", result)
        self.assertIn("Y", result)
        self.assertNotIn("Z", result)

    def test_mcode_without_params_preserved(self):
        """M-codes without parameters (M5, M9, etc.) should NOT be suppressed."""
        cmd = Path.Command("M5")
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNotNone(result, "M5 should not be suppressed")
        self.assertIn("M5", result)

    def test_m9_without_params_preserved(self):
        """M9 coolant off should NOT be suppressed."""
        cmd = Path.Command("M9")
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNotNone(result, "M9 should not be suppressed")
        self.assertIn("M9", result)

    def test_drill_z_only_suppressed(self):
        """A G81 drill cycle with only Z should be suppressed."""
        cmd = Path.Command("G81", {"Z": -5.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNone(result, "G81 with only Z should be suppressed")

    def test_default_parameter_order_preserves_z(self):
        """With default parameter_order (including Z), Z moves should be preserved."""
        # Reset to default parameter order
        self.processor.values["PARAMETER_ORDER"] = [
            "X",
            "Y",
            "Z",
            "A",
            "B",
            "C",
            "I",
            "J",
            "F",
            "S",
            "T",
            "Q",
            "R",
            "L",
            "H",
            "D",
            "P",
        ]
        cmd = Path.Command("G0", {"Z": 5.0})
        result = self.processor.convert_command_to_gcode(cmd)
        self.assertIsNotNone(result, "G0 Z should be preserved with default parameter_order")
        self.assertIn("Z", result)


if __name__ == "__main__":
    unittest.main()
