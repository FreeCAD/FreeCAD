# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2016 sliptonic
# SPDX-FileCopyrightText: 2022 Larry Woestman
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

import json
import os
import tempfile

import unittest
from unittest.mock import patch, Mock

import FreeCAD
import Path
import Path.Preferences
import Path.Main.Job as PathJob
from Path.Post.Processor import (
    PostProcessor,
    PostProcessorFactory,
    SCOPE_INTERNAL,
    SCOPE_JOB,
    SCOPE_MACHINE,
    SCOPE_RUN,
    VALID_SCOPES,
    _HeaderBuilder,
    properties_in_scope,
    property_scope,
)
import Path.Post.Command as PathCommand
from Path.Post.CAMErrors import CAMValueError
from Path.Post.PostList import Postable
from Machine.models.machine import Machine, OutputUnits, Toolhead, ToolheadType

from CAMTests.PostTestMocks import MockJob, MockStock

PathCommand.LOG_MODULE = Path.Log.thisModule()
Path.Log.setLevel(Path.Log.Level.INFO, PathCommand.LOG_MODULE)


class TestResolvingPostProcessorName(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "True")
        # Create a new document instead of opening external file
        cls.doc = FreeCAD.newDocument("boxtest")

        # Create a simple geometry object for the job
        box = cls.doc.addObject("Part::Box", "TestBox")
        box.Length = 100
        box.Width = 100
        box.Height = 20

        # Create CAM job programmatically
        cls.job = PathJob.Create("MainJob", [box], None)
        cls.job.PostProcessorOutputFile = ""
        cls.job.SplitOutput = False
        cls.job.OrderOutputBy = "Operation"
        cls.job.Fixtures = ["G54", "G55"]

    @classmethod
    def tearDownClass(cls):
        FreeCAD.closeDocument(cls.doc.Name)
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "")

    def setUp(self):
        pref = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        pref.SetString("PostProcessorDefault", "")

    def tearDown(self):
        pass

    def test010(self):
        # Test if post is defined in job
        self.job.PostProcessor = "linuxcnc_legacy"
        with patch("Path.Post.Processor.PostProcessor.exists", return_value=True):
            postname = PathCommand._resolve_post_processor_name(self.job)
            self.assertEqual(postname, "linuxcnc_legacy")

    def test020(self):
        # Test if post is invalid
        with patch("Path.Post.Processor.PostProcessor.exists", return_value=False):
            with self.assertRaises(ValueError):
                PathCommand._resolve_post_processor_name(self.job)

    def test030(self):
        # Test if post is defined in prefs
        self.job.PostProcessor = ""
        pref = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        pref.SetString("PostProcessorDefault", "grbl_legacy")

        with patch("Path.Post.Processor.PostProcessor.exists", return_value=True):
            postname = PathCommand._resolve_post_processor_name(self.job)
            self.assertEqual(postname, "grbl_legacy")

    def test040(self):
        # Test if user interaction is correctly handled
        if FreeCAD.GuiUp:
            with patch("Path.Post.Command.DlgSelectPostProcessor") as mock_dlg, patch(
                "Path.Post.Processor.PostProcessor.exists", return_value=True
            ):
                mock_dlg.return_value.exec_.return_value = "generic"
                postname = PathCommand._resolve_post_processor_name(self.job)
                self.assertEqual(postname, "generic")
        else:
            with patch.object(self.job, "PostProcessor", ""):
                with self.assertRaises(ValueError):
                    PathCommand._resolve_post_processor_name(self.job)

    def test050(self):
        # Test that dismissing the selection dialog aborts quietly
        if not FreeCAD.GuiUp:
            return
        self.job.PostProcessor = ""
        with patch("Path.Post.Command.DlgSelectPostProcessor") as mock_dlg:
            mock_dlg.return_value.exec_.return_value = None
            self.assertIsNone(PathCommand._resolve_post_processor_name(self.job))


class TestPostProcessorFactory(unittest.TestCase):
    """Test creation of postprocessor objects."""

    @classmethod
    def setUpClass(cls):
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "True")
        # Create a new document instead of opening external file
        cls.doc = FreeCAD.newDocument("boxtest")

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

    @classmethod
    def tearDownClass(cls):
        FreeCAD.closeDocument(cls.doc.Name)
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "")

    def setUp(self):
        pass

    def tearDown(self):
        pass

    def test020(self):
        # test creation of postprocessor object
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        self.assertIsNotNone(post)
        self.assertTrue(hasattr(post, "export"))
        self.assertTrue(hasattr(post, "_buildPostList"))

    def test030(self):
        # test wrapping of old school postprocessor scripts
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        self.assertIsNotNone(post)
        self.assertTrue(hasattr(post, "_buildPostList"))

        post = PostProcessorFactory.get_post_processor(None, "linuxcnc_legacy")
        self.assertTrue(
            isinstance(post, Path.Post.Processor.WrapperPost), "Is a WrapperPost: {post}"
        )

    def test040(self):
        """Test that the __name__ of the postprocessor is correct."""
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        # Refactored post processors don't have script_module, they are the module
        if hasattr(post, "script_module"):
            self.assertEqual(post.script_module.__name__, "linuxcnc_legacy_post")
        else:
            # For refactored posts, check the class module name
            self.assertEqual(post.__class__.__module__, "linuxcnc_legacy_post")

    def test050(self):
        """Test that a path is refused as a postprocessor name and its file is not run."""
        with tempfile.TemporaryDirectory() as folder:
            marker = os.path.join(folder, "marker")
            with open(os.path.join(folder, "mill_post.py"), "w") as script:
                script.write(f"open({marker!r}, 'w').close()\n")
            for path in (os.path.join(folder, "mill"), "../mill"):
                with self.assertRaises(ValueError):
                    PostProcessorFactory.get_post_processor(None, path)
                self.assertEqual(Path.Preferences.classifyPostProcessor(path), "unknown")
            self.assertFalse(os.path.exists(marker))


