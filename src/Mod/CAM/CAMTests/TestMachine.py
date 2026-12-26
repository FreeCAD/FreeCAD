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
import tempfile
import pathlib
from unittest import mock
import CAMTests.PathTestUtils as PathTestUtils
from Machine.models import library
from Machine.models.machine import (
    Machine,
    Toolhead,
    ToolheadType,
    OutputOptions,
    OutputUnits,
    HeaderOptions,
    CommentOptions,
    FormattingOptions,
    PrecisionOptions,
    DuplicateOptions,
    ProcessingOptions,
    MachineFactory,
)


class TestMachineDataclass(PathTestUtils.PathTestBase):
    """Test the unified Machine dataclass"""

    def setUp(self):
        """Set up test fixtures"""
        self.default_machine = Machine()

    def test_default_initialization(self):
        """Test that Machine initializes with sensible defaults"""
        machine = Machine()

        # Basic identification
        self.assertEqual(machine.name, "Default Machine")
        self.assertEqual(machine.manufacturer, "")
        self.assertEqual(machine.description, "")

        # Machine type is derived from axes configuration
        self.assertEqual(machine.machine_type, "custom")  # No axes configured yet

        # Add axes and verify machine type updates
        machine.add_linear_axis("X", FreeCAD.Vector(1, 0, 0))
        machine.add_linear_axis("Y", FreeCAD.Vector(0, 1, 0))
        self.assertEqual(machine.machine_type, "custom")  # Still missing Z axis

        machine.add_linear_axis("Z", FreeCAD.Vector(0, 0, 1))
        self.assertEqual(machine.machine_type, "xyz")  # Now has XYZ axes

        # Add rotary axes and verify machine type updates
        machine.add_rotary_axis("A", FreeCAD.Vector(1, 0, 0), -120, 120)
        self.assertEqual(machine.machine_type, "xyza")

        machine.add_rotary_axis("C", FreeCAD.Vector(0, 0, 1), -360, 360)
        self.assertEqual(machine.machine_type, "xyzac")

        # Units and versioning
        self.assertEqual(machine.configuration_units, "metric")
        self.assertEqual(machine.version, 1)
        self.assertIsNotNone(machine.freecad_version)

        # Post-processor defaults
        self.assertIsInstance(machine.output, OutputOptions)
        self.assertIsInstance(machine.processing, ProcessingOptions)
        self.assertEqual(machine.postprocessor_file_name, "")
        self.assertIsInstance(machine.postprocessor_properties, dict)

    def test_custom_initialization(self):
        """Test Machine initialization with custom values and verify machine_type is derived"""
        # Create a 5-axis machine (XYZAC)
        machine = Machine(
            name="Test Mill",
            manufacturer="ACME Corp",
            description="5-axis mill",
            configuration_units="imperial",
        )

        # Add axes to make it a 5-axis machine
        machine.add_linear_axis("X", FreeCAD.Vector(1, 0, 0))
        machine.add_linear_axis("Y", FreeCAD.Vector(0, 1, 0))
        machine.add_linear_axis("Z", FreeCAD.Vector(0, 0, 1))
        machine.add_rotary_axis("A", FreeCAD.Vector(1, 0, 0), -120, 120)
        machine.add_rotary_axis("C", FreeCAD.Vector(0, 0, 1), -360, 360)

        self.assertEqual(machine.name, "Test Mill")
        self.assertEqual(machine.manufacturer, "ACME Corp")
        self.assertEqual(machine.description, "5-axis mill")
        self.assertEqual(machine.machine_type, "xyzac")
        self.assertEqual(machine.configuration_units, "imperial")

    def test_configuration_units_property(self):
        """Test configuration_units property returns correct values"""
        metric_machine = Machine(configuration_units="metric")
        self.assertEqual(metric_machine.configuration_units, "metric")

        imperial_machine = Machine(configuration_units="imperial")
        self.assertEqual(imperial_machine.configuration_units, "imperial")


