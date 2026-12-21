# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2016 sliptonic <shopinthewoods@gmail.com>               *
# *   Copyright (c) 2022 Larry Woestman <LarryWoestman2@gmail.com>          *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   This program is distributed in the hope that it will be useful,       *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with this program; if not, write to the Free Software   *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

import os
import unittest
from unittest import mock

import FreeCAD
from Path.Post.Processor import PostProcessorFactory
import Constants
import Path
import Path.Post.Command as PathCommand
from Path.Post import PostList
import Path.Post.Utils as PostUtils
from Path.Post.CAMErrors import CAMValueError
import Path.Main.Job as PathJob
import Path.Tool.Controller as PathToolController
from Machine.models.machine import Machine, OutputUnits, Toolhead, ToolheadType

from .FilePathTestUtils import assertFilePathsEqual

PathCommand.LOG_MODULE = Path.Log.thisModule()
Path.Log.setLevel(Path.Log.Level.INFO, PathCommand.LOG_MODULE)


class TestFileNameGenerator(unittest.TestCase):
    r"""
    String substitution allows the following:
    %D ... directory of the active document
    %d ... name of the active document (with extension)
    %M ... user macro directory
    %j ... name of the active Job object


    The Following can be used if output is being split. If Output is not split
    these will be ignored.

    %S ... Sequence Number (default)

    Either:
    %T ... Tool Number
    %t ... Tool Controller label

    %W ... Work Coordinate System
    %O ... Operation Label

    |split on| use | Ignore |
    |-----------|-------|--------|
    |fixture | %W | %O %T %t |
    |Operation| %O | %T %t %W |
    |Tool| **Either %T or %t** | %O %W |

    The confusing bit is that for split on tool,  it will use EITHER the tool number or the tool label.
    If you include both, the second one overrides the first.
    And for split on operation, where including the tool should be possible, it ignores it altogether.

        self.job.Fixtures = ["G54"]
        self.job.SplitOutput = False
        self.job.OrderOutputBy = "Fixture"

    Assume:
    active document: self.assertTrue(filename, f"{home}/testdoc.fcstd
    user macro: ~/.local/share/FreeCAD/Macro
    Job:  MainJob
    Operations:
        OutsideProfile
        DrillAllHoles
    TC: 7/16" two flute  (5)
    TC: Drill (2)
    Fixtures: (G54, G55)

    Strings should be sanitized like this to ensure valid filenames
    # import re
    # filename="TC: 7/16" two flute"
    # >>> re.sub(r"[^\w\d-]","_",filename)
    # "TC__7_16__two_flute"

    """

    @classmethod
    def setUpClass(cls):
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "True")

        # Create a new document instead of opening external file
        cls.doc = FreeCAD.newDocument("TestFileNaming")
        cls.testfilename = cls.doc.Name
        cls.testfilepath = os.getcwd()
        cls.macro = FreeCAD.getUserMacroDir()

        # Create a simple geometry object for the job
        box = cls.doc.addObject("Part::Box", "TestBox")
        box.Length = 100
        box.Width = 100
        box.Height = 20

        # Create CAM job programmatically
        cls.job = PathJob.Create("MainJob", [box], None)
        cls.job.PostProcessor = "linuxcnc_legacy"
        cls.job.PostProcessorOutputFile = ""
        cls.job.SplitOutput = False
        cls.job.OrderOutputBy = "Operation"
        cls.job.Fixtures = ["G54", "G55"]

        # Create a tool controller for testing tool-related substitutions
        from Path.Tool.toolbit import ToolBit

        tool_attrs = {
            "name": "TestTool",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 6.0},
            "attribute": {},
        }
        toolbit = ToolBit.from_dict(tool_attrs)
        tool = toolbit.attach_to_doc(doc=cls.doc)
        tool.Label = "6mm_Endmill"

        tc = PathToolController.Create("TC_Test_Tool", tool, 5)
        tc.Label = "TC: 6mm Endmill"
        cls.job.Proxy.addToolController(tc)

        # Create a simple mock operation for testing operation-related substitutions
        profile_op = cls.doc.addObject("Path::FeaturePython", "TestProfile")
        profile_op.Label = "OutsideProfile"
        # Path::FeaturePython objects already have a Path property
        profile_op.Path = Path.Path()
        cls.job.Operations.addObject(profile_op)

        cls.doc.recompute()

    @classmethod
    def tearDownClass(cls):
        FreeCAD.closeDocument(cls.doc.Name)
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "")

    def test000(self):
        # Test basic name generation with empty string
        FreeCAD.setActiveDocument(self.doc.Label)
        teststring = ""
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)
        Path.Log.debug(filename)
        assertFilePathsEqual(
            self, filename, os.path.join(self.testfilepath, f"{self.testfilename}.nc")
        )

    def test010(self):
        # Substitute current file path
        teststring = "%D/testfile.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, f"{self.testfilepath}/testfile.nc")

    def test015(self):
        # Test basic string substitution without splitting
        teststring = "~/Desktop/%j.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, "~/Desktop/MainJob.nc")

    def test020(self):
        teststring = "%d.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        expected = os.path.join(self.testfilepath, f"{self.testfilename}.nc")

        assertFilePathsEqual(self, filename, expected)

    def test030(self):
        teststring = "%M/outfile.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, f"{self.macro}outfile.nc")

    def test040(self):
        # unused substitution strings should be ignored
        teststring = "%d%T%t%W%O/testdoc.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, f"{self.testfilename}/testdoc.nc")

    def test045(self):
        """Testing the sequence number substitution"""
        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        expected_filenames = [f"TestFileNaming{os.sep}testdoc.nc"] + [
            f"TestFileNaming{os.sep}testdoc-{i}.nc" for i in range(1, 5)
        ]
        for expected_filename in expected_filenames:
            filename = next(filename_generator)
            assertFilePathsEqual(self, filename, expected_filename)

    def test046(self):
        """Testing the sequence number substitution"""
        teststring = "%S-%d.nc"
        self.job.PostProcessorOutputFile = teststring
        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        expected_filenames = [
            os.path.join(self.testfilepath, f"{i}-TestFileNaming.nc") for i in range(5)
        ]
        for expected_filename in expected_filenames:
            filename = next(filename_generator)
            assertFilePathsEqual(self, filename, expected_filename)

    def test050(self):
        # explicitly using the sequence number should include it where indicated.
        teststring = "%S-%d.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "0-TestFileNaming.nc"))

    def test060(self):
        """Test subpart naming"""
        teststring = "%M/outfile.nc"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("Tool")
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, f"{self.macro}outfile-Tool.nc")

    def test070(self):
        """Test %T substitution (tool number) with actual tool controller"""
        teststring = "%T.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("5")  # Tool number from our test tool controller
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "5.nc"))

    def test071(self):
        """Test %t substitution (tool description) with actual tool controller"""
        teststring = "%t.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("TC__6mm_Endmill")  # Sanitized tool label
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "TC__6mm_Endmill.nc"))

    def test072(self):
        """Test %W substitution (work coordinate system/fixture)"""
        teststring = "%W.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("G54")  # First fixture from our job setup
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "G54.nc"))

    def test073(self):
        """Test %O substitution (operation label)"""
        teststring = "%O.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("OutsideProfile")  # Operation label from our test setup
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "OutsideProfile.nc"))

    def test074(self):
        """Test %O substitution when the template has literal text around it"""
        teststring = "%j-Op-%O.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        generator.set_subpartname("OutsideProfile")
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        assertFilePathsEqual(
            self, filename, os.path.join(self.testfilepath, "MainJob-Op-OutsideProfile.nc")
        )

    def test075(self):
        """Test path and filename substitutions together"""
        teststring = "%D/%j_%S.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        # %D should resolve to document directory (empty since doc has no filename)
        # %j should resolve to job name "MainJob"
        # %S should resolve to sequence number "0"
        assertFilePathsEqual(self, filename, os.path.join(".", "MainJob_0.nc"))

    def test076(self):
        """Test invalid substitution characters are ignored"""
        teststring = "%X%Y%Z/invalid_%Q.nc"
        self.job.PostProcessorOutputFile = teststring

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        # Invalid substitutions should be removed, leaving "invalid_.nc"
        assertFilePathsEqual(self, filename, os.path.join(self.testfilepath, "invalid_.nc"))

    def test080_file_extension_override(self):
        """
        Test that a file_extension override replaces the default .nc extension.

        Expected:
            file_extension = "gcode"
            PostProcessorOutputFile = ""
            -> output file ends with .gcode instead of .nc
        """
        FreeCAD.setActiveDocument(self.doc.Label)
        self.job.PostProcessorOutputFile = ""
        Path.Preferences.setOutputFileDefaults("", "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job, file_extension="gcode")
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        self.assertTrue(filename.endswith(".gcode"), f"Expected .gcode extension, got: {filename}")

    def test081_file_extension_overrides_job_extension(self):
        """
        Test that file_extension override always wins over the extension
        from PostProcessorOutputFile, since the postprocessor is the
        authoritative source for the output format.

        Expected:
            file_extension = "gcode"
            PostProcessorOutputFile = "output.tap"
            -> output file ends with .gcode (postprocessor wins)
        """
        FreeCAD.setActiveDocument(self.doc.Label)
        teststring = "output.tap"
        self.job.PostProcessorOutputFile = teststring
        Path.Preferences.setOutputFileDefaults(teststring, "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job, file_extension="gcode")
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        self.assertTrue(
            filename.endswith(".gcode"),
            f"Expected .gcode extension (postprocessor override), got: {filename}",
        )

    def test082_no_machine_falls_back_to_nc(self):
        """
        Test that .nc is used when no machine is provided and no extension
        is specified by the user.

        Expected:
            No machine, PostProcessorOutputFile = ""
            -> output file ends with .nc
        """
        FreeCAD.setActiveDocument(self.doc.Label)
        self.job.PostProcessorOutputFile = ""
        Path.Preferences.setOutputFileDefaults("", "Append Unique ID on conflict")

        generator = PostUtils.FilenameGenerator(job=self.job)
        filename_generator = generator.generate_filenames()
        filename = next(filename_generator)

        self.assertTrue(
            filename.endswith(".nc"), f"Expected .nc fallback extension, got: {filename}"
        )


class TestExport2Integration(unittest.TestCase):
    """Integration tests for the export2() function."""

    @classmethod
    def setUpClass(cls):
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "True")
        cls.doc = FreeCAD.newDocument("export2_test")

        box = cls.doc.addObject("Part::Box", "TestBox")
        box.Length = 100
        box.Width = 100
        box.Height = 20

        cls.job = PathJob.Create("Export2TestJob", [box], None)
        cls.job.PostProcessor = "linuxcnc_legacy"
        cls.job.PostProcessorOutputFile = ""
        cls.job.SplitOutput = False
        cls.job.OrderOutputBy = "Operation"
        cls.job.Fixtures = ["G54"]

        cls.job.Machine = "linuxcnc"

        from Path.Tool.toolbit import ToolBit

        tool_attrs = {
            "name": "TestTool",
            "shape": "endmill.fcstd",
            "parameter": {"Diameter": 6.0},
            "attribute": {},
        }
        toolbit = ToolBit.from_dict(tool_attrs)
        tool = toolbit.attach_to_doc(doc=cls.doc)
        tool.Label = "6mm_Endmill"

        tc = PathToolController.Create("TC_Test_Tool", tool, 1)
        tc.Label = "TC: 6mm Endmill"
        cls.job.Proxy.addToolController(tc)

        profile_op = cls.doc.addObject("Path::FeaturePython", "TestProfile")
        profile_op.Label = "TestProfile"
        cls._default_path = Path.Path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                Path.Command("G1", {"X": 100.0, "Y": 0.0, "Z": -5.0, "F": 100.0}),
                Path.Command("G1", {"X": 100.0, "Y": 100.0, "Z": -5.0}),
                Path.Command("G1", {"X": 0.0, "Y": 100.0, "Z": -5.0}),
                Path.Command("G1", {"X": 0.0, "Y": 0.0, "Z": -5.0}),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        )
        profile_op.Path = cls._default_path
        cls.job.Operations.addObject(profile_op)

        cls.doc.recompute()

    @classmethod
    def tearDownClass(cls):
        FreeCAD.closeDocument(cls.doc.Name)
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "")

    def _create_machine(self, **output_options):
        """Helper to create a machine with specified output options."""
        machine = Machine.create_3axis_config()
        machine.name = "TestMachine"

        # Add a default toolhead since post processor expects toolhead index 0
        default_toolhead = Toolhead(
            name="Default Toolhead",
            toolhead_type=ToolheadType.ROTARY,
            id="toolhead1",
            max_power_kw=2.2,
            max_rpm=24000,
            min_rpm=6000,
            tool_change="manual",
            toolhead_wait=1.0,
        )
        machine.toolheads = [default_toolhead]

        for key, value in output_options.items():
            # Handle nested output structure
            if key in ["header", "comments", "formatting", "precision", "duplicates"]:
                # Set nested attribute
                setattr(getattr(machine.output, key), key, value)
            elif key in [
                "include_date",
                "include_description",
                "include_document_name",
                "include_machine_name",
                "include_project_file",
                "include_units",
                "include_tool_list",
                "include_fixture_list",
            ]:
                # Set header nested attribute
                setattr(machine.output.header, key, value)
            elif key in [
                "enabled",
                "symbol",
                "include_operation_labels",
                "include_blank_lines",
                "output_bcnc_comments",
            ]:
                # Set comments nested attribute
                setattr(machine.output.comments, key, value)
            elif key == "comment_symbol":
                # Handle legacy test parameter name
                setattr(machine.output.comments, "symbol", value)
            elif key == "comments_enabled":
                # Handle legacy test parameter name
                setattr(machine.output.comments, "enabled", value)
            elif key in [
                "line_numbers",
                "line_number_start",
                "line_number_prefix",
                "line_increment",
                "command_space",
                "end_of_line_chars",
            ]:
                # Set formatting nested attribute
                setattr(machine.output.formatting, key, value)
            elif key in ["axis", "feed", "spindle"]:
                # Set precision nested attribute
                setattr(machine.output.precision, key, value)
            elif key == "axis_precision":
                # Handle legacy test parameter name
                setattr(machine.output.precision, "axis", value)
            elif key == "feed_precision":
                # Handle legacy test parameter name
                setattr(machine.output.precision, "feed", value)
            elif key == "spindle_precision":
                # Handle legacy test parameter name
                setattr(machine.output.precision, "spindle", value)
            elif key in ["commands", "parameters"]:
                # Set duplicates nested attribute
                setattr(machine.output.duplicates, key, value)
            elif key == "output_duplicate_commands":
                # Handle legacy test parameter name
                setattr(machine.output.duplicates, "commands", value)
            elif key == "output_duplicate_parameters":
                # Handle legacy test parameter name
                setattr(machine.output.duplicates, "parameters", value)
            elif key == "output_units":
                # Convert string output_units to enum
                if value == "metric":
                    machine.output.units = OutputUnits.METRIC
                elif value == "imperial":
                    machine.output.units = OutputUnits.IMPERIAL
            elif key == "output_header":
                # Set top-level output_header attribute
                setattr(machine.output, key, value)
            else:
                # Set top-level attribute
                setattr(machine.output, key, value)
        return machine

    def _create_postprocessor(self, machine=None, job=None):
        """Helper to create a PostProcessor with optional machine config."""
        from Path.Post.Processor import PostProcessor

        if job is None:
            job = self.job
        post = PostProcessor(job, "", "", "mm")
        if machine:
            post._machine = machine
        post.apply_configuration_bundle()
        return post

    def _run_export2(self, machine=None, job=None):
        """Helper to run export2 and return results."""
        if machine is None:
            machine = self._create_machine()
        post = self._create_postprocessor(machine, job)
        return post.export2()

    def _get_first_section_gcode(self, results):
        """Helper to extract first section's G-code from results."""
        if results and len(results) > 0:
            return results[0][1]
        return ""

    def _get_all_gcode(self, results):
        """Helper to combine all sections into single G-code string."""
        all_output = ""
        for section_name, gcode in results:
            all_output += f"\n--- {section_name} ---\n{gcode}"
        return all_output

    def _modify_operation_path(self, commands):
        """Context manager to temporarily modify operation path."""

        class PathModifier:
            def __init__(modifier_self, test_self, commands):
                modifier_self.test_self = test_self
                modifier_self.commands = commands
                modifier_self.profile_op = None
                modifier_self.original_path = None

            def __enter__(modifier_self):
                modifier_self.profile_op = modifier_self.test_self.doc.getObject("TestProfile")
                modifier_self.original_path = modifier_self.profile_op.Path
                modifier_self.profile_op.Path = Path.Path(modifier_self.commands)
                return modifier_self

            def __exit__(modifier_self, exc_type, exc_val, exc_tb):
                modifier_self.profile_op.Path = modifier_self.original_path

        return PathModifier(self, commands)

    @staticmethod
    def _get_full_machine_config():  # FIXME: find other example that creates this correctly
        """Helper to get the complete machine config used in multiple tests."""
        return {
            "freecad_version": "26.3.0",
            "machine": {
                "axes": {
                    "A": {
                        "joint": [[0, 0, 0], [0.0, 0.0, 1.0]],
                        "max_velocity": 36000,
                        "prefer_positive": True,
                        "sequence": 0,
                        "type": "rotary",
                    },
                    "C": {
                        "joint": [[0, 0, 0], [0.0, 0.0, 1.0]],
                        "max_velocity": 36000,
                        "prefer_positive": True,
                        "sequence": 0,
                        "type": "rotary",
                    },
                    "X": {
                        "joint": [[0, 0, 0], [1.0, 0.0, 0.0]],
                        "max_velocity": 10000,
                        "sequence": 0,
                        "type": "linear",
                    },
                    "Y": {
                        "joint": [[0, 0, 0], [0.0, 1.0, 0.0]],
                        "max_velocity": 10000,
                        "sequence": 0,
                        "type": "linear",
                    },
                    "Z": {
                        "joint": [[0, 0, 0], [0.0, 0.0, 1.0]],
                        "max_velocity": 10000,
                        "sequence": 0,
                        "type": "linear",
                    },
                },
                "description": "My linuxcnc mill",
                "manufacturer": "Supermax",
                "name": "MillStone",
                "toolheads": [
                    {
                        "id": "spindle1",
                        "max_power_kw": 3.0,
                        "max_rpm": 24000,
                        "min_rpm": 6000,
                        "name": "Spindle 1",
                        "tool_change": "manual",
                        "coolant_flood": False,
                        "coolant_mist": False,
                        "coolant_delay": 0.0,
                        "toolhead_wait": 0.0,
                    }
                ],
                "units": "metric",
            },
            "output": {
                "units": "metric",
                "header": {
                    "output_header": False,
                    "include_date": False,
                    "include_description": False,
                    "include_document_name": False,
                    "include_machine_name": False,
                    "include_project_file": False,
                    "include_units": False,
                    "include_tool_list": False,
                    "include_fixture_list": False,
                },
                "comments": {"enabled": False},
            },
            "postprocessor": {
                "file_name": "",
                "properties": {
                    "supports_tool_radius_compensation": False,
                    "supported_commands": Constants.GCODE_SUPPORTED
                    + Constants.GCODE_FIXTURES
                    + Constants.MCODE_SUPPORTED
                    + Constants.GCODE_NON_CONFORMING,
                    "drill_cycles_to_translate": "",
                    "preamble": "(preamble)",
                    "postamble": "(postamble)",
                    "safetyblock": "(safety)",
                    "pre_operation": "(preoperation)",
                    "post_operation": "(postoperation)",
                    "pre_job": "(prejob)",
                    "post_job": "(postjob)",
                    "pre_fixture_change": "(prefixture)",
                    "post_fixture_change": "(postfixture)",
                    "pre_rotary_move": "(prerotary)",
                    "post_rotary_move": "(Postrotary)",
                    "pre_tool_change": "(pretoolchange)",
                    "post_tool_change": "(posttoolchange)",  # immediate after m6
                    "tool_return": "(toolreturn)",  # at end of tool-change item
                },
            },
            "processing": {
                "early_tool_prep": False,
                "filter_inefficient_moves": False,
                "split_arcs": False,
                "translate_rapid_moves": False,
            },
            "version": 1,
        }

    def test002_g0_convert(self):

        # Default, no G0 F's

        machine = self._create_machine()
        post = self._create_postprocessor(machine)

        # convert_command_to_gcode: No spurious F
        cmd = Path.Command("G0 X1")
        gcode = post.convert_command_to_gcode(cmd)
        self.assertNotIn(" F", gcode)

        # convert_command_to_gcode: No F by default for G0
        cmd = Path.Command("G0 X1 F9")
        gcode = post.convert_command_to_gcode(cmd)
        self.assertNotIn(" F", gcode)

        # Output G0 F's if asked
        machine.postprocessor_properties["f_for_rapid_moves"] = True
        post = self._create_postprocessor(machine)

        # convert_command_to_gcode level: no spurious F
        cmd = Path.Command("G0 X1")
        gcode = post.convert_command_to_gcode(cmd)
        self.assertNotIn(" F", gcode)

        # convert_command_to_gcode level: include F
        cmd = Path.Command("G0 X1 F8")
        gcode = post.convert_command_to_gcode(cmd)
        self.assertIn(" F", gcode)

        # set zero F if tool wasn't setup with rapid speed
        cmd = Path.Command("G0 X1 F0")
        gcode = post.convert_command_to_gcode(cmd)
        self.assertIn(" F0", gcode)

    def test003_arc_center_words_follow_the_plane(self):
        """K is dropped under G17, J under G18, I under G19. A plane word in a
        block the post writes as-is, such as a '!' command, is read too."""
        commands = [
            Path.Command("G0 X0 Y0 Z0"),
            Path.Command("G2 X10 Y10 Z-1 I10 J0 K-0.5 F10"),
            Path.Command("G18"),
            Path.Command("G2 X20 Z-10 I5 J0 K-5 F10"),
            Path.Command("G19"),
            Path.Command("G2 Y10 Z0 I0 J5 K5 F10"),
            Path.Command("", {}, {"as-is": "G17"}),
            Path.Command("G2 X0 Y0 I-5 J0 K0 F10"),
        ]
        with self._modify_operation_path(commands):
            lines = [l.strip() for l in self._get_all_gcode(self._run_export2()).splitlines()]

        arcs = [l for l in lines if l.startswith("G2 ")]
        self.assertEqual(4, len(arcs), lines)
        self.assertNotIn("K", arcs[0], arcs[0])
        self.assertIn("G18", lines)
        self.assertNotIn("J", arcs[1], arcs[1])
        self.assertIn("K-5.000", arcs[1])
        self.assertIn("G19", lines)
        self.assertNotIn("I", arcs[2], arcs[2])
        self.assertIn("J5.000", arcs[2])
        self.assertIn("G17", lines)
        self.assertNotIn("K", arcs[3], arcs[3])
        self.assertIn("I-5.000", arcs[3])

    def test004_unsupported_convert(self):
        """Test if throws on unsupported"""

        machine = self._create_machine()
        post = self._create_postprocessor(machine)

        # Basic unsupported
        cmd = Path.Command("G9999")
        with self.assertRaisesRegex(CAMValueError, "Unsupported command") as cm:
            gcode = post.convert_command_to_gcode(cmd)
        self.assertIn("Unsupported command: G9999", str(cm.exception))

        # But, allow ANNOT_ALLOW_UNSUPPORTED
        cmd = Path.Command("G9999", {}, {Constants.ANNOT_ALLOW_UNSUPPORTED: "True"})
        gcode = post.convert_command_to_gcode(cmd)
        self.assertIn("G9999", gcode)

    def test005_feed_move_never_runs_at_rapid_feed(self):
        """
        A G1 must run at its own feed, never at the F of an earlier G0.

        F is modal on the control: a G0 F also sets the feed of the next G1.
        So after a G0 that writes F, the next G1 must write its F again,
        also when duplicate parameters are off and the F is the same as before.

        Path (F in mm/s):          Control (F in mm/min):
            G1 Z-1 F100                G1 Z-1.000 F6000.000
            G1 X10 F100                G1 X10.000
            G0 Z5 F3000                G0 Z5.000 [F180000.000]
            G0 X20 F3000               G0 X20.000
            G1 Z-1 F100                G1 Z-1.000 F6000.000   <- must have F
        """
        commands = [
            Path.Command("G0", {"Z": 5.0, "F": 100.0}),
            Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            Path.Command("G1", {"Z": -1.0, "F": 100.0}),
            Path.Command("G1", {"X": 10.0, "F": 100.0}),
            Path.Command("G0", {"Z": 5.0, "F": 3000.0}),
            Path.Command("G0", {"X": 20.0, "F": 3000.0}),
            Path.Command("G1", {"Z": -1.0, "F": 100.0}),
            Path.Command("G1", {"X": 30.0, "F": 100.0}),
        ]
        cut_feed = 6000.0  # 100 mm/s

        for f_for_rapid_moves in (False, True):
            for duplicates in (False, True):
                with self.subTest(f_for_rapid_moves=f_for_rapid_moves, duplicates=duplicates):
                    machine = self._create_machine(output_duplicate_parameters=duplicates)
                    machine.postprocessor_properties["f_for_rapid_moves"] = f_for_rapid_moves
                    with self._modify_operation_path(commands):
                        gcode = self._run_export2(machine)[0][1]

                    body = gcode.split("(TestProfile)")[-1]
                    lines = [l.strip() for l in body.splitlines() if l.strip()[:2] in ("G0", "G1")]

                    # Simulate the modal F of the control.
                    modal_f = None
                    cuts = 0
                    for line in lines:
                        for word in line.split():
                            if word.startswith("F"):
                                modal_f = float(word[1:])
                        if line.startswith("G1"):
                            cuts += 1
                            self.assertEqual(
                                modal_f,
                                cut_feed,
                                f"'{line}' runs at F{modal_f}, not F{cut_feed}:\n"
                                + "\n".join(lines),
                            )
                    self.assertEqual(cuts, 4, "\n".join(lines))

    # ===== 010-019: Basic smoke tests =====

    def test010_export2_returns_gcode_sections(self):
        """Test that export2() returns a non-empty list of (name, gcode) tuples."""
        results = self._run_export2()

        self.assertIsNotNone(results, "export2 should return results")
        self.assertIsInstance(results, list)
        self.assertGreater(len(results), 0, "Should have at least one section")

        section_name, gcode = results[0]
        self.assertIsInstance(section_name, str)
        self.assertGreater(len(gcode), 0, "First section should contain G-code")

    # ===== 020-039: _build_header tests =====

    def test020_header_enabled_shows_machine_name(self):
        """
        Test that _build_header includes machine name when header and include_machine_name are True.

        Expected:
            Output contains a comment line with the machine name.
        """
        machine = self._create_machine(
            output_header=True, include_machine_name=True, line_numbers=False
        )

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)

        header_comments = [
            line for line in gcode.split("\n") if line.startswith("(") and "Machine" in line
        ]
        self.assertGreater(len(header_comments), 0, "Header should contain machine name comment")

    def test021_header_disabled_suppresses_all_header(self):
        """
        Test that _build_header produces no header when output_header is False.

        Expected:
            No machine name, no tool list, no date in output header area.
        """
        machine = self._create_machine(
            output_header=False, include_machine_name=True, line_numbers=False
        )

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)

        header_comments = [
            line for line in gcode.split("\n") if line.startswith("(") and "Machine" in line
        ]
        self.assertEqual(
            len(header_comments), 0, "Header comments should be suppressed when header:false"
        )

    def test022_header_true_comments_false_suppresses_inline(self):
        """
        Test that header:true + comments:false shows header but suppresses inline comments.

        Expected:
            Header comments present, but inline (Test comment) is suppressed.
        """
        machine = self._create_machine(
            output_header=True, comments_enabled=False, line_numbers=False
        )

        with self._modify_operation_path(
            [
                Path.Command("(Test inline comment)"),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            self.assertNotIn(
                "Test inline comment",
                gcode,
                "Inline comments should be suppressed when comments:false",
            )

    def test023_header_false_comments_true_shows_inline(self):
        """
        Test that header:false + comments:true suppresses header but shows inline comments.

        Expected:
            No header comments, but inline (Test inline comment) is present.
        """
        machine = self._create_machine(
            output_header=False, comments_enabled=True, line_numbers=False
        )

        with self._modify_operation_path(
            [
                Path.Command("(Test inline comment)"),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)

            header_comments = [
                line for line in gcode.split("\n") if line.startswith("(") and "Machine" in line
            ]
            self.assertEqual(
                len(header_comments), 0, "Header should be suppressed when header:false"
            )
            self.assertIn(
                "Test inline comment", gcode, "Inline comments should be present when comments:true"
            )

    # ===== 040-049: _expand_canned_cycles tests =====

    def test040_canned_cycle_termination(self):
        """
        Test that _expand_canned_cycles adds G80 termination after drill cycle sequences.

        Expected:
            BEFORE: G81 X10 Y20 Z-10 R1 F100
                    G81 X10 Y30 Z-10 R1 F100

            AFTER:  G81 X10 Y20 Z-10 R1 F100
                    G81 X10 Y30 Z-10 R1 F100
                    G80
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)

        cmd1 = Path.Command("G81", {"X": 10.0, "Y": 20.0, "Z": -10.0, "R": 1.0, "F": 100.0})
        cmd1.Annotations = {"RetractMode": "G98"}
        cmd2 = Path.Command("G81", {"X": 10.0, "Y": 30.0, "Z": -10.0, "R": 1.0, "F": 100.0})
        cmd2.Annotations = {"RetractMode": "G98"}
        cmd3 = Path.Command("G81", {"X": 20.0, "Y": 30.0, "Z": -10.0, "R": 1.0, "F": 100.0})
        cmd3.Annotations = {"RetractMode": "G98"}

        with self._modify_operation_path(
            [
                Path.Command("G0", {"Z": 20.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
                Path.Command("G0", {"Z": 1.0}),
                cmd1,
                cmd2,
                cmd3,
                Path.Command("G0", {"Z": 20.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g81_lines = [line for line in lines if line.startswith("G81")]
            self.assertEqual(len(g81_lines), 3, "Should have 3 G81 drill commands")

            for g81_line in g81_lines:
                self.assertIn("Z", g81_line, f"G81 should have Z parameter: {g81_line}")
                self.assertIn("R", g81_line, f"G81 should have R parameter: {g81_line}")
                self.assertIn("F", g81_line, f"G81 should have F parameter: {g81_line}")

            g80_count = sum(1 for line in lines if line.startswith("G80"))
            self.assertEqual(g80_count, 1, "Should have exactly one G80 termination")

            g81_indices = [i for i, line in enumerate(lines) if line.startswith("G81")]
            g80_indices = [i for i, line in enumerate(lines) if line.startswith("G80")]
            self.assertGreater(
                min(g80_indices), max(g81_indices), "G80 should come after all G81 commands"
            )

    # ===== 050-059: _expand_split_arcs tests =====

    def test050_split_arcs(self):
        """
        Test that _expand_split_arcs splits arc moves into linear segments.

        Expected when split_arcs=True:
            BEFORE: G2 X10 Y0 I5 J0 F100

            AFTER:  G1 X... Y... F100  (multiple linear segments)
        """
        config = self._get_full_machine_config()
        config["processing"]["split_arcs"] = True
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 1.0}),
                Path.Command("G1", {"Z": -5.0, "F": 100.0}),
                Path.Command("G2", {"X": 10.0, "Y": 0.0, "I": 5.0, "J": 0.0, "F": 100.0}),
                Path.Command("G0", {"Z": 20.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g1_lines = [line for line in lines if line.startswith("G1")]
            self.assertGreater(
                len(g1_lines), 1, "Should have multiple G1 commands from arc splitting"
            )

    # ===== 060-069: _expand_spindle_wait tests =====

    def test060_spindle_wait_injects_dwell(self):
        """
        Test that _expand_spindle_wait injects G4 pause after M3/M4 spindle start.

        Expected when spindle_wait=2.5:
            BEFORE: M3 S1000
                    G0 X10 Y20

            AFTER:  M3 S1000
                    G4 P2.5
                    G0 X10 Y20
        """
        config = self._get_full_machine_config()
        config["machine"]["toolheads"][0]["toolhead_wait"] = 2.5
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("M3", {"S": 1000.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
                Path.Command("G1", {"Z": -5.0, "F": 100.0}),
                Path.Command("M4", {"S": 1500.0}),
                Path.Command("G1", {"X": 20.0, "Y": 30.0, "F": 100.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g4_lines = [line for line in lines if line.startswith("G4")]
            self.assertGreaterEqual(
                len(g4_lines), 2, "Should have at least 2 G4 commands (after M3 and M4)"
            )

            for g4_line in g4_lines:
                self.assertIn("P2.5", g4_line, f"G4 command should have P2.5 parameter: {g4_line}")

            # Verify G4 appears immediately after M3 and M4
            m3_idx = next((i for i, l in enumerate(lines) if l.startswith("M3")), None)
            m4_idx = next((i for i, l in enumerate(lines) if l.startswith("M4")), None)
            g4_indices = [i for i, l in enumerate(lines) if l.startswith("G4")]

            if m3_idx is not None:
                self.assertIn(m3_idx + 1, g4_indices, "G4 should appear immediately after M3")
            if m4_idx is not None:
                self.assertIn(m4_idx + 1, g4_indices, "G4 should appear immediately after M4")

    def test061_spindle_wait_zero_no_dwell(self):
        """
        Test that no G4 is injected when spindle_wait is 0.

        Expected:
            M3 S1000
            G0 X10 Y20   (no G4 between)
        """
        config = self._get_full_machine_config()
        config["machine"]["toolheads"][0]["toolhead_wait"] = 0.0
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("M3", {"S": 1000.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g4_lines = [line for line in lines if line.startswith("G4")]
            self.assertEqual(len(g4_lines), 0, "Should have no G4 commands when spindle_wait is 0")

    # ===== 070-079: _expand_coolant_delay tests =====

    def test070_coolant_delay_injects_dwell(self):
        """
        Test that _expand_coolant_delay injects G4 pause after coolant on commands.

        Expected when coolant_delay=1.5:
            BEFORE: M8
                    G1 X10 F100

            AFTER:  M8
                    G4 P1.5
                    G1 X10 F100
        """
        config = self._get_full_machine_config()
        config["machine"]["toolheads"][0]["coolant_delay"] = 1.5
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("M8"),
                Path.Command("G1", {"X": 10.0, "F": 100.0}),
                Path.Command("M7"),
                Path.Command("G1", {"X": 20.0, "F": 100.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g4_lines = [line for line in lines if line.startswith("G4")]
            self.assertGreater(len(g4_lines), 0, "Should have G4 pause after coolant on command")

            for g4_line in g4_lines:
                self.assertIn("P1.5", g4_line, f"G4 should have P1.5 parameter: {g4_line}")

    # ===== 080-089: _expand_translate_rapids tests =====

    def test080_translate_rapid_moves(self):
        """
        Test that _expand_translate_rapids converts G0 to G1 when enabled.

        Expected when translate_rapid_moves=True:
            BEFORE: G0 X10 Y10
                    G1 X20 Y10 F100
                    G0 Z5

            AFTER:  G1 X10 Y10
                    G1 X20 Y10 F100
                    G1 Z5
        """
        config = self._get_full_machine_config()
        config["processing"]["translate_rapid_moves"] = True
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                Path.Command("G0", {"X": 10.0, "Y": 10.0}),
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "F": 100.0}),
                Path.Command("G0", {"Z": 10.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [
                line.strip()
                for line in gcode.split("\n")
                if line.strip() and not line.strip().startswith("(")
            ]

            g0_count = sum(1 for line in lines if line.startswith("G0"))
            g1_count = sum(1 for line in lines if line.startswith("G1"))

            self.assertEqual(
                g0_count, 0, "Should have no G0 commands when rapid move translation is enabled"
            )
            self.assertGreaterEqual(
                g1_count, 4, f"Should have at least 4 G1 commands, found {g1_count}"
            )

    def test080_translate_no_engagement(self):
        """
        Test that _expand_translate_rapids converts G0 to G1
        when TRANSLATE_NO_ENGAGEMENT_FEED && ANNOT_NO_ENGAGEMENT_FEED
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)

        # Do G0->G1
        machine.postprocessor_properties["translate_no_engagement_feed"] = True
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),  # not translated
                Path.Command(
                    "G0",
                    {"X": 10.0, "Y": 10.0, "F": 100.0},  # should replace F
                    {Constants.ANNOT_NO_ENGAGEMENT_FEED: "500"},
                ),  # translated
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "F": 100.0}),
            ]
        ):
            results = self._run_export2(machine)[0][1]
            _, interested = results.split("(preoperation)\n")
            interested, _ = interested.split("(postoperation)")
            expected = """G0 X0.000 Y0.000 Z5.000
G1 X10.000 Y10.000 F30000.000
G1 X20.000 Y10.000 F6000.000
"""

            self.assertEqual(expected, interested)

        # Don't G0->G1
        machine.postprocessor_properties["translate_no_engagement_feed"] = False
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                # not translated, and F is dropped ("f_for_rapid_moves")
                Path.Command(
                    "G0",
                    {"X": 10.0, "Y": 10.0, "F": 500.0},
                    {Constants.ANNOT_NO_ENGAGEMENT_FEED: "True"},
                ),  # not translated
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "F": 100.0}),
            ]
        ):
            results = self._run_export2(machine)[0][1]
            _, interested = results.split("(preoperation)\n")
            interested, _ = interested.split("(postoperation)")
            expected = """G0 X0.000 Y0.000 Z5.000
G0 X10.000 Y10.000
G1 X20.000 Y10.000 F6000.000
"""
            self.assertEqual(interested, expected)

    # ===== 090-099: _expand_xy_before_z tests =====

    def _xy_before_z_moves(self, commands, enabled=True, **processing):
        """Post the commands as the operation path and return its moves, words without F."""
        config = self._get_full_machine_config()
        config["processing"]["xy_before_z_after_tool_change"] = enabled
        config["processing"].update(processing)
        machine = Machine.from_dict(config)

        with self._modify_operation_path([Path.Command("M6", {"T": 1})] + commands):
            gcode = self._get_all_gcode(self._run_export2(machine))

        lines = gcode.split("\n")
        start = next(i for i, line in enumerate(lines) if line.startswith("M6"))
        return [
            " ".join(word for word in line.split() if not word.startswith("F"))
            for line in lines[start:]
            if line.startswith(("G0", "G1"))
        ]

    def test090_xy_before_z_after_tool_change(self):
        """A rapid with XY and Z after a tool change is split into XY, then Z."""
        moves = self._xy_before_z_moves(
            [
                Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
                Path.Command("G1", {"X": 20.0, "Y": 30.0, "Z": -5.0, "F": 100.0}),
            ]
        )
        self.assertEqual(
            moves,
            ["G0 X10.000 Y20.000", "G0 Z5.000", "G1 X20.000 Y30.000 Z-5.000"],
        )

    def test091_xy_before_z_holds_z_rapids(self):
        """Z rapids before the first XY rapid go after it; later moves keep their order.
        A Z rapid going up from a held one keeps the order."""
        moves = self._xy_before_z_moves(
            [
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"Z": 10.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
                Path.Command("G1", {"Z": -1.0, "F": 100.0}),
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"X": 30.0, "Y": 40.0}),
            ]
        )
        self.assertEqual(
            moves,
            [
                "G0 X10.000 Y20.000",
                "G0 Z15.000",
                "G0 Z10.000",
                "G0 Z5.000",
                "G1 Z-1.000",
                "G0 Z15.000",
                "G0 X30.000 Y40.000",
            ],
        )

        z5 = Path.Command("G0", {"Z": 5.0})
        for up in (
            [Path.Command("G0", {"Z": 30.0}), Path.Command("G0", {"X": 200.0, "Y": 50.0})],
            [Path.Command("G0", {"X": 1.0, "Z": 30.0})],
        ):
            with self.subTest(up=up):
                self._assert_xy_before_z_kept([z5, *up])

    def test092_xy_before_z_feed_move_first(self):
        """A feed move before any XY rapid leaves the order as it was."""
        commands = [
            Path.Command("G0", {"Z": 15.0}),
            Path.Command("G1", {"X": 10.0, "Y": 20.0, "Z": 5.0, "F": 100.0}),
            Path.Command("G0", {"X": 30.0, "Y": 40.0}),
        ]
        self.assertEqual(
            self._xy_before_z_moves(commands),
            ["G0 Z15.000", "G1 X10.000 Y20.000 Z5.000", "G0 X30.000 Y40.000"],
        )
        for feed in (
            Path.Command("G2", {"I": 5.0, "J": 0.0, "F": 300.0}),
            Path.Command("G1", {"A": 90.0, "F": 300.0}),
        ):
            with self.subTest(feed=feed):
                commands = [
                    Path.Command("G0", {"Z": 15.0}),
                    feed,
                    Path.Command("G0", {"X": 10.0, "Y": 20.0}),
                ]
                self._assert_xy_before_z_kept(commands)

    def test093_xy_before_z_disabled(self):
        """With the option off, the moves stay in their order."""
        commands = [
            Path.Command("G0", {"Z": 15.0}),
            Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
        ]
        self.assertEqual(
            self._xy_before_z_moves(commands, enabled=False),
            ["G0 Z15.000", "G0 X10.000 Y20.000 Z5.000"],
        )

    def _xy_before_z_run(self, *sections, blocks=None, output=None, tlo=None, **processing):
        """Run _expand_xy_before_z on the sections, each a list of items. tlo replaces
        the post's tool length offset commands, or its hook when it is callable."""
        config = self._get_full_machine_config()
        config["processing"]["xy_before_z_after_tool_change"] = True
        config["processing"].update(processing)
        config["postprocessor"]["properties"].update(blocks or {})
        config["output"].update(output or {})
        post = self._create_postprocessor(Machine.from_dict(config))
        if tlo is not None:
            post._expand_tool_length_offset_post_command = (
                tlo if callable(tlo) else lambda item, command: tlo
            )
        post._expand_xy_before_z([(f"section{i}", items) for i, items in enumerate(sections)])

    @staticmethod
    def _xy_before_z_item(item_type, commands=None, text=None, tool_number=None):
        return PostList.Postable(
            item_type=item_type,
            label=item_type,
            path=None if text is not None else Path.Path(commands),
            source=None,
            data={"str": text} if text is not None else {"tool_number": tool_number},
        )

    def _xy_before_z_expanded(self, commands, before_op=(), blocks=None, **processing):
        """Run _expand_xy_before_z on a change to T1, the items in before_op, then an
        operation with the commands; return the operation's commands."""
        op_item = self._xy_before_z_item("operation", commands)
        tc_item = self._xy_before_z_item("tool_controller", [Path.Command("M6", {"T": 1})], None, 1)
        items = [tc_item, *before_op, op_item]
        self._xy_before_z_run(items, blocks=blocks, **processing)
        return items[-1].path.Commands

    @staticmethod
    def _words(commands):
        return [(cmd.Name, cmd.Parameters) for cmd in commands]

    def _assert_xy_before_z_kept(self, commands, before_op=(), blocks=None, **processing):
        result = self._xy_before_z_expanded(commands, before_op, blocks, **processing)
        self.assertEqual(self._words(result), self._words(commands))

    def test094_xy_before_z_translate_rapids(self):
        """Rapids translated to G1 are still put in order."""
        moves = self._xy_before_z_moves(
            [
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
            ],
            translate_rapid_moves=True,
        )
        self.assertEqual(moves, ["G1 X10.000 Y20.000", "G1 Z15.000", "G1 Z5.000"])

    def test095_xy_before_z_items_before_op(self):
        """Items between the tool change and the operation that do not move the tool down
        are passed by; a text block that could move it keeps the order."""
        item = self._xy_before_z_item
        commands = [Path.Command("G0", {"Z": 15.0}), Path.Command("G0", {"X": 10.0, "Y": 20.0})]
        for before in (
            item("rotation", [Path.Command("G0", {"A": 0.0, "B": 0.0})]),
            item("fixture", [Path.Command("G54")]),
            item("command", [Path.Command("G43", {"H": 1.0})]),
            item("command", [Path.Command("T2")]),
            item("str", text="(posttoolchange)\nM8 ; coolant"),
            item("str", text="G53 G0 Z0"),
        ):
            with self.subTest(before=before.label, data=before.data.get("str")):
                self.assertEqual(
                    self._words(self._xy_before_z_expanded(commands, [before])),
                    [("G0", {"X": 10.0, "Y": 20.0}), ("G0", {"Z": 15.0})],
                )
        for text in ("G0 Z5", "G53 G0 Z-10", "M0", "G0 Z[#5422 + 10]", "G68.2 X0 Y0 Z0 I30 J0 K0"):
            with self.subTest(text=text):
                self._assert_xy_before_z_kept(commands, [item("str", text=text)])

        # Blocks the post adds after this step
        for key, before in (
            ("post_tool_change", []),
            ("tool_return", []),
            ("post_fixture_change", [item("fixture", [Path.Command("G54")])]),
            ("post_operation", [item("operation", [Path.Command("(no moves)")])]),
        ):
            with self.subTest(block=key):
                self._assert_xy_before_z_kept(commands, before, {key: "G38.2 Z-100"})

        # The tool length offset the post puts after each M6
        tlo_on = {"output_tool_length_offset": True}
        self.assertEqual(
            self._words(self._xy_before_z_expanded(commands, output=tlo_on)),
            [("G0", {"X": 10.0, "Y": 20.0}), ("G0", {"Z": 15.0})],
        )
        macro = [
            Path.Command("", {}, {Constants.ANNOT_AS_IS: "G91 G0 G43 Z-[#5] H1"}),
            Path.Command("", {}, {Constants.ANNOT_AS_IS: "G90"}),
        ]
        self._assert_xy_before_z_kept(commands, output=tlo_on, tlo=macro)

        # The post's hook gets the real tool controller and its M6
        def tlo_from_item(item, command):
            self.assertEqual(item.item_type, "tool_controller")
            return [Path.Command("G43", {"H": item.data["tool_number"]})]

        self.assertEqual(
            self._words(self._xy_before_z_expanded(commands, output=tlo_on, tlo=tlo_from_item)),
            [("G0", {"X": 10.0, "Y": 20.0}), ("G0", {"Z": 15.0})],
        )

    def test096_xy_before_z_commands_between(self):
        """Held Z rapids move past a dwell, spindle or coolant start and modes that do not
        change where a Z rapid goes; past anything else they keep their order."""
        xy = Path.Command("G0", {"X": 10.0, "Y": 0.0})
        for between in (
            Path.Command("G90"),
            Path.Command("G98"),
            Path.Command("M3", {"S": 1000.0}),
            Path.Command("M8"),
            Path.Command("G4", {"P": 1.0}),
            Path.Command("T2"),
        ):
            with self.subTest(between=between):
                result = self._xy_before_z_expanded(
                    [Path.Command("(comment)"), Path.Command("G0", {"Z": 15.0}), between, xy]
                )
                self.assertEqual(
                    self._words(result),
                    self._words([Path.Command("(comment)"), between, xy]) + [("G0", {"Z": 15.0})],
                )
        for between in (
            Path.Command("G91"),
            Path.Command("G55"),
            Path.Command("G20"),
            Path.Command("G43", {"H": 2.0}),
            Path.Command("G28"),
            Path.Command("G38.2", {"Z": -10.0}),
            Path.Command("M5"),
        ):
            with self.subTest(between=between):
                self._assert_xy_before_z_kept([Path.Command("G0", {"Z": 15.0}), between, xy])

        # Before any Z is held, a mode change is passed by
        result = self._xy_before_z_expanded(
            [Path.Command("G43", {"H": 1.0}), Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 10.0})]
        )
        self.assertEqual(
            self._words(result),
            [("G43", {"H": 1.0}), ("G0", {"X": 0.0, "Y": 0.0}), ("G0", {"Z": 10.0})],
        )
        # but not G49, which can move Z on a control that applies offsets with motion
        self._assert_xy_before_z_kept([Path.Command("G49"), Path.Command("G0", {"Z": 15.0}), xy])

    def test097_xy_before_z_rotary_moves_with_xy(self):
        """Rotary words move at the safe height: with the XY rapid, or split off a Z rapid."""
        z15 = ("G0", {"Z": 15.0})
        xy = ("G0", {"X": 10.0, "Y": 20.0})
        cases = (
            (
                [
                    Path.Command("G0", {"Z": 15.0}),
                    Path.Command("G0", {"X": 10.0, "Y": 20.0, "A": 90.0}),
                ],
                [("G0", {"X": 10.0, "Y": 20.0, "A": 90.0}), z15],
            ),
            (
                [
                    Path.Command("G0", {"Z": 15.0, "A": 90.0}),
                    Path.Command("G0", {"X": 10.0, "Y": 20.0}),
                ],
                [("G0", {"A": 90.0}), xy, z15],
            ),
            (
                [
                    Path.Command("G0", {"Z": 15.0}),
                    Path.Command("G0", {"A": 90.0}),
                    Path.Command("G0", {"X": 10.0, "Y": 20.0}),
                ],
                [("G0", {"A": 90.0}), xy, z15],
            ),
            (
                [
                    Path.Command("G0", {"Z": 15.0}),
                    Path.Command("G0", {"A": 90.0}),
                    Path.Command("G1", {"Z": -1.0, "F": 100.0}),
                ],
                [("G0", {"A": 90.0}), z15, ("G1", {"Z": -1.0, "F": 100.0})],
            ),
        )
        for commands, expected in cases:
            with self.subTest(commands=commands):
                self.assertEqual(self._words(self._xy_before_z_expanded(commands)), expected)

        # A pre- or post-rotary block that could move the machine goes with each rapid
        # with A, B or C: such a rapid ends the reordering, even with no Z held yet
        blocks = {"pre_rotary_move": "G53 G0 Z-10"}
        for commands, expected in cases:
            with self.subTest(commands=commands, blocks=blocks):
                self._assert_xy_before_z_kept(commands, blocks=blocks)
            # A retract to the top of Z goes up only
            with self.subTest(commands=commands, blocks="G53 G0 Z0"):
                result = self._xy_before_z_expanded(
                    commands, blocks={"pre_rotary_move": "G53 G0 Z0"}
                )
                self.assertEqual(self._words(result), expected)
        self._assert_xy_before_z_kept(
            [
                Path.Command("G0", {"A": 90.0}),
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
            ],
            blocks=blocks,
        )

        # A held Z only crosses rotary blocks that leave where a Z rapid goes alone
        blocks = {"post_rotary_move": "G55"}
        self._assert_xy_before_z_kept(
            [
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"A": 90.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
            ],
            blocks=blocks,
        )
        result = self._xy_before_z_expanded(
            [
                Path.Command("G0", {"A": 90.0}),
                Path.Command("G0", {"Z": 15.0}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
            ],
            blocks=blocks,
        )
        self.assertEqual(self._words(result), [("G0", {"A": 90.0}), xy, z15])

    def test098_xy_before_z_split_keeps_words(self):
        """Both halves of a split rapid keep the feed and the annotations."""
        annotations = {Constants.ANNOT_NO_COLLAPSE_G0: True}
        params = {"X": 10.0, "Y": 20.0, "Z": 5.0, "A": 30.0, "F": 3000.0}
        result = self._xy_before_z_expanded([Path.Command("G0", params, annotations)])
        self.assertEqual(
            self._words(result),
            [
                ("G0", {"X": 10.0, "Y": 20.0, "A": 30.0, "F": 3000.0}),
                ("G0", {"Z": 5.0, "F": 3000.0}),
            ],
        )
        for cmd in result:
            self.assertTrue(cmd.Annotations.get(Constants.ANNOT_NO_COLLAPSE_G0))

        # U and V go with X and Y; W runs along Z, so a rapid with W keeps its order
        result = self._xy_before_z_expanded(
            [Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0, "U": 3.0})]
        )
        self.assertEqual(
            self._words(result),
            [("G0", {"X": 10.0, "Y": 20.0, "U": 3.0}), ("G0", {"Z": 5.0})],
        )
        for commands in (
            [Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0, "W": -40.0})],
            [Path.Command("G0", {"Z": 15.0}), Path.Command("G0", {"W": -40.0})],
        ):
            with self.subTest(commands=commands):
                self._assert_xy_before_z_kept(commands)

    def test099_xy_before_z_which_tool_changes(self):
        """Only an M6 that may change the tool counts: a new tool, an M6 with no tool
        number, and the first M6 of each output file. The same tool again, a tool change
        under G91, and tool changes that are not output keep the order."""
        item = self._xy_before_z_item
        z_then_xy = [Path.Command("G0", {"Z": 30.0}), Path.Command("G0", {"X": 200.0, "Y": 50.0})]
        xy_then_z = [("G0", {"X": 200.0, "Y": 50.0}), ("G0", {"Z": 30.0})]

        def tc(number):
            return item("tool_controller", [Path.Command("M6", {"T": number})], None, number)

        def op(commands):
            return item("operation", list(commands))

        first_op = [Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0})]
        bare_m6 = op([Path.Command("M6")])
        cases = (
            ("same tool, spindle change only", [[tc(1), op(first_op), tc(1)]], False),
            ("new tool", [[tc(1), op(first_op), tc(2)]], True),
            (
                "same tool, M6 in the path",
                [[tc(1), op([*first_op, Path.Command("M6", {"T": 1})])]],
                False,
            ),
            (
                "M6 with no tool number, T1 selected",
                [[tc(1), op([*first_op, Path.Command("M6")])]],
                False,
            ),
            ("M6 with no tool number, first in the file", [[op([Path.Command("M6")])]], True),
            (
                "M6 for the tool prepped, already in the spindle",
                [[tc(1), op([*first_op, Path.Command("T1"), Path.Command("M6")])]],
                False,
            ),
            ("G91 before the tool change", [[op([Path.Command("G91")]), tc(1)]], False),
            ("first M6 of the next file", [[tc(1), op(first_op)], [tc(1)]], True),
            (
                "next file without a tool change",
                [[tc(1), op([Path.Command("(empty)")])], []],
                False,
            ),
            (
                "tool changed in a text block, then back",
                [[tc(1), op(first_op), item("str", text="T2 M6"), tc(1)]],
                True,
            ),
            (
                "M6 with no tool number, T1 selected in a text block",
                [[tc(1), op([*first_op, Path.Command("T2")]), item("str", text="T1"), bare_m6]],
                False,
            ),
            (
                "M6 with no tool number, T2 selected in a text block",
                [[tc(1), op(first_op), item("str", text="T2"), bare_m6]],
                True,
            ),
        )
        for name, sections, reordered in cases:
            with self.subTest(name):
                sections[-1].append(op(z_then_xy))
                self._xy_before_z_run(*sections)
                self.assertEqual(
                    self._words(sections[-1][-1].path.Commands),
                    xy_then_z if reordered else self._words(z_then_xy),
                )

        with self.subTest("G91 before the tool change, G90 after it"):
            sections = [[op([Path.Command("G91")]), tc(1), op(z_then_xy)]]
            self._xy_before_z_run(*sections, blocks={"post_tool_change": "G90"})
            self.assertEqual(self._words(sections[0][-1].path.Commands), xy_then_z)

        with self.subTest("tool controller path that moves after the M6"):
            sections = [
                [
                    item(
                        "tool_controller",
                        [Path.Command("M6", {"T": 1}), Path.Command("G0", {"Z": -50.0})],
                        None,
                        1,
                    ),
                    op(z_then_xy),
                ]
            ]
            self._xy_before_z_run(*sections)
            self.assertEqual(self._words(sections[0][-1].path.Commands), self._words(z_then_xy))

        with self.subTest("G91 left by a rotary block"):
            sections = [[tc(1), op([Path.Command("G0", {"A": 90.0})]), tc(2), op(z_then_xy)]]
            self._xy_before_z_run(*sections, blocks={"post_rotary_move": "G91"})
            self.assertEqual(self._words(sections[0][-1].path.Commands), self._words(z_then_xy))

        with self.subTest("same operation under the next fixture"):
            shared = op(z_then_xy)
            items = [
                tc(1),
                item("fixture", [Path.Command("G54")]),
                shared,
                item("fixture", [Path.Command("G55"), Path.Command("G0", {"Z": 10.0})]),
                shared,
            ]
            self._xy_before_z_run(items)
            self.assertEqual(self._words(items[2].path.Commands), xy_then_z)
            self.assertEqual(self._words(items[4].path.Commands), self._words(z_then_xy))

        with self.subTest("tool changes not output"):
            self._assert_xy_before_z_kept(z_then_xy, tool_change_format="no_tool_change")

        with self.subTest("a block of the post keeps the order, said once"):
            sections = [[tc(1), op(z_then_xy), tc(2), op(z_then_xy)]]
            with mock.patch.object(Path.Log, "warning") as warning:
                self._xy_before_z_run(*sections, blocks={"tool_return": "M5\nM25\nG49 H0"})
            self.assertEqual(self._words(sections[0][-1].path.Commands), self._words(z_then_xy))
            said = [c.args[0] for c in warning.call_args_list if "XY Before Z" in c.args[0]]
            self.assertEqual(len(said), 1)
            self.assertIn("'M5 M25 G49 H0'", said[0])

    # ===== 100-109: _expand_bcnc_commands tests =====

    def test100_bcnc_comments_enabled(self):
        """
        Test that _expand_bcnc_commands injects bCNC block annotations when enabled.

        Expected when output_bcnc_comments=True:
            (Block-name: TestProfile)
            (Block-expand: 0)
            (Block-enable: 1)
            G0 X0 Y0 Z5
            ...
            (Block-name: post_amble)
            (Block-expand: 0)
            (Block-enable: 1)
        """
        machine = self._create_machine(output_bcnc_comments=True, output_header=True)

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)

        self.assertIn("(Block-name:", gcode, "Should contain bCNC block name comments")
        self.assertIn("(Block-expand: 0)", gcode, "Should contain bCNC block expand comments")
        self.assertIn("(Block-enable: 1)", gcode, "Should contain bCNC block enable comments")
        self.assertIn("(Block-name: post_amble)", gcode, "Should contain bCNC postamble block")

    def test101_bcnc_comments_disabled(self):
        """
        Test that _expand_bcnc_commands removes bCNC annotations when disabled.

        Expected when output_bcnc_comments=False:
            No (Block-name:, (Block-expand:, or (Block-enable: lines.
        """
        machine = self._create_machine(output_bcnc_comments=False, output_header=True)

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)

        self.assertNotIn("(Block-name:", gcode, "Should not contain bCNC block name comments")
        self.assertNotIn("(Block-expand: 0)", gcode, "Should not contain bCNC expand comments")
        self.assertNotIn("(Block-enable: 1)", gcode, "Should not contain bCNC enable comments")

    def test102_bcnc_with_regular_comments_disabled(self):
        """
        Test that bCNC comments appear even when regular comments are disabled.

        bCNC block annotations are structural, not user comments, so they should
        be output regardless of the comments.enabled setting.
        """
        machine = self._create_machine(
            output_bcnc_comments=True, comments_enabled=False, output_header=False
        )

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)

        self.assertIn(
            "(Block-name:", gcode, "bCNC blocks should appear even when comments disabled"
        )
        self.assertIn("(Block-name: post_amble)", gcode, "bCNC postamble should appear")

    def test103_bcnc_block_structure(self):
        """
        Test that each bCNC block has the correct 3-line structure:
            (Block-name: <label>)
            (Block-expand: 0)
            (Block-enable: 1)
        """
        machine = self._create_machine(output_bcnc_comments=True, comments_enabled=True)

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)
        lines = gcode.split("\n")

        for i, line in enumerate(lines):
            if line.startswith("(Block-name:") and i + 2 < len(lines):
                self.assertEqual(
                    lines[i + 1], "(Block-expand: 0)", "Block should be followed by expand: 0"
                )
                self.assertEqual(
                    lines[i + 2], "(Block-enable: 1)", "Block should be followed by enable: 1"
                )

    def test104_bcnc_block_position(self):
        """
        Test that the bCNC block headers are in the correct position:
            - each operation has a block header before its first move
            - the post_amble block header is before the postamble lines
        """
        machine = self._create_machine(output_bcnc_comments=True, comments_enabled=False)
        machine.postprocessor_properties["postamble"] = "M2"

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)
        lines = gcode.split("\n")

        names = [l for l in lines if l.startswith("(Block-name:")]
        self.assertGreater(len(names), 1, "Each operation should have a bCNC block header")
        self.assertEqual(names[-1], "(Block-name: post_amble)")
        self.assertEqual(names.count("(Block-name: post_amble)"), 1)

        first_move = next(i for i, l in enumerate(lines) if l.startswith(("G0", "G1")))
        self.assertLess(
            lines.index(names[0]), first_move, "Operation block header should precede its moves"
        )

        post_amble = lines.index("(Block-name: post_amble)")
        last_m2 = len(lines) - 1 - lines[::-1].index("M2")
        self.assertLess(post_amble, last_m2, "post_amble block should precede the postamble")

    def _bcnc_block_layout(self, sublist):
        """The bCNC block names of a section, each with the labels of the items in the block."""
        layout = []
        for item in sublist:
            if item.label == "Post: bCNC block":
                layout.append((item.path.Commands[0].Name, []))
            elif layout:
                layout[-1][1].append(item.label)
        return layout

    def _bcnc_postable(self, item_type, label, command, data=None):
        return PostList.Postable(
            item_type=item_type,
            label=label,
            path=Path.Path([Path.Command(command)]),
            source=None,
            data=data or {},
        )

    def test105_bcnc_tool_change_and_fixture_blocks(self):
        """
        Test that a tool change and a Job fixture each have their own bCNC block.

        If the tool change of Op2 is in the block of Op1, then a disabled Op1
        block makes Op2 run with the tool of Op1.
        """
        post = self._create_postprocessor(self._create_machine(output_bcnc_comments=True))
        postables = [
            (
                "allitems",
                [
                    self._bcnc_postable("fixture", "Fixture", "G54"),
                    self._bcnc_postable("tool_controller", "T1", "M6 T1"),
                    self._bcnc_postable("operation", "Op1", "G0 X1"),
                    self._bcnc_postable("tool_controller", "T2", "M6 T2"),
                    self._bcnc_postable("operation", "Op2", "G0 X2"),
                ],
            )
        ]

        result = post._expand_bcnc_commands(postables)

        self.assertEqual(
            self._bcnc_block_layout(result[0][1]),
            [
                ("(Block-name: Fixture)", ["Fixture"]),
                ("(Block-name: T1)", ["T1"]),
                ("(Block-name: Op1)", ["Op1"]),
                ("(Block-name: T2)", ["T2"]),
                ("(Block-name: Op2)", ["Op2"]),
            ],
        )

    def test106_bcnc_operation_setup_in_operation_block(self):
        """
        Test that the fixture selection and the pose change of a work plane
        are in the bCNC block of their operation, not in the previous block.
        """
        post = self._create_postprocessor(self._create_machine(output_bcnc_comments=True))
        setup = {Constants.DATA_OPERATION_SETUP: True}
        postables = [
            (
                "allitems",
                [
                    self._bcnc_postable("operation", "Op1", "G0 X1"),
                    self._bcnc_postable("fixture", "Fixture", "G55", dict(setup)),
                    self._bcnc_postable("rotation", "Rotary positioning", "G0 A90", dict(setup)),
                    self._bcnc_postable("operation", "Op2", "G0 X2"),
                ],
            )
        ]

        result = post._expand_bcnc_commands(postables)

        self.assertEqual(
            self._bcnc_block_layout(result[0][1]),
            [
                ("(Block-name: Op1)", ["Op1"]),
                ("(Block-name: Op2)", ["Fixture", "Rotary positioning", "Op2"]),
            ],
        )

    def test107_bcnc_block_sequence(self):
        """
        Test the bCNC block sequence of a complete Job: the Header block,
        the fixture block, the operation block, post_amble.
        The pre-item lines are after the header of their block.
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)
        machine.output.comments.output_bcnc_comments = True

        results = self._run_export2(machine)
        lines = self._get_first_section_gcode(results).split("\n")

        names = [l for l in lines if l.startswith("(Block-name:")]
        self.assertEqual(names[0], "(Block-name: Header)")
        self.assertEqual(names[-2], "(Block-name: TestProfile)")
        self.assertEqual(names[-1], "(Block-name: post_amble)")
        self.assertIn("(Block-name: Fixture)", names)
        self.assertEqual(len(names), len(set(names)), "Each block name occurs one time")

        self.assertLess(lines.index("(Block-name: Header)"), lines.index("(preamble)"))
        self.assertLess(lines.index("(Block-name: Fixture)"), lines.index("(prefixture)"))
        self.assertLess(lines.index("(Block-name: TestProfile)"), lines.index("(preoperation)"))
        # The pose change of the operation is in the block of the operation
        self.assertLess(lines.index("(Block-name: TestProfile)"), lines.index("(prerotary)"))

    # ===== 110-119: _expand_tool_change tests =====

    def test110_tool_length_offset_enabled(self):
        """
        Test that _expand_tool_change adds G43 after M6 in a tool controller path.

        G43 (tool length offset) must be injected immediately after M6 in the tool
        controller postable's path.  M6 belongs in the tool_controller postable — not
        in operation paths — so the test builds a postlist directly rather than using
        the full export2 pipeline.

        Given:  A tool_controller postable whose path is [M6 T1]
                followed by an operation postable [G0 ...]
        When:   _expand_tool_change is called with output_tool_length_offset=True
        Then:   The tool_controller path becomes [M6 T1, G43 H1]

        Example:
            BEFORE TC path:  M6 T1
            AFTER TC path:   M6 T1
                             G43 H1
        """
        config = self._get_full_machine_config()
        config["output"]["output_tool_length_offset"] = True
        machine = Machine.from_dict(config)
        post = self._create_postprocessor(machine)

        tc_item = PostList.Postable(
            item_type="tool_controller",
            label="6mm Endmill",
            path=Path.Path([Path.Command("M6", {"T": 1})]),
            source=None,
            data={"tool_number": 1},
        )
        op_item = PostList.Postable(
            item_type="operation",
            label="TestProfile",
            path=Path.Path(
                [
                    Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
                    Path.Command("G1", {"X": 20.0, "Y": 30.0, "Z": -5.0, "F": 100.0}),
                ]
            ),
            source=None,
            data={},
        )
        postables = [("allitems", [tc_item, op_item])]

        post._expand_tool_change(postables)

        tc_commands = [cmd.Name for cmd in tc_item.path.Commands]
        self.assertIn("G43", tc_commands, "G43 should be injected into TC path after M6")

        m6_idx = tc_commands.index("M6")
        g43_cmd = tc_item.path.Commands[m6_idx + 2]
        self.assertEqual(
            g43_cmd.Name, "G43", "G43 must immediately follow M6\n(posttoolchange) in TC path"
        )
        self.assertIn("H", g43_cmd.Parameters, "G43 should carry an H (tool number) parameter")
        self.assertEqual(g43_cmd.Parameters["H"], 1, "G43 H value must match the T number in M6")

    def test111_tool_length_offset_disabled(self):
        """
        Test that no G43 commands appear when tool length offset is disabled.

        When output_tool_length_offset=False, M6 in the operation path should
        NOT be followed by G43.

        Expected:
            BEFORE: M6 T1
                    G0 X10 Y20 Z5

            AFTER:  M6 T1
                    G0 X10 Y20 Z5
                    (no G43)
        """
        config = self._get_full_machine_config()
        config["output"]["output_tool_length_offset"] = False
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("M6", {"T": 1}),
                Path.Command("G0", {"X": 10.0, "Y": 20.0, "Z": 5.0}),
                Path.Command("G1", {"X": 20.0, "Y": 30.0, "Z": -5.0, "F": 100.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            g43_lines = [line for line in lines if line.startswith("G43")]
            self.assertEqual(
                len(g43_lines), 0, "Should have no G43 commands when tool length offset is disabled"
            )

    # ===== 120-139: Output formatting tests =====

    def test120_line_numbers_exclude_header(self):
        """
        Test that line numbers are applied to G-code body but not header comments.

        Expected:
            (Machine: TestMachine)     <- no line number
            N100 G21                   <- numbered
            N110 G0 X0 Y0 Z5          <- numbered
        """
        machine = self._create_machine(
            output_header=True,
            comments_enabled=False,
            line_numbers=True,
            line_number_start=100,
            line_increment=10,
        )

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)
        lines = gcode.split("\n")

        for line in lines:
            if line.strip().startswith("("):
                self.assertFalse(
                    line.strip().startswith("N"),
                    f"Header comment should not have line number: {line}",
                )

        numbered_lines = [line for line in lines if line.strip().startswith("N")]
        self.assertGreater(
            len(numbered_lines), 0, f"G-code lines should have line numbers in---\n{gcode}\n--"
        )
        self.assertTrue(
            numbered_lines[0].strip().startswith("N100"),
            f"First line number should be N100, got: {numbered_lines[0].strip()}",
        )

    def test121_line_numbers_start_and_increment(self):
        """
        Test that line_number_start and line_increment are respected.

        Expected with start=50, increment=5:
            N50 ...
            N55 ...
            N60 ...
        """
        machine = self._create_machine(line_numbers=True, line_number_start=50, line_increment=5)

        results = self._run_export2(machine)
        gcode = self._get_first_section_gcode(results)
        numbered_lines = [
            line.strip() for line in gcode.split("\n") if line.strip().startswith("N")
        ]

        self.assertGreaterEqual(len(numbered_lines), 2, "Should have at least 2 numbered lines")
        self.assertTrue(
            numbered_lines[0].startswith("N50"),
            f"First line should be N50, got: {numbered_lines[0]}",
        )
        self.assertTrue(
            numbered_lines[1].startswith("N55"),
            f"Second line should be N55, got: {numbered_lines[1]}",
        )

    def test122_precision_from_config(self):
        """
        Test that axis_precision and feed_precision control decimal places.

        Expected with axis_precision=4, feed_precision=1:
            G0 X10.1235 Y20.9876 Z5.5000
            G1 X100.1235 ... F6007.4
        """
        machine = self._create_machine(axis_precision=4, feed_precision=1, line_numbers=False)

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.12345, "Y": 20.98765, "Z": 5.5}),
                Path.Command("G1", {"X": 100.123456, "Y": 0.0, "Z": -5.0, "F": 100.123}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)

            self.assertIn("X10.1235", gcode, "X should have 4 decimal places (rounded)")
            self.assertIn("Y20.9876", gcode, "Y should have 4 decimal places (rounded)")
            self.assertIn("Z5.5000", gcode, "Z should have 4 decimal places")
            self.assertIn(
                "F6007.4", gcode, f"Feed should have 1 decimal place in the G1 F value\n{gcode}"
            )

    def test123_spindle_decimals(self):
        """
        Test that spindle_decimals controls decimal places for spindle speed.

        Expected with spindle_decimals=0:
            M3 S1235   (rounded, no decimals)
        """
        machine = self._create_machine(spindle_decimals=0, output_header=False, line_numbers=False)

        with self._modify_operation_path(
            [
                Path.Command("M3", {"S": 1234.567}),
                Path.Command("G0", {"X": 10.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            self.assertIn(
                "S1235",
                gcode,
                f"Should have 0 decimal places for spindle speed\n---\n{results}\n---",
            )

    def test123b_invalid_precision_falls_back_to_defaults(self):
        """An invalid or missing machine precision gives the PrecisionOptions defaults."""
        from Machine.models.machine import PrecisionOptions

        machine = self._create_machine()
        machine.output.precision.axis = -1
        machine.output.precision.feed = None
        machine.output.precision.spindle = None

        post = self._create_postprocessor(machine)

        defaults = PrecisionOptions()
        self.assertEqual(post.values["AXIS_PRECISION"], defaults.axis)
        self.assertEqual(post.values["FEED_PRECISION"], defaults.feed)
        self.assertEqual(post.values["SPINDLE_DECIMALS"], defaults.spindle)

    def test124_comment_symbol_formatting(self):
        """
        Test that comment_symbol controls comment format.

        Expected with comment_symbol='(':  (Test comment)
        Expected with comment_symbol=';':  ; Test comment
        """
        with self._modify_operation_path(
            [
                Path.Command("(Test comment)"),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        ):
            machine_paren = self._create_machine(
                comment_symbol="(", comments_enabled=True, output_header=False, line_numbers=False
            )
            results1 = self._run_export2(machine_paren)
            gcode1 = self._get_first_section_gcode(results1)
            self.assertIn(
                "(Test comment)", gcode1, "Comments should use parentheses when comment_symbol='('"
            )

            machine_semi = self._create_machine(
                comment_symbol=";", comments_enabled=True, output_header=False, line_numbers=False
            )
            results2 = self._run_export2(machine_semi)
            gcode2 = self._get_first_section_gcode(results2)
            self.assertIn(
                "; Test comment", gcode2, "Comments should use semicolon when comment_symbol=';'"
            )

    def test125_command_space_option(self):
        """
        Test that command_space controls spacing between command and parameters.

        Expected with command_space=" ":  G0 X10.000
        Expected with command_space="":   G0X10.000
        """
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0, "Y": 20.0}),
            ]
        ):
            machine_space = self._create_machine(
                command_space=" ", output_header=False, line_numbers=False
            )
            gcode_space = self._get_first_section_gcode(self._run_export2(machine_space))
            self.assertIn("G0 X", gcode_space, "Should have space between command and parameter")

            machine_no_space = self._create_machine(
                command_space="", output_header=False, line_numbers=False
            )
            gcode_no_space = self._get_first_section_gcode(self._run_export2(machine_no_space))
            self.assertIn(
                "G0X", gcode_no_space, "Should have no space between command and parameter"
            )

    def test126_end_of_line_chars(self):
        """
        Test that end_of_line_chars controls line ending characters.

        Expected with "\\r\\n": CRLF line endings
        Expected with "\\n": LF-only line endings
        """
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0}),
                Path.Command("G1", {"Y": 20.0}),
            ]
        ):
            machine_crlf = self._create_machine(
                end_of_line_chars="\r\n", output_header=False, line_numbers=False
            )
            gcode_crlf = self._get_first_section_gcode(self._run_export2(machine_crlf))
            self.assertIn("\r\n", gcode_crlf, "Should have CRLF line endings")

            machine_lf = self._create_machine(
                end_of_line_chars="\n", output_header=False, line_numbers=False
            )
            gcode_lf = self._get_first_section_gcode(self._run_export2(machine_lf))
            self.assertNotIn("\r", gcode_lf, "Should have LF-only line endings")

    def test127_output_units(self):
        """
        Test that output_units inserts G20 (imperial) or G21 (metric).

        Expected: G21 for metric, G20 for imperial.
        """
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 25.4, "Y": 50.8}),
            ]
        ):
            machine_metric = self._create_machine(
                output_units="metric", output_header=False, line_numbers=False
            )
            gcode_metric = self._get_first_section_gcode(self._run_export2(machine_metric))
            self.assertIn("G21", gcode_metric, "Metric output should contain G21")

            machine_imperial = self._create_machine(
                output_units="imperial", output_header=False, line_numbers=False
            )
            gcode_imperial = self._get_first_section_gcode(self._run_export2(machine_imperial))
            self.assertIn("G20", gcode_imperial, "Imperial output should contain G20")

    def test128_duplicate_parameters_suppressed(self):
        """
        Test that duplicate parameters are suppressed when duplicates.parameters=False.

        Expected:
            BEFORE: G0 X10 Y10 Z5 F60000
                    G1 X20 Y10 Z5 F60000

            AFTER:  G0 X10 Y10 Z5 F60000
                    G1 X20              (Y, Z, F suppressed — unchanged)
        """
        machine = self._create_machine(
            parameters=False, line_numbers=False, comments_enabled=False, output_header=False
        )

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0, "F": 1000.0}),
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "Z": 5.0, "F": 1000.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [
                l.strip() for l in gcode.split("\n") if l.strip() and not l.strip().startswith("(")
            ]

            second_commands = [l for l in lines if "G1" in l and "X20" in l]
            self.assertGreater(len(second_commands), 0, "Should have G1 with X20")
            self.assertNotIn("Y", second_commands[0], "Y should be suppressed (unchanged)")
            self.assertNotIn("Z", second_commands[0], "Z should be suppressed (unchanged)")

    def test129_duplicate_commands_suppressed(self):
        """
        Test that duplicate G-code commands are suppressed when duplicates.commands=False.

        Expected:
            BEFORE: G1 X10 Y10
                    G1 X20 Y10
                    G1 X20 Y20

            AFTER:  G1 X10 Y10
                    X20 Y10      (G1 suppressed — same as previous)
                    X20 Y20
        """
        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                Path.Command("G1", {"X": 10.0, "Y": 10.0, "Z": -5.0, "F": 100.0}),
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "Z": -5.0}),
                Path.Command("G1", {"X": 20.0, "Y": 20.0, "Z": -5.0}),
                Path.Command("G1", {"X": 10.0, "Y": 20.0, "Z": -5.0}),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
            ]
        ):
            machine = self._create_machine(commands=False, parameters=True, duplicates=False)
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [
                l.strip() for l in gcode.split("\n") if l.strip() and not l.strip().startswith("(")
            ]

            g1_count = sum(1 for l in lines if l.startswith("G1"))
            suppressed_count = sum(
                1 for l in lines if l and l[0] in "XYZ" and not l.startswith("G")
            )

            self.assertEqual(
                g1_count,
                1,
                f"Should have only 1 G1 command when duplicates suppressed, found {g1_count}",
            )
            self.assertEqual(
                suppressed_count,
                3,
                f"Should have 3 suppressed G1 moves, found {suppressed_count}, in\n{gcode}",
            )

    def test128b_bare_command_suppressed_when_all_params_duplicate(self):
        """
        Test that a command is fully suppressed when all its parameters are
        duplicates, rather than emitting a bare command name.

        Expected:
            G0 X10 Y10 Z5     <- first move, all params output
            G0 X10 Y10 Z5     <- identical, ALL params suppressed -> entire line dropped
        """
        machine = self._create_machine(
            parameters=False, line_numbers=False, comments_enabled=False, output_header=False
        )

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0}),
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [
                l.strip() for l in gcode.split("\n") if l.strip() and not l.strip().startswith("(")
            ]

            # There should be no bare "G0" line (command with no parameters)
            bare_g0 = [l for l in lines if l == "G0"]
            self.assertEqual(
                len(bare_g0),
                0,
                f"Bare G0 with no parameters should be suppressed, found: {bare_g0}",
            )

    def test129b_modal_commands_and_axes_together(self):
        """
        Test that modal G-code words and modal axes both apply to the same run
        of moves.

        Modal axis has to run on the original command so that the running axis
        state is accumulated under the command's real name.  Deriving it from
        the name-stripped command made every other move compare unequal to its
        predecessor, so the G-code word came back on alternating lines, and the
        stripped lines kept a leading separator from the empty command name:

            BEFORE: G0 Z7.000
                    G1 X3.750 Y2.625
                    " X3.753 Y2.621"     <- leading space, G1 wrongly dropped/restored
                    G1 X3.756 Y2.617     <- G1 re-emitted
                    " X3.758 Y2.612"
                    G1 Y2.598

            AFTER:  G0 Z7.000
                    G1 X3.750 Y2.625
                    X3.753 Y2.621
                    X3.756 Y2.617
                    X3.758 Y2.612
                    Y2.598               <- X unchanged, so only Y is emitted
        """
        machine = self._create_machine(
            commands=False,
            parameters=False,
            axis_precision=3,
            line_numbers=False,
            comments_enabled=False,
            output_header=False,
        )

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 7.0}),
                Path.Command("G1", {"X": 3.750, "Y": 2.625}),
                Path.Command("G1", {"X": 3.753, "Y": 2.621}),
                Path.Command("G1", {"X": 3.756, "Y": 2.617}),
                Path.Command("G1", {"X": 3.758, "Y": 2.612}),
                Path.Command("G1", {"X": 3.758, "Y": 2.598}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)

            # NB: deliberately not stripped, a stripped line hides the leading
            # separator that an empty command name used to leave behind.
            lines = gcode.split("\n")

            expected = [
                "G1 X3.750 Y2.625",
                "X3.753 Y2.621",
                "X3.756 Y2.617",
                "X3.758 Y2.612",
                "Y2.598",
            ]

            self.assertIn(
                expected[0],
                lines,
                f"First cut should carry its G1, in\n{gcode}",
            )
            start = lines.index(expected[0])
            self.assertEqual(
                lines[start : start + len(expected)],
                expected,
                f"Modal moves should keep the G1 only on the first line, in\n{gcode}",
            )

    def test129c_modal_commands_without_modal_axes(self):
        """
        Test that modal G-code words alone (duplicates.parameters=True) still
        drop only the command word, keeping every parameter.

        Expected:
            G1 X3.750 Y2.625
            X3.753 Y2.621
            X3.758 Y2.625     <- Y is a duplicate, but axis modal is off
        """
        machine = self._create_machine(
            commands=False,
            parameters=True,
            axis_precision=3,
            line_numbers=False,
            comments_enabled=False,
            output_header=False,
        )

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 7.0}),
                Path.Command("G1", {"X": 3.750, "Y": 2.625}),
                Path.Command("G1", {"X": 3.753, "Y": 2.621}),
                Path.Command("G1", {"X": 3.758, "Y": 2.625}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = gcode.split("\n")

            expected = [
                "G1 X3.750 Y2.625",
                "X3.753 Y2.621",
                "X3.758 Y2.625",
            ]

            self.assertIn(expected[0], lines, f"First cut should carry its G1, in\n{gcode}")
            start = lines.index(expected[0])
            self.assertEqual(
                lines[start : start + len(expected)],
                expected,
                f"Only the G1 word should be dropped, in\n{gcode}",
            )

    def test129d_modal_arc_drops_the_normal_center_word(self):
        """A second G2 in a row loses its G2 word, and is still an arc in the
        plane: LinuxCNC refuses its K under G17 just the same."""
        machine = self._create_machine(
            commands=False,
            parameters=True,
            axis_precision=4,
            line_numbers=False,
            comments_enabled=False,
            output_header=False,
        )

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 7.0}),
                Path.Command("G2", {"X": 10.0, "Y": 10.0, "I": 10.0, "J": 0.0, "K": 0.0}),
                Path.Command("G2", {"X": 20.0, "Y": 0.0, "I": 10.0, "J": 0.0, "K": 0.0}),
            ]
        ):
            gcode = self._get_first_section_gcode(self._run_export2(machine))

        self.assertIn("X20.0000 Y0.0000 I10.0000 J0.0000", gcode.split("\n"), gcode)
        self.assertNotIn("K", gcode, gcode)

    def test130_modal_state_reset_after_tool_change(self):
        """
        Test that modal state resets after tool change so parameters are not
        suppressed as duplicates.

        When duplicates.parameters=False, the second M3 S6000 and G4 P4.000
        after a tool change must still include S and P parameters even though
        they are numerically identical to the first occurrence.

        Expected:
            M6 T2
            M3 S6000
            G4 P4.000
            G0 X10 Y10 Z5
            M5
            M6 T3
            M3 S6000    <- S must NOT be suppressed
            G4 P4.000   <- P must NOT be suppressed
        """
        machine = self._create_machine(
            parameters=False, line_numbers=False, comments_enabled=False, output_header=False
        )

        with self._modify_operation_path(
            [
                Path.Command("M6", {"T": 2}),
                Path.Command("M3", {"S": 6000.0}),
                Path.Command("G4", {"P": 4.0}),
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0}),
                Path.Command("M5"),
                Path.Command("M6", {"T": 3}),
                Path.Command("M3", {"S": 6000.0}),
                Path.Command("G4", {"P": 4.0}),
                Path.Command("G0", {"X": 20.0, "Y": 20.0, "Z": 5.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [
                l.strip() for l in gcode.split("\n") if l.strip() and not l.strip().startswith("(")
            ]

            # Find the second M3 line (after second M6)
            m3_lines = [l for l in lines if l.startswith("M3")]
            self.assertGreaterEqual(
                len(m3_lines), 2, f"Should have at least 2 M3 lines, got: {m3_lines}, in\n{gcode}"
            )
            self.assertIn(
                "S", m3_lines[1], f"Second M3 must include S parameter, got: '{m3_lines[1]}'"
            )

            # Find the second G4 line
            g4_lines = [l for l in lines if l.startswith("G4")]
            self.assertGreaterEqual(
                len(g4_lines), 2, f"Should have at least 2 G4 lines, got: {g4_lines}"
            )
            self.assertIn(
                "P", g4_lines[1], f"Second G4 must include P parameter, got: '{g4_lines[1]}'"
            )

    # ===== 140-149: G-code blocks insertion tests =====

    def test140_blocks_insertion(self):
        """
        Test that all blocks from machine config are properly inserted.

        Expected: safety, preamble, prejob, preoperation, postoperation,
                  postjob, and postamble all appear in output.
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0, "F": 1000.0}),
                Path.Command("G1", {"X": 20.0, "Y": 10.0, "Z": 5.0, "F": 1000.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)

            self.assertIn("(safety)", gcode, "Safetyblock should appear in output")
            self.assertIn("(preamble)", gcode, "Preamble should appear in output")
            self.assertIn("(prejob)", gcode, "Pre-job should appear in output")
            self.assertIn("(preoperation)", gcode, "Pre-operation should appear in output")
            self.assertIn("(postoperation)", gcode, "Post-operation should appear in output")
            self.assertIn("(postjob)", gcode, "Post-job should appear in output")
            self.assertIn("(postamble)", gcode, "Postamble should appear in output")

    def test141_rotary_blocks_insertion(self):
        """
        Test that pre/post rotary blocks are inserted around rotary axis moves.

        Expected: 3 pre-rotary + 3 post-rotary blocks. On a machine with
        rotary axes the post commands every operation's pose before it - here
        the rotaries home, since the operation has no work plane - and that
        move is wrapped like any other; the path's own 2 rotary groups are the
        other two.
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)

        with self._modify_operation_path(
            [
                Path.Command("G1", {"X": 10.0}),
                Path.Command("G0", {"A": 45.0}),
                Path.Command("G0", {"C": 90.0, "Y": 11.0}),
                Path.Command("G1", {"Y": 10.0}),
                Path.Command("G0", {"B": 30.0}),
                Path.Command("G1", {"X": 20.0}),
            ]
        ):
            results = self._run_export2(machine)
            gcode = "\n".join(g for _, g in results)

            self.assertIn("(prerotary)", gcode, "Pre-rotary block should appear")
            self.assertIn("(Postrotary)", gcode, "Post-rotary block should appear")

            self.assertEqual(
                gcode.count("(prerotary)"),
                3,
                "Should have 3 pre-rotary blocks (the initial pose, then one per rotary group)",
            )
            self.assertEqual(
                gcode.count("(Postrotary)"),
                3,
                "Should have 3 post-rotary blocks (the initial pose, then one per rotary group)",
            )

    def test142_fixture_change_blocks_insertion(self):
        """
        Test that pre/post fixture change blocks are inserted when fixtures change.

        Expected with fixtures=[G54, G55]:
            (prefixture) before each fixture, (postfixture) after.
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)

        self.job.Fixtures = ["G54", "G55"]
        self.job.SplitOutput = False

        try:
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)

            self.assertIn("(prefixture)", gcode, "Pre-fixture block should appear")
            self.assertIn("(postfixture)", gcode, "Post-fixture block should appear")

            self.assertGreaterEqual(
                gcode.count("(prefixture)"), 1, "Should have at least 1 pre-fixture block"
            )
            self.assertGreaterEqual(
                gcode.count("(postfixture)"), 1, "Should have at least 1 post-fixture block"
            )
        finally:
            self.job.Fixtures = ["G54"]

    # ===== 150-159: Postprocessor properties and misc tests =====

    def test150_tool_radius_compensation_property(self):
        """
        Test that postprocessors declare support for G41/G42 tool radius compensation.

        Expected: LinuxCNC schema has supports_tool_radius_compensation=True.
        """
        linuxcnc_post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc")
        schema = linuxcnc_post.get_full_property_schema()

        trc_property = next(
            (p for p in schema if p.get("name") == "supports_tool_radius_compensation"), None
        )
        self.assertIsNotNone(trc_property, "Property should exist in schema")
        self.assertEqual(trc_property.get("type"), "bool", "Should be boolean type")
        self.assertTrue(trc_property.get("default"), "LinuxCNC should support G41/G42 by default")

    def test151_supported_commands_property(self):
        """
        Test that postprocessors declare their supported G-code command list.

        Expected: Generic post has a substantial list including G0, G1, G2, G3, M3, M6.
        """
        generic_post = PostProcessorFactory.get_post_processor(self.job, "generic")
        schema = generic_post.get_full_property_schema()

        commands_property = next((p for p in schema if p.get("name") == "supported_commands"), None)
        self.assertIsNotNone(commands_property, "Property should exist in schema")
        self.assertEqual(commands_property.get("type"), "text", "Should be text type")

        command_list = [
            c.strip() for c in commands_property.get("default", "").split("\n") if c.strip()
        ]
        for cmd in ["G0", "G1", "G2", "G3", "M3", "M6"]:
            self.assertIn(cmd, command_list, f"Should include {cmd}")
        self.assertGreater(len(command_list), 20, "Should have substantial command list")

    def test152_nested_parentheses_in_comments(self):
        """
        Test that nested parentheses in comments are sanitized.

        Path.Command truncates at first ) after (, so nested parens get mangled.
        The post processor must ensure output has balanced parentheses.

        Expected:
            INPUT:  (Begin operation: Pocket (fast))
            OUTPUT: (Begin operation: Pocket fast])  <- balanced, ] replaces nested )
        """
        with self._modify_operation_path(
            [
                Path.Command("(Begin operation: Test Operation (fast))"),
                Path.Command("G0", {"X": 0.0, "Y": 0.0, "Z": 5.0}),
                Path.Command("(Tool: 5mm Endmill (HSS))"),
                Path.Command("G1", {"X": 10.0, "Y": 10.0, "F": 100.0}),
            ]
        ):
            machine = self._create_machine(
                comments_enabled=True, output_header=False, line_numbers=False
            )
            results = self._run_export2(machine)
            gcode = self._get_all_gcode(results)
            lines = [l.strip() for l in gcode.split("\n") if l.strip()]

            for line in lines:
                if line.startswith("("):
                    self.assertEqual(
                        line.count("("), 1, f"Should have exactly 1 opening paren in: {line}"
                    )
                    self.assertEqual(
                        line.count(")"), 1, f"Should have exactly 1 closing paren in: {line}"
                    )

    def test153_drill_cycles_to_translate_property(self):
        """
        Test that drill_cycles_to_translate postprocessor property is stored correctly.

        Expected: Property value round-trips through Machine.from_dict.
        """
        config = self._get_full_machine_config()
        config["postprocessor"]["properties"]["drill_cycles_to_translate"] = "G81\nG82\nG83"
        machine = Machine.from_dict(config)

        self.assertIn("drill_cycles_to_translate", machine.postprocessor_properties)
        self.assertEqual(
            machine.postprocessor_properties["drill_cycles_to_translate"], "G81\nG82\nG83"
        )

    def test154_schema_defaults_applied_for_missing_properties(self):
        """
        Test that schema defaults are applied when postprocessor.properties
        is sparse (only contains user-changed values).

        Real .fcm files only store properties the user explicitly changed.
        Properties like preamble, postamble, safetyblock may be absent.
        _apply_schema_defaults must fill them in from the schema so that
        export2 can read them.

        INPUT:
        - Machine config with sparse postprocessor.properties (only
          file_extension set, all block properties absent)
        - Base PostProcessor class (empty-string defaults for blocks)

        EXPECTED OUTPUT:
        - After export2, postprocessor_properties contains all schema keys
        - Keys that were absent get their schema default values
        - Keys that were present retain their original values
        """
        config = self._get_full_machine_config()
        # Simulate a sparse .fcm: only file_extension is stored
        config["postprocessor"]["properties"] = {
            "file_extension": "nc",
        }
        machine = Machine.from_dict(config)

        # Verify the key is absent before export
        self.assertNotIn("preamble", machine.postprocessor_properties)
        self.assertNotIn("postamble", machine.postprocessor_properties)
        self.assertNotIn("safetyblock", machine.postprocessor_properties)

        with self._modify_operation_path(
            [
                Path.Command("G0", {"X": 10.0, "Y": 10.0, "Z": 5.0}),
            ]
        ):
            self._run_export2(machine)

            # After export2, schema defaults should have been applied
            self.assertIn(
                "preamble",
                machine.postprocessor_properties,
                "preamble key should exist after _apply_schema_defaults",
            )
            self.assertIn(
                "postamble",
                machine.postprocessor_properties,
                "postamble key should exist after _apply_schema_defaults",
            )
            self.assertIn(
                "safetyblock",
                machine.postprocessor_properties,
                "safetyblock key should exist after _apply_schema_defaults",
            )
            self.assertIn(
                "pre_operation",
                machine.postprocessor_properties,
                "pre_operation key should exist after _apply_schema_defaults",
            )
            self.assertIn(
                "post_operation",
                machine.postprocessor_properties,
                "post_operation key should exist after _apply_schema_defaults",
            )
            # Original value should be preserved
            self.assertEqual(
                machine.postprocessor_properties["file_extension"],
                "nc",
                "Existing property should not be overwritten",
            )

    def test080_dwell_not_scaled_in_imperial(self):
        """
        Test that a dwell time survives imperial output unscaled.

        P on G4 and on a canned cycle is a time in seconds, not a distance.
        Scaling it as an axis value divides it by 25.4, so a 0.1 second dwell
        posts as P0.004.
        """
        config = self._get_full_machine_config()
        machine = Machine.from_dict(config)
        machine.output.units = OutputUnits.IMPERIAL

        with self._modify_operation_path(
            [
                Path.Command("G4", {"P": 0.5}),
                Path.Command(
                    "G82", {"X": 0.0, "Y": 0.0, "Z": -10.0, "R": 2.0, "F": 100.0, "P": 0.1}
                ),
            ]
        ):
            results = self._run_export2(machine)
            gcode = self._get_first_section_gcode(results)
            lines = [line.strip() for line in gcode.split("\n") if line.strip()]

            def p_value(line):
                for word in line.split():
                    if word.startswith("P"):
                        return float(word[1:])
                return None

            g4 = next((l for l in lines if l.startswith("G4")), None)
            self.assertIsNotNone(g4, "expected a G4 dwell in the output")
            self.assertAlmostEqual(
                p_value(g4), 0.5, places=4, msg=f"G4 dwell must not be unit-scaled: {g4}"
            )

            g82 = next((l for l in lines if l.startswith("G82")), None)
            self.assertIsNotNone(g82, "expected a G82 cycle in the output")
            self.assertAlmostEqual(
                p_value(g82), 0.1, places=4, msg=f"cycle dwell must not be unit-scaled: {g82}"
            )