class TestHeaderBuilder(unittest.TestCase):
    """Test the HeaderBuilder class."""

    def test010_initialization(self):
        """Test that HeaderBuilder initializes with empty data structures."""

        builder = _HeaderBuilder()

        # Check initial state
        self.assertIsNone(builder._exporter)
        self.assertIsNone(builder._post_processor)
        self.assertIsNone(builder._cam_file)
        self.assertIsNone(builder._project_file)
        self.assertIsNone(builder._output_units)
        self.assertIsNone(builder._document_name)
        self.assertIsNone(builder._description)
        self.assertIsNone(builder._author)
        self.assertIsNone(builder._output_time)
        self.assertEqual(builder._tools, [])
        self.assertEqual(builder._fixtures, [])
        self.assertEqual(builder._notes, [])

    def test020_add_methods(self):
        """Test adding header elements."""

        builder = _HeaderBuilder()

        # Add various elements
        builder.add_exporter_info("TestExporter")
        builder.add_machine_info("TestMachine")
        builder.add_post_processor("test_post")
        builder.add_cam_file("test.fcstd")
        builder.add_project_file("/path/to/project.FCStd")
        builder.add_output_units("Metric - mm")
        builder.add_document_name("TestDocument")
        builder.add_description("Test job description")
        builder.add_author("Test Author")
        builder.add_output_time("2024-12-24 10:00:00")
        builder.add_tool(1, "End Mill")
        builder.add_tool(2, "Drill Bit")
        builder.add_fixture("G54")
        builder.add_fixture("G55")
        builder.add_note("This is a test note")

        # Verify elements were added
        self.assertEqual(builder._exporter, "TestExporter")
        self.assertEqual(builder._machine, "TestMachine")
        self.assertEqual(builder._post_processor, "test_post")
        self.assertEqual(builder._cam_file, "test.fcstd")
        self.assertEqual(builder._project_file, "/path/to/project.FCStd")
        self.assertEqual(builder._output_units, "Metric - mm")
        self.assertEqual(builder._document_name, "TestDocument")
        self.assertEqual(builder._description, "Test job description")
        self.assertEqual(builder._author, "Test Author")
        self.assertEqual(builder._output_time, "2024-12-24 10:00:00")
        self.assertEqual(builder._tools, [(1, "End Mill"), (2, "Drill Bit")])
        self.assertEqual(builder._fixtures, ["G54", "G55"])
        self.assertEqual(builder._notes, ["This is a test note"])

    def test030_path_property_empty(self):
        """Test Path property with no data returns empty Path."""

        builder = _HeaderBuilder()
        path = builder.Path

        self.assertIsInstance(path, Path.Path)
        self.assertEqual(len(path.Commands), 0)

    def test040_path_property_complete(self):
        """Test Path property generates correct comment commands."""

        builder = _HeaderBuilder()

        # Add complete header data
        builder.add_exporter_info("FreeCAD")
        builder.add_machine_info("CNC Router")
        builder.add_post_processor("linuxcnc")
        builder.add_cam_file("project.fcstd")
        builder.add_project_file("/home/user/myproject.FCStd")
        builder.add_output_units("Metric - mm")
        builder.add_document_name("MyProject")
        builder.add_description("CNC milling project")
        builder.add_author("John Doe")
        builder.add_output_time("2024-12-24 10:00:00")
        builder.add_tool(1, '1/4" End Mill')
        builder.add_fixture("G54")
        builder.add_note("Test operation")

        path = builder.Path

        # Verify it's a Path object
        self.assertIsInstance(path, Path.Path)

        # Check expected number of commands
        expected_commands = [
            "(Exported by FreeCAD)",
            "(Machine: CNC Router)",
            "(Post Processor: linuxcnc)",
            "(Cam File: project.fcstd)",
            "(Project File: /home/user/myproject.FCStd)",
            "(Output Units: Metric - mm)",
            "(Document: MyProject)",
            "(Description: CNC milling project)",
            "(Author: John Doe)",
            "(Output Time: 2024-12-24 10:00:00)",
            '(T1=1/4" End Mill)',
            "(Fixture: G54)",
            "(Note: Test operation)",
        ]

        self.assertEqual(len(path.Commands), len(expected_commands))

        # Verify each command
        for i, expected_comment in enumerate(expected_commands):
            self.assertIsInstance(path.Commands[i], Path.Command)
            self.assertEqual(path.Commands[i].Name, expected_comment)

    def test050_path_property_partial(self):
        """Test Path property with partial data."""

        builder = _HeaderBuilder()

        # Add only some elements
        builder.add_exporter_info()
        builder.add_tool(5, "Drill")
        builder.add_note("Partial test")

        path = builder.Path

        expected_commands = ["(Exported by FreeCAD)", "(T5=Drill)", "(Note: Partial test)"]

        self.assertEqual(len(path.Commands), len(expected_commands))
        for i, expected_comment in enumerate(expected_commands):
            self.assertEqual(path.Commands[i].Name, expected_comment)

        # converted
        expected_gcode = "(Exported by FreeCAD)\n(T5=Drill)\n(Note: Partial test)\n"
        gcode = path.toGCode()
        self.assertEqual(gcode, expected_gcode)

    def test060_multiple_tools_fixtures_notes(self):
        """Test adding multiple tools, fixtures, and notes."""

        builder = _HeaderBuilder()

        # Add multiple items
        builder.add_tool(1, "Tool A")
        builder.add_tool(2, "Tool B")
        builder.add_tool(3, "Tool C")

        builder.add_fixture("G54")
        builder.add_fixture("G55")
        builder.add_fixture("G56")

        builder.add_note("Note 1")
        builder.add_note("Note 2")

        path = builder.Path

        # Should have 8 commands (3 tools + 3 fixtures + 2 notes)
        self.assertEqual(len(path.Commands), 8)

        # Check tool commands
        self.assertEqual(path.Commands[0].Name, "(T1=Tool A)")
        self.assertEqual(path.Commands[1].Name, "(T2=Tool B)")
        self.assertEqual(path.Commands[2].Name, "(T3=Tool C)")

        # Check fixture commands
        self.assertEqual(path.Commands[3].Name, "(Fixture: G54)")
        self.assertEqual(path.Commands[4].Name, "(Fixture: G55)")
        self.assertEqual(path.Commands[5].Name, "(Fixture: G56)")

        # Check note commands
        self.assertEqual(path.Commands[6].Name, "(Note: Note 1)")
        self.assertEqual(path.Commands[7].Name, "(Note: Note 2)")