class TestOutputOptions(PathTestUtils.PathTestBase):
    """Test OutputOptions dataclass"""

    def test_default_initialization(self):
        """Test OutputOptions initialization with defaults"""
        opts = OutputOptions()

        self.assertEqual(opts.units, OutputUnits.METRIC)
        self.assertTrue(opts.output_tool_length_offset)
        self.assertFalse(opts.remote_post)
        self.assertTrue(opts.output_header)

        self.assertTrue(opts.header.include_date)
        self.assertTrue(opts.header.include_description)
        self.assertTrue(opts.header.include_document_name)
        self.assertTrue(opts.header.include_machine_name)
        self.assertTrue(opts.header.include_project_file)
        self.assertTrue(opts.header.include_units)
        self.assertTrue(opts.header.include_tool_list)
        self.assertTrue(opts.header.include_fixture_list)

        self.assertTrue(opts.comments.enabled)
        self.assertEqual(opts.comments.symbol, "(")
        self.assertFalse(opts.comments.include_operation_labels)
        self.assertTrue(opts.comments.include_blank_lines)
        self.assertFalse(opts.comments.output_bcnc_comments)

        self.assertFalse(opts.formatting.line_numbers)
        self.assertEqual(opts.formatting.line_number_start, 100)
        self.assertEqual(opts.formatting.line_number_prefix, "N")
        self.assertEqual(opts.formatting.line_increment, 10)
        self.assertEqual(opts.formatting.command_space, " ")
        self.assertEqual(opts.formatting.end_of_line_chars, "\n")

        self.assertEqual(opts.precision.axis, 3)
        self.assertEqual(opts.precision.feed, 3)
        self.assertEqual(opts.precision.spindle, 0)

        self.assertTrue(opts.duplicates.commands)
        self.assertTrue(opts.duplicates.parameters)

    def test_custom_initialization(self):
        """Test OutputOptions initialization with custom values"""
        opts = OutputOptions(
            units=OutputUnits.IMPERIAL,
            output_tool_length_offset=False,
            output_header=False,
            header=HeaderOptions(include_date=False, include_tool_list=False),
            comments=CommentOptions(enabled=False, symbol=";"),
            formatting=FormattingOptions(
                line_numbers=True,
                line_number_start=10,
                line_number_prefix="L",
                line_increment=5,
                command_space="",
                end_of_line_chars="\r\n",
            ),
            precision=PrecisionOptions(axis=4, feed=2, spindle=1),
            duplicates=DuplicateOptions(commands=False, parameters=False),
        )

        self.assertEqual(opts.units, OutputUnits.IMPERIAL)
        self.assertFalse(opts.output_tool_length_offset)
        self.assertFalse(opts.output_header)
        self.assertFalse(opts.header.include_date)
        self.assertFalse(opts.header.include_tool_list)
        self.assertTrue(opts.header.include_description)
        self.assertFalse(opts.comments.enabled)
        self.assertEqual(opts.comments.symbol, ";")
        self.assertTrue(opts.formatting.line_numbers)
        self.assertEqual(opts.formatting.line_number_start, 10)
        self.assertEqual(opts.formatting.line_number_prefix, "L")
        self.assertEqual(opts.formatting.line_increment, 5)
        self.assertEqual(opts.formatting.command_space, "")
        self.assertEqual(opts.formatting.end_of_line_chars, "\r\n")
        self.assertEqual(opts.precision.axis, 4)
        self.assertEqual(opts.precision.feed, 2)
        self.assertEqual(opts.precision.spindle, 1)
        self.assertFalse(opts.duplicates.commands)
        self.assertFalse(opts.duplicates.parameters)

    def test_equality(self):
        """Test OutputOptions equality comparison"""
        opts1 = OutputOptions()
        opts2 = OutputOptions()
        self.assertEqual(opts1, opts2)

        opts2.comments.enabled = False
        self.assertNotEqual(opts1, opts2)

    def test_nested_defaults_are_not_shared(self):
        """Each OutputOptions gets its own nested option objects"""
        opts1 = OutputOptions()
        opts2 = OutputOptions()
        opts2.formatting.line_numbers = True
        self.assertFalse(opts1.formatting.line_numbers)


class TestProcessingOptions(PathTestUtils.PathTestBase):
    """Test ProcessingOptions dataclass"""

    def test_default_initialization(self):
        """Test ProcessingOptions initialization with defaults"""
        opts = ProcessingOptions()

        # Default values
        self.assertFalse(opts.early_tool_prep)
        self.assertFalse(opts.filter_inefficient_moves)
        self.assertFalse(opts.split_arcs)
        self.assertFalse(opts.translate_rapid_moves)
        self.assertIsNone(opts.return_to)

    def test_custom_initialization(self):
        """Test ProcessingOptions initialization with custom values"""
        opts = ProcessingOptions(
            early_tool_prep=True,
            filter_inefficient_moves=True,
            split_arcs=True,
            translate_rapid_moves=True,
            return_to=(10.0, 20.0, 30.0),
        )

        # Verify custom values
        self.assertTrue(opts.early_tool_prep)
        self.assertTrue(opts.filter_inefficient_moves)
        self.assertTrue(opts.split_arcs)
        self.assertTrue(opts.translate_rapid_moves)
        self.assertEqual(opts.return_to, (10.0, 20.0, 30.0))

    def test_equality(self):
        """Test ProcessingOptions equality comparison"""
        opts1 = ProcessingOptions()
        opts2 = ProcessingOptions()
        self.assertEqual(opts1, opts2)

        opts2.filter_inefficient_moves = True
        self.assertNotEqual(opts1, opts2)


class TestToolhead(PathTestUtils.PathTestBase):
    """Test Toolhead dataclass"""

    def test_toolhead_initialization(self):
        """Test Toolhead initialization with defaults"""
        toolhead = Toolhead(
            name="Main Toolhead",
            max_power_kw=5.5,
            max_rpm=24000,
            min_rpm=1000,
            tool_change="automatic",
        )

        self.assertEqual(toolhead.name, "Main Toolhead")
        self.assertEqual(toolhead.max_power_kw, 5.5)
        self.assertEqual(toolhead.max_rpm, 24000)
        self.assertEqual(toolhead.min_rpm, 1000)
        self.assertEqual(toolhead.tool_change, "automatic")
        # Default toolhead_wait should be 0.0
        self.assertEqual(toolhead.toolhead_wait, 0.0)

    def test_toolhead_serialization(self):
        """Test to_dict and from_dict"""
        toolhead = Toolhead(
            name="Test Toolhead",
            id="toolhead-001",
            max_power_kw=3.0,
            max_rpm=18000,
            min_rpm=500,
            tool_change="manual",
            toolhead_wait=1.5,
        )

        data = toolhead.to_dict()
        self.assertEqual(data["name"], "Test Toolhead")
        self.assertEqual(data["id"], "toolhead-001")
        self.assertEqual(data["max_power_kw"], 3.0)
        self.assertEqual(data["toolhead_wait"], 1.5)

        restored = Toolhead.from_dict(data)
        self.assertEqual(restored.name, toolhead.name)
        self.assertEqual(restored.id, toolhead.id)
        self.assertEqual(restored.max_power_kw, toolhead.max_power_kw)
        self.assertEqual(restored.toolhead_wait, toolhead.toolhead_wait)

    def test_toolhead_wire_edm_from_dict(self):
        """Regression: wire_edm must deserialize to a valid toolhead type"""
        toolhead = Toolhead.from_dict({"name": "EDM Head", "toolhead_type": "wire_edm"})

        self.assertEqual(toolhead.toolhead_type, ToolheadType.WIRE_EDM)
        self.assertTrue(toolhead.is_wire_edm())
        self.assertTrue(toolhead.capabilities.has_pulse_control)
        self.assertTrue(toolhead.capabilities.uses_water)
        self.assertFalse(toolhead.capabilities.can_rotate)

    def test_toolhead_type_display_names(self):
        """Display names should be properly capitalized, including abbreviations"""
        self.assertEqual(ToolheadType.WIRE_EDM.display_name, "Wire EDM")
        for toolhead_type in ToolheadType:
            self.assertNotIn("_", toolhead_type.display_name)