class TestPostProcessorClassification(unittest.TestCase):
    """Test the POST_TYPE-based postprocessor classification system."""

    def setUp(self):
        # Clear the classification cache before each test
        Path.Preferences._post_type_cache = {}
        Path.Preferences._post_type_cache_keys = None

    def test010_classify_machine_post(self):
        """New-style posts with POST_TYPE = 'machine' are classified as 'machine'."""
        machine_posts = [
            "generic",
            "linuxcnc",
            "centroid",
            "mach3_mach4",
            "opensbp",
            "generic_sheet_cutting",
            "smoothie",
        ]
        for post in machine_posts:
            result = Path.Preferences.classifyPostProcessor(post)
            self.assertEqual(result, "machine", f"Expected 'machine' for {post}, got '{result}'")

    def test020_classify_legacy_post(self):
        """Legacy posts without POST_TYPE are classified as 'legacy'."""
        legacy_posts = ["linuxcnc_legacy", "grbl_legacy", "test"]
        available = Path.Preferences.allAvailablePostProcessors()
        for post in legacy_posts:
            if post in available:
                result = Path.Preferences.classifyPostProcessor(post)
                self.assertEqual(result, "legacy", f"Expected 'legacy' for {post}, got '{result}'")

    def test030_classify_nonexistent_post(self):
        """A nonexistent postprocessor is classified as 'unknown'."""
        result = Path.Preferences.classifyPostProcessor("nonexistent_xyz_post_that_does_not_exist")
        self.assertEqual(result, "unknown")

    def test040_legacy_list_excludes_machine(self):
        """allAvailableLegacyPostProcessors excludes machine-type posts."""
        legacy = Path.Preferences.allAvailableLegacyPostProcessors()
        machine = Path.Preferences.allAvailableMachinePostProcessors()

        # No overlap
        overlap = set(legacy) & set(machine)
        self.assertEqual(overlap, set(), f"Unexpected overlap: {overlap}")

        # Machine posts should not appear in legacy list
        for post in ["generic", "linuxcnc"]:
            self.assertNotIn(post, legacy, f"Machine post '{post}' found in legacy list")

    def test050_machine_list_excludes_legacy(self):
        """allAvailableMachinePostProcessors excludes legacy-type posts."""
        machine = Path.Preferences.allAvailableMachinePostProcessors()

        # Legacy posts should not appear in machine list
        available = Path.Preferences.allAvailablePostProcessors()
        for post in available:
            if "_legacy" in post:
                self.assertNotIn(post, machine, f"Legacy post '{post}' found in machine list")

    def test060_all_posts_accounted_for(self):
        """Every available post is classified as either 'machine', 'legacy', or 'unknown'."""
        all_posts = Path.Preferences.allAvailablePostProcessors()
        for post in all_posts:
            result = Path.Preferences.classifyPostProcessor(post)
            self.assertIn(
                result,
                ["machine", "legacy", "unknown"],
                f"Unexpected classification '{result}' for {post}",
            )

    def test070_cache_invalidation(self):
        """Cache invalidates when available post list changes."""
        # Prime the cache
        Path.Preferences.classifyPostProcessor("generic")
        self.assertIn("generic", Path.Preferences._post_type_cache)

        # Simulate a change in available posts by modifying the cache key
        Path.Preferences._post_type_cache_keys = ("fake_post",)

        # Next call should rebuild the cache
        result = Path.Preferences.classifyPostProcessor("generic")
        self.assertEqual(result, "machine")

    def test080_postprocessor_sanity_checks_hook(self):
        """Test PostProcessor.get_sanity_checks() hook method."""

        # Create a test postprocessor instance
        class TestPostProcessor(PostProcessor):
            def __init__(self):
                # Don't call super().__init__ to avoid complex setup
                self.values = {}

            def get_sanity_checks(self, job):
                return [
                    self._create_squawk("WARNING", "Test warning"),
                    self._create_squawk("NOTE", "Test note"),
                ]

        processor = TestPostProcessor()

        # Test the hook method
        mock_job = Mock()
        squawks = processor.get_sanity_checks(mock_job)

        self.assertEqual(len(squawks), 2)
        self.assertEqual(squawks[0]["squawkType"], "WARNING")
        self.assertEqual(squawks[0]["Note"], "Test warning")
        self.assertEqual(squawks[0]["Operator"], "TestPostProcessor")
        self.assertEqual(squawks[1]["squawkType"], "NOTE")
        self.assertEqual(squawks[1]["Note"], "Test note")

    def test081_postprocessor_create_squawk_helper(self):
        """Test PostProcessor._create_squawk() helper method."""

        class TestPostProcessor(PostProcessor):
            def __init__(self):
                pass

        processor = TestPostProcessor()

        # Test squawk creation
        squawk = processor._create_squawk("WARNING", "Test message")

        # Verify structure
        self.assertIn("Date", squawk)
        self.assertIn("Operator", squawk)
        self.assertIn("Note", squawk)
        self.assertIn("squawkType", squawk)
        self.assertIn("squawkIcon", squawk)

        # Verify values
        self.assertEqual(squawk["squawkType"], "WARNING")
        self.assertEqual(squawk["Note"], "Test message")
        self.assertEqual(squawk["Operator"], "TestPostProcessor")
        self.assertTrue(squawk["squawkIcon"].endswith(".svg"))

        # Test different squawk types
        for squawk_type in ["NOTE", "WARNING", "CAUTION", "TIP"]:
            squawk = processor._create_squawk(squawk_type, f"Test {squawk_type}")
            self.assertEqual(squawk["squawkType"], squawk_type)

    def test082_postprocessor_default_sanity_checks(self):
        """Test PostProcessor default get_sanity_checks() with no known limits."""

        class TestPostProcessor(PostProcessor):
            def __init__(self):
                super().__init__(None, tooltip=None, tooltipargs=None, units=None)
                self.values = {}

        processor = TestPostProcessor()
        mock_job = Mock()

        # With no spindle speed limits merged there is nothing to check
        squawks = processor.get_sanity_checks(mock_job)
        self.assertEqual(squawks, [])

    def test083_postprocessor_sanity_check_failure_is_contained(self):
        """A check that raises is logged and skipped, the rest still run."""

        class TestPostProcessor(PostProcessor):
            def __init__(self):
                super().__init__(None, tooltip=None, tooltipargs=None, units=None)
                self.values = {}

            def _broken_check(self, job):
                raise RuntimeError("boom")

            def _working_check(self, job):
                return [self._create_squawk("NOTE", "still here")]

            def sanity_check_methods(self):
                return [self._broken_check, self._working_check]

        squawks = TestPostProcessor().get_sanity_checks(Mock())

        self.assertEqual(len(squawks), 1)
        self.assertEqual(squawks[0]["Note"], "still here")