class TestMachineFactory(PathTestUtils.PathTestBase):
    """Test MachineFactory class for loading/saving configurations"""

    def setUp(self):
        """Set up test fixtures with temporary directory"""
        self.temp_dir = tempfile.mkdtemp()
        self.temp_path = pathlib.Path(self.temp_dir)
        MachineFactory.set_config_directory(self.temp_dir)

    def tearDown(self):
        """Clean up temporary directory"""
        import shutil

        if self.temp_path.exists():
            shutil.rmtree(self.temp_path)

    def test_set_and_get_config_directory(self):
        """Test setting and getting configuration directory"""
        test_dir = self.temp_path / "test_configs"
        MachineFactory.set_config_directory(test_dir)

        config_dir = MachineFactory.get_config_directory()
        self.assertEqual(config_dir, test_dir)
        self.assertTrue(config_dir.exists())

    def test_save_and_load_configuration(self):
        """Test saving and loading a machine configuration"""
        # Create a test machine
        machine = Machine(
            name="Test Machine",
            manufacturer="Test Corp",
            description="Test description",
            configuration_units="metric",
        )

        # Add axes to make it an XYZ machine
        machine.add_linear_axis("X", FreeCAD.Vector(1, 0, 0))
        machine.add_linear_axis("Y", FreeCAD.Vector(0, 1, 0))
        machine.add_linear_axis("Z", FreeCAD.Vector(0, 0, 1))

        # Add a toolhead
        toolhead = Toolhead(
            name="Main Toolhead",
            max_power_kw=5.5,
            max_rpm=24000,
            min_rpm=1000,
        )
        machine.toolheads.append(toolhead)

        # Save configuration
        filepath = MachineFactory.save_configuration(machine, "test_machine.fcm")
        self.assertTrue(filepath.exists())

        # Load configuration
        loaded_machine = MachineFactory.load_configuration("test_machine.fcm")

        # Verify loaded data
        self.assertEqual(loaded_machine.name, "Test Machine")
        self.assertEqual(loaded_machine.manufacturer, "Test Corp")
        self.assertEqual(loaded_machine.description, "Test description")
        self.assertEqual(loaded_machine.machine_type, "xyz")
        self.assertEqual(loaded_machine.configuration_units, "metric")
        self.assertEqual(len(loaded_machine.toolheads), 1)
        self.assertEqual(loaded_machine.toolheads[0].name, "Main Toolhead")

    def test_save_configuration_auto_filename(self):
        """Test saving with automatic filename generation"""
        machine = Machine(name="My Test Machine")

        filepath = MachineFactory.save_configuration(machine)

        # Should create file with sanitized name
        self.assertTrue(filepath.exists())
        self.assertEqual(filepath.name, "My_Test_Machine.fcm")

    def test_load_nonexistent_file(self):
        """Test loading a file that doesn't exist"""
        with self.assertRaises(FileNotFoundError):
            MachineFactory.load_configuration("nonexistent.fcm")

    def test_create_default_machine_data(self):
        """Test creating default machine data dictionary"""
        data = MachineFactory.create_default_machine_data()

        self.assertIsInstance(data, dict)
        # The data structure has nested "machine" key
        self.assertIn("machine", data)
        self.assertEqual(data["machine"]["name"], "New Machine")
        self.assertIn("toolheads", data["machine"])

    def test_list_configuration_files(self):
        """Test listing available configuration files"""
        # Create some test configurations
        machine1 = Machine(name="Machine 1")
        machine2 = Machine(name="Machine 2")

        MachineFactory.save_configuration(machine1, "machine1.fcm")
        MachineFactory.save_configuration(machine2, "machine2.fcm")

        # List configurations
        configs = MachineFactory.list_configuration_files()

        # Only real machine files, no placeholder entry
        self.assertGreaterEqual(len(configs), 2)
        self.assertTrue(all(path is not None for name, path in configs))

        # Check that our machines are in the list (by display name, not filename)
        names = [name for name, path in configs]
        self.assertIn("Machine 1", names)
        self.assertIn("Machine 2", names)

    def test_list_configurations(self):
        """Test listing configuration names"""
        machine = Machine(name="Test Machine")
        MachineFactory.save_configuration(machine, "test.fcm")

        configs = MachineFactory.list_configurations()

        self.assertIsInstance(configs, list)
        # Returns display name from JSON, not filename
        self.assertIn("Test Machine", configs)

    def test_delete_configuration(self):
        """Test deleting a configuration file"""
        machine = Machine(name="To Delete")
        filepath = MachineFactory.save_configuration(machine, "delete_me.fcm")

        self.assertTrue(filepath.exists())

        # Delete the configuration
        result = MachineFactory.delete_configuration("delete_me.fcm")
        self.assertTrue(result)
        self.assertFalse(filepath.exists())

        # Try deleting again (should return False)
        result = MachineFactory.delete_configuration("delete_me.fcm")
        self.assertFalse(result)

    def test_get_builtin_config(self):
        """Test getting built-in machine configurations"""
        # Test each built-in config type
        config_types = ["XYZ", "XYZAC", "XYZBC", "XYZA", "XYZB"]

        for config_type in config_types:
            machine = MachineFactory.get_builtin_config(config_type)
            self.assertIsInstance(machine, Machine)
            self.assertIsNotNone(machine.name)

    def test_get_builtin_config_invalid_type(self):
        """Test getting built-in config with invalid type"""
        with self.assertRaises(ValueError):
            MachineFactory.get_builtin_config("INVALID")

    def test_serialization_roundtrip(self):
        """Test full serialization roundtrip with complex machine"""
        # Create a complex machine with all components
        machine = Machine(
            name="Complex Machine",
            manufacturer="Test Mfg",
            description="Full featured machine",
            configuration_units="metric",
        )

        # Add toolhead
        machine.toolheads.append(
            Toolhead(
                name="Main",
                max_power_kw=7.5,
                max_rpm=30000,
            )
        )

        # Configure post-processor settings
        machine.output.comments.enabled = False
        machine.output.precision.axis = 4
        machine.output.formatting.line_increment = 5

        # line_increment is set to default 10 in OutputOptions

        # Save and load
        filepath = MachineFactory.save_configuration(machine, "complex.fcm")
        loaded = MachineFactory.load_configuration(filepath)

        # Verify all components
        self.assertEqual(loaded.name, machine.name)
        self.assertEqual(loaded.manufacturer, machine.manufacturer)
        self.assertEqual(len(loaded.toolheads), 1)
        self.assertFalse(loaded.output.comments.enabled)
        self.assertEqual(loaded.output.precision.axis, 4)
        self.assertEqual(loaded.output.formatting.line_increment, 5)

    def test_unknown_keys_survive_load_and_save(self):
        """Keys this FreeCAD does not read come back out of a load and save, every time."""
        machine = Machine.create_4axis_A_config()
        machine.toolheads.append(Toolhead(name="Main"))
        data = machine.to_dict()
        data["newer_section"] = {"nested": [1, 2]}
        data["machine"]["newer_key"] = "kept"
        data["machine"]["axes"]["A"]["newer_axis_key"] = 3
        data["machine"]["toolheads"][0]["newer_toolhead_key"] = True
        data["output"]["comments"]["newer_comment_key"] = ";"

        saved = Machine.from_dict(Machine.from_dict(data).to_dict()).to_dict()
        self.assertEqual(saved["newer_section"], {"nested": [1, 2]})
        self.assertEqual(saved["machine"]["newer_key"], "kept")
        self.assertEqual(saved["machine"]["axes"]["A"]["newer_axis_key"], 3)
        self.assertTrue(saved["machine"]["toolheads"][0]["newer_toolhead_key"])
        self.assertEqual(saved["output"]["comments"]["newer_comment_key"], ";")

        # an edit still wins over what the file had, and a deleted axis takes its keys with it
        loaded = Machine.from_dict(data)
        loaded.name = "Edited"
        del loaded.rotary_axes["A"]
        saved = loaded.to_dict()
        self.assertEqual(saved["machine"]["name"], "Edited")
        self.assertNotIn("A", saved["machine"]["axes"])
        self.assertNotIn("unknown_keys", saved)
        self.assertEqual(saved["machine"]["newer_key"], "kept")

    def test_unknown_toolhead_keys_stay_with_their_toolhead(self):
        """A removed or reordered toolhead does not hand its unknown keys to another."""
        machine = Machine.create_3axis_config()
        machine.toolheads = [Toolhead(name="T0"), Toolhead(name="T1")]
        data = machine.to_dict()
        data["machine"]["toolheads"][0]["newer_toolhead_key"] = "T0's"

        loaded = Machine.from_dict(data)
        loaded.toolheads.pop(0)
        (remaining,) = loaded.to_dict()["machine"]["toolheads"]
        self.assertEqual(remaining["name"], "T1")
        self.assertNotIn("newer_toolhead_key", remaining)

        loaded = Machine.from_dict(data)
        loaded.toolheads.reverse()
        first, second = loaded.to_dict()["machine"]["toolheads"]
        self.assertNotIn("newer_toolhead_key", first)
        self.assertEqual(second["name"], "T0")
        self.assertEqual(second["newer_toolhead_key"], "T0's")

    def test_unknown_axis_keys_stay_with_their_axis(self):
        """An axis built new under an old name, as the editor's Type does, starts clean."""
        data = Machine.create_AC_table_config().to_dict()
        data["machine"]["axes"]["C"]["newer_axis_key"] = "old C's"
        data["machine"]["axes"]["X"]["newer_axis_key"] = "X's"

        loaded = Machine.from_dict(data)
        loaded.rotary_axes["A"].min_limit = -90
        self.assertEqual(loaded.to_dict()["machine"]["axes"]["C"]["newer_axis_key"], "old C's")

        loaded._initialize_from_machine_type("xyzbc")
        axes = loaded.to_dict()["machine"]["axes"]
        self.assertIn("C", axes)
        self.assertNotIn("newer_axis_key", axes["C"])
        self.assertNotIn("newer_axis_key", axes["X"])

    def test_cleared_optional_key_stays_cleared(self):
        """A key this FreeCAD writes only when set is not brought back once cleared."""
        machine = Machine.create_3axis_config()
        machine.processing.return_to = (0, 0, 10)
        loaded = Machine.from_dict(machine.to_dict())
        loaded.processing.return_to = None
        self.assertNotIn("return_to", loaded.to_dict()["processing"])

    def test_register_addon_machine_dir(self):
        """register_addon_machine_dir() adds path to _addon_machine_dirs without duplicates.

        Given: a temporary directory not yet registered
        When: register_addon_machine_dir() is called twice with the same path
        Then: _addon_machine_dirs contains it exactly once
        """
        with tempfile.TemporaryDirectory() as tmpdir:
            p = pathlib.Path(tmpdir)
            before = len(MachineFactory._addon_machine_dirs)
            MachineFactory.register_addon_machine_dir(p)
            self.assertEqual(len(MachineFactory._addon_machine_dirs), before + 1)
            MachineFactory.register_addon_machine_dir(p)  # second call — no duplicate
            self.assertEqual(len(MachineFactory._addon_machine_dirs), before + 1)
            MachineFactory._addon_machine_dirs[:] = [
                (ns, d) for ns, d in MachineFactory._addon_machine_dirs if d != p
            ]

    def test_list_addon_templates(self):
        """list_addon_templates() returns machines from registered addon dirs.

        Given: a registered addon directory containing one .fcm file with name "Addon Machine"
        When: list_addon_templates() is called
        Then: "Addon Machine" appears in the returned display names
        """
        import json

        with tempfile.TemporaryDirectory() as tmpdir:
            p = pathlib.Path(tmpdir)
            fcm = {"machine": {"name": "Addon Machine", "axes": {}, "toolheads": []}}
            (p / "addon_machine.fcm").write_text(json.dumps(fcm))
            MachineFactory.register_addon_machine_dir(p)
            templates = MachineFactory.list_addon_templates()
            names = [dn for _ns, dn, _path in templates]
            self.assertIn("Addon Machine", names)
            MachineFactory._addon_machine_dirs[:] = [
                (ns, d) for ns, d in MachineFactory._addon_machine_dirs if d != p
            ]

    def test_get_machine_from_addon(self):
        """get_machine() can load a machine from a registered addon directory.

        Given: a registered addon directory containing a valid .fcm file
              for "Addon Test Machine"
        When: get_machine("Addon Test Machine") is called
        Then: a Machine object with name "Addon Test Machine" is returned
        """
        with tempfile.TemporaryDirectory() as tmpdir:
            p = pathlib.Path(tmpdir)
            machine = Machine(name="Addon Test Machine")
            import json

            (p / "addon_test.fcm").write_text(json.dumps(machine.to_dict()))
            MachineFactory.register_addon_machine_dir(p)
            loaded = MachineFactory.get_machine("Addon Test Machine")
            self.assertIsInstance(loaded, Machine)
            self.assertEqual(loaded.name, "Addon Test Machine")
            MachineFactory._addon_machine_dirs[:] = [
                (ns, d) for ns, d in MachineFactory._addon_machine_dirs if d != p
            ]

    def test_list_configurations_includes_addon(self):
        """list_configurations() includes addon machine names.

        Given: a registered addon directory with a machine named "Community Mill"
        When: list_configurations() is called
        Then: "Community Mill" appears in the returned list
        """
        import json

        with tempfile.TemporaryDirectory() as tmpdir:
            p = pathlib.Path(tmpdir)
            fcm = {"machine": {"name": "Community Mill", "axes": {}, "toolheads": []}}
            (p / "community_mill.fcm").write_text(json.dumps(fcm))
            MachineFactory.register_addon_machine_dir(p)
            configs = MachineFactory.list_configurations()
            self.assertIn("Community Mill", configs)
            MachineFactory._addon_machine_dirs[:] = [
                (ns, d) for ns, d in MachineFactory._addon_machine_dirs if d != p
            ]

    def test_rescan_addon_dirs(self):
        """rescan_addon_dirs() makes the next tree request scan the Mod directories again.

        Given: the addon directories were scanned
        When: rescan_addon_dirs() is called
        Then: the scan flag is cleared, and get_addon_machine_tree() sets it again
        """
        MachineFactory.get_addon_machine_tree()
        self.assertTrue(MachineFactory._addon_dirs_scanned)
        MachineFactory.rescan_addon_dirs()
        self.assertFalse(MachineFactory._addon_dirs_scanned)
        MachineFactory.get_addon_machine_tree()
        self.assertTrue(MachineFactory._addon_dirs_scanned)