class TestPropertyScope(unittest.TestCase):
    """Tests for property_scope() and properties_in_scope().

    Scope decides which UI surface may edit a postprocessor property:
    the machine editor ("machine", "job"), the post-processing dialog
    ("job" on Options, "run" on Overview), or neither ("internal").
    """

    def test00_explicit_scope_is_returned(self):
        """An entry declaring a valid scope gets that scope back."""
        for scope in VALID_SCOPES:
            with self.subTest(scope=scope):
                self.assertEqual(property_scope({"name": "p", "scope": scope}), scope)

    def test01_missing_scope_defaults_to_job(self):
        """An entry declaring no scope is editable in both surfaces.

        This preserves the historical behaviour of postprocessor-specific
        properties written before the scope key existed.
        """
        self.assertEqual(property_scope({"name": "p"}), SCOPE_JOB)

    def test02_runtime_true_is_an_alias_for_run(self):
        """The deprecated "runtime": True spelling still means "run" scope.

        Out-of-tree postprocessors written against the older API must keep
        working without modification.
        """
        self.assertEqual(property_scope({"name": "p", "runtime": True}), SCOPE_RUN)

    def test03_runtime_false_defaults_to_job(self):
        """An explicit "runtime": False is not a scope declaration."""
        self.assertEqual(property_scope({"name": "p", "runtime": False}), SCOPE_JOB)

    def test04_explicit_scope_beats_runtime_alias(self):
        """When both keys are present, "scope" wins over the deprecated alias."""
        prop = {"name": "p", "scope": SCOPE_MACHINE, "runtime": True}
        self.assertEqual(property_scope(prop), SCOPE_MACHINE)

    def test05_unknown_scope_degrades_to_job(self):
        """A typo must leave the property visible rather than silently hidden."""
        self.assertEqual(property_scope({"name": "p", "scope": "mahcine"}), SCOPE_JOB)

    def test06_properties_in_scope_filters_and_preserves_order(self):
        """Filtering keeps schema order and accepts several scopes at once."""
        schema = [
            {"name": "a", "scope": SCOPE_MACHINE},
            {"name": "b", "scope": SCOPE_RUN},
            {"name": "c", "scope": SCOPE_JOB},
            {"name": "d", "scope": SCOPE_INTERNAL},
            {"name": "e"},  # defaults to job
        ]

        editor = [p["name"] for p in properties_in_scope(schema, SCOPE_MACHINE, SCOPE_JOB)]
        self.assertEqual(editor, ["a", "c", "e"])

        overview = [p["name"] for p in properties_in_scope(schema, SCOPE_RUN)]
        self.assertEqual(overview, ["b"])

        self.assertEqual(properties_in_scope(schema, SCOPE_INTERNAL)[0]["name"], "d")

    def test07_properties_in_scope_handles_empty_schema(self):
        """None and [] are both acceptable schemas."""
        self.assertEqual(properties_in_scope(None, SCOPE_JOB), [])
        self.assertEqual(properties_in_scope([], SCOPE_JOB), [])

    def test08_every_common_property_declares_a_scope(self):
        """The common schema must not rely on the default scope.

        Common properties are machine configuration by default; leaving the
        key off would silently promote them to "job" and expose them on the
        post-processing dialog.
        """
        for prop in PostProcessor.get_common_property_schema():
            with self.subTest(prop=prop["name"]):
                self.assertIn("scope", prop)
                self.assertIn(prop["scope"], VALID_SCOPES)

    def test09_scopes_partition_the_full_schema(self):
        """The four scopes are exhaustive and mutually exclusive."""
        schema = PostProcessor.get_full_property_schema()
        buckets = [properties_in_scope(schema, scope) for scope in VALID_SCOPES]
        self.assertEqual(sum(len(b) for b in buckets), len(schema))


class TestConfigurationBundle(unittest.TestCase):
    """Tests for build_configuration_bundle() and apply_configuration_bundle().

    build_configuration_bundle() is a pure function that returns a flat dict.
    apply_configuration_bundle() applies the bundle to self.values as UPPERCASE.
    """

    # ------------------------------------------------------------------
    # Helpers
    # ------------------------------------------------------------------

    def _make_postprocessor(self, machine_props=None, job_overrides=None, schema=None):
        """Create a minimal PostProcessor with controllable inputs.

        Args:
            machine_props: dict for machine.postprocessor_properties
            job_overrides: dict serialised as JSON on the mock job
            schema: list of schema dicts; if None a small default is used
        """
        test_schema = schema

        class BundleTestPP(PostProcessor):
            def __init__(self):
                # Skip super().__init__() — we only need the bundle methods
                self.values = {}
                self._machine = None
                self._job = None

            @classmethod
            def get_property_schema(cls):
                if test_schema is not None:
                    return test_schema
                return [
                    {"name": "blend_mode", "type": "choice", "default": "BLEND"},
                    {"name": "blend_tolerance", "type": "float", "default": 0.0},
                ]

        pp = BundleTestPP()

        # Mock machine
        pp._machine = Machine.create_3axis_config()
        if machine_props is not None:
            pp._machine.postprocessor_properties.update(dict(machine_props))

        # Mock job
        if job_overrides is not None:
            pp._job = Mock()
            pp._job.PostProcessorPropertyOverrides = json.dumps(job_overrides)
        else:
            pp._job = Mock()
            pp._job.PostProcessorPropertyOverrides = "{}"

        return pp

    # ------------------------------------------------------------------
    # build_configuration_bundle — pure function tests
    # ------------------------------------------------------------------

    def test100_build_bundle_no_machine(self):
        """build_configuration_bundle with no machine returns schema defaults."""
        pp = self._make_postprocessor()
        bundle = pp.build_configuration_bundle()

        # Common schema keys (from base class) + our two specific keys
        self.assertIn("blend_mode", bundle)
        self.assertIn("blend_tolerance", bundle)
        self.assertEqual(bundle["blend_mode"], "BLEND")
        self.assertEqual(bundle["blend_tolerance"], 0.0)
        # Common property from base schema
        self.assertIn("preamble", bundle)

    def test110_build_bundle_machine_props_take_priority_over_schema(self):
        """Machine postprocessor_properties override schema defaults."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "EXACT_PATH"}
        )
        bundle = pp.build_configuration_bundle()

        self.assertEqual(bundle["blend_tolerance"], 0.05)
        self.assertEqual(bundle["blend_mode"], "EXACT_PATH")
        # Schema-only key still present via defaults
        self.assertIn("preamble", bundle)

    def test120_build_bundle_schema_fills_missing_keys(self):
        """Schema defaults fill keys absent from machine props."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.02}
            # blend_mode NOT in machine props
        )
        bundle = pp.build_configuration_bundle()

        self.assertEqual(bundle["blend_tolerance"], 0.02)  # from machine
        self.assertEqual(bundle["blend_mode"], "BLEND")  # from schema default

    def test130_build_bundle_job_overrides_win(self):
        """Job overrides take priority over machine props and schema defaults."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
            job_overrides={"blend_tolerance": 0.018},
        )
        bundle = pp.build_configuration_bundle()

        self.assertEqual(bundle["blend_tolerance"], 0.018)  # job override wins
        self.assertEqual(bundle["blend_mode"], "BLEND")  # untouched

    def test140_build_bundle_explicit_overrides_win_over_job(self):
        """Explicit overrides dict beats job-stored overrides."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
            job_overrides={"blend_tolerance": 0.018},
        )
        dialog_overrides = {"blend_tolerance": 0.1}
        bundle = pp.build_configuration_bundle(overrides=dialog_overrides)

        # Explicit override wins — job overrides are never read
        self.assertEqual(bundle["blend_tolerance"], 0.1)

    def test150_build_bundle_unknown_override_key_ignored(self):
        """Override keys not present in the bundle are silently ignored."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05},
        )
        bundle = pp.build_configuration_bundle(overrides={"nonexistent_key": 42})

        self.assertNotIn("nonexistent_key", bundle)
        self.assertEqual(bundle["blend_tolerance"], 0.05)

    def test160_build_bundle_empty_overrides(self):
        """Empty overrides dict changes nothing."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05},
        )
        bundle = pp.build_configuration_bundle(overrides={})

        self.assertEqual(bundle["blend_tolerance"], 0.05)

    def test170_build_bundle_is_pure(self):
        """build_configuration_bundle has no side effects on self.values or machine."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
        )
        original_values = dict(pp.values)
        original_props = dict(pp._machine.postprocessor_properties)

        pp.build_configuration_bundle(overrides={"blend_tolerance": 999.0})

        # self.values unchanged
        self.assertEqual(pp.values, original_values)
        # machine.postprocessor_properties unchanged
        self.assertEqual(pp._machine.postprocessor_properties, original_props)

    # ------------------------------------------------------------------
    # apply_configuration_bundle — side-effecting tests
    # ------------------------------------------------------------------

    def test200_apply_bundle_syncs_uppercase_keys(self):
        """apply_configuration_bundle writes bundle keys as UPPERCASE into self.values."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
        )
        pp.apply_configuration_bundle()

        self.assertEqual(pp.values["BLEND_TOLERANCE"], 0.05)
        self.assertEqual(pp.values["BLEND_MODE"], "BLEND")

    def test210_apply_bundle_with_overrides(self):
        """apply_configuration_bundle(overrides) writes overridden values."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
        )
        pp.apply_configuration_bundle(overrides={"blend_tolerance": 0.018})

        self.assertEqual(pp.values["BLEND_TOLERANCE"], 0.018)
        self.assertEqual(pp.values["BLEND_MODE"], "BLEND")

    def test220_apply_bundle_updates_machine_properties(self):
        """apply_configuration_bundle writes bundle back to machine.postprocessor_properties."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05},
        )
        pp.apply_configuration_bundle(overrides={"blend_tolerance": 0.018})

        # Machine props updated
        self.assertEqual(pp._machine.postprocessor_properties["blend_tolerance"], 0.018)
        # Schema-default keys also backfilled
        self.assertIn("blend_mode", pp._machine.postprocessor_properties)

    def test230_apply_bundle_idempotent(self):
        """Calling apply_configuration_bundle twice produces the same result."""
        pp = self._make_postprocessor(
            machine_props={"blend_tolerance": 0.05, "blend_mode": "BLEND"},
            job_overrides={"blend_tolerance": 0.018},
        )
        pp.apply_configuration_bundle()
        first = dict(pp.values)

        pp.apply_configuration_bundle()
        second = dict(pp.values)

        self.assertEqual(first, second)

    # ------------------------------------------------------------------
    # _read_job_overrides — parsing tests
    # ------------------------------------------------------------------

    def test300_read_job_overrides_valid_json(self):
        """Valid JSON string is parsed correctly."""
        pp = self._make_postprocessor(job_overrides={"blend_tolerance": 0.018})
        result = pp._read_job_overrides()
        self.assertEqual(result, {"blend_tolerance": 0.018})

    def test310_read_job_overrides_empty(self):
        """Empty JSON returns empty dict."""
        pp = self._make_postprocessor()
        result = pp._read_job_overrides()
        self.assertEqual(result, {})

    def test320_read_job_overrides_no_job(self):
        """No job returns empty dict."""
        pp = self._make_postprocessor()
        pp._job = None
        result = pp._read_job_overrides()
        self.assertEqual(result, {})

    def test330_read_job_overrides_invalid_json(self):
        """Invalid JSON raises"""
        pp = self._make_postprocessor()
        pp._job.PostProcessorPropertyOverrides = "not valid json {"
        with self.assertRaisesRegex(CAMValueError, "Invalid PostProcessorPropertyOverrides JSON"):
            pp._read_job_overrides()

    def test335_read_job_overrides_invalid_json(self):
        """Valid JSON, but not dict, returns empty dict without raising."""
        pp = self._make_postprocessor()
        pp._job.PostProcessorPropertyOverrides = "[1,2,3]"
        result = pp._read_job_overrides()
        self.assertEqual(result, {})

    def test340_read_job_overrides_non_dict_json(self):
        """JSON that parses to non-dict returns empty dict."""
        pp = self._make_postprocessor()
        pp._job.PostProcessorPropertyOverrides = "[1, 2, 3]"
        result = pp._read_job_overrides()
        self.assertEqual(result, {})