class TestMachinesAddonHint(PathTestUtils.PathTestBase):
    """The machine editor hint that points to the Machines addon."""

    def setUp(self):
        from Machine.ui.editor.machine_editor import machines_addon_hint_wanted

        self.wanted = machines_addon_hint_wanted
        # no machine library registered
        self.registered = mock.patch.object(library.MachineLibrary, "libraries", return_value=[])
        self.registered.start()

    def tearDown(self):
        self.registered.stop()

    def test_shown_without_addons(self):
        """The hint shows when no addon supplies machines."""
        self.assertTrue(self.wanted([], True))

    def test_shown_with_other_addon(self):
        """A different machine addon does not hide the hint."""
        self.assertTrue(self.wanted([("VendorMachines", [])], True))

    def test_hidden_when_installed(self):
        """The hint hides when the Machines addon is in the addon tree."""
        tree = [("VendorMachines", []), ("Machines", [("file", "Mill", "/m.fcm")])]
        self.assertFalse(self.wanted(tree, True))

    def test_hidden_with_a_library(self):
        """The hint hides while a machine library is registered, as FreeCAD Commons does."""
        with mock.patch.object(library.MachineLibrary, "libraries", return_value=[("L", "/lib")]):
            self.assertFalse(self.wanted([], True))

    def test_hidden_when_dismissed(self):
        """The hint stays hidden after the user dismissed it."""
        self.assertFalse(self.wanted([], False))