class TestPostProcessorMBPPMethods(unittest.TestCase):

    @classmethod
    def _make_job(cls, xmin=0.0, ymin=0.0, zmin=0.0, xmax=10.0, ymax=10.0, zmax=4.0):
        """A shared MockJob whose stock spans the requested bounding box."""
        job = MockJob()
        job.Stock = MockStock(xmin=xmin, xmax=xmax, ymin=ymin, ymax=ymax, zmin=zmin, zmax=zmax)
        return job

    @classmethod
    def setUpClass(cls):

        cls.job = cls._make_job()
        # we shouldn't need any of the arguments
        cls.pp = PostProcessor(cls.job, "tooltip", "args", units="G21")

    def test_edit_postable_list(self):
        """test the several cases of appending/not-appending"""

        def initial_sections():
            # new each time

            postables = [
                Postable(
                    label=f"p{pi}",
                    item_type=f"item{pi}",  # what we append based on
                    data={},
                    path=None,
                    source=None,
                )
                for pi in range(1, 3)
            ]

            # [ ("s1", [ Postable("p1", "item1")...])... ]
            initial = []
            for si in range(1, 3):
                initial.append((f"s{si}", postables))
            return initial

        def to_str(sections):
            rez = []
            for si, (sn, postables) in enumerate(sections):
                rez.append(f"Section[{si}] '{sn}'")
                for pi, p in enumerate(postables):
                    rez.append(f"  Postable[{pi}] '{p.Name}'")
            return "\n".join(rez)

        unmodified = initial_sections()

        sections = self.pp._edit_postable_list(initial_sections(), lambda sn, i, ss: (None, None))

        # unchanged
        self.assertEqual(len(sections), len(unmodified))
        for i in range(0, 2):
            self.assertEqual(
                len(sections[i]),
                len(unmodified[i]),
                f"Items in section[{i}] are same length, modified=\n---\n{to_str(sections)}\n---",
            )
            for item_i in range(0, 2):
                self.assertEqual(
                    unmodified[i][1],
                    sections[i][1],
                    f"Section[{i}].item[{item_i}] are unchanged, modified=\n---\n{to_str(sections)}\n---",
                )

        def append_s1_p1(sn, postable, section_state):
            if postable.Name == "p1":
                section_state["dumy"] = 1
                return (
                    1,
                    [
                        Postable(
                            label="append_p1",
                            item_type="itemp1_a",
                            data={},
                            path=None,
                            source=None,
                        )
                    ],
                )
            else:
                return (None, None)

        sections = self.pp._edit_postable_list(initial_sections(), append_s1_p1)
        self.assertEqual(len(sections), len(unmodified))
        self.assertEqual(
            sections[0][1][1].Name,
            "append_p1",
            f"in section[0].Postable[1]---\n{to_str(sections)}\n---",
        )
        self.assertEqual(
            sections[1][1][1].Name,
            "append_p1",
            f"in section[1].Postable[1]---\n{to_str(sections)}\n---",
        )

    def enable_line_numbering(self, prefix=None):
        """Setup for line-numbering"""
        self.pp.values.update(
            {
                "OUTPUT_LINE_NUMBERS": True,
                "LINE_NUMBER_START": 100,
                "LINE_INCREMENT": 10,
            }
        )
        if prefix is not None:
            self.pp.values["LINE_NUMBER_PREFIX"] = prefix

    def test_line_number_ignores_blocks(self):
        """Numbers Path.Commands but not "blocks" (item_type=="str")"""
        self.enable_line_numbering()

        # G1 X1
        gcode1 = Postable(
            label="gcode1",
            item_type="operation",  # anything but 'str'
            data={},
            path=Path.Path([Path.Command("G1 X1")]),
            source=None,
        )

        # 2 lines in block
        block1 = Postable(
            label="block1",
            item_type="str",
            data={"str": "line1\nline2\nG99"},  # G99 is NOT treated as parsed gcode
            path=None,
            source=None,
        )

        # G1 Y2
        gcode2 = Postable(
            label="gcode2",
            item_type="operation",  # anything but 'str'
            data={},
            path=Path.Path([Path.Command("G1 Y2")]),
            source=None,
        )

        postables = [gcode1, block1, gcode2]
        self.pp._add_line_numbers([("section1", postables)])

        # gcode1 is numbered
        self.assertEqual(
            len(gcode1.Path.Commands),
            1,
            f"Only expected the 1 command, but saw {gcode1.Path.Commands}",
        )
        # nb: parameters have floating point type
        self.assertEqual(
            gcode1.Path.Commands[0].Parameters.get("N", None),
            100.0,
            f"Expected N:100, but saw {gcode1.Path.Commands[0]}",
        )

        # block is not
        block1.data["str"].split("\n")
        self.assertEqual(
            block1.data["str"], "line1\nline2\nG99", "Expected a block to be un-numbered"
        )

        # gcode2 is numbered
        self.assertEqual(
            len(gcode2.Path.Commands),
            1,
            f"Only expected the 1 command, but saw {gcode2.Path.Commands}",
        )
        # NB: counts the lines in block1, so next is 140:
        self.assertEqual(
            gcode2.Path.Commands[0].Parameters.get("N", None),
            140.0,
            f"Expected N:140, but saw {gcode2.Path.Commands[0]}",
        )

    def test_doesnt_renumber(self):
        """Don't renumber gcode that already has an N"""
        self.enable_line_numbering()

        # G1 X1 N9: leave the N9
        gcode1 = Postable(
            label="gcode1",
            item_type="operation",  # anything but 'str'
            data={},
            path=Path.Path([Path.Command("G1 X1 N9")]),
            source=None,
        )

        postables = [gcode1]
        self.pp._add_line_numbers([("section1", postables)])

        # gcode1 is numbered
        self.assertEqual(
            len(gcode1.Path.Commands),
            1,
            f"Only expected the 1 command, but saw {gcode1.Path.Commands}",
        )
        # nb: parameters have floating point type
        self.assertEqual(
            gcode1.Path.Commands[0].Parameters.get("N", None),
            9.0,
            f"Expected undisturbed N:9, but saw {gcode1.Path.Commands[0]}",
        )

    def test_line_number_prefix(self):
        """Uses the formatting.line_number_prefix"""
        self.enable_line_numbering(prefix="%")
        self.pp.values["OUTPUT_UNITS"] = OutputUnits.IMPERIAL

        # G1 X1
        gcode1 = Postable(
            label="gcode1",
            item_type="operation",  # anything but 'str'
            data={},
            path=Path.Path([Path.Command("G1 X1")]),
            source=None,
        )

        postables = [gcode1]
        self.pp._add_line_numbers([("section1", postables)])

        self.assertEqual(
            len(gcode1.Path.Commands),
            1,
            f"Only expected the 1 command, but saw {gcode1.Path.Commands}",
        )

        gcode = self.pp._convert_move(gcode1.Path.Commands[0])

        # gcode1 has %n when converted
        self.assertIn("%100", gcode, "Expected 'N100' to use % instead of N")


class TestSpindleSpeedSanityCheck(unittest.TestCase):
    """Tests for the machine-level spindle speed range check.

    Covers _merge_toolhead_limits() (machine model -> values) and
    _sanity_spindle_speed() (values + job commands -> squawks).
    """

    # ------------------------------------------------------------------
    # Helpers
    # ------------------------------------------------------------------

    def _make_postprocessor(self, toolheads=None):
        """Create a minimal PostProcessor carrying the given toolheads."""

        class SpindleTestPP(PostProcessor):
            def __init__(self):
                super().__init__(None, tooltip=None, tooltipargs=None, units=None)
                # Only the limit and check methods are exercised here
                self.values = {}

        pp = SpindleTestPP()
        pp._machine = Machine.create_3axis_config()
        pp._machine.toolheads = list(toolheads) if toolheads is not None else []
        return pp

    def _rotary_toolhead(self, min_rpm=0, max_rpm=0):
        return Toolhead(
            name="Spindle",
            toolhead_type=ToolheadType.ROTARY,
            min_rpm=min_rpm,
            max_rpm=max_rpm,
        )

    def _job_with_speeds(self, speeds, label="TC: 5mm Endmill"):
        """A stand-in job whose tool controllers command the given speeds."""
        tools = Mock()
        tools.Group = []
        for speed in speeds:
            controller = Mock()
            controller.Label = label
            controller.Path = Path.Path([Path.Command("M3", {"S": speed})])
            tools.Group.append(controller)

        job = Mock()
        job.Tools = tools
        job.Operations = Mock()
        job.Operations.Group = []
        return job

    # ------------------------------------------------------------------
    # _merge_toolhead_limits
    # ------------------------------------------------------------------

    def test200_merge_single_rotary_toolhead(self):
        """A single rotary toolhead's rpm limits reach the values dict."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=6000, max_rpm=24000)])
        pp._merge_toolhead_limits()

        self.assertEqual(pp.values["MIN_SPINDLE_SPEED"], 6000.0)
        self.assertEqual(pp.values["MAX_SPINDLE_SPEED"], 24000.0)

    def test201_merge_treats_zero_as_unspecified(self):
        """A limit of 0 in the model means "not specified", not a real limit."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=0, max_rpm=24000)])
        pp._merge_toolhead_limits()

        self.assertIsNone(pp.values["MIN_SPINDLE_SPEED"])
        self.assertEqual(pp.values["MAX_SPINDLE_SPEED"], 24000.0)

    def test202_merge_no_toolheads(self):
        """A machine with no toolheads leaves both limits unset."""
        pp = self._make_postprocessor([])
        pp._merge_toolhead_limits()

        self.assertIsNone(pp.values["MIN_SPINDLE_SPEED"])
        self.assertIsNone(pp.values["MAX_SPINDLE_SPEED"])

    def test203_merge_skips_multiple_toolheads(self):
        """With several toolheads there is no active one, so nothing is merged."""
        pp = self._make_postprocessor(
            [
                self._rotary_toolhead(min_rpm=6000, max_rpm=24000),
                self._rotary_toolhead(min_rpm=100, max_rpm=3000),
            ]
        )
        pp._merge_toolhead_limits()

        self.assertIsNone(pp.values["MIN_SPINDLE_SPEED"])
        self.assertIsNone(pp.values["MAX_SPINDLE_SPEED"])

    def test204_merge_skips_non_rotary_toolhead(self):
        """On a laser head S is power, not rpm, so no limits are merged."""
        pp = self._make_postprocessor(
            [Toolhead(name="Laser", toolhead_type=ToolheadType.LASER, max_rpm=255)]
        )
        pp._merge_toolhead_limits()

        self.assertIsNone(pp.values["MIN_SPINDLE_SPEED"])
        self.assertIsNone(pp.values["MAX_SPINDLE_SPEED"])

    # ------------------------------------------------------------------
    # _sanity_spindle_speed
    # ------------------------------------------------------------------

    def test210_no_squawk_without_limits(self):
        """A machine that specifies no limits is never squawked at."""
        pp = self._make_postprocessor([])
        pp._merge_toolhead_limits()

        self.assertEqual(pp._sanity_spindle_speed(self._job_with_speeds([1000000])), [])

    def test211_no_squawk_within_range(self):
        """Speeds inside the range produce nothing."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=6000, max_rpm=24000)])
        pp._merge_toolhead_limits()

        self.assertEqual(pp._sanity_spindle_speed(self._job_with_speeds([6000, 12000, 24000])), [])

    def test212_squawk_above_maximum(self):
        """A speed above the maximum produces one WARNING naming the source."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=6000, max_rpm=24000)])
        pp._merge_toolhead_limits()

        squawks = pp._sanity_spindle_speed(self._job_with_speeds([30000], label="TC: Big Bit"))

        self.assertEqual(len(squawks), 1)
        self.assertEqual(squawks[0]["squawkType"], "WARNING")
        self.assertIn("TC: Big Bit", squawks[0]["Note"])
        self.assertIn("30000", squawks[0]["Note"])
        self.assertIn("24000", squawks[0]["Note"])

    def test213_squawk_below_minimum(self):
        """A speed below the minimum produces one WARNING."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=6000, max_rpm=24000)])
        pp._merge_toolhead_limits()

        squawks = pp._sanity_spindle_speed(self._job_with_speeds([1200]))

        self.assertEqual(len(squawks), 1)
        self.assertEqual(squawks[0]["squawkType"], "WARNING")
        self.assertIn("1200", squawks[0]["Note"])
        self.assertIn("6000", squawks[0]["Note"])

    def test214_zero_speed_is_not_squawked(self):
        """Zero means the spindle is not running; CAMSanity covers that already."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=6000, max_rpm=24000)])
        pp._merge_toolhead_limits()

        self.assertEqual(pp._sanity_spindle_speed(self._job_with_speeds([0])), [])

    def test215_only_maximum_known(self):
        """With only a maximum, low speeds pass and high speeds squawk."""
        pp = self._make_postprocessor([self._rotary_toolhead(max_rpm=24000)])
        pp._merge_toolhead_limits()

        self.assertEqual(pp._sanity_spindle_speed(self._job_with_speeds([10])), [])
        self.assertEqual(len(pp._sanity_spindle_speed(self._job_with_speeds([24001]))), 1)

    def test216_repeated_speed_squawks_once(self):
        """The same source and speed is reported once, not per command."""
        pp = self._make_postprocessor([self._rotary_toolhead(max_rpm=24000)])
        pp._merge_toolhead_limits()

        job = self._job_with_speeds([30000, 30000])

        self.assertEqual(len(pp._sanity_spindle_speed(job)), 1)

    def test217_speed_read_from_operation_commands(self):
        """Spindle commands emitted by an operation are checked too."""
        pp = self._make_postprocessor([self._rotary_toolhead(max_rpm=24000)])
        pp._merge_toolhead_limits()

        operation = Mock()
        operation.Label = "Profile"
        operation.Path = Path.Path([Path.Command("M4", {"S": 40000})])

        job = self._job_with_speeds([])
        job.Operations.Group = [operation]

        squawks = pp._sanity_spindle_speed(job)

        self.assertEqual(len(squawks), 1)
        self.assertIn("Profile", squawks[0]["Note"])

    def test219b_min_above_max_reports_both(self):
        """A machine misconfigured with min > max reports both violations."""
        pp = self._make_postprocessor([self._rotary_toolhead(min_rpm=24000, max_rpm=6000)])
        pp._merge_toolhead_limits()

        squawks = pp._sanity_spindle_speed(self._job_with_speeds([12000]))

        self.assertEqual(len(squawks), 2)
        self.assertIn("below", squawks[0]["Note"])
        self.assertIn("above", squawks[1]["Note"])

    def test219_multiple_toolheads_squawk_note(self):
        """With several toolheads the skipped check says so with a NOTE."""
        pp = self._make_postprocessor(
            [
                self._rotary_toolhead(min_rpm=6000, max_rpm=24000),
                self._rotary_toolhead(min_rpm=100, max_rpm=3000),
            ]
        )
        pp._merge_toolhead_limits()

        squawks = pp._sanity_spindle_speed(self._job_with_speeds([1000000]))

        self.assertEqual(len(squawks), 1)
        self.assertEqual(squawks[0]["squawkType"], "NOTE")
        self.assertIn("2 toolheads", squawks[0]["Note"])

    def test218_check_runs_from_get_sanity_checks(self):
        """The check is wired into the base get_sanity_checks() composition."""
        pp = self._make_postprocessor([self._rotary_toolhead(max_rpm=24000)])
        pp._merge_toolhead_limits()

        squawks = pp.get_sanity_checks(self._job_with_speeds([30000]))

        self.assertEqual(len(squawks), 1)
        self.assertEqual(squawks[0]["squawkType"], "WARNING")


class TestAddSpindleHelper(unittest.TestCase):
    """Toolhead construction must not shift values onto the wrong fields."""

    def test221_from_dict_sets_named_fields(self):
        toolhead = Toolhead.from_dict(
            {
                "name": "Spindle",
                "toolhead_type": "rotary",
                "id": "th1",
                "max_power_kw": 3.0,
                "max_rpm": 24000,
                "min_rpm": 6000,
                "tool_change": "auto",
                "coolant_flood": True,
                "toolhead_wait": 2.5,
                "plasma_amperage": 45,
            }
        )

        self.assertEqual(toolhead.name, "Spindle")
        self.assertEqual(toolhead.toolhead_type, ToolheadType.ROTARY)
        self.assertEqual(toolhead.id, "th1")
        self.assertEqual(toolhead.max_power_kw, 3.0)
        self.assertEqual(toolhead.max_rpm, 24000)
        self.assertEqual(toolhead.min_rpm, 6000)
        self.assertEqual(toolhead.tool_change, "auto")
        self.assertTrue(toolhead.coolant_flood)
        self.assertFalse(toolhead.coolant_mist)
        self.assertEqual(toolhead.toolhead_wait, 2.5)
        self.assertIsNone(toolhead.laser_wavelength)
        self.assertEqual(toolhead.plasma_amperage, 45)

    def test220_add_toolhead_sets_named_fields(self):
        machine = Machine.create_3axis_config()
        machine.toolheads = []
        machine.add_toolhead("Spindle", id="th1", max_power_kw=3.0, max_rpm=24000, min_rpm=6000)

        toolhead = machine.toolheads[0]
        self.assertEqual(toolhead.name, "Spindle")
        self.assertEqual(toolhead.id, "th1")
        self.assertEqual(toolhead.toolhead_type, ToolheadType.ROTARY)
        self.assertEqual(toolhead.max_power_kw, 3.0)
        self.assertEqual(toolhead.max_rpm, 24000)
        self.assertEqual(toolhead.min_rpm, 6000)


class TestTrimTrailingZeros(unittest.TestCase):
    """Tests for optional trimming of trailing zeros in formatted values."""

    def _make_postprocessor(self, trim=True):
        pp = object.__new__(PostProcessor)
        pp.values = {
            "OUTPUT_UNITS": OutputUnits.METRIC,
            "AXIS_PRECISION": 3,
            "FEED_PRECISION": 3,
            "SPINDLE_DECIMALS": 0,
            "TRIM_TRAILING_ZEROS": trim,
        }
        return pp

    def test_preference_is_disabled_by_default(self):
        schema = PostProcessor.get_common_property_schema()
        prop = next(item for item in schema if item["name"] == "trim_trailing_zeros")

        self.assertFalse(prop["default"])

    def test_axis_formatting_unchanged_when_disabled(self):
        pp = self._make_postprocessor(trim=False)

        self.assertEqual(pp.format_parameter("X", 10.0), "10.000")
        self.assertEqual(pp.format_parameter("Y", 0.0), "0.000")

    def test_axis_formatting_trims_trailing_zeros_when_enabled(self):
        pp = self._make_postprocessor(trim=True)

        self.assertEqual(pp.format_parameter("X", 10.0), "10.0")
        self.assertEqual(pp.format_parameter("Y", 0.0), "0.0")
        self.assertEqual(pp.format_parameter("Z", -7.945), "-7.945")
        self.assertEqual(pp.format_parameter("X", 12.340), "12.34")

    def test_angle_formatting_trims_trailing_zeros_when_enabled(self):
        pp = self._make_postprocessor(trim=True)

        self.assertEqual(pp.format_parameter("A", 10.0), "10.0")
        self.assertEqual(pp.format_parameter("B", 0.0), "0.0")
        self.assertEqual(pp.format_parameter("C", -7.945), "-7.945")

    def test_feed_formatting_is_not_affected(self):
        pp = self._make_postprocessor(trim=True)

        self.assertEqual(pp.format_parameter("F", 10.0), "600.000")
