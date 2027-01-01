# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2014 Yorik van Havre
# SPDX-FileCopyrightText: 2014 sliptonic
# SPDX-FileCopyrightText: 2022 Larry Woestman
# SPDX-FileCopyrightText: 2024 Ondsel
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

"""
The base classes for post processors in the CAM workbench.
"""

import argparse
import importlib.util
import json
import os
import re
import sys
import itertools
from typing import Any
import datetime
from contextlib import contextmanager
from itertools import groupby
from dataclasses import replace

import FreeCAD
import Constants
import Path
import Path.Post.UtilsArguments as PostUtilsArguments
import Path.Post.UtilsExport as PostUtilsExport
from Path.Post import PostList
import Path.Post.Utils as PostUtils
from Path.Post.PostList import Postable
from Path.Post.DrillCycleExpander import DrillCycleExpander
from Path.Post import TiltedWorkPlane
from Path.Post.UtilsParse import format_command_line
from Path.Post.PathOptimizationUtils import modal_gcode, modal_axis
from Path.Post.CAMErrors import CAMError, CAMValueError, CAMAttributeError, CAMNotImplementedError
from Path.Base.MachineState import MachineState
import Path.Base.FeedRate as PathFeedRate
import Path.Base.Util as PathUtil
from Machine.models.machine import (
    MachineFactory,
    OutputUnits,
    PrecisionOptions,
    ToolheadType,
)
from PathScripts.PathUtils import getOperations

translate = FreeCAD.Qt.translate

Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

debug = False
if debug:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


def trim_trailing_zeros(value: str) -> str:
    """Remove insignificant trailing zeros while keeping one decimal place."""
    if "." not in value:
        return value

    value = value.rstrip("0").rstrip(".")

    if "." not in value:
        value += ".0"

    return value


def _clean_line_breaks(string: str) -> str:
    """Put a comment's text on one line: each line break becomes one space.

    Text after a line break would be written as its own line of G-code, and
    the machine would run it. Text without line breaks is returned unchanged.
    """
    if "\n" not in string and "\r" not in string:
        return string
    # \r\n first, so that it gives one space and not two
    return string.replace("\r\n", " ").replace("\r", " ").replace("\n", " ").strip()


def _sanitize_comment(string) -> str:
    """shared sanitizer"""
    # extra () could be confusing
    return _clean_line_breaks(string).replace("(", "[").replace(")", "]")


class _HeaderBuilder:
    """Builder class for constructing G-code header with structured data storage."""

    def __init__(self):
        """Initialize the header builder with empty data structures."""
        self._exporter = None
        self._machine = None
        self._post_processor = None
        self._cam_file = None
        self._project_file = None
        self._output_units = None
        self._document_name = None
        self._description = None
        self._author = None
        self._output_time = None
        self._tools = []  # List of (tool_number, tool_name) tuples
        self._fixtures = []  # List of fixture names
        self._notes = []  # list of notes

    def add_exporter_info(self, exporter: str = "FreeCAD"):
        """Add exporter information to the header."""
        self._exporter = exporter

    def add_machine_info(self, machine: str):
        """Add machine information to the header."""
        self._machine = machine

    def add_post_processor(self, name: str):
        """Add post processor name to the header."""
        self._post_processor = name

    def add_cam_file(self, filename: str):
        """Add CAM file information to the header."""
        self._cam_file = filename

    def add_project_file(self, filename: str):
        """Add project file information to the header."""
        self._project_file = filename

    def add_output_units(self, units: str):
        """Add output units information to the header."""
        self._output_units = units

    def add_document_name(self, name: str):
        """Add document name to the header."""
        self._document_name = name

    def add_description(self, description: str):
        """Add description to the header."""
        self._description = description

    def add_author(self, author: str):
        """Add author information to the header."""
        self._author = author

    def add_output_time(self, timestamp: str):
        """Add output timestamp to the header."""
        self._output_time = timestamp

    def add_tool(self, tool_number: int, tool_name: str):
        """Add a tool to the header."""
        self._tools.append((tool_number, tool_name))

    def add_fixture(self, fixture_name: str):
        """Add a fixture to the header."""
        self._fixtures.append(fixture_name)

    def add_note(self, note: str):
        """Add a note to the header."""
        self._notes.append(note)

    @property
    def Path(self) -> Path.Path:
        """Return a Path.Path containing Path.Commands as G-code comments for the header."""
        commands = []

        # Add exporter info
        if self._exporter:
            commands.append(Path.Command(f"(Exported by {self._exporter})"))

        # Add machine info
        if self._machine:
            commands.append(Path.Command(f"(Machine: {self._machine})"))

        # Add post processor info
        if self._post_processor:
            commands.append(Path.Command(f"(Post Processor: {self._post_processor})"))

        # Add CAM file info
        if self._cam_file:
            commands.append(Path.Command(f"(Cam File: {self._cam_file})"))

        # Add project file info
        if self._project_file:
            commands.append(Path.Command(f"(Project File: {self._project_file})"))

        # Add output units info
        if self._output_units:
            commands.append(Path.Command(f"(Output Units: {self._output_units})"))

        # Add document name
        if c := self._document_name:
            commands.append(Path.Command(f"(Document: {_sanitize_comment(c)})"))

        # Add description
        if c := self._description:
            commands.append(Path.Command(f"(Description: {_sanitize_comment(c)})"))

        # Add author info
        if c := self._author:
            commands.append(Path.Command(f"(Author: {_sanitize_comment(c)})"))

        # Add output time
        if self._output_time:
            commands.append(Path.Command(f"(Output Time: {self._output_time})"))

        # Add tools
        for tool_number, tool_name in self._tools:
            commands.append(Path.Command(f"(T{tool_number}={_sanitize_comment(tool_name)})"))

        # Add fixtures (if needed in header)
        for fixture in self._fixtures:
            commands.append(Path.Command(f"(Fixture: {_sanitize_comment(fixture)})"))

        # Add notes
        for note in self._notes:
            commands.append(Path.Command(f"(Note: {_sanitize_comment(note)})"))

        return Path.Path(commands)


#
# Define some types that are used throughout this file.
#
Defaults = dict[str, bool]
FormatHelp = str
GCodeOrNone = str | None
GCodeSections = list[tuple[str, GCodeOrNone]]
Parser = argparse.ArgumentParser
ParserArgs = None | str | argparse.Namespace
Postables = list | list[tuple[str, list]]
Section = tuple[str, list]
Sublist = list
Units = str
Values = dict[str, Any]
Visible = dict[str, bool]


# ---------------------------------------------------------------------------
# Property scope
# ---------------------------------------------------------------------------
#
# Every entry in a postprocessor property schema declares a *scope*: the tier
# at which the property may be edited.  The scopes correspond one-to-one with
# the merge tiers in build_configuration_bundle().
#
SCOPE_MACHINE = "machine"
"""Edited in the machine editor only; suppressed in the post-processing dialog.
Persisted in the .fcm machine file.  Use for properties that describe the
machine or controller itself and must not vary between runs."""

SCOPE_JOB = "job"
"""Edited in the machine editor (which sets the default) and overridable per
run on the post-processing dialog's Options tab.  Persisted in the .fcm file;
per-run changes go through Job.PostProcessorPropertyOverrides."""

SCOPE_RUN = "run"
"""Edited only on the post-processing dialog's Overview tab.  Never shown in
the machine editor and never written back to the .fcm file - the value applies
to a single export."""

SCOPE_INTERNAL = "internal"
"""Never presented in any UI.  Use for schema entries that exist so the
postprocessor can read them from the configuration bundle but which are
derived rather than user-set."""

VALID_SCOPES = (SCOPE_MACHINE, SCOPE_JOB, SCOPE_RUN, SCOPE_INTERNAL)

#: Scope assumed when a schema entry declares none.  Matches the historical
#: behaviour of postprocessor-specific properties without a "runtime" key.
DEFAULT_SCOPE = SCOPE_JOB


def property_scope(prop: dict[str, Any]) -> str:
    """Return the scope of a property schema entry.

    Reads the "scope" key.  For backwards compatibility with schemas written
    against the older API, a truthy "runtime" key is accepted as an alias for
    SCOPE_RUN.  Entries declaring neither get DEFAULT_SCOPE.

    An unrecognised scope is logged and treated as DEFAULT_SCOPE so that a
    typo in a third-party postprocessor degrades to a visible property rather
    than silently hiding it.

    Args:
        prop: A single property schema dictionary.

    Returns:
        One of VALID_SCOPES.
    """
    scope = prop.get("scope")
    if scope is None:
        # Deprecated: "runtime": True is the old spelling of scope "run".
        if prop.get("runtime", False):
            return SCOPE_RUN
        return DEFAULT_SCOPE
    if scope not in VALID_SCOPES:
        Path.Log.warning(
            f"Unknown property scope {scope!r} for property "
            f"{prop.get('name', '?')!r}; treating as {DEFAULT_SCOPE!r}"
        )
        return DEFAULT_SCOPE
    return scope


def properties_in_scope(schema, *scopes) -> list[dict[str, Any]]:
    """Filter a property schema down to the entries in the given scopes.

    Args:
        schema: A property schema (list of dicts), or None.
        *scopes: One or more scope constants to keep.

    Returns:
        The matching schema entries, in schema order.
    """
    if not schema:
        return []
    wanted = set(scopes)
    return [prop for prop in schema if property_scope(prop) in wanted]


# A Fixture word as the Job's Fixtures list spells it: G54-G59, G59.1-G59.3,
# or G54.1 with a P number.
_FIXTURE_WORD = re.compile(r"^G5[4-9](?:\.[1-9])?(?:\s+P\d+)?$", re.IGNORECASE)


def _tool_axis_tilted(placement):
    """Whether a work plane's tool axis leaves Z: what needs rotary axes.

    A plane with its Z up but an origin elsewhere, or a turned X, is not
    tilted; any three-axis machine cuts it from world coordinates."""
    z_up = FreeCAD.Vector(0, 0, 1)
    return not placement.Rotation.multVec(z_up).isEqual(z_up, 1e-6)


def _program_placement(job, source):
    """Where an operation's path goes in the Job's program: its Placement in
    the document, measured from the Job's zero (Workplane.toProgram). With the
    zero at the document's origin that is its Placement itself."""
    from Path.Main import Workplane as PathWorkplane

    return PathWorkplane.toProgram(job, getattr(source, "Placement", None) or FreeCAD.Placement())


_CODE_WORD = re.compile(r"([GMT])\s*(\d+(?:\.\d+)?)", re.IGNORECASE)
_BLOCK_WORD = re.compile(r"([A-Z])\s*([-+]?(?:\d+\.?\d*|\.\d+))", re.IGNORECASE)
_BLOCK_COMMENT = re.compile(r"\([^)]*\)|;[^\n]*")
# A retract to the top of Z travel in machine coordinates, as in G53 G0 Z0
_BLOCK_RETRACT = re.compile(
    r"^\s*(?:N\d+\s*)?(?:G0*0\s*)?G53\s*(?:G0*0\s*)?Z\s*\+?(?:0+\.?0*|\.0+)\s*$",
    re.IGNORECASE | re.MULTILINE,
)


def _code(name):
    """A G or M code in one spelling: G00 and G0 both give G0. A tool
    selection such as T6 gives T."""
    match = _CODE_WORD.fullmatch(name.strip())
    if not match:
        return name.upper()
    if match[1].upper() == "T":
        return Constants.GCODE_BARE_T[0]
    return f"{match[1].upper()}{float(match[2]):g}"


def _block_codes(text):
    """The G and M codes and T words of a text block, and whether it holds nothing
    else that could move the machine down or sideways: no axis word, expression,
    call or unknown word. A line that retracts to machine Z0 (G53 G0 Z0) is let
    through."""
    text = _BLOCK_RETRACT.sub("", _BLOCK_COMMENT.sub(" ", text))
    codes = []
    only_codes = not _BLOCK_WORD.sub("", text).strip()
    for letter, value in _BLOCK_WORD.findall(text):
        letter = letter.upper()
        if letter in ("G", "M", "T"):
            codes.append(f"{letter}{float(value):g}")
        elif letter not in ("S", "F", "H", "D", "P", "N"):
            only_codes = False
    return codes, only_codes


# XY before Z after a tool change moves held Z rapids past these and nothing else:
# they do not move the machine nor change where a Z rapid goes (T is a tool prep).
# G90 is among them because nothing is held under G91.
_XY_BEFORE_Z_CROSS = {
    _code(name)
    for name in Constants.GCODE_DWELL
    + Constants.GCODE_PLANE
    + Constants.GCODE_CYCLE_CANCEL
    + Constants.GCODE_ABSOLUTE
    + Constants.GCODE_FEED_UNITS_PER_MIN
    + Constants.GCODE_RETURN_MODE
    + Constants.MCODE_SPINDLE_ON
    + Constants.MCODE_COOLANT_ON
    + Constants.GCODE_BARE_T
}

# Before a Z rapid is held, these may also come between the tool change and the
# operation's first move: they change modes but do not move the machine.
_XY_BEFORE_Z_PASS = _XY_BEFORE_Z_CROSS | {
    _code(name)
    for name in Constants.GCODE_UNITS
    + Constants.GCODE_FIXTURES
    + ["G54.1", "G40"]
    + Constants.GCODE_TOOL_LENGTH_OFFSET
    + Constants.MCODE_SPINDLE_OFF
    + Constants.MCODE_COOLANT_OFF
}


def _block_passes(text, allowed=_XY_BEFORE_Z_PASS):
    """Whether a text block holds only comments and allowed codes."""
    codes, only_codes = _block_codes(text or "")
    return only_codes and {_code(code) for code in codes} <= allowed


def _blocks_after(texts, allowed=_XY_BEFORE_Z_PASS):
    """Whether the text blocks all hold only comments and allowed codes, and
    the distance mode, G90 or G91, that they leave set, or None."""
    mode = None
    for text in texts:
        for code in _block_codes(text or "")[0]:
            if code in ("G90", "G91"):
                mode = code
    return all(_block_passes(text, allowed) for text in texts), mode


class PostProcessorFactory:
    """Factory class for creating post processors."""

    @staticmethod
    def get_post_processor(job, postname):
        # Log initial debug message
        Path.Log.debug("PostProcessorFactory.get_post_processor()")

        # The name can come from a document; a path would run a file outside the search paths
        if os.path.basename(postname) != postname:
            raise ValueError(f"Invalid post processor name '{postname}'")

        # Posts have to be in a place we can find them
        paths = Path.Preferences.searchPathsPost()
        paths.extend(sys.path)

        module_name = f"{postname}_post"
        class_name = postname.title()
        Path.Log.debug(f"PostProcessorFactory.get_post_processor() - postname: {postname}")
        Path.Log.debug(f"PostProcessorFactory.get_post_processor() - module_name: {module_name}")
        Path.Log.debug(f"PostProcessorFactory.get_post_processor() - class_name: {class_name}")

        # Iterate all the paths to find the module
        for path in paths:
            module_path = os.path.join(path, f"{module_name}.py")
            if not os.path.isfile(module_path):
                continue

            spec = importlib.util.spec_from_file_location(module_name, module_path)

            if spec and spec.loader:
                module = importlib.util.module_from_spec(spec)
                try:
                    spec.loader.exec_module(module)
                    Path.Log.debug(f"found module {module_name} at {module_path}")

                except ModuleNotFoundError as e:
                    # skips if module actually doesn't exist
                    # throws if some error in executing it
                    Path.Log.debug(f"Failed to load {module_path}: {e}")
                    if f"'{module_name}'" not in str(e):
                        raise
                    continue

                try:
                    PostClass = getattr(module, class_name)
                except AttributeError:
                    # Return an instance of WrapperPost if no valid class is found
                    Path.Log.debug(f"Post processor {postname} is a script")
                    return WrapperPost(job, module_path, module_name)

                try:
                    Path.Log.debug(f"Found class {class_name} in module {module_name}")
                    return PostClass(job)
                except Exception as e:
                    # Log any other exception during instantiation
                    Path.Log.debug(f"Error instantiating {class_name}: {e}")
                    # If job is None (filtering context), try to return the class itself
                    # so the machine editor can check its schema methods
                    if job is None:

                        Path.Log.debug(
                            f"Returning uninstantiated class {class_name} for schema inspection"
                        )
                        # Return a mock instance that can be used for schema inspection
                        return PostClass.__new__(PostClass)
                    raise

        Path.Log.warning(
            f"Post processor '{postname}' found not in any search path. "
            f"Searched for '{module_name}.py' in {len(paths)} paths."
        )
        return CAMError(
            f"Post processor '{postname}', '{module_name}.py' not found in any search path: {paths}"
        )


def needsTcOp(oldTc, newTc):
    return PostList.needsTcOp(oldTc, newTc)


class PostProcessor:
    """Base Class.  All non-legacy postprocessors should inherit from this class."""

    # Which rotation strategies this post can emit for an operation on a
    # tilted work plane, by RotationStrategy value. The machine selects one;
    # a post that cannot write it refuses. "dwo" commands the rotaries and
    # emits the path in the frame the machine reaches, "twp" declares the
    # plane and emits the path in plane coordinates. "post_transform" emits
    # what "dwo" does with nothing on the control to follow the table, which
    # is right only when the work offset's zero lies on the rotary axes; a post
    # lists it where its controls are run that way.
    ROTATION_STRATEGIES = ("dwo", "twp")
    # Whether this post writes the control's dynamic work offset word itself
    # (Haas G254). Otherwise under DWO the machine's Post-Rotary Move has to.
    WRITES_DWO_COMMAND = False
    # The tilted-work-plane command family this post writes for "twp": the
    # control family is what selecting a post means. See
    # Path.Post.TiltedWorkPlane for the dialects.
    PLANE_COMMAND = TiltedWorkPlane.PlaneCommand.G68_2

    @classmethod
    def get_common_property_schema(cls) -> list[dict[str, Any]]:
        """
        Return schema for common properties that all postprocessors should expose.

        These are properties that apply to all postprocessors and define fundamental
        capabilities or behaviors. Subclasses can override this to change defaults
        but should generally include all common properties.

        Returns:
            List of common property schema dictionaries.
        """
        # Use centralized command lists from Constants
        all_supported_commands = (
            Constants.GCODE_SUPPORTED
            + Constants.GCODE_FIXTURES
            + Constants.MCODE_SUPPORTED
            + Constants.GCODE_NON_CONFORMING
        )

        return [  # FIXME: this list does not match _merge_machine_config(), nor machine_editor.py
            {
                "name": "file_extension",
                "scope": SCOPE_MACHINE,
                "type": "string",
                "label": translate("CAM", "File Extension"),
                "default": "nc",
                "help": translate(
                    "CAM",
                    "Default file extension for output files (without the dot). "
                    "Common extensions: nc, gcode, tap, ngc, sbp, etc.",
                ),
            },
            {
                "name": "supports_tool_radius_compensation",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate("CAM", "Tool Radius Compensation (G41/G42)"),
                "default": False,
                "help": translate(
                    "CAM",
                    "Enable if this postprocessor supports G41/G42 tool radius compensation commands. "
                    "When enabled, the postprocessor can output cutter compensation codes.",
                ),
            },
            {
                "name": "supported_commands",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Supported G-code Commands"),
                "default": "\n".join(all_supported_commands),
                "help": translate(
                    "CAM",
                    "List of G-code commands supported by this postprocessor (one per line). "
                    "Commands not in this list will be filtered out or cause warnings.",
                ),
            },
            {
                "name": "ignored_commands",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Ignore G-code Commands"),
                "default": "",
                "help": translate(
                    "CAM",
                    "List of G-code commands, "
                    "tolerated but ignored by this post-processor (one per line). "
                    "Commands in this list will be filtered out.",
                ),
            },
            {
                "name": "drill_cycles_to_translate",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Drill Cycles to Translate"),
                "default": "\n".join(Constants.EXPANDABLE_DRILL_CYCLES),
                "help": translate(
                    "CAM",
                    "List of drill cycle commands to translate to G0/G1 moves (one per line). "
                    f"Standard drill cycles: {', '.join(Constants.EXPANDABLE_DRILL_CYCLES)}. "
                    "Leave empty if postprocessor supports drill cycles natively.",
                ),
            },
            {
                "name": "preamble",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Preamble"),
                "default": "",
                "help": translate(
                    "CAM", "G-code commands inserted at the start of the program after the header."
                ),
            },
            {
                "name": "postamble",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Postamble"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted at the end of the program."),
            },
            {
                "name": "safetyblock",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Safety Block"),
                "default": "",
                "help": translate(
                    "CAM",
                    "Safety commands to reset machine to known safe condition (e.g., G40, G49, G80).",
                ),
            },
            {
                "name": "pre_job",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Pre-Job"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted before each Job."),
            },
            {
                "name": "post_job",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Post-Job"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted after each Job."),
            },
            {
                "name": "pre_fixture_change",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Pre-Fixture"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted before fixture change."),
            },
            {
                "name": "post_fixture_change",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Post-Fixture"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted after fixture change."),
            },
            {
                "name": "pre_operation",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Pre-Operation"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted before each operation."),
            },
            {
                "name": "post_operation",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Post-Operation"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted after each operation."),
            },
            {
                "name": "pre_tool_change",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Pre-Tool Change"),
                "default": "",
                "help": translate("CAM", "G-code commands inserted before tool changes."),
            },
            {
                "name": "post_tool_change",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Post-Tool Change"),
                "default": "",
                "help": translate(
                    "CAM",
                    "G-code to execute immediately after a tool change (M6), before the spindle is turned on. Use for a custom tool length offset routine, custom cutter compensation, or a return motion before the spindle starts.",
                ),
            },
            {
                "name": "tool_return",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Tool Return after tool changes"),
                "default": "",
                "help": translate(
                    "CAM",
                    "G-code to execute immediately after the spindle is turned on after a tool change.",
                ),
            },
            {
                "name": "pre_rotary_move",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Pre-Rotary Move"),
                "default": "",
                "help": translate(
                    "CAM",
                    "G-code commands inserted before the rotary axes move: before a rotary "
                    "positioning move, and before a tilted work plane is declared when the "
                    "control positions the axes itself. Put the moves that bring the tool clear "
                    "of the part here, in machine coordinates (for example G53 G0 Z0); an "
                    "operation's clearance height is measured in its own work plane and says "
                    "nothing about the tool while the table turns.",
                ),
            },
            {
                "name": "post_rotary_move",
                "scope": SCOPE_MACHINE,
                "type": "text",
                "label": translate("CAM", "Post-Rotary Move"),
                "default": "",
                "help": translate(
                    "CAM",
                    "G-code commands inserted after the rotary axes have moved, and after a "
                    "tilted work plane has been declared and aligned to.",
                ),
            },
            {
                "name": "twp_control_positions_rotaries",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate("CAM", "Tilted work plane: control positions the rotaries"),
                "default": True,
                "help": translate(
                    "CAM",
                    "The plane command positions the rotary axes itself (G53.1, TURN). Off, the "
                    "program commands them with a rotary move before declaring the plane.",
                ),
            },
            {
                "name": "twp_declare",
                "scope": SCOPE_MACHINE,
                "type": "string",
                "label": translate("CAM", "Tilted work plane: declare"),
                "default": "",
                "help": translate(
                    "CAM",
                    "The line that declares a tilted work plane, with {x} {y} {z} the plane's "
                    "origin and {a1} {a2} {a3} the plane command's angles. Empty uses the "
                    "plane command's own form.",
                ),
            },
            {
                "name": "twp_align",
                "scope": SCOPE_MACHINE,
                "type": "string",
                "label": translate("CAM", "Tilted work plane: align"),
                "default": "",
                "help": translate(
                    "CAM",
                    "The line that points the tool along a declared plane when the control "
                    "positions the rotary axes itself. Empty uses the plane command's own form.",
                ),
            },
            {
                "name": "twp_cancel",
                "scope": SCOPE_MACHINE,
                "type": "string",
                "label": translate("CAM", "Tilted work plane: cancel"),
                "default": "",
                "help": translate(
                    "CAM",
                    "The line that cancels a declared plane. Empty uses the plane command's "
                    "own form.",
                ),
            },
            {
                "name": "show_dialog",
                "scope": SCOPE_RUN,
                "type": "bool",
                "label": translate("CAM", "Show Pre-processing Dialogs"),
                "default": True,
                "help": translate(
                    "CAM",
                    "Show interactive dialogs during post-processing. "
                    "Disable for automated operation or testing.",
                ),
            },
            {
                "name": "parameter_order",
                "scope": SCOPE_MACHINE,
                "type": "text",  # one line
                "label": translate("CAM", "Generated Parameter Order for GCode"),
                "default": Constants.PARAMETER_ORDER,
                "help": translate("CAM", "Generated Parameter Order for GCode for output"),
            },
            {
                "name": "output_tool_length_offset",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate("CAM", "TLO after tool-change"),
                "default": True,
                "help": translate(
                    "CAM",
                    "Output a G43 TLO after tool-change",
                ),
            },
            {
                "name": "trim_trailing_zeros",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate("CAM", "Trim trailing zeros"),
                "default": False,
                "help": translate(
                    "CAM",
                    "Remove unnecessary trailing zeros from axis and angle values.",
                ),
            },
            {
                "name": "f_for_rapid_moves",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate("CAM", "Output F parameter for G0 (rapid)"),
                "default": False,
                "help": translate(
                    "CAM",
                    "Whether to output the F parameter for G0 (rapid moves)",
                ),
            },
            {
                "name": "translate_no_engagement_feed",
                "scope": SCOPE_MACHINE,
                "type": "bool",
                "label": translate(
                    "CAM", "Output non-engaging moves at the no-engagement feed rate"
                ),
                "default": False,
                "help": translate(
                    "CAM",
                    'Certain G0\'s become G1 for operations that have "No-Engagement Feedrate"',
                ),
            },
        ]

    @classmethod
    def get_property_schema(cls) -> list[dict[str, Any]]:
        """
        Return schema describing configurable properties for this postprocessor.

        This method should be overridden by subclasses to add postprocessor-specific
        properties. The common properties from get_common_property_schema() are
        automatically included.

        Each property is a dictionary with the following keys:
        - name: str - Internal property name (used as key in machine.postprocessor_properties)
        - type: str - Property type: 'bool', 'int', 'float', 'str', 'text', 'choice', 'file'
        - label: str - Human-readable label for the UI
        - default: Any - Default value for the property
        - scope: str - Where the property may be edited.  One of:
            SCOPE_MACHINE  ("machine")  machine editor only; suppressed in the
                                        post-processing dialog
            SCOPE_JOB      ("job")      machine editor sets the default; the
                                        dialog's Options tab overrides it per run
            SCOPE_RUN      ("run")      dialog Overview tab only; never shown in
                                        the machine editor, never persisted
            SCOPE_INTERNAL ("internal") never presented in any UI
          Omitting the key means SCOPE_JOB.  The deprecated "runtime": True is
          still honoured as an alias for SCOPE_RUN.
        - help: str - Help text describing the property
        - Additional type-specific keys:
          - For 'int'/'float': min, max, decimals (float only)
          - For 'choice': choices (list of valid values)
          - For 'file': filters (file type filters)

        Returns:
            List of property schema dictionaries. Empty list means no configurable properties.
        """
        return []

    @classmethod
    def get_full_property_schema(cls) -> list[dict[str, Any]]:
        """
        Return the complete property schema including both common and postprocessor-specific properties.

        This method combines common properties with postprocessor-specific properties.
        The machine editor should call this method to get all properties.

        Returns:
            List of all property schema dictionaries (common + specific).
        """
        common_props = cls.get_common_property_schema()
        specific_props = cls.get_property_schema()
        return common_props + specific_props

    def __init__(self, job, tooltip, tooltipargs, units, *args, **kwargs):
        self._tooltip = tooltip
        self._tooltipargs = tooltipargs
        self._units = units  # not used by MBPP
        self._args = args
        self._kwargs = kwargs
        self._optimize_start = None
        self._bcnc_postamble_commands = None
        self._operation = None

        # Reset this to None when not in-use (e.g. _convert_job_sections)
        # Use `with self.use_machine_state():`
        self.machine_state = None

        # The parsed command names of the ignored and supported text properties
        self._command_name_sets = {}

        # Handle job: can be single job or list of jobs
        if isinstance(job, list):
            self._jobs = job
            if len(self._jobs) == 0:
                raise CAMAttributeError("At least one job must be provided")

            # For now, only single job supported
            if len(self._jobs) > 1:
                raise CAMNotImplementedError(
                    "Multiple jobs are not yet supported. Please process one job at a time."
                )
            self._job = self._jobs[0]  # For backward compatibility

            # Validate all jobs have the same machine (if Machine attribute exists)
            if hasattr(self._jobs[0], "Machine"):
                machine_name = self._jobs[0].Machine
                for my_job in self._jobs[1:]:
                    if hasattr(my_job, "Machine") and my_job.Machine != machine_name:
                        raise CAMAttributeError(
                            f"All jobs must have the same machine '{machine_name}' (as in <{self._jobs[0].Label}>), saw '{my_job.Machine}'",
                            job=my_job,
                        )
        else:
            self._jobs = [job]
            self._job = job

        # Get machine
        if self._job is None:
            self._machine = None
        elif hasattr(self._job, "Machine"):
            try:
                machine = MachineFactory.get_machine(self._job.Machine)
                if machine is None:
                    # Machine not found in factory - allow manual assignment later
                    Path.Log.warning(
                        f"Machine '{self._job.Machine}' not found in factory. Machine can be set manually."
                    )
                    self._machine = None
                else:
                    self._machine = machine
            except FileNotFoundError as e:
                # Machine not found in factory - allow manual assignment later (e.g., in tests)
                # FIXME: if this is only for tests, remove it
                Path.Log.warning(
                    f"Machine '{self._job.Machine}' not found: {e}. Machine can be set manually."
                )
                self._machine = None
        else:
            # Job doesn't have Machine attribute yet (e.g., MockJob or legacy job)
            self._machine = None
        self.reinitialize()

        self._operations = []
        if isinstance(job, dict):
            # process only selected operations
            self._job = job["job"]
            self._operations = job["operations"]
        if not self._operations:
            # get all operations from 'Operations' group
            self._operations = getOperations(self._job)

    @classmethod
    def exists(cls, processor):
        return processor in Path.Preferences.allAvailablePostProcessors()

    @property
    def tooltip(self):
        """Get the tooltip text for the post processor."""
        raise CAMNotImplementedError(
            "Post-processor must implement abstract method", pp=self.__class__.__name__
        )

    @property
    def tooltipArgs(self) -> FormatHelp:
        return self.parser.format_help()

    @property
    def units(self):
        """Get the units used by the post processor."""
        return self._units

    def get_file_extension(self):
        """Return the effective file extension for output files.
        Legacy PP's use this method

        Returns:
            Extension string without leading dot (e.g. 'sbp', 'gcode', 'nc').
        """
        return self.values["FILE_EXTENSION"]

    def _buildPostList(self):
        """Determine the specific objects and order to postprocess.

        Then applies the machine's tool change format / early tool prep /
        assert tool prep from self._machine.processing.

        Returns:
            List of (name, operations) tuples where every item is a PostList.Postable.
        """
        return self._apply_tool_change_format(PostList.buildPostList(self))

    def _tool_change_format(self) -> "Constants.ToolChangeFormat":
        """The machine's tool change format, M6_T if unset or unrecognised."""
        processing = getattr(getattr(self, "_machine", None), "processing", None)
        raw = getattr(processing, "tool_change_format", None)
        raw = getattr(raw, "value", raw)  # the machine's enum, or already a plain value
        try:
            return Constants.ToolChangeFormat(raw)
        except ValueError:
            return Constants.ToolChangeFormat.M6_T

    def _tool_prep_postable(self, tool_number) -> Postable:
        """Standalone 'T<n>' command item."""
        return self._make_postable(
            "Command", Path.Command(f"{Constants.GCODE_BARE_T[0]}{int(tool_number)}")
        )

    def _ends_with_tool_prep(self, item: Postable, tool_number) -> bool:
        """True if the item's last command is already 'T<tool_number>'."""
        cmds = item.path.Commands if item.path else []
        return bool(cmds) and cmds[-1].Name == f"{Constants.GCODE_BARE_T[0]}{int(tool_number)}"

    def _apply_tool_change_format(self, postlist: list[tuple[str, list]]) -> list[tuple[str, list]]:
        """
        Rewrite tool change items according to the machine's tool change settings.

        tool_change_format (Constants.ToolChangeFormat), applied when the G-code is written:
            M6_T             M6 T4          (tool change to T4)
            T_M6             T4 M6          (tool change to T4)
            M6_T_EARLY_PREP  M6 T6          (M6 changes to the prepped tool, T6 preps the NEXT tool)
            M6_ONLY          M6             (no T parameter. T parameter may be written by early tool prep)
            NO_TOOL_CHANGE                  (No T or M parameters written)

        The M6 command itself always keeps T<current tool>; the layout is stored in its
        annotations (Constants.ANNOT_TOOL_CHANGE_FORMAT, Constants.ANNOT_NEXT_TOOL).

        machine.processing.early_tool_prep:
            For formats other than M6_T_EARLY_PREP, a standalone "T<next>" is emitted after
            each tool change so the machine can prep the next tool while the current one cuts.
            For M6_T_EARLY_PREP the next tool prep is part of the M6 line, and the first tool
            of each output group is prepped with a standalone "T<n>" before its M6.

        machine.processing.assert_tool_prep (only active with early_tool_prep):
            A "T<n>" is written immediately before every M6
            Useful when starting partway through the file.

        Redundant consecutive T commands for the same tool are never written. Example with
        early prep + assert, format M6_ONLY:
            T4          <- prep / assert
            M6
            T6          <- prep next tool
            (gcode)
            T6          <- assert
            M6
        """
        fmt = self._tool_change_format()
        processing = getattr(getattr(self, "_machine", None), "processing", None)
        early_tool_prep = bool(getattr(processing, "early_tool_prep", False))
        assert_tool_prep = bool(getattr(processing, "assert_tool_prep", False))

        use_early = early_tool_prep
        use_assert = early_tool_prep and assert_tool_prep
        early_tool_change_fmt = fmt == Constants.ToolChangeFormat.M6_T_EARLY_PREP
        no_tool_change = fmt == Constants.ToolChangeFormat.NO_TOOL_CHANGE

        # Flatten tool controllers across all groups so "next tool" can cross group boundaries.
        all_tcs = [
            (g, i)
            for g, (_, sub) in enumerate(postlist)
            for i, item in enumerate(sub)
            if item.item_type == "tool_controller"
        ]
        next_lookup = {}
        for pos, key in enumerate(all_tcs):
            if pos + 1 < len(all_tcs):
                ng, ni = all_tcs[pos + 1]
                next_lookup[key] = postlist[ng][1][ni].data.get("tool_number")

        def add_tool(new_sublist: list, tool_number) -> None:
            if tool_number is None:
                return
            if new_sublist and self._ends_with_tool_prep(new_sublist[-1], tool_number):
                return  # redundant, same T directly before
            new_sublist.append(self._tool_prep_postable(tool_number))

        new_postlist = []

        for g, (name, sublist) in enumerate(postlist):
            new_sublist: list = []
            first_in_group = True
            for i, item in enumerate(sublist):
                if item.item_type != "tool_controller":
                    new_sublist.append(item)
                    continue

                cmds = list(item.path.Commands)
                m6_idx = next(
                    (k for k, c in enumerate(cmds) if c.Name in Constants.MCODE_TOOL_CHANGE), None
                )
                tool_number = item.data.get("tool_number")
                if m6_idx is None or tool_number is None:
                    new_sublist.append(item)
                    continue

                next_tool = next_lookup.get((g, i))

                # Formats whose M6 line does not name the tool being changed to need the first
                # tool of each output group prepped explicitly.
                needs_initial_prep = first_in_group and (
                    early_tool_change_fmt
                    or (use_early and fmt == Constants.ToolChangeFormat.M6_ONLY)
                )
                if (
                    (needs_initial_prep or use_assert)
                    and not no_tool_change
                    and fmt != Constants.ToolChangeFormat.T_M6  # format already leads with this T
                ):
                    add_tool(new_sublist, tool_number)

                # The M6 keeps T<current tool> so everything downstream that reads
                # Parameters["T"] (G43 TLO, tool tracking) keeps working. The requested layout
                # is an annotation that is applied when the G-code text is written in
                # _format_tool_change.
                annotations = {Constants.ANNOT_TOOL_CHANGE_FORMAT: fmt.value}
                if next_tool is not None:
                    annotations[Constants.ANNOT_NEXT_TOOL] = str(int(next_tool))
                cmds[m6_idx : m6_idx + 1] = [
                    Path.Command(cmds[m6_idx].Name, {"T": int(tool_number)}, annotations)
                ]
                new_sublist.append(replace(item, path=Path.Path(cmds)))

                # Prep for next tool
                if (
                    use_early
                    and not early_tool_change_fmt
                    and not no_tool_change
                    and next_tool is not None
                ):
                    new_sublist.append(self._tool_prep_postable(next_tool))

                first_in_group = False
            new_postlist.append((name, new_sublist))
        return new_postlist

    def _merge_machine_config(self):
        """Merge machine configuration into the values dict.
        .postprocessor_properties has the result of build_configuration_bundle()

        The .values set here will NOT be over-wrote later

        Maps machine config output options to the canonical values dict keys
        used throughout the postprocessor. Subclasses can override to add
        custom config merging.

        Override to force _machine.x, or .values if needed
        """

        # Machine level
        self.values["MACHINE_NAME"] = self._machine.name

        # Map machine config to values dict keys using new nested structure
        output_options = self._machine.output

        # Main output options
        if hasattr(output_options, "output_tool_length_offset"):
            self.values["OUTPUT_TOOL_LENGTH_OFFSET"] = output_options.output_tool_length_offset
        if hasattr(output_options, "remote_post"):
            self.values["REMOTE_POST"] = output_options.remote_post
        if hasattr(output_options, "units"):
            self.values["OUTPUT_UNITS"] = output_options.units

        # Header options
        self.values["OUTPUT_HEADER"] = output_options.output_header
        if hasattr(output_options, "header"):
            header = output_options.header
            if hasattr(header, "include_date"):
                self.values["INCLUDE_DATE"] = header.include_date
            if hasattr(header, "include_tool_list"):
                self.values["LIST_TOOLS_IN_HEADER"] = header.include_tool_list
            if hasattr(header, "include_fixture_list"):
                self.values["LIST_FIXTURES_IN_HEADER"] = header.include_fixture_list
            if hasattr(header, "include_machine_name"):
                self.values["MACHINE_NAME_IN_HEADER"] = header.include_machine_name
            if hasattr(header, "include_description"):
                self.values["DESCRIPTION_IN_HEADER"] = header.include_description
            if hasattr(header, "include_project_file"):
                self.values["PROJECT_FILE_IN_HEADER"] = header.include_project_file
            if hasattr(header, "include_units"):
                self.values["OUTPUT_UNITS_IN_HEADER"] = header.include_units
            if hasattr(header, "include_document_name"):
                self.values["DOCUMENT_NAME_IN_HEADER"] = header.include_document_name

        # Comment options
        if hasattr(output_options, "comments"):
            comments = output_options.comments
            if hasattr(comments, "enabled"):
                self.values["OUTPUT_COMMENTS"] = comments.enabled
            if hasattr(comments, "symbol"):
                self.values["COMMENT_SYMBOL"] = comments.symbol
                Path.Log.debug(f"Set COMMENT_SYMBOL to: {comments.symbol}")
            if hasattr(comments, "include_operation_labels"):
                self.values["OUTPUT_OPERATION_LABELS"] = comments.include_operation_labels
            if hasattr(comments, "include_blank_lines"):
                self.values["OUTPUT_BLANK_LINES"] = comments.include_blank_lines
            if hasattr(comments, "output_bcnc_comments"):
                Path.Log.debug(f"Found output_bcnc_comments: {comments.output_bcnc_comments}")
                self.values["OUTPUT_BCNC"] = comments.output_bcnc_comments
                Path.Log.debug(f"Set OUTPUT_BCNC to: {self.values['OUTPUT_BCNC']}")

        # Formatting options
        if hasattr(output_options, "formatting"):
            formatting = output_options.formatting
            self.values["OUTPUT_LINE_NUMBERS"] = formatting.line_numbers
            if hasattr(formatting, "line_number_start"):
                self.values["line_number"] = (
                    formatting.line_number_start
                )  # some legacy have lowercase
                self.values["LINE_NUMBER_START"] = formatting.line_number_start
            if hasattr(formatting, "line_increment"):
                self.values["LINE_INCREMENT"] = formatting.line_increment
            if hasattr(formatting, "line_number_prefix"):
                self.values["LINE_NUMBER_PREFIX"] = formatting.line_number_prefix
            if hasattr(formatting, "command_space"):
                self.values["COMMAND_SPACE"] = formatting.command_space
            if hasattr(formatting, "end_of_line_chars"):
                self.values["END_OF_LINE_CHARS"] = formatting.end_of_line_chars

        # Precision options
        if hasattr(output_options, "precision"):
            precision = output_options.precision
            Path.Log.debug(
                f"Loading precision from machine config - axis: {getattr(precision, 'axis', 'N/A')}, feed: {getattr(precision, 'feed', 'N/A')}, spindle: {getattr(precision, 'spindle', 'N/A')}"
            )
            if hasattr(precision, "axis") and precision.axis is not None:
                if isinstance(precision.axis, (int, float)) and precision.axis >= 0:
                    self.values["AXIS_PRECISION"] = int(precision.axis)
                    Path.Log.debug(f"Set AXIS_PRECISION to: {precision.axis}")
                else:
                    Path.Log.warning(
                        f"Invalid axis precision value: {precision.axis}. Must be non-negative. Using default."
                    )
            if hasattr(precision, "feed") and precision.feed is not None:
                if isinstance(precision.feed, (int, float)) and precision.feed >= 0:
                    self.values["FEED_PRECISION"] = int(precision.feed)
                    Path.Log.debug(f"Set FEED_PRECISION to: {precision.feed}")
                else:
                    Path.Log.warning(
                        f"Invalid feed precision value: {precision.feed}. Must be non-negative. Using default."
                    )
            if hasattr(precision, "spindle") and precision.spindle is not None:
                if isinstance(precision.spindle, (int, float)) and precision.spindle >= 0:
                    self.values["SPINDLE_DECIMALS"] = int(precision.spindle)
                    Path.Log.debug(f"Set SPINDLE_DECIMALS to: {precision.spindle}")
                else:
                    Path.Log.warning(
                        f"Invalid spindle precision value: {precision.spindle}. Must be non-negative. Using default."
                    )

        # No post-processor property supplies these, so an invalid or missing
        # machine value falls back to the PrecisionOptions defaults.
        default_precision = PrecisionOptions()
        self.values.setdefault("AXIS_PRECISION", default_precision.axis)
        self.values.setdefault("FEED_PRECISION", default_precision.feed)
        self.values.setdefault("SPINDLE_DECIMALS", default_precision.spindle)

        # Duplicate options
        duplicates = getattr(output_options, "duplicates", object())
        self.values["OUTPUT_DUPLICATE_COMMANDS"] = getattr(duplicates, "commands", True)
        self.values["OUTPUT_DOUBLES"] = getattr(duplicates, "parameters", False)

        # Processing options
        for option in (
            "filter_inefficient_moves",
            "split_arcs",
            "translate_drill_cycles",
            "translate_rapid_moves",
            "xy_before_z_after_tool_change",
        ):
            self.values[option.upper()] = getattr(self._machine.processing, option)

        # Toolhead limits
        self._merge_toolhead_limits()

    def _merge_toolhead_limits(self):
        """Merge the machine's spindle speed limits into the values dict.

        The limits live on Toolhead in the machine model, so every
        machine-based postprocessor gets them without redeclaring them in its
        own property schema.

        The model has no notion of an active toolhead, so the limits are only
        merged when the machine defines exactly one.  Machines with several
        toolheads leave them unset, and the checks that read them are skipped
        rather than guessing which toolhead a job uses.

        A limit of 0 in the model means "not specified".  It is stored here as
        None so consumers can tell it apart from a real limit of zero.
        """
        self.values["MIN_SPINDLE_SPEED"] = None
        self.values["MAX_SPINDLE_SPEED"] = None

        toolheads = getattr(self._machine, "toolheads", None) or []
        if len(toolheads) != 1:
            Path.Log.debug(
                f"Machine has {len(toolheads)} toolheads; spindle speed limits not merged"
            )
            return

        toolhead = toolheads[0]
        if toolhead.toolhead_type is not ToolheadType.ROTARY:
            # On laser, plasma and waterjet heads S is power, not rpm.
            Path.Log.debug(
                f"Toolhead is {toolhead.toolhead_type.value}; spindle speed limits not merged"
            )
            return

        for key, attribute in (
            ("MIN_SPINDLE_SPEED", "min_rpm"),
            ("MAX_SPINDLE_SPEED", "max_rpm"),
        ):
            limit = getattr(toolhead, attribute, 0)
            if isinstance(limit, (int, float)) and limit > 0:
                self.values[key] = float(limit)
                Path.Log.debug(f"Set {key} to: {self.values[key]}")

    def _apply_schema_defaults(self):
        """Populate postprocessor_properties with schema defaults for missing keys.

        The .fcm file only stores properties explicitly changed by the user.
        Properties not present in the file (e.g. preamble, safetyblock, postamble)
        still have defaults defined in the postprocessor's property schema.

        This method merges those defaults so that export2 and other consumers
        can read them from postprocessor_properties without special-case fallback
        logic.

        Must be called after self._machine is set and before any code reads
        postprocessor_properties.
        """
        if not self._machine:
            raise Exception("Internal: We must have a ._machine by now")

        schema = self.get_full_property_schema()
        for prop in schema:
            name = prop.get("name", "")
            if name and name not in self._machine.postprocessor_properties:
                default = prop.get("default", "")
                self._machine.postprocessor_properties[name] = default
                Path.Log.debug(f"Schema default applied: {name} = {default!r}")

    def build_configuration_bundle(self, overrides=None):
        """Build the complete postprocessor configuration as a flat dict.

        Pure computation with no side effects — suitable for testing.

        Merges in priority order:
          1. Machine postprocessor_properties (from .fcm file)
          2. Schema defaults (for keys not already present)
          3. Overrides (from job or caller)
          4. other job configuration elements (author, comment, selected fixtures)

        If *overrides* is None the overrides are read from
        Job.PostProcessorPropertyOverrides.  If *overrides* is a dict
        it is used directly, allowing the dialog to inject values
        without touching the job object.

        Args:
            overrides: Optional dict of property overrides.

        Returns:
            dict: The final postprocessor property bundle.
        """
        # Stage 1 — machine postprocessor_properties
        bundle = {}
        bundle.update(self._machine.postprocessor_properties)

        # Stage 2 — schema defaults for missing keys
        schema = self.get_full_property_schema()
        schema_keys = {x["name"] for x in schema}
        # HACK: not really schema-keys, but no-where else to deal with
        schema_keys |= {"comment", "selected_fixtures", "job_author"}

        for prop in schema:
            name = prop.get("name", "")
            if name and name not in bundle:
                bundle[name] = prop.get("default", "")

        # Stage 3 — job configuration elements (defaults from the document/job)
        # These are not schema properties but are needed by the postprocessor.
        # They provide sensible defaults that can be overridden in Stage 4.
        if self._job:
            doc = getattr(self._job, "Document", None)
            bundle.setdefault("job_author", getattr(doc, "CreatedBy", "") if doc else "")
            bundle.setdefault("comment", getattr(self._job, "Description", "") or "")
            bundle.setdefault("selected_fixtures", [])

        # Stage 4 — caller / dialog overrides (highest priority)
        if overrides is None:
            overrides = self._read_job_overrides()

        for key, value in overrides.items():
            if key in bundle:
                bundle[key] = value
            else:
                Path.Log.warning(f"override key '{key}' not in bundle, ignoring")

        return bundle

    def apply_configuration_bundle(self, overrides=None):
        """Build the bundle and apply it everywhere.

        1. Calls build_configuration_bundle() to get the final dict.
        2. Writes the result back to machine.postprocessor_properties.
        3. Merges machine output config into self.values (header, comments, etc.).
        4. Syncs every bundle key into self.values as UPPERCASE so that
           all consumers (G-code generation, sanity checks) read from
           one source of truth.

        Args:
            overrides: Optional dict passed through to build_configuration_bundle().
        """
        self.values = {}

        if overrides is None:
            overrides = self._read_job_overrides()

        bundle = self.build_configuration_bundle(overrides)

        # Write back to machine postprocessor_properties
        if self._machine:
            self._machine.postprocessor_properties.update(bundle)

        # Merge machine output config (header, comments, formatting, etc.)
        self._merge_machine_config()

        # Sync all bundle keys into self.values as UPPERCASE
        # IF they weren't already set (by _merge_machine_config)
        for key, value in bundle.items():
            if key.upper() not in self.values:
                self.values[key.upper()] = value

        # Explicit overrides (job dialog / caller-supplied) are documented as
        # highest priority, so they must win even over values already set by
        # _merge_machine_config() straight from the live machine model —
        # otherwise a per-job override of e.g. f_for_rapid_moves
        # is silently discarded in favor of the machine-level setting.
        for key, value in overrides.items():
            if key in bundle:
                self.values[key.upper()] = value

        Path.Log.debug(f"Configuration bundle applied — " f"bundle: {bundle}")

    # ------------------------------------------------------------------
    # Bundle helpers
    # ------------------------------------------------------------------

    def _read_job_overrides(self):
        """Read overrides dict from Job.PostProcessorPropertyOverrides JSON."""
        if not self._job:
            return {}

        overrides_str = getattr(self._job, "PostProcessorPropertyOverrides", "{}")
        if not overrides_str or overrides_str == "{}":
            return {}

        try:
            overrides = json.loads(overrides_str)
        except (json.JSONDecodeError, TypeError) as e:
            # It would surprise the user if there settings silently were ignored because of a JSON error
            raise CAMValueError(
                f"Invalid PostProcessorPropertyOverrides JSON: {e} in\n{overrides_str}"
            )

        if not isinstance(overrides, dict):
            Path.Log.warning("PostProcessorPropertyOverrides is not a dict, ignoring")
            return {}

        return overrides

    # Keep backward-compat aliases so nothing breaks during transition
    def _apply_job_property_overrides(self):
        self.apply_configuration_bundle()

    def _apply_overrides(self, overrides):
        self.apply_configuration_bundle(overrides)

    def _build_header(self, postables):
        """Build the G-code header from job/machine metadata.

        Creates a _HeaderBuilder populated with machine name, project file,
        document name, description, author, and timestamp based on machine
        config settings. Also collects tool and fixture info from postables.

        Subclasses can override to customize header content.

        Returns:
            _HeaderBuilder instance with header data populated.
        """
        gcodeheader = _HeaderBuilder()

        # Only add header information if output_header is enabled
        header_enabled = self.values["OUTPUT_HEADER"]

        if header_enabled:
            # Add machine name if enabled
            if self.values["MACHINE_NAME_IN_HEADER"]:
                gcodeheader.add_machine_info(self.values["MACHINE_NAME"])

            # Add project file if enabled
            if self.values["PROJECT_FILE_IN_HEADER"] and getattr(self._job, "Document", None):
                project_file = self._job.Document.FileName
                if project_file:
                    gcodeheader.add_project_file(project_file)

            # Add document name if enabled
            if self.values["DOCUMENT_NAME_IN_HEADER"] and getattr(self._job, "Document", None):
                doc_name = self._job.Document.Label
                if doc_name:
                    gcodeheader.add_document_name(doc_name)

            # Add description if enabled
            if self.values["DESCRIPTION_IN_HEADER"]:
                description = self.values["COMMENT"]  # FIXME: no provenance
                if description:
                    gcodeheader.add_description(description)

            # Add author if enabled
            author = self.values["JOB_AUTHOR"]
            if author:
                gcodeheader.add_author(author)

            # Add date/time if enabled
            if self.values["INCLUDE_DATE"]:
                timestamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                gcodeheader.add_output_time(timestamp)

        # Collect tool and fixture info from postables.
        # Tool/fixture lists are part of the header block — gate on header_enabled,
        # not OUTPUT_HEADER (which tracks include_date and is a different field).
        if header_enabled:
            list_tools = self.values["LIST_TOOLS_IN_HEADER"]
            list_fixtures = self.values["LIST_FIXTURES_IN_HEADER"]

            seen_tools = set()
            seen_fixtures = set()
            for section_name, sublist in postables:
                for item in sublist:
                    if item.item_type == "tool_controller":
                        if list_tools:
                            tool_key = item.data["tool_number"]
                            if tool_key not in seen_tools:
                                seen_tools.add(tool_key)
                                gcodeheader.add_tool(tool_key, item.label)
                    elif (
                        item.item_type == "fixture"
                        and list_fixtures
                        and item.path
                        and item.path.Commands
                    ):
                        fixture_name = item.path.Commands[0].Name
                        if fixture_name not in seen_fixtures:
                            seen_fixtures.add(fixture_name)
                            gcodeheader.add_fixture(fixture_name)

        return gcodeheader

    def _add_line_numbers(self, postables):
        """Add N word if we are line-numbering
        Subclasses are expected to render N as line-number (if present)
            the default _convert_move() will do that
        Numbering does not know about the subclass inserting/removing commands/lines,
            so is NOT the physical line-number.

        Subclasses can override to customize.
        """
        if not self.values["OUTPUT_LINE_NUMBERS"]:
            return

        Path.Log.track("Line numbering")

        start = self.values["LINE_NUMBER_START"]
        increment = self.values["LINE_INCREMENT"]

        for section_name, sublist in postables:
            # per section
            line_number = itertools.count(start, increment)

            for item in sublist:

                # count 'str' lines, because it might be gcode/commands
                if item.item_type == "str":
                    str_lines = item.data["str"].count("\n")
                    if item.data["str"] != "" and not item.data["str"].endswith("\n"):
                        # count last line
                        str_lines += 1
                    for _ in range(str_lines):
                        next(line_number)

                # number Path.Command's
                elif item.Path:
                    new_commands = []
                    for command in item.Path.Commands:

                        # don't count comments
                        if command.Name.startswith("("):
                            new_commands.append(command)
                            continue

                        # Have to remake, because we change Parameters
                        # _convert_move() does the LINE_NUMBER_PREFIX
                        new_params = {"N": next(line_number)}
                        new_params.update(command.Parameters)
                        new_commands.append(
                            Path.Command(command.Name, new_params, command.Annotations)
                        )
                    item.path = Path.Path(new_commands)

    def _expand_rapid_feed(self, postables):
        """Add missed rapid feed"""
        if not self._machine.postprocessor_properties.get("f_for_rapid_moves"):
            return
        for section_name, sublist in postables:
            for item in sublist:
                if item.source and getattr(item.source, "ToolController", None):
                    commands = PathFeedRate.setFeedRate(
                        item.path.Commands, item.source.ToolController, onlyMissedRapid=True
                    )
                    item.path = Path.Path(commands)

    def _expand_canned_cycles(self, postables):
        """Terminate canned drill cycles in postable paths.

        Adds cycle termination commands (G80) after canned cycle sequences.
        Drill cycle translation is handled separately by the postprocessor
        via the drill_cycles_to_translate property.

        Subclasses can override to customize canned cycle handling.
        """
        Path.Log.track("Expanding canned cycles")
        for section_name, sublist in postables:
            for item in sublist:
                has_drill_cycles = False
                if item.path:
                    has_drill_cycles = any(
                        cmd.Name in Constants.GCODE_DRILL_COMMANDS for cmd in item.path.Commands
                    )

                if has_drill_cycles:
                    item.path = PostUtils.cannedCycleTerminator(item.path)

    def _expand_split_arcs(self, postables):
        """Split arc commands into linear segments if configured.

        When machine processing.split_arcs is True, replaces G2/G3 arc
        commands with sequences of G1 linear moves.

        Subclasses can override to customize arc handling.
        """
        if not self.values["SPLIT_ARCS"]:
            return

        for section_name, sublist in postables:
            for item in sublist:
                if item.path:
                    item.path = PostUtils.splitArcs(item.path)

    def _expand_spindle_wait(self, postables):
        """Inject G4 dwell after spindle start commands (M3/M4).

        When the toolhead has toolhead_wait > 0, inserts a G4 pause command
        after each spindle start command to allow the spindle to reach speed.

        Subclasses can override to customize spindle wait behavior.
        """

        toolheads = self._machine.toolheads
        if not (toolheads and toolheads[0].toolhead_wait > 0):
            return

        wait_time = toolheads[0].toolhead_wait
        for section_name, sublist in postables:
            for item in sublist:
                if item.path:
                    new_commands = []
                    for cmd in item.path.Commands:
                        new_commands.append(cmd)
                        if cmd.Name in Constants.MCODE_SPINDLE_ON:
                            pause_cmd = Path.Command("G4", {"P": wait_time})
                            new_commands.append(pause_cmd)
                    item.path = Path.Path(new_commands)

    def _expand_coolant_delay(self, postables):
        """Inject G4 dwell after coolant on commands.

        When the toolhead has coolant_delay > 0, inserts a G4 pause command
        after each coolant on command.

        Subclasses can override to customize coolant delay behavior.
        """
        toolheads = self._machine.toolheads  # FIXME: needs to be in .values
        if not (toolheads and toolheads[0].coolant_delay > 0):
            return

        for section_name, sublist in postables:
            for item in sublist:
                if item.path:
                    new_commands = []
                    for cmd in item.path.Commands:
                        new_commands.append(cmd)
                        if cmd.Name in Constants.MCODE_COOLANT_ON:
                            pause_cmd = Path.Command("G4", {"P": toolheads[0].coolant_delay})
                            new_commands.append(pause_cmd)
                    item.path = Path.Path(new_commands)

    def _expand_translate_rapids(self, postables):
        """Replace G0 rapid moves with G1 linear moves for TRANSLATE_RAPID_MOVES.
        Replace G0 with G1 if ANNOT_NO_ENGAGEMENT_FEED and TRANSLATE_NO_ENGAGEMENT_FEED.

        Subclasses can override to customize rapid move translation.
        """
        if (
            not self.values["TRANSLATE_RAPID_MOVES"]
            and not self.values["TRANSLATE_NO_ENGAGEMENT_FEED"]
        ):
            return

        for section_name, sublist in postables:
            for item in sublist:
                if item.path:
                    new_commands = []
                    Path.Log.debug(f"Translating rapid moves for {item.label}")
                    for cmd in item.path.Commands:

                        # Modify to G1?
                        if (
                            self.values["TRANSLATE_RAPID_MOVES"]
                            and cmd.Name in Constants.GCODE_MOVE_RAPID
                        ):
                            cmd.Name = "G1"

                        # G0->G1 for non-engagement-feed
                        elif (
                            self.values["TRANSLATE_NO_ENGAGEMENT_FEED"]
                            and (
                                feed_str := cmd.Annotations.get(
                                    Constants.ANNOT_NO_ENGAGEMENT_FEED, None
                                )
                            )
                            is not None
                        ):
                            if not isinstance(feed_str, str):
                                raise CAMAttributeError(
                                    f"Expected ANNOT_NO_ENGAGEMENT_FEED to be a string convertable to a float, saw {feed_str.__class__.__name__} '{feed_str}'",
                                    job=self._job,
                                    operation=self._operation,
                                    command=cmd,
                                    pp=self.values["MACHINE_NAME"],
                                )

                            cmd.Name = "G1"
                            try:
                                feed = float(feed_str)
                            except Exception:
                                # any conversion error
                                raise CAMAttributeError(
                                    f"Expected ANNOT_NO_ENGAGEMENT_FEED to be convertable to a float, saw '{feed_str}'",
                                    job=self._job,
                                    operation=self._operation,
                                    command=cmd,
                                    pp=self.values["MACHINE_NAME"],
                                )
                            cmd.Parameters = {**cmd.Parameters, **{"F": feed}}

                        new_commands.append(cmd)
                    item.path = Path.Path(new_commands)

    def _expand_translate_drill_cycles(self, postables):
        """Translate canned drill cycles to G0/G1 move sequences.

        When machine processing.translate_drill_cycles is True, expands
        canned drill cycle commands (G73, G81, G82, G83) into equivalent
        G0/G1 move sequences using the DrillCycleExpander.

        Subclasses can override to customize drill cycle translation.
        """
        Path.Log.track("Translating drill cycles")
        if not self.values["TRANSLATE_DRILL_CYCLES"]:
            Path.Log.debug("Drill cycle translation disabled")
            return

        for section_name, sublist in postables:
            with self.use_machine_state():
                for item in sublist:
                    Path.Log.track(f"Processing item: {item.label}")
                    if item.path:
                        has_drill = any(
                            cmd.Name in DrillCycleExpander.EXPANDABLE_CYCLES
                            for cmd in item.path.Commands
                        )
                        if has_drill:
                            Path.Log.debug(f"Translating drill cycles for {item.label}")
                            expander = DrillCycleExpander(self.machine_state)
                            item.path = expander.expand_path(item.path)
                            # DrillCycleExpander tracks it's commands: machine_state.addCommands(...)

                        else:
                            # track a normal command
                            self.machine_state.addCommands(item.path.Commands)

    @contextmanager
    def use_machine_state(self):
        """Initialize machine_state for a looping over postables.
        resets to None on finish
        """
        self.machine_state = MachineState(None)
        try:
            yield
        finally:
            self.machine_state = None

    def _expand_xy_before_z(self, postables):
        """Move to XY before Z after a tool change.

        When machine processing.xy_before_z_after_tool_change is True, the
        tool change is taken to leave the tool at a safe height, so the Z
        rapids after it are moves down. They are held back until the first XY
        rapid, which goes first. A rapid with Z and other axes is split: the
        rest goes where it is, the Z part is held. Rotary axes move at the
        safe height, with the XY rapid or on their own.

        Wherever that is not certain, the order is kept: the held Z rapids go
        out where they were and nothing more is moved until the next tool
        change. That happens at
        - a Z rapid that goes up from the one held before it,
        - a feed move, a probe or any other move that is not a rapid,
        - a command not in _XY_BEFORE_Z_CROSS once a Z rapid is held (G91,
          G43, a fixture, ...), or not in _XY_BEFORE_Z_PASS before that
          (G28, G53, M0, ...),
        - a text block with anything in it but comments, a retract to machine
          Z0 (G53 G0 Z0) and the codes of _XY_BEFORE_Z_PASS, including the
          blocks the post adds later: post tool change and the tool length
          offset after each M6, tool return, post fixture and post
          operation, and pre/post rotary around each rapid with A, B or C
          (to _XY_BEFORE_Z_CROSS when a held Z would cross them),
        - a rapid with W, which runs along Z, or any rapid under G91.
        A warning names the text blocks that keep the order.
        An M6 for the tool already selected, a tool controller that only
        changes the spindle, and the NO_TOOL_CHANGE format are not tool
        changes; the first M6 of each output file is one. It runs before
        _expand_translate_rapids, while rapids are still G0.

        Subclasses can override to customize post-tool-change move ordering.
        """
        if (
            not self.values["XY_BEFORE_Z_AFTER_TOOL_CHANGE"]
            or self._tool_change_format() == Constants.ToolChangeFormat.NO_TOOL_CHANGE
        ):
            return

        Path.Log.debug("Processing XY before Z after tool change")

        # What the post adds later: after each M6 (the post tool change block
        # and the tool length offset, as _expand_tool_change puts them), after
        # a tool controller, fixture or operation, and around each rapid with
        # A, B or C
        def after_m6(item, m6):
            texts = [self.values.get("POST_TOOL_CHANGE")]
            if self.values.get("OUTPUT_TOOL_LENGTH_OFFSET") and "T" in m6.Parameters:
                texts += [
                    cmd.Annotations.get(Constants.ANNOT_AS_IS) or cmd.toGCode()
                    for cmd in self._expand_tool_length_offset_post_command(item, m6)
                ]
            return texts

        after_item = {
            "tool_controller": [self.values.get("TOOL_RETURN")],
            "fixture": [self.values.get("POST_FIXTURE_CHANGE")],
            "operation": [self.values.get("POST_OPERATION")],
        }
        rotary_blocks = [self.values.get("PRE_ROTARY_MOVE"), self.values.get("POST_ROTARY_MOVE")]
        rotary_blocks_pass, rotary_mode = _blocks_after(rotary_blocks)
        rotary_blocks_cross = _blocks_after(rotary_blocks, _XY_BEFORE_Z_CROSS)[0]
        # What goes with the XY part of a split rapid; W runs along Z
        level = ("X", "Y", "U", "V", "A", "B", "C")
        warned = set()

        def warn(text):
            # Once for each set of codes: a work plane block, say, differs only in its numbers
            codes = tuple(_block_codes(text)[0])
            if codes not in warned:
                warned.add(codes)
                text = " ".join(text.split())
                Path.Log.warning(
                    f"XY Before Z After Tool Change: order kept, the post writes '{text}'"
                    " before the first XY move"
                )

        def text_block(text):
            """Follow the modes and tools a text block of the post sets, and keep
            the order from a block that does not pass."""
            nonlocal incremental, tool, prepped, tool_change_seen
            for code in _block_codes(text or "")[0]:
                if code in ("G90", "G91"):
                    incremental = code == "G91"
                elif code == "M6":
                    tool = prepped = None
                elif code.startswith("T"):
                    prepped = float(code[1:])
            if tool_change_seen and not _block_passes(text):
                tool_change_seen = False
                warn(text)

        def tool_change(number):
            nonlocal tool, prepped
            new = number is None or number != tool
            tool = prepped = number
            return new

        # A section is a file of its own when the output is split
        for section_name, sublist in postables:
            tool = None
            prepped = None
            incremental = False
            tool_change_seen = False

            # An operation under several fixtures is one Postable, listed once for each:
            # a changed path goes on a new Postable at this place in the list only
            for index, item in enumerate(sublist):
                if item.item_type == "str":
                    text_block(item.data.get("str", ""))

                elif item.path:
                    commands = item.path.Commands
                    new_commands = []
                    held_z = []

                    for cmd in commands:
                        if cmd.Name in Constants.GCODE_DISTANCE_MODE:
                            incremental = cmd.Name in Constants.GCODE_INCREMENTAL
                        elif cmd.Name.startswith(Constants.GCODE_BARE_T[0]):
                            word = _CODE_WORD.fullmatch(cmd.Name)
                            prepped = float(word[2]) if word else None
                        if rotary_mode and cmd.Parameters.keys() & {"A", "B", "C"}:
                            incremental = rotary_mode == "G91"

                        if cmd.Name.startswith("("):
                            pass

                        elif cmd.Name in Constants.MCODE_TOOL_CHANGE:
                            holding = bool(held_z)
                            new_commands.extend(held_z)
                            held_z = []
                            if tool_change(cmd.Parameters.get("T", prepped)):
                                tool_change_seen = True
                            elif holding:
                                tool_change_seen = False
                            for text in after_m6(item, cmd):
                                text_block(text)

                        elif not tool_change_seen:
                            pass

                        elif cmd.Name in Constants.GCODE_MOVE_RAPID:
                            params = cmd.Parameters
                            z = params.get("Z")
                            rotary_ok = not params.keys() & {"A", "B", "C"} or (
                                rotary_blocks_cross
                                if held_z or z is not None
                                else rotary_blocks_pass
                            )
                            if (
                                not incremental
                                and "W" not in params
                                and (z is None or not held_z or z <= held_z[-1].Parameters["Z"])
                                and rotary_ok
                            ):
                                if z is not None:
                                    rest = {k: v for k, v in params.items() if k != "Z"}
                                    if rest.keys() & set(level):
                                        new_commands.append(
                                            Path.Command(cmd.Name, rest, cmd.Annotations)
                                        )
                                        z_params = {
                                            k: v for k, v in params.items() if k not in level
                                        }
                                        cmd = Path.Command(cmd.Name, z_params, cmd.Annotations)
                                    held_z.append(cmd)
                                else:
                                    new_commands.append(cmd)
                                if "X" in params or "Y" in params:
                                    new_commands.extend(held_z)
                                    held_z = []
                                    tool_change_seen = False
                                continue

                            if not rotary_ok:
                                warn(" ".join(text for text in rotary_blocks if text))
                            new_commands.extend(held_z)
                            held_z = []
                            tool_change_seen = False

                        elif _code(cmd.Name) in (
                            _XY_BEFORE_Z_CROSS if held_z else _XY_BEFORE_Z_PASS
                        ) and not (cmd.Parameters.keys() & {*level, "Z", "W"}):
                            pass

                        else:
                            new_commands.extend(held_z)
                            held_z = []
                            tool_change_seen = False

                        new_commands.append(cmd)

                    if held_z:
                        new_commands.extend(held_z)
                        tool_change_seen = False

                    if len(new_commands) != len(commands) or any(
                        new is not old for new, old in zip(new_commands, commands)
                    ):
                        sublist[index] = replace(item, path=Path.Path(new_commands))
                        Path.Log.debug(f"Updated path for {item.label}")

                for text in after_item.get(item.item_type, []):
                    text_block(text)

    def _expand_bcnc_commands(self, postables):
        """Inject or remove bCNC block annotation commands.

        When OUTPUT_BCNC is True, injects bCNC block-name, block-expand,
        and block-enable commands before the prefix lines ("Header"), each
        tool change, each Job fixture and each operation, and stores
        postamble commands for later insertion. The fixture selection and the
        pose change that a work plane adds are in the block of their operation.

        Returns the new postable list. The caller must keep the result.

        When OUTPUT_BCNC is False, removes any existing bCNC commands.

        Subclasses can override to customize bCNC command handling.

        nb: add Annotation{"bcnc":...} to any bCNC comment, to force it to be included
        """
        output_bcnc = self.values["OUTPUT_BCNC"]
        Path.Log.debug(f"OUTPUT_BCNC value: {output_bcnc}")
        # Clear any existing bCNC postamble commands to avoid state leakage
        self._bcnc_postamble_commands = None

        if output_bcnc:
            Path.Log.debug("Creating bCNC commands")

            def block_header(name: str):
                return self._make_postable(
                    "Post: bCNC block",
                    [
                        Path.Command(f"(Block-name: {name})", {}, {"bcnc": "block_start"}),
                        Path.Command("(Block-expand: 0)", {}, {"bcnc": "block_meta"}),
                        Path.Command("(Block-enable: 1)", {}, {"bcnc": "block_meta"}),
                    ],
                )

            def next_operation(sublist, start):
                for later in sublist[start:]:
                    if later.item_type == "operation":
                        return later
                return None

            new_sections = []
            for section_name, sublist in postables:
                new_sublist = []
                # The lines before the first item of the Job: safety block, header, preamble
                has_prefix = bool(sublist) and sublist[0].label.startswith("Post: ")
                header_done = not has_prefix
                # True while the setup items of the next operation go by
                in_setup = False
                for index, item in enumerate(sublist):
                    if not header_done and item.label != "Post: start optimizable":
                        # after the marker, which must stay first
                        new_sublist.append(block_header("Header"))
                        header_done = True

                    if item.data.get(Constants.DATA_OPERATION_SETUP):
                        # The fixture selection and the pose change of an operation
                        # are in the block of that operation
                        operation = next_operation(sublist, index)
                        if not in_setup and operation is not None and operation.path:
                            new_sublist.append(block_header(operation.label))
                            in_setup = True
                    elif item.item_type == "operation":
                        if not in_setup and item.path:
                            new_sublist.append(block_header(item.label))
                        in_setup = False
                    elif item.item_type in ("tool_controller", "fixture") and item.path:
                        # As in the legacy post: a block for each tool change and
                        # each fixture, so that a disabled operation block does
                        # not remove the tool change of the next operation
                        new_sublist.append(block_header(item.label))

                    new_sublist.append(item)
                new_sections.append((section_name, new_sublist))

            # Store bCNC postamble commands for later insertion
            self._bcnc_postamble_commands = [
                Path.Command("(Block-name: post_amble)", {}, {"bcnc": "postamble_start"}),
                Path.Command("(Block-expand: 0)", {}, {"bcnc": "postamble_meta"}),
                Path.Command("(Block-enable: 1)", {}, {"bcnc": "postamble_meta"}),
            ]

            return new_sections

        else:
            Path.Log.debug("Removing existing bCNC commands")
            for section_name, sublist in postables:
                for item in sublist:
                    if item.item_type == "operation" and item.path:
                        filtered_commands = []
                        for cmd in item.path.Commands:
                            if not (
                                cmd.Name.startswith("(Block-name:")
                                or cmd.Name.startswith("(Block-expand:")
                                or cmd.Name.startswith("(Block-enable:")
                            ):
                                filtered_commands.append(cmd)

                        if len(filtered_commands) != len(item.path.Commands):
                            item.path = Path.Path(filtered_commands)
            return postables

    def _expand_tool_length_offset_post_command(self, item, command):
        """override in a PP if your TLO is different.
        return a list of Path.Commands
        _expand_xy_before_z also calls it, to see what will follow each M6:
        return the commands and change nothing else.
        """
        tool_num = command.Parameters["T"]
        return [Path.Command("G43", {"H": tool_num}, {Constants.ANNOT_ADDED_TLO: True})]

    def _expand_tool_change(self, postables):
        """Expand what follows a tool change (M6).
        Immediately after each M6, inserts in order:
          1. POST_TOOL_CHANGE lines, verbatim, if non-empty
          2. G43 H<tool>, if OUTPUT_TOOL_LENGTH_OFFSET
        When OUTPUT_TOOL_LENGTH_OFFSET is off, existing G43 commands are
        replaced with a comment.
        """

        output_tool_length_offset = self.values["OUTPUT_TOOL_LENGTH_OFFSET"]
        Path.Log.debug(f"OUTPUT_TOOL_LENGTH_OFFSET value: {output_tool_length_offset}")

        def edit(section_name, item, cmd, section_state):
            # suppress G43
            if cmd.Name in Constants.GCODE_TOOL_LENGTH_OFFSET:
                if not output_tool_length_offset:
                    return 0, [Path.Command(f"(TLO suppressed {cmd.toGCode()})")]
                else:
                    return None, None

            # append things after M6
            elif cmd.Name in Constants.MCODE_TOOL_CHANGE:
                # accumulate changes
                changes = []

                # POST_TOOL_CHANGE
                if (block := self.values["POST_TOOL_CHANGE"]) != "":
                    # instead of inserting an item of type=='str'
                    for l in block.split("\n"):
                        if l != "":
                            changes.append(Path.Command("", {}, {Constants.ANNOT_AS_IS: l}))

                # add G43
                if output_tool_length_offset and "T" in cmd.Parameters:
                    tool_num = cmd.Parameters["T"]
                    Path.Log.debug(f"Added G43 H{tool_num} after M6 in operation {item.label}")
                    changes.extend(self._expand_tool_length_offset_post_command(item, cmd))

                if changes:
                    return 1, changes
                else:
                    return None, None
            else:
                return None, None

        self._edit_command_list(postables, edit)

    def _expand_prefix(self, postables) -> None:
        """Add prefix to each section"""

        # collect in order
        prefix = []

        # must be first
        # optimization can start after _build_header lines
        prefix.append(self._make_postable("Post: start optimizable", [], {"optimizable": False}))

        # SAFETYBLOCK
        # must be before any possible commands
        if (lines := self.values["SAFETYBLOCK"]) is not None and lines != "":
            prefix.append(self._make_postable("Post: safetyblock", lines))

        # OUTPUT_HEADER
        gcodeheader = self._build_header(postables)
        if commands := gcodeheader.Path.Commands:
            prefix.append(self._make_postable("Post: header", commands))

        # optimization can start now
        prefix.append(self._make_postable("Post: start optimizable", [], {"optimizable": True}))

        # PREAMBLE
        if (lines := self.values["PREAMBLE"]) is not None and lines != "":
            prefix.append(self._make_postable("Post: preamble", lines))

        # OUTPUT_UNITS
        if unit_command := self._collect_unit_command():
            prefix.append(self._make_postable("Post: units", unit_command))

        # FIXME: PRE_JOB should be per-job, but there is no 'job' item, so fallback to every section
        # see _expand_pre_job()
        if (lines := self.values["PRE_JOB"]) is not None and lines != "":
            prefix.append(self._make_postable("Post: prejob", lines))

        for _, section in postables:
            if prefix:
                section[:0] = prefix  # prepend

    def _collect_unit_command(self) -> list:
        """Return G20/G21 unit command based on output_units setting."""

        if self.values["OUTPUT_UNITS"] == OutputUnits.METRIC:
            return Path.Command("G21")
        elif self.values["OUTPUT_UNITS"] == OutputUnits.IMPERIAL:
            return Path.Command("G20")
        else:
            raise CAMAttributeError(
                f"Must have _machine.output.units (in {self._machine.name}) as one of [{OutputUnits.METRIC},{OutputUnits.IMPERIAL}], someone replaced the default with: {self.values['OUTPUT_UNITS'].__class__.__name__} {self.values['OUTPUT_UNITS']}",
                job=self._job,
                operation=self._operation,
                pp=self.values["MACHINE_NAME"],
            )

    def _expand_pre_job(self, postables):
        """Prefix pre-job lines to each job
        FIXME: there is no item that is the 'job', so we can't prefix to each job
        FIXME: so this method isn't called. see _expand_prefix()
        """
        if (lines := self.values["PRE_JOB"]) and lines is not None and lines != "":
            pre_job = self._make_postable("Post: pre-job", lines)

            def prepend(section_name: str, item, section_state: dict):
                if item.item_type == "job":
                    return -1, pre_job
                else:
                    return None, None

            return self._edit_postable_list(postables, prepend)

        else:
            return postables

    def _expand_pre_item(self, postables):
        """prefix pre-block lines for a postable item based on its type.

        Handles tool_controller, fixture, and operation item types.
        Derived postprocessors can override to customize pre-block
        behavior.
        """

        def prepend(section_name, item, section_state):
            if item.item_type == "tool_controller":
                if self._tool_change_format() == Constants.ToolChangeFormat.NO_TOOL_CHANGE:
                    tool_num = item.data["tool_number"]
                    return (
                        -1,
                        [
                            self._make_postable(
                                "Post: tool-change",
                                Path.Command(f"(Tool change suppressed: M6 T{tool_num})"),
                            )
                        ],
                    )

                elif lines := self.values["PRE_TOOL_CHANGE"]:
                    return -1, [self._make_postable("Post: pre_tool_change", lines)]
                else:
                    return None, None

            elif item.item_type == "fixture" and (lines := self.values["PRE_FIXTURE_CHANGE"]):
                return -1, [self._make_postable("Post: pre_fixture_change", lines)]

            elif item.item_type == "operation" and (lines := self.values["PRE_OPERATION"]):
                return -1, [self._make_postable("Post: pre_operation", lines)]

            else:
                return None, None

        return self._edit_postable_list(postables, prepend)

    def _rotation_strategy(self):
        """The machine's RotationStrategy, or None when there is no rotary machine."""
        machine = self._machine
        if machine is None or not getattr(machine, "has_rotary_axes", False):
            return None
        return machine.kinematics.rotation_strategy

    def _refuse_without_rotary_axes(self, item):
        machine = getattr(self._machine, "name", None)
        raise CAMValueError(
            translate(
                "CAM",
                "{op} is on a tilted work plane, and {machine} has no rotary axes to point the "
                "tool along it. Without rotary axes a work plane must be parallel to the table.",
            ).format(
                op=item.label,
                machine=("machine '%s'" % machine) if machine else translate("CAM", "the Job"),
            ),
            job=self._job,
            operation=item.source,
        )

    def _check_rotation_strategy(self, strategy, item):
        """Refuse a tilted operation the machine or this post cannot express."""
        from Machine.models.machine import RotationStrategy

        name = self._machine.name
        if strategy == RotationStrategy.NONE:
            raise CAMValueError(
                translate(
                    "CAM",
                    "{op} is on a tilted work plane, and machine '{machine}' does not say how "
                    "it handles rotation. Set its Rotation strategy in the Machine Editor: DWO "
                    "for a control with dynamic work offsets, TWP for one with a tilted work "
                    "plane command.",
                ).format(op=item.label, machine=name),
                job=self._job,
                operation=item.source,
            )
        if strategy.value not in self.ROTATION_STRATEGIES:
            raise CAMValueError(
                translate(
                    "CAM",
                    "{op} is on a tilted work plane, and this post-processor cannot emit the "
                    "{strategy} strategy machine '{machine}' declares.",
                ).format(op=item.label, strategy=strategy.value.upper(), machine=name),
                job=self._job,
                operation=item.source,
                pp=self.values["MACHINE_NAME"],
            )

    def _format_angle(self, value):
        precision = self.values["AXIS_PRECISION"]
        formatted = f"{float(value):.{precision}f}"
        if self.values.get("TRIM_TRAILING_ZEROS", False):
            return trim_trailing_zeros(formatted)
        return formatted

    def _plane_postables(self, key, placement=None):
        """Postables for one tilted-work-plane line: TWP_DECLARE, TWP_ALIGN or
        TWP_CANCEL, from the post property of that name when it is set, else
        the plane command's own form.
        """
        dialect = self.PLANE_COMMAND
        text = TiltedWorkPlane.template(
            dialect, key.split("_", 1)[1].lower(), self.values.get(key) or None
        )
        if not text:
            return []
        fields = {}
        if key == "TWP_DECLARE":
            a1, a2, a3 = TiltedWorkPlane.plane_angles(dialect, placement.Rotation)
            fields = {
                "x": self.format_parameter("X", placement.Base.x),
                "y": self.format_parameter("Y", placement.Base.y),
                "z": self.format_parameter("Z", placement.Base.z),
                "a1": self._format_angle(a1),
                "a2": self._format_angle(a2),
                "a3": self._format_angle(a3),
            }
        label = {
            "TWP_DECLARE": "Work plane",
            "TWP_ALIGN": "Align to work plane",
            "TWP_CANCEL": "Cancel work plane",
        }[key]
        return [self._make_postable(f"Post: {label}", text.format(**fields))]

    def _rotary_block_postables(self, key):
        """The machine's PRE_ROTARY_MOVE or POST_ROTARY_MOVE block, if any."""
        lines = self.values.get(key) or ""
        if not lines.strip():
            return []
        label = "pre-rotary" if key == "PRE_ROTARY_MOVE" else "post-rotary"
        return [self._make_postable(f"Post: {label}", lines)]

    def _pose_change_postables(
        self, strategy, placement, positions, declared, rotaries_move, fixture=None, before=None
    ):
        """What the machine does between one operation's pose and the next.

        DWO: the rotary move. TWP: cancel the plane that was declared,
        position the rotaries unless the control's align command does it,
        declare the new plane, align. A return to the table-parallel pose
        under TWP cancels and commands the rotaries home explicitly, since
        cancelling a plane moves nothing.

        A Fixture to select goes after the cancel and before anything that
        depends on the coordinate system: a plane command is relative to
        the active fixture, and a control will not change fixtures under a
        declared plane.

        The rotaries move one sequence number at a time, lowest first, and
        axes that share a number move together. before is where they are, as
        rounded angles; a group already there is left out.

        When the rotaries move, the machine's pre- and post-rotary blocks
        wrap the whole of it. That is where the moves that bring the tool
        clear of the part belong: a rotary move here is marked so
        _expand_rotary_move does not wrap it a second time.
        """
        from Machine.models.machine import RotationStrategy

        items = []
        twp = strategy == RotationStrategy.TWP
        tilted = _tool_axis_tilted(placement)
        control_positions = (
            twp and tilted and self.values.get("TWP_CONTROL_POSITIONS_ROTARIES", True)
        )

        if rotaries_move:
            items.extend(self._rotary_block_postables("PRE_ROTARY_MOVE"))
        if twp and declared:
            items.extend(self._plane_postables("TWP_CANCEL"))
        if fixture:
            items.append(self._fixture_postable(fixture))
        if positions and rotaries_move and not control_positions:
            groups = {}
            for name, angle in positions.items():
                groups.setdefault(self._machine.rotary_axes[name].sequence, {})[name] = angle
            moves = [
                group
                for _, group in sorted(groups.items())
                if before is None or any(round(v, 6) != before.get(k) for k, v in group.items())
            ]
            items.append(
                Postable(
                    item_type="rotation",
                    label="Rotary positioning",
                    path=Path.Path([Path.Command("G0", move) for move in moves]),
                    source=None,
                    data={"pose_change": True},
                )
            )
        if twp and tilted:
            items.extend(self._plane_postables("TWP_DECLARE", placement))
            if control_positions:
                items.extend(self._plane_postables("TWP_ALIGN"))
        if rotaries_move:
            items.extend(self._rotary_block_postables("POST_ROTARY_MOVE"))
        return items

    @staticmethod
    def _operation_setup(items):
        """Mark items as the setup of the operation that follows them: the
        fixture selection and the pose change that the operation's work plane
        needs. They belong to that operation, and anything that groups the
        output by operation (the bCNC blocks) must keep them with it."""
        for item in items:
            item.data[Constants.DATA_OPERATION_SETUP] = True
        return items

    def _operations_to_post(self):
        """The operations this export covers: the selected ones or the Job's,
        minus any that are inactive - the same set the post list is built
        from. A disabled operation must not block or colour the output."""
        return [op for op in self._operations if PathUtil.activeForOp(op)]

    def _solve_pose(self, placement, chain, current=None):
        """The rotary positions that index the machine to placement's tool
        axis: zeros when the axis is Z, the solver's answer otherwise.
        current is where the rotaries are, the previous operation's
        positions: of the poses that reach the plane the solver prefers the
        nearest, so operations on one plane keep one pose.
        Returns (positions, reason); positions is None when unreachable."""
        from Path.Base.Generator import rotation

        if not _tool_axis_tilted(placement):
            return {axis.name: 0.0 for axis in chain}, None
        tool_axis = placement.Rotation.multVec(FreeCAD.Vector(0, 0, 1))
        result = rotation.solve_orientation(self._machine, tool_axis, current_state=current)
        if not result.success:
            return None, result.reason
        return {k: float(v) for k, v in result.angles.items()}, None

    def _solve_positions(self, item, placement, chain, current=None):
        """Rotary positions for an operation, or a refusal naming the plane,
        the machine and its rotary limits."""
        import Path.Dressup.Utils as PathDressup

        positions, reason = self._solve_pose(placement, chain, current)
        if positions is not None:
            return positions
        plane = getattr(PathDressup.baseOp(item.source), "Workplane", None)
        limits = ", ".join(
            "%s %g to %g" % (axis.name, axis.min_limit, axis.max_limit) for axis in chain
        )
        raise CAMValueError(
            translate(
                "CAM",
                "{op} is on work plane '{plane}', which machine '{machine}' cannot index to: "
                "{reason}. Its rotary limits are {limits}.",
            ).format(
                op=item.label,
                plane=plane.Label if plane is not None else "?",
                machine=self._machine.name,
                reason=reason,
                limits=limits,
            ),
            job=self._job,
            operation=item.source,
        )

    @staticmethod
    def _fixture_postable(fixture):
        """The selection of a work coordinate system, as a Job-level fixture
        item is shaped, so the fixture blocks wrap it and the header lists it."""
        return Postable(
            item_type="fixture",
            label="Fixture",
            path=Path.Path([Path.Command(fixture)]),
            source=None,
            data={"work_plane_fixture": True},
        )

    def _plane_fixture_of(self, item):
        """The Fixture the operation's work plane names, or None.

        A malformed one is refused here, naming the plane: the control would
        take an unknown word as a fault or, worse, as something else."""
        import Path.Dressup.Utils as PathDressup
        import Path.Main.Workplane as PathWorkplane

        if item.source is None or item.item_type != "operation":
            return None
        plane = getattr(PathDressup.baseOp(item.source), "Workplane", None)
        fixture = PathWorkplane.fixtureOf(plane)
        if fixture is None:
            return None
        if not _FIXTURE_WORD.match(fixture):
            raise CAMValueError(
                translate(
                    "CAM",
                    "Work plane '{plane}' names '{fixture}' as its fixture, which is not a "
                    "work coordinate system (G54-G59.9, or G54.1 Pn).",
                ).format(plane=plane.Label, fixture=fixture),
                job=self._job,
                operation=item.source,
            )
        return fixture.upper()

    def _expand_workplane_frames(self, postables):
        """Operations on a work plane: express each in the form the machine runs.

        An operation's path is stored in its work plane's frame, with the
        operation's Placement positioning it in the world. Generation knows
        nothing about the machine; this is where the machine comes in. The
        rotary positions are solved here, from the Placement, for the machine
        this post is running for - on a rotary machine every operation gets a
        pose, zeros included, because operations are atomic and the pose is
        commanded explicitly before each one - and the machine's rotation
        strategy decides the shape:

        DWO (dynamic work offset): the rotaries move to the recorded
        positions and the path is emitted in the frame the machine reaches
        after that move - world coordinates rotated by the machine's rotation
        for those angles, relative to the Job's zero. The control applies the
        pivot. Rotating a world path by that rotation is exact for the path
        representation, because it is the one that makes the plane's cuts
        horizontal again: lines stay lines and arcs stay arcs in XY.

        TWP (tilted work plane): the plane is declared to the control in its
        own command and the path is emitted exactly as stored, in plane
        coordinates. The control positions the rotaries and applies the
        pivot. The plane is cancelled before a tool or fixture change and at
        the end of the section. Only a tilted plane is declared: a datum
        plane or a turned X is a shift and a turn about Z, which world
        coordinates carry exactly, and is emitted as under DWO.

        Whenever the rotaries move, the machine's pre- and post-rotary blocks
        wrap the move: that is where the user puts the moves that bring the
        tool clear of the part, since an operation's clearance height is
        measured in its own plane and says nothing about the tool while the
        table turns. A pose is commanded when it differs from the previous
        operation's, and after a tool or fixture change, where the control's
        state is not assumed.

        A tilted operation on a rotary machine that declares no strategy, or
        one this post cannot emit, refuses to post, and so does a tilted
        operation without a rotary machine at all. An operation with no plane
        and no recorded positions is left untouched, so a three-axis Job is
        byte-identical to before. A plane parallel to the table - a datum for
        depths, a turned X - is placed into world coordinates without a
        rotary machine, and under a strategy the machine has not declared:
        rotating a 2.5D path about Z keeps it 2.5D, and any machine cuts it.

        A work plane may name a Fixture. It is selected with the pose, the
        first time an operation on the plane comes up after the Job's own
        fixture or another plane's, and the Job's fixture is selected again
        for the next operation that does not name one. This works the same
        with and without a rotary machine, so a two-sided job on a
        three-axis machine can give each side its own fixture.
        """
        from Path.Base.Generator import rotation
        from Machine.models.machine import RotationStrategy
        from Path.Main import Workplane as PathWorkplane

        machine = self._machine
        strategy = self._rotation_strategy()
        chain = rotation.build_kinematic_chain(machine) if strategy is not None else []
        # the zero turned from the machine table's axes
        if strategy is not None and not PathWorkplane.zeroPlacement(self._job).Rotation.isSame(
            FreeCAD.Rotation(), 1e-9
        ):
            self._refuse_turned_zero_on_rotary_machine()

        def placement_of(item):
            """The operation's frame in the program, measured from the Job's
            zero, or None for anything that is not an operation. Without a
            rotary machine an unframed operation is None too, so a three-axis
            Job with its zero at the document's origin passes through
            untouched."""
            src = item.source
            if src is None or item.item_type != "operation":
                return None
            placement = _program_placement(self._job, src)
            if strategy is None and placement.isIdentity(1e-9):
                return None
            return placement

        tool_axis_tilted = _tool_axis_tilted

        def pose_of(placement, positions):
            frame = tuple(round(v, 6) for v in placement.toMatrix().A)
            angles = tuple(sorted((k, round(v, 6)) for k, v in positions.items()))
            return frame, angles

        result = []
        # Where the rotaries are: the last operation's positions. A tool or
        # fixture change does not move them, so this outlives the pose.
        positions = None
        for section_name, sublist in postables:
            pose = None  # (frame, angles) the machine is at; None when not assumed
            declared = False  # a TWP plane is in effect
            job_fixture = None  # the Job's own fixture, from the last fixture item
            selected = None  # the fixture the control has selected; None when not assumed
            new_items = []
            for item in sublist:
                if item.item_type in ("tool_controller", "fixture"):
                    if declared:
                        new_items.extend(self._plane_postables("TWP_CANCEL"))
                        declared = False
                    pose = None
                    if item.item_type == "fixture" and item.path.Commands:
                        job_fixture = selected = item.path.Commands[0].Name.upper()
                    new_items.append(item)
                    continue

                # The fixture this operation runs under: its plane's, or the
                # Job's. A change is emitted with the pose change below, or
                # on its own when nothing else changes.
                wanted = self._plane_fixture_of(item) or job_fixture
                fixture_change = wanted if wanted is not None and wanted != selected else None

                placement = placement_of(item)
                if placement is None:
                    if fixture_change:
                        new_items.extend(
                            self._operation_setup([self._fixture_postable(fixture_change)])
                        )
                        selected = fixture_change
                    new_items.append(item)
                    continue
                tilted = tool_axis_tilted(placement)

                if strategy is None:
                    if tilted:
                        self._refuse_without_rotary_axes(item)
                    if fixture_change:
                        new_items.extend(
                            self._operation_setup([self._fixture_postable(fixture_change)])
                        )
                        selected = fixture_change
                    item.path = PathUtil.applyPlacementToPath(placement, item.path)
                    new_items.append(item)
                    continue

                if tilted:
                    self._check_rotation_strategy(strategy, item)
                positions = self._solve_positions(item, placement, chain, positions)

                # A plane that will not be declared has no pose of its own
                # beyond the rotary angles: two datum planes at different
                # heights share one, and nothing moves between them.
                declares = strategy == RotationStrategy.TWP and tilted
                frame, angles = pose_of(placement if declares else FreeCAD.Placement(), positions)
                if (frame, angles) != pose or fixture_change:
                    rotaries_move = pose is None or angles != pose[1]
                    new_items.extend(
                        self._operation_setup(
                            self._pose_change_postables(
                                strategy,
                                placement,
                                positions,
                                declared,
                                rotaries_move,
                                fixture_change,
                                dict(pose[1]) if pose else None,
                            )
                        )
                    )
                    if fixture_change:
                        selected = fixture_change
                    pose = (frame, angles)
                    declared = strategy == RotationStrategy.TWP and tilted

                if strategy != RotationStrategy.TWP or not tilted:
                    # A datum plane under TWP is not declared: its frame is
                    # a shift and a turn about Z, which world coordinates
                    # carry exactly, with nothing for the control to solve.
                    # world = placement * local; machine = R_m * world
                    machine_rotation = (
                        rotation.compute_rotation_matrix(chain, positions)
                        if positions
                        else FreeCAD.Rotation()
                    )
                    to_machine = FreeCAD.Placement(
                        FreeCAD.Vector(0, 0, 0), machine_rotation
                    ).multiply(placement)
                    if not to_machine.isIdentity(1e-9):
                        item.path = PathUtil.applyPlacementToPath(to_machine, item.path)
                new_items.append(item)

            if declared:
                new_items.extend(self._plane_postables("TWP_CANCEL"))
            result.append((section_name, new_items))
        return result

    def _refuse_turned_zero_on_rotary_machine(self):
        """A zero moved from the document's origin is a shift: each plane and
        each path is measured from it, the rotary positions solved as before.
        A zero turned from the document's axes would have them solved against
        its axes rather than the table's, so it is refused on a rotary
        machine."""
        raise CAMValueError(
            translate(
                "CAM",
                "{job}'s zero is turned from the document's axes. Machine '{machine}' has "
                "rotary axes, whose positions are solved against the table: turn the zero "
                "back square to the document's axes.",
            ).format(job=self._job.Label, machine=self._machine.name),
            job=self._job,
        )

    def _expand_rotary_move(self, postables):
        """Wrap any commands that have ABC axis
        with PRE_ROTARY_MOVE/POST_ROTARY_MOVE
        """

        def wrap_rotary(section_name: str, item, section_state: dict):
            """We are going to replace the item with something like:
                PRE_ROTARY_MOVE literal
                commands...
                POST_ROTARY_MOVE literal
                ...
            because the pre/post are literals, not commands,
            so we have to split up the item.Path.Commands
            """

            def is_rotary_pred(cmd):
                return any(param in cmd.Parameters for param in ["A", "B", "C"])

            if item.data.get("pose_change"):
                return None, None  # already wrapped by _expand_workplane_frames

            # only rebuild if there is a rotary
            if item.Path and any(is_rotary_pred(c) for c in item.Path.Commands):
                new_items = []

                # group by has-ABC/not-has-ABC
                for is_rotary_group, commands in groupby(item.Path.Commands, key=is_rotary_pred):
                    if is_rotary_group:
                        new_items.extend(
                            [
                                self._make_postable(
                                    "Post: pre-rotary", self.values["PRE_ROTARY_MOVE"]
                                ),
                                self._make_postable("Post: rotary", list(commands)),
                                self._make_postable(
                                    "Post: pre-rotary", self.values["POST_ROTARY_MOVE"]
                                ),
                            ]
                        )
                    else:
                        new_items.append(self._make_postable("Post: non-rotary", list(commands)))
                return 0, new_items

            else:
                return None, None

        self._edit_item_list(postables, wrap_rotary)

    def _convert_item_commands(self, item, gcode_lines) -> None:
        """Convert Path.Commands to G-code strings for a single item.

        Notes start of [optimizable] postables
        """

        if item.data.get("optimizable", None):
            # we rely on gcode_lines being accumulated per-section
            # this is for ._optimize_gcode() to bypass the header
            self._optimize_start = len(gcode_lines)

        if item.item_type == "str":
            # append the output & done
            str_lines = [line for line in item.data["str"].split("\n") if line != ""]
            # no empty
            if str_lines:
                gcode_lines.extend(str_lines)

            # could be "gcode" in the block, so MachineState is now invalid
            self.machine_state.setState(None)
            self.machine_state.addGcodeText(item.data["str"])
            return

        if not item.path:
            raise AttributeError(
                f"Internal: expected item.type=='str' or item.path, saw {item.item_type}:{item.label} {item}",
                job=self._job,
                operation=self._operation,
            )

        for cmd in item.path.Commands:
            # Update the MachineState before the PP converts it
            # So, `machine_state` reflects where we end up.
            # And, so `machine_state` reflects the intended location for the next command
            # (we can't update on the result of the PP's convert).
            # `.previous` is where we were before the cmd (often useful)
            # If the MachineState won't be right after the PP's convert,
            # then the PP must fix MachineState.
            self.machine_state.addCommand(cmd)

            try:

                gcode = self.convert_command_to_gcode(cmd)

                if gcode is not None and gcode.strip():
                    gcode_lines.extend(gcode.split("\n"))

            except (ValueError, AttributeError) as e:  # FIXCAME
                Path.Log.error(f"Failed to convert a command to output {cmd.Name}: {e}")
                raise

    def _expand_post_item(self, postables) -> None:
        """Expand post-block lines for a postable item based on its type.

        Handles tool_controller, fixture, and operation item types.
        Derived postprocessors can override to customize post-block
        behavior.
        """

        def append(section_name: str, item, section_state: dict) -> list[Postable]:
            """figure out what to append based on item_type
            [...] is appended
            """

            def pblock(block_name):
                # factored postable maker, name/count/contents
                lines = self.values[block_name].split("\n")
                if lines and lines != "":
                    state["count"] += 1
                    count = "" if state["count"] == 0 else f"{state['count']:03d}"
                    return self._make_postable(
                        f"Post: {section_name} {item.label} post-block:{block_name}{count}",
                        lines,
                    )
                else:
                    return None  # empty

            # our per-section state
            if "_expand_post_item" not in section_state:
                section_state["_expand_post_item"] = {"count": -1}  # nb. pre-incremented
            state = section_state["_expand_post_item"]

            # item -> 'str' Postable's
            if item.item_type == "tool_controller":
                return 1, [pblock("TOOL_RETURN")]
            elif item.item_type == "fixture":
                return 1, [pblock("POST_FIXTURE_CHANGE")]
            elif item.item_type == "operation":
                return 1, [pblock("POST_OPERATION")]
            else:
                return None, None

        return self._edit_postable_list(postables, append)

    def _make_postable(
        self,
        label: str,
        contents: str | list[str] | Path.Command | list[Path.Command] | list[Any],
        extra_data=None,
    ) -> Postable:
        """Makes a Postable with the right kind of args and item_type
        for the supported inputs.
        A postable contents=[] is fine, it's just a marker with no content
        extra_data is added to the `data`
        """
        if extra_data is None:
            extra_data = {}

        if isinstance(contents, str):
            args = {"item_type": "str", "data": {"str": contents}, "path": None, "source": None}
        elif isinstance(contents, Path.Command):
            args = {
                "item_type": "command",
                "data": {},
                "path": Path.Path([contents]),
                "source": None,
            }
        elif contents == [] or isinstance(contents[0], Path.Command):
            # A postable of "command" with empty .path is fine, it's just a marker with no content
            args = {"item_type": "command", "data": {}, "path": Path.Path(contents), "source": None}
        elif isinstance(contents[0], str):
            # one blob
            args = {
                "item_type": "str",
                "data": {"str": "\n".join(contents)},
                "path": None,
                "source": None,
            }
        else:
            # not a user-level CAM error
            raise ValueError(
                f"Internal: Can't smartly make a Postable for label '{label}'\n\tfor contents: {contents.__class__.__name__}: {contents}"
            )

        args["data"].update(extra_data)
        return Postable(label=label, **args)

    def _edit_command_list(self, postables: list[Postable], edit_fn, all_postables=False):
        """in place edit commands in each item.Path in postables
        edit_fn(section_name, item, command, section_state) is called for each item
            section_state is a dict for you, you have to initialize your sub-state:
                # e.g.
                # section_state is reset to {} for each section
                if "myfnname" not in section_state:
                    section_state["myfnname"] = { mystate:x }
             return: ( editflag, [items] )
                editflag:
                -1  insert before
                 0  replace
                 1  insert after
                None    no action
            eliding None commands in the list
        If all_postables==False, edit_fn() only gets called for a postable with .path (each .Path.Commands)
        If all_postables==True, it's called like this (once per postable):
            # Treat `item` as readonly, no edits allowed
            _,_ = edit_fn(section_name, item, None, section_state)
            # this let's you see other postables go by, and check their annotations and type
        """
        for section_name, sublist in postables:
            section_state = {}
            for item in sublist:
                if item.path:
                    new_commands = []
                    for cmd in item.Path.Commands:
                        editflag, edit_commands = edit_fn(section_name, item, cmd, section_state)

                        # reduce None's
                        rez = (
                            [x for x in edit_commands if x is not None]
                            if editflag is not None
                            else None
                        )

                        # no-edit just leaves the command
                        if editflag is None:
                            new_commands.append(cmd)

                        # before
                        elif editflag == -1 and rez:
                            new_commands.extend(rez)
                            new_commands.append(cmd)

                        # replace
                        elif editflag == 0:
                            new_commands.extend(rez)

                        # after
                        elif editflag == 1:
                            new_commands.append(cmd)
                            new_commands.extend(rez)

                        else:
                            # Not a user-level CAM error
                            raise ValueError(
                                f"Internal: Expected -1|0|1|None from edit_fn, saw {editflag.__class__.__name__} {editflag}"
                            )
                    if new_commands:
                        item.path = Path.Path(new_commands)

                elif all_postables:
                    # let edit_fn() see it, but no edits
                    edit_fn(section_name, item, None, section_state)

    def _edit_item_list(self, postables: list[Postable], edit_fn):
        """in place edit items in postables
        edit_fn(section_name, item, section_state) is called for each item
            section_state is a dict for you, you have to initialize your sub-state:
                # e.g.
                # section_state is reset to {} for each section
                if "myfnname" not in section_state:
                section_state["myfnname"] = { mystate:x }
             return: ( editflag, [items] )
                editflag:
                -1  insert before
                 0  replace
                 1  insert after
                None    no action
            eliding None items in the list
        """
        for section_name, sublist in postables:
            section_state = {}
            new_sublist = []
            for item in sublist:
                editflag, new_items = edit_fn(section_name, item, section_state)

                # reduce None's
                rez = [x for x in new_items if x is not None] if editflag is not None else None

                # no-edit just leaves the item
                if editflag is None:
                    new_sublist.append(item)

                # before
                elif editflag == -1 and rez:
                    new_sublist.extend(rez)
                    new_sublist.append(item)

                # replace
                elif editflag == 0:
                    new_sublist.extend(rez)

                # after
                elif editflag == 1:
                    new_sublist.append(item)
                    sublist.extend(rez)

                else:
                    # not a user-level CAM error
                    raise ValueError(
                        f"Internal: Expected -1|0|1|None from edit_fn, saw {editflag.__class__.__name__} {editflag}"
                    )
            if new_sublist:
                sublist[0:] = new_sublist  # in-place

    def _edit_postable_list(
        self, postables: list[Postable], edit_fn
    ):  # -> [ (section_name, [Postable]) ]
        """Prefix/Replace/Postfix/leave new-postables for items, according to edit_fn():
        edit_fn(section_name, item, section_state) is called for each item
            section_state is a dict for you, you have to initialize your sub-state:
                # e.g.
                # section_state is reset to {} for each section
                if "myfnname" not in section_state:
                    section_state["myfnname"] = { mystate:x }
            return: ( editflag, [Postable,...] )
                editflag:
                -1  insert before
                 0  replace
                 1  insert after
                None    no action
            eliding None items in the Postable list
        """
        new_sections = []  # have to rebuild sections, sadly
        for section_name, sublist in postables:
            # sadly, we have to rebuild the sublist whether or not any items gets appended to
            #   since we can't tell yet
            new_sublist = []
            section_state = {}
            for item in sublist:
                editflag, new_postables = edit_fn(section_name, item, section_state)

                # no-edit just re-inserts the item
                if editflag is None:
                    new_sublist.append(item)
                    continue

                elif editflag == 1:
                    new_sublist.append(item)

                # reduce None's
                rez = [x for x in new_postables if x is not None]
                if rez:
                    new_sublist.extend(rez)

                if editflag == -1:
                    new_sublist.append(item)

            new_sections.append((section_name, new_sublist))
        return new_sections

    def _optimize_duplicates_doubles(self, postables):
        """Remove the .Name if duplicate
        Remove a .Parameter if duplicate
        """

        def edit(section_name, item, cmd, section_state):

            # "previous" crosses postables, but not sections
            if "previous" not in section_state:
                section_state["previous"] = None

            # A non-path.command postable: is a dedup barrier
            if cmd is None:
                section_state["previous"] = None
                return None, None  # no-edit, result not used

            else:

                params = cmd.Parameters
                if (
                    cmd.Name in Constants.GCODE_MOVE_RAPID
                    and not self.values["F_FOR_RAPID_MOVES"]
                    and "F" in params
                ):
                    # remove F from rapid to not drop it in mill if F equals
                    params.pop("F", None)
                    cmd.Parameters = params

                # Modal Axis always runs on the original command, so "previous"
                # accumulates the axis state under the command's real name.
                # Deriving it from a name-stripped command instead makes every
                # other duplicate compare unequal and re-emit its gcode word.
                next_previous, axis_command = modal_axis(cmd, section_state["previous"])
                new_command = axis_command if not self.values["OUTPUT_DOUBLES"] else cmd

                # Modal GCode
                if not self.values["OUTPUT_DUPLICATE_COMMANDS"] and new_command is not None:
                    _, new_command = modal_gcode(new_command, section_state["previous"])

                section_state["previous"] = next_previous

                # we always replace, even if we didn't edit the command
                # can elide when new_command is None
                return 0, [new_command]

        self._edit_command_list(postables, edit, all_postables=True)

    def _optimize_g0(self, postables):
        """Collapse g0 chains, conservatively"""

        def edit(section_name, item, section_state):
            if not item.path:
                return None, None

            # "previous" crosses postables, but not sections
            if "previous" not in section_state:
                section_state["previous"] = None

            # A non-path.command postable: is a dedup barrier
            if cmd is None:
                section_state["previous"] = None
                return None, None  # no-edit, not used

            else:
                item.Path = Path.Path(list(collapse_g0(item.path.Commands)))
                return None, None  # updated item.Path, in place

        self._edit_item_list(self, postables, edit)

    def _expand_trailing_lines(self, postables) -> None:
        """Append post_job and postamble lines, to each section."""
        trailing = []
        if (lines := self.values["POST_JOB"]) is not None and lines != "":
            trailing.append(self._make_postable("Post: post_job", lines))
        if (lines := self.values["POSTAMBLE"]) is not None and lines != "":
            trailing.append(self._make_postable("Post: postamble", lines))

        if trailing:
            for _, section in postables:
                section.extend(trailing)

    def _expand_bcnc_postamble(self, postables) -> None:
        """Append the bCNC postamble block header to each section.

        Call this before _expand_trailing_lines, so that the block
        contains the post_job and postamble lines.
        """
        if self._bcnc_postamble_commands:
            for _, sections in postables:
                sections.append(
                    self._make_postable("Post: bCNC postjob", self._bcnc_postamble_commands)
                )
        else:
            Path.Log.debug("No bCNC postamble commands to process")

    def _convert_start_section(self, section_name, sublist):
        """Override if your PP needs to notice when each section (file) starts"""

    def _convert_job_sections(self, postables):
        """Convert each section to output-code"""

        job_sections = []

        for section_name, sublist in postables:

            # MachineState per file (section)
            with self.use_machine_state():
                gcode_lines = []

                # For _optimize_gcode, FIXME: do annotations on Postables instead
                self._optimize_start = None

                self._convert_start_section(section_name, sublist)

                for item in sublist:
                    # for error context
                    if item.item_type == "operation":
                        self._operation = item.source

                    self._convert_item_commands(item, gcode_lines)

                    self._operation = None  # operation `item` is over

                if gcode_lines:
                    # one place for end-of-line_chars
                    gcode_string = "\n".join(gcode_lines)
                    line_ending = self.values.get("END_OF_LINE_CHARS", "\n")
                    if line_ending != "\n":
                        gcode_string = gcode_string.replace("\n", line_ending)

                    job_sections.append((section_name, gcode_string))

        return job_sections

    def export2(self) -> None | GCodeSections:
        """
        Process jobs through all postprocessing stages to produce final G-code.

        Assumes Stage 0 (Configuration) is complete.

        Stages:
        0. Pre-processing Dialog - Collect user input before processing
        1. Ordering - Build ordered list of postables
        2. Command Expansion - Canned cycles, arc splitting
        3. Command Conversion - Convert Path.Commands to G-code strings
        4. G-code Optimization - Deduplication, line numbering
        5. Output Production - Assemble final structure
        6. Remote Posting - Post-processing network operations
        """
        Path.Log.debug("Starting export2()")

        # ===== STAGE 0: PRE-PROCESSING DIALOG =====
        if not self.pre_processing_dialog():
            Path.Log.info("Pre-processing dialog cancelled - aborting export")
            return None

        if not getattr(self, "_bundle_applied", False):
            self.apply_configuration_bundle()

        # ===== STAGE 1: Postable List =====
        # FreeCAD "supported" g-code
        postables = self._buildPostList()
        self._expand_postprocessor_commands(postables)

        # ===== STAGE 2: COMMAND EXPANSION =====
        # and block insertion
        # Postable world:
        # Either a_Postable.item.path of Path.Commands,
        # or a_Postable.item.type == "str" for opaque "blob" of text
        # Path.Commands can become "Non-Conforming"

        # First, before anything reads a coordinate: bring each operation's
        # path from its work plane's frame into the frame the machine reaches,
        # and command the rotaries it was solved for.
        postables = self._expand_workplane_frames(postables)

        self._expand_prefix(postables)
        # postables = self._expand_pre_job(postables) # FIXME: need an item for a job, handled by _expand_prefix for now
        # After _expand_prefix: the Header block contains the prefix lines
        # Before _expand_pre_item: a bCNC block header comes before the pre-item lines
        postables = self._expand_bcnc_commands(postables)
        postables = self._expand_pre_item(postables)

        self._expand_rapid_feed(postables)
        self._expand_canned_cycles(postables)
        self._expand_translate_drill_cycles(postables)
        self._expand_split_arcs(postables)
        self._expand_spindle_wait(postables)
        self._expand_coolant_delay(postables)
        self._expand_xy_before_z(postables)
        self._expand_translate_rapids(postables)
        self._expand_tool_change(postables)

        postables = self._expand_post_item(postables)
        # Before _expand_trailing_lines: the bCNC block contains the post_job and postamble lines
        self._expand_bcnc_postamble(postables)
        self._expand_trailing_lines(postables)
        self._expand_rotary_move(postables)

        # must be after all expansions
        self._optimize_duplicates_doubles(postables)

        # Add line-numbers to all Path.Command's (if option is on)
        # must be last
        self._add_line_numbers(postables)

        Path.Log.debug(postables)

        # ===== STAGE 3: COMMAND CONVERSION =====
        # String world

        # convert postables to machine-specific gcode
        # [ gcode-stringified ]
        job_sections = self._convert_job_sections(postables)

        # ===== STAGE 5: OUTPUT PRODUCTION =====

        Path.Log.debug(f"Returning {len(job_sections)} sections")
        Path.Log.debug(f"Sections: {job_sections}")

        # ===== STAGE 6: REMOTE POSTING =====
        try:
            self.remote_post(job_sections)
        except Exception as e:
            # Our output still might be interesting, so continue
            # FIXME: can we make the user notice this situation?
            Path.Log.error(f"Remote posting failed: {e}")

        return job_sections

    def export(self) -> None | GCodeSections:
        """Process the parser arguments, then postprocess the 'postables'."""
        args: ParserArgs
        flag: bool

        Path.Log.debug("Exporting the job")

        flag, args = self.process_arguments()
        #
        # If the flag is True, then continue postprocessing the 'postables'.
        #
        if flag:
            return self.process_postables()
        #
        # The flag is False meaning something unusual happened.
        #
        # If args is None then there was an error during argument processing.
        #
        if args is None:
            return None
        #
        # Otherwise args will contain the argument list formatted for output
        # instead of the "usual" gcode.
        #
        return [("allitems", args)]  # type: ignore

    def init_arguments(
        self,
        values: Values,
        argument_defaults: Defaults,
        arguments_visible: Visible,
    ) -> Parser:
        """Initialize the shared argument definitions."""
        _parser: Parser = PostUtilsArguments.init_shared_arguments(
            values, argument_defaults, arguments_visible
        )
        #
        # Add any argument definitions that are not shared with other postprocessors here.
        #
        return _parser

    def init_argument_defaults(self, argument_defaults: Defaults) -> None:
        """Initialize which arguments (in a pair) are shown as the default argument."""
        PostUtilsArguments.init_argument_defaults(argument_defaults)
        #
        # Modify which argument to show as the default in flag-type arguments here.
        # If the value is True, the first argument will be shown as the default.
        # If the value is False, the second argument will be shown as the default.
        #
        # For example, if you want to show Metric mode as the default, use:
        #   argument_defaults["metric_inch"] = True
        #
        # If you want to show that "Don't pop up editor for writing output" is
        # the default, use:
        #   argument_defaults["show-editor"] = False.
        #
        # Note:  You also need to modify the corresponding entries in the "values" hash
        #        to actually make the default value(s) change to match.
        #

    def init_arguments_visible(self, arguments_visible: Visible) -> None:
        """Initialize which argument pairs are visible in TOOLTIP_ARGS."""
        PostUtilsArguments.init_arguments_visible(arguments_visible)
        #
        # Modify the visibility of any arguments from the defaults here.
        #

    def init_values(self, values: Values) -> None:
        """Initialize values that are used throughout the postprocessor."""
        PostUtilsArguments.init_shared_values(values)
        #
        # Set any values here that need to override the default values set
        # in the init_shared_values routine.
        #
        values["UNITS"] = self._units

    def process_arguments(self) -> tuple[bool, ParserArgs]:
        """Process any arguments to the postprocessor."""
        #
        # This function is separated out to make it easier to inherit from this class.
        #
        args: ParserArgs
        flag: bool

        flag, args = PostUtilsArguments.process_shared_arguments(
            self.values, self.parser, self._job.PostProcessorArgs, self.all_visible, "-"
        )
        #
        # If the flag is True, then all of the arguments should be processed normally.
        #
        if flag:
            #
            # Process any additional arguments here.
            #
            #
            # Update any variables that might have been modified while processing the arguments.
            #
            self._units = self.values["UNITS"]
        #
        # If the flag is False, then args is either None (indicating an error while
        # processing the arguments) or a string containing the argument list formatted
        # for output.  Either way the calling routine will need to handle the args value.
        #
        return flag, args

    def process_postables(self) -> GCodeSections:
        """Postprocess the 'postables' in the job to g code sections."""
        #
        # This function is separated out to make it easier to inherit from this class.
        #
        gcode: GCodeOrNone
        g_code_sections: GCodeSections
        partname: str
        postables: Postables
        section: Section
        sublist: Sublist

        postables = self._buildPostList()
        Path.Log.debug(f"postables {postables}")
        # each operation from its work plane's frame, measured from the Job's zero, as export2 does
        postables = self._expand_workplane_frames(postables)

        Path.Log.debug(f"postables count: {len(postables)}")

        g_code_sections = []
        for _, section in enumerate(postables):
            partname, sublist = section
            gcode = PostUtilsExport.export_common(self.values, sublist, "-")
            g_code_sections.append((partname, gcode))

        return g_code_sections

    def reinitialize(self) -> None:
        """Initialize or reinitialize the 'core' data structures for the postprocessor."""
        #
        # This is also used to reinitialize the data structures between tests.
        #
        self.values: Values = {}
        self.init_values(self.values)
        self.argument_defaults: Defaults = {}
        self.init_argument_defaults(self.argument_defaults)
        self.arguments_visible: Visible = {}
        self.init_arguments_visible(self.arguments_visible)
        self.parser: Parser = self.init_arguments(
            self.values, self.argument_defaults, self.arguments_visible
        )
        self.machine_state = None

        #
        # Create another parser just to get a list of all possible arguments
        # that may be output using --output_all_arguments.
        #
        self.all_arguments_visible: Visible = {}
        for k in iter(self.arguments_visible):
            self.all_arguments_visible[k] = True
        self.all_visible: Parser = self.init_arguments(
            self.values, self.argument_defaults, self.all_arguments_visible
        )

    def remote_post(self, gcode_sections):
        """
        Hook for remote posting functionality.

        This method is called after all G-code has been generated and written.
        Base implementation does nothing, but subclasses can override to implement
        remote posting, file uploads, or other post-processing actions.

        Args:
            gcode_sections: List of (section_name, gcode) tuples containing all generated G-code
        """

    def _expand_postprocessor_commands(self, postables):
        """
        Hook for derived postprocessors to transform postables before command expansion.

        Called after Stage 1 (ordering) and before Stage 2 (command expansion).
        Derived postprocessors can override this to inject, remove, or modify
        Path commands in the postables list before they are converted to G-code.

        Args:
            postables: List of (section_name, items) tuples
        """

    def pre_processing_dialog(self):
        """
        Hook for pre-processing dialog functionality.

        This method is called before any post-processing begins, allowing post processors
        to collect user input through dialogs or other interactive means.
        Base implementation does nothing, but subclasses can override to implement
        configuration dialogs, validation checks, or user input collection.

        When the unified PostProcessDialog is used, it sets _dialog_handled = True
        on the postprocessor instance before calling export2(), so this method
        returns True immediately (the dialog already collected user input).

        Returns:
            bool: True to continue with post-processing, False to cancel
        """
        if getattr(self, "_dialog_handled", False):
            Path.Log.debug("pre_processing_dialog skipped (handled by unified dialog)")
            return True
        return True

    def get_sanity_checks(self, job):
        """
        Run the sanity checks for this postprocessor.

        The checks themselves live in the methods returned by
        sanity_check_methods().  A postprocessor that needs to change one
        check should override that check, and one that needs to add or drop a
        check should override sanity_check_methods(); overriding this method
        is rarely necessary.  A subclass that does override it should call
        super() so the machine-level checks still run.

        A failing check is logged and skipped so that one broken check does
        not suppress the rest of the report.

        Args:
            job: FreeCAD CAM job object to validate

        Returns:
            list: List of squawk dictionaries following the same format as CAMSanity
                  Each squawk should have: Date, Operator, Note, squawkType, squawkIcon
        """
        squawks = []
        for check in self.sanity_check_methods():
            try:
                squawks.extend(check(job))
            except Exception as e:
                Path.Log.warning(f"Sanity check {check.__name__} failed: {e}")
        return squawks

    def sanity_check_methods(self):
        """
        The checks run by get_sanity_checks(), in report order.

        Each takes the job and returns a list of squawks.

        Returns:
            list: List of bound methods.
        """
        return [
            self._sanity_spindle_speed,
            self._rotation_sanity_checks,
            self._fixture_sanity_checks,
            self._tool_change_sanity_checks,
        ]

    def _sanity_spindle_speed(self, job):
        """
        Squawk for commanded spindle speeds outside the machine's range.

        The limits come from the machine's toolhead by way of
        _merge_toolhead_limits().  When neither limit is known the speeds are
        not checked, so a machine that has not specified them is not squawked
        at.  A machine whose limits could not be resolved gets a NOTE instead.

        Args:
            job: FreeCAD CAM job object to validate

        Returns:
            list: List of squawk dictionaries.
        """
        min_speed = self.values.get("MIN_SPINDLE_SPEED")
        max_speed = self.values.get("MAX_SPINDLE_SPEED")
        if min_speed is None and max_speed is None:
            return self._sanity_spindle_speed_unresolved()

        squawks = []
        for label, speed in self._commanded_spindle_speeds(job):
            if speed == 0:
                # Zero is "spindle not running".  CAMSanity already squawks
                # about tool controllers with no spindle speed.
                continue
            if min_speed is not None and speed < min_speed:
                squawks.append(
                    self._create_squawk(
                        "WARNING",
                        translate(
                            "CAM_Post",
                            "'{}' commands spindle speed {} rpm, below the machine minimum of {} rpm",
                        ).format(label, f"{speed:g}", f"{min_speed:g}"),
                    )
                )
            # Not elif: a machine misconfigured with min_rpm > max_rpm
            # should report both violations, not hide the second.
            if max_speed is not None and speed > max_speed:
                squawks.append(
                    self._create_squawk(
                        "WARNING",
                        translate(
                            "CAM_Post",
                            "'{}' commands spindle speed {} rpm, above the machine maximum of {} rpm",
                        ).format(label, f"{speed:g}", f"{max_speed:g}"),
                    )
                )
        return squawks

    def _sanity_spindle_speed_unresolved(self):
        """
        Squawk when spindle speed limits exist but could not be applied.

        With several toolheads there is no rule for which one a job uses, so
        _merge_toolhead_limits() leaves the limits unset.  Say so, rather
        than let the check silently do nothing.

        Returns:
            list: List of squawk dictionaries.
        """
        toolheads = getattr(getattr(self, "_machine", None), "toolheads", None) or []
        if len(toolheads) > 1:
            return [
                self._create_squawk(
                    "NOTE",
                    translate(
                        "CAM_Post",
                        "Machine defines {} toolheads; spindle speed was not checked against their limits",
                    ).format(len(toolheads)),
                )
            ]
        return []

    def _commanded_spindle_speeds(self, job):
        """
        The distinct spindle speeds commanded by a job.

        Speeds are read from the commands rather than from
        ToolController.SpindleSpeed so that anything rewriting the spindle
        command is accounted for.  Tool controllers are the usual source, but
        operations are scanned too in case a generator emits its own M3/M4.

        Args:
            job: FreeCAD CAM job object to scan

        Returns:
            list: List of (label, speed) tuples, without duplicates.
        """
        sources = list(getattr(getattr(job, "Tools", None), "Group", None) or [])
        sources += getOperations(job)

        seen = []
        for source in sources:
            path = getattr(source, "Path", None)
            if not path:
                continue
            for command in path.Commands:
                if command.Name not in Constants.MCODE_SPINDLE_ON:
                    continue
                speed = command.Parameters.get("S")
                if speed is None:
                    continue
                entry = (getattr(source, "Label", ""), float(speed))
                if entry not in seen:
                    seen.append(entry)
        return seen

    def _rotation_sanity_checks(self, job):
        """Warn when this program will move the rotary axes between operations
        and the machine's Pre-Rotary Move block is empty: nothing then brings
        the tool clear of the part before the table turns. Under DWO, warn when
        nothing tells the control to follow the table; under post transform,
        say where the work offset's zero has to be."""
        from Machine.models.machine import RotationStrategy

        machine = getattr(self, "_machine", None)
        if machine is None or not getattr(machine, "has_rotary_axes", False):
            return []
        values = getattr(self, "values", {})
        squawks = []
        if not (values.get("PRE_ROTARY_MOVE") or "").strip():
            if self._rotaries_move_between_operations(job):
                squawks.append(
                    self._create_squawk(
                        "WARNING",
                        translate(
                            "CAM",
                            "The rotary axes move between operations and the Pre-Rotary Move "
                            "property of machine '{machine}' is empty. Put the moves that bring "
                            "the tool clear of the part there, in machine coordinates (for "
                            "example G53 G0 Z0).",
                        ).format(machine=machine.name),
                    )
                )

        strategy = machine.kinematics.rotation_strategy
        if (
            strategy == RotationStrategy.DWO
            and not self.WRITES_DWO_COMMAND
            and not (values.get("POST_ROTARY_MOVE") or "").strip()
            and self._tilted_operation_fixtures(job)
        ):
            squawks.append(
                self._create_squawk(
                    "WARNING",
                    translate(
                        "CAM",
                        "Machine '{machine}' uses the DWO rotation strategy and its Post-Rotary "
                        "Move property is empty. The control has to be told to recompute the "
                        "work offset after the rotary axes move: put that command there (G54.2 "
                        "P1 on a Fanuc, or the call to a macro that does it).",
                    ).format(machine=machine.name),
                )
            )
        elif strategy == RotationStrategy.POST_TRANSFORM:
            fixtures = self._tilted_operation_fixtures(job)
            if fixtures:
                squawks.append(
                    self._create_squawk(
                        "NOTE",
                        translate(
                            "CAM",
                            "Machine '{machine}' uses the post transform rotation strategy: the "
                            "path is rotated about the work offset's zero and the control applies "
                            "no pivot offset. Set that zero ({fixtures}) on the rotary axis "
                            "centerline: anywhere else the cuts land off by its distance from "
                            "the axis.",
                        ).format(machine=machine.name, fixtures=", ".join(fixtures)),
                    )
                )
        return squawks

    def _tilted_operation_fixtures(self, job):
        """The work offsets the tilted operations run in: each one's work plane
        Fixture, else the Job's Fixtures."""
        import Path.Dressup.Utils as PathDressup
        import Path.Main.Workplane as PathWorkplane

        fixtures = []
        for op in self._operations_to_post():
            base = PathDressup.baseOp(op)
            placement = getattr(base, "Placement", None)
            if placement is None or not _tool_axis_tilted(placement):
                continue
            plane_fixture = PathWorkplane.fixtureOf(getattr(base, "Workplane", None))
            for fixture in [plane_fixture] if plane_fixture else job.Fixtures:
                if fixture.upper() not in fixtures:
                    fixtures.append(fixture.upper())
        return fixtures

    def _tool_change_sanity_checks(self, job):
        """Warns:
        if early tool prep and T# M6 are both enabled as that is likely
        a mistake. The T# will likely force a tool change to the wrong tool

        if assert tool prep is on but early tool prep is off as assert early tool
        prep will do nothing in this instance.
        """
        squawks = []
        machine = getattr(self, "_machine", None)
        processing = getattr(machine, "processing", None)
        if processing is None:
            return squawks
        tool_change_format = self._tool_change_format()
        if tool_change_format == Constants.ToolChangeFormat.T_M6 and getattr(
            processing, "early_tool_prep", False
        ):
            squawks.append(
                self._create_squawk(
                    "WARNING",
                    translate(
                        "CAM",
                        "'T# M6' tool change and early "
                        "tool prep are both enabled. Depending on the machine this may cause the "
                        "wrong tool to be loaded",
                    ).format(machine=machine.name),
                )
            )
        if getattr(processing, "assert_tool_prep", False) and not getattr(
            processing, "early_tool_prep", False
        ):
            squawks.append(
                self._create_squawk(
                    "WARNING",
                    translate(
                        "CAM",
                        "Machine '{machine}' uses Assert Tool Prep without Early Tool Prep. "
                        "No tool prep commands will be written",
                    ).format(machine=machine.name),
                )
            )

        return squawks

    def _fixture_sanity_checks(self, job):
        """Warn about a work plane's Fixture before the post refuses it, and
        about one the Job also repeats the program for: inside that repetition
        the plane's selection wins, which is rarely what was meant."""
        import Path.Main.Workplane as PathWorkplane

        squawks = []
        job_fixtures = [f.upper() for f in (getattr(job, "Fixtures", None) or [])]
        for plane in PathWorkplane.workplanesOf(job):
            fixture = PathWorkplane.fixtureOf(plane)
            if fixture is None:
                continue
            if not _FIXTURE_WORD.match(fixture):
                squawks.append(
                    self._create_squawk(
                        "WARNING",
                        translate(
                            "CAM",
                            "Work plane '{plane}' names '{fixture}' as its fixture, which is "
                            "not a work coordinate system (G54-G59.9, or G54.1 Pn). The post "
                            "will refuse it.",
                        ).format(plane=plane.Label, fixture=fixture),
                    )
                )
            elif len(job_fixtures) > 1 and fixture.upper() in job_fixtures:
                squawks.append(
                    self._create_squawk(
                        "WARNING",
                        translate(
                            "CAM",
                            "Work plane '{plane}' selects {fixture}, which is also one of the "
                            "fixtures the Job repeats its program for. Inside each repetition "
                            "the plane's selection wins.",
                        ).format(plane=plane.Label, fixture=fixture),
                    )
                )
        return squawks

    def _rotaries_move_between_operations(self, job):
        """Whether consecutive operations solve to different rotary positions
        on this post's machine. An unreachable plane is skipped here; the
        export refuses it with the reason."""
        from Path.Base.Generator import rotation
        import Path.Dressup.Utils as PathDressup

        chain = rotation.build_kinematic_chain(self._machine)
        previous = None
        current = None
        for op in self._operations_to_post():
            base = PathDressup.baseOp(op)
            placement = getattr(base, "Placement", None) or FreeCAD.Placement()
            positions, _ = self._solve_pose(placement, chain, current)
            if positions is None:
                continue
            current = positions
            key = tuple(sorted((k, round(float(v), 6)) for k, v in positions.items()))
            if previous is not None and key != previous:
                return True
            previous = key
        return False

    def _create_squawk(self, squawk_type, note):
        """
        Helper to create squawk dictionaries in CAMSanity format.

        Args:
            squawk_type: str - One of "NOTE", "WARNING", "CAUTION", "TIP"
            note: str - Human-readable message

        Returns:
            dict: Squawk dictionary compatible with CAMSanity
        """
        # Map to same icons used by CAMSanity
        icon_map = {
            "TIP": "Sanity_Bulb",
            "NOTE": "Sanity_Note",
            "WARNING": "Sanity_Warning",
            "CAUTION": "Sanity_Caution",
        }

        return {
            "Date": datetime.datetime.now().strftime("%c"),
            "Operator": self.__class__.__name__,
            "Note": note,
            "squawkType": squawk_type,
            "squawkIcon": f"{FreeCAD.getHomePath()}Mod/CAM/Path/Main/Sanity/{icon_map.get(squawk_type, 'Sanity_Note')}.svg",
        }

    def _command_names(self, value) -> frozenset:
        """The command names in a text property, one per line, or in a list.

        A text property is matched name by name, not as a substring: G1 is
        not in "G17", nor G5 in "G54".
        """
        if not isinstance(value, str):
            return frozenset(value or ())
        names = self._command_name_sets.get(value)
        if names is None:
            names = frozenset(name.strip() for name in value.splitlines() if name.strip())
            self._command_name_sets[value] = names
        return names

    def convert_command_to_gcode(self, command: Path.Command) -> str:
        """
        Converts a single-line command to gcode.
        Return one-string
            use "\n" to join multiple-lines
        Return None or "" for nothing.

        This method dispatches to specialized hook methods based on command type.
        Derived postprocessors can override individual hook methods to customize
        specific command handling without reimplementing the entire function.

        Hook methods available for override:
          - _convert_comment() - Comment handling
          - _convert_rapid_move() - G0/G00 rapid positioning
          - _convert_linear_move() - G1/G01 linear interpolation
          - _convert_arc_move() - G2/G3 circular interpolation
          - _convert_drill_cycle() - G73, G81-G89 canned cycles
          - _convert_probe() - G38.2 probing
          - _convert_dwell() - G4 dwell
          - _convert_tool_change() - M6 tool change
          - _convert_spindle_command() - M3/M4/M5 spindle control
          - _convert_coolant_command() - M7/M8/M9 coolant control
          - _convert_program_control() - M0/M1/M2/M30 program control
          - _convert_fixture() - G54-G59.x work coordinate systems
          - _convert_modal_command() - Other modal G-codes
          - _convert_generic_command() - Fallback for unhandled commands

        Example override in derived class:
            def _convert_drill_cycle(self, command):
                if command.Name == 'G84':
                    # Custom G84 handling
                    return "custom G84 code"
                # Fall back to parent for other drill cycles
                return super()._convert_drill_cycle(command)
        """

        # Pass through G-code as-is
        if "as-is" in command.Annotations:
            # and we no longer know the MachineState
            self.machine_state.setState(None)
            self.machine_state.addGcodeText(command.Annotations[Constants.ANNOT_AS_IS])
            return command.Annotations[Constants.ANNOT_AS_IS]

        # "ignored" commands need not be in "SUPPORTED_COMMANDS"
        if command.Name != "" and command.Name in self._command_names(
            self.values["IGNORED_COMMANDS"]
        ):
            Path.Log.debug(f"ignored {command}")
            return None

        # Validate command is supported
        supported = self._command_names(
            self.values.get(
                "SUPPORTED_COMMANDS",
                Constants.GCODE_SUPPORTED + Constants.GCODE_FIXTURES + Constants.MCODE_SUPPORTED,
            )
        )
        if not (
            command.Name == ""  # a modal-stripped command: its parameters alone
            or command.Name in supported
            or (len(command.Name) > 0 and command.Name[0] in Constants.GCODE_NON_CONFORMING_BARE)
            or command.Name.startswith("(")
            or command.Annotations.get(Constants.ANNOT_ALLOW_UNSUPPORTED, False)
        ):
            # Try to help them if it is Custom op
            extra = ""
            if (
                self._operation
                and getattr(self._operation, "source", None)
                and getattr(self._operation.source, "Proxy", None)
                and isinstance(self._operation.source.Proxy, Path.Op.Custom.ObjectCustom)
            ):
                extra = translate(
                    "CAM",
                    " (in the Custom op, uncheck Post Process Output, or put '!' in front of specific command)",
                )
            raise CAMValueError(
                f"Unsupported command: {command.Name}{extra}",
                job=self._job,
                operation=self._operation,
                command=command,
                pp=self.values["MACHINE_NAME"],
            )

        # Dispatch to appropriate hook method based on command type
        command_name = command.Name

        # Comments
        if command_name.startswith("("):
            gcode = [self._convert_comment(command)]

            # We use comments for some sequence signals (Probe, etc.)
            if "probe_open" in command.Annotations:
                gcode.append(self._convert_probe_open(command))
            elif "probe_close" in command.Annotations:
                gcode.append(self._convert_probe_close(command))

            # drop None/""
            return "\n".join(s for s in gcode if s)

        # Rapid moves
        if command_name in Constants.GCODE_MOVE_RAPID:
            return self._convert_rapid_move(command)

        # Linear moves
        if command_name in Constants.GCODE_MOVE_STRAIGHT:
            return self._convert_linear_move(command)

        # Arc moves
        if command_name in Constants.GCODE_MOVE_ARC:
            return self._convert_arc_move(command)

        # Drill cycles
        if command_name in Constants.EXPANDABLE_DRILL_CYCLES + Constants.GCODE_DRILL_EXTENDED:
            return self._convert_drill_cycle(command)

        # Probe
        if command_name in Constants.GCODE_PROBE:
            return self._convert_probe(command)

        # Dwell
        if command_name in Constants.GCODE_DWELL:
            return self._convert_dwell(command)

        # Tool change
        if command_name in Constants.MCODE_TOOL_CHANGE:
            return self._convert_tool_change(command)

        # Spindle control
        if command_name in Constants.MCODE_SPINDLE_ON + Constants.MCODE_SPINDLE_OFF:
            return self._convert_spindle_command(command)

        # Coolant control
        if command_name in Constants.MCODE_COOLANT:
            return self._convert_coolant_command(command)

        # Program control
        if command_name in Constants.MCODE_STOP + Constants.MCODE_OPTIONAL_STOP:
            return self._convert_program_control(command)

        # Fixtures
        if command_name in Constants.GCODE_FIXTURES:
            return self._convert_fixture(command)

        # Modal commands (G17, G43, G80, G90, G91, G92, G93, G94, G95, G96, G97, G98, G99, etc.)
        if (
            command_name
            in Constants.GCODE_PLANE
            + Constants.GCODE_TOOL_LENGTH_OFFSET
            + Constants.GCODE_CYCLE_CANCEL
            + Constants.GCODE_DISTANCE_MODE
            + Constants.GCODE_OFFSET
            + Constants.GCODE_FEED_INVERSE_TIME
            + Constants.GCODE_FEED_UNITS_PER_MIN
            + Constants.GCODE_FEED_UNITS_PER_REV
            + Constants.GCODE_SPINDLE_CSS
            + Constants.GCODE_SPINDLE_RPM
            + Constants.GCODE_RETURN_MODE
        ):
            return self._convert_modal_command(command)

        # Fallback for any unhandled commands
        return self._convert_generic_command(command)

    def _convert_comment(self, command: Path.Command) -> str:
        """
        Converts a comment command to gcode.

        This method can be overridden by derived postprocessors to customize comment handling.
        """
        annotations = command.Annotations

        # Check if comments should be output
        if self.values["OUTPUT_BCNC"] and annotations.get("bcnc"):
            # bCNC commands should be output even if OUTPUT_COMMENTS is false
            pass
        elif not self.values["OUTPUT_COMMENTS"]:
            # Comments are disabled and this is not a bCNC command - suppress it
            return None

        # Check for blockdelete annotation
        block_delete_string = "/" if annotations.get("blockdelete") else ""

        # Get comment symbol
        comment_symbol = self.values["COMMENT_SYMBOL"]

        # Extract comment text from command name
        # Command names come in as "(comment text)" so strip the outer delimiters
        comment_text = (
            command.Name[1:-1]
            if command.Name.startswith("(") and command.Name.endswith(")")
            else command.Name[1:]
        )

        # For every comment symbol: a line break would end the comment early
        comment_text = _clean_line_breaks(comment_text)

        # Sanitize nested parentheses when using parenthesis comment symbol
        # Note: Path.Command truncates at first ) after opening (, so (text (nested)) becomes (text nested))
        # We can't recover the lost opening (, but we can clean up what remains
        if comment_symbol == "(":
            # Replace any remaining parentheses with square brackets
            comment_text = _sanitize_comment(comment_text)

        Path.Log.debug(
            f"Formatting comment with symbol: '{comment_symbol}', text: '{comment_text}'"
        )
        if comment_symbol == "(":
            return f"{block_delete_string}({comment_text})"
        else:
            return f"{block_delete_string}{comment_symbol} {comment_text}"  # FIXME: no extra space

    def format_parameter(self, param_name, value, command_name=None):

        def _convert_axis_param(value):
            # Apply unit conversion based on machine units setting
            is_imperial = self.values["OUTPUT_UNITS"] == OutputUnits.IMPERIAL

            if is_imperial:
                converted_value = value / 25.4  # Convert mm to inches
            else:
                converted_value = value  # Keep as mm
            return converted_value

        def format_axis_param(value):
            """Format axis parameter with unit conversion and precision."""
            converted_value = _convert_axis_param(value)
            precision = self.values["AXIS_PRECISION"]
            formatted = f"{converted_value:.{precision}f}"
            if self.values.get("TRIM_TRAILING_ZEROS", False):
                return trim_trailing_zeros(formatted)
            return formatted

        def format_feed_param(value):
            """Format feed parameter with speed precision and unit conversion."""
            # Convert from mm/sec to mm/min (multiply by 60)
            feed_value = value * 60.0
            feed_value = _convert_axis_param(feed_value)
            precision = self.values["FEED_PRECISION"]
            return f"{feed_value:.{precision}f}"

        def format_spindle_param(value):
            """Format spindle parameter with spindle decimals."""
            decimals = self.values["SPINDLE_DECIMALS"]
            if decimals is None:
                decimals = 0
            return f"{value:.{decimals}f}"

        def format_int_param(value):
            """Format integer parameter."""
            return str(int(value))

        def format_p_param(value):
            """Format P according to what it means for this command."""
            if command_name in Constants.GCODE_P_IS_DWELL:
                # A dwell keeps the axis precision but must not be unit converted
                precision = self.values["AXIS_PRECISION"]
                return f"{value:.{precision}f}"
            return format_axis_param(value)

        # Parameter type mappings
        # Should cover Constants.PARAMETER_ORDER
        param_formatters = {
            # Axis parameters
            "X": format_axis_param,
            "Y": format_axis_param,
            "Z": format_axis_param,
            "U": format_axis_param,
            "V": format_axis_param,
            "W": format_axis_param,
            # Rotary axes are angles: precision, but no mm -> inch conversion
            "A": self._format_angle,
            "B": self._format_angle,
            "C": self._format_angle,
            # Arc parameters
            "I": format_axis_param,
            "J": format_axis_param,
            "K": format_axis_param,
            "R": format_axis_param,
            "Q": format_axis_param,
            # Feed and spindle
            "F": format_feed_param,
            "S": format_spindle_param,
            # P is a dwell on G4 and the canned cycles, a distance on G5/G64
            "P": format_p_param,
            # Integer parameters
            "D": format_int_param,
            "H": format_int_param,
            "L": format_int_param,
            "T": format_int_param,
        }
        if param_name in param_formatters:
            return param_formatters[param_name](value)
        else:
            # Default formatting for unhandled parameters
            return f"{param_name}{value}"

    def _convert_move(self, command: Path.Command) -> str:
        """
        Converts a generic move command to gcode.

        This method can be overridden by derived postprocessors to customize rapid move handling.
        """

        # Extract command components
        command_name = command.Name
        params = command.Parameters
        annotations = command.Annotations

        # Check for blockdelete annotation
        block_delete_string = "/" if annotations.get("blockdelete") else ""  # FIXME: never set

        # Parameter words that are written before the command name, e.g. T4 M6
        lead_params = annotations.get(Constants.ANNOT_LEAD_PARAMS, "")

        # Build command line
        command_line = []

        # line numbers as prefix
        if params.get("N", None) is not None:
            prefix = self.values["LINE_NUMBER_PREFIX"]
            command_line.append(f"{prefix}{ int(params['N']):d}")

        # Lead words follow the line number and precede the command name. They go into
        # command_line as words, so format_command_line() separates them with COMMAND_SPACE
        for letter in lead_params:
            if letter in params:
                formatted_value = self.format_parameter(letter, params[letter], command_name)
                command_line.append(f"{letter}{formatted_value}")

        # A modal-stripped command has no name. Appending it anyway leaves an
        # empty leading element, which format_command_line renders as a leading
        # separator: "G1 X1.0 Y2.0" followed by " X3.0 Y4.0".
        if command_name:
            command_line.append(command_name)

        # Format parameters with clean, stateless implementation
        parameter_order = list(self.values.get("PARAMETER_ORDER", Constants.PARAMETER_ORDER))

        # An arc's center is given in its plane. The center word along the
        # plane's normal, K on a G17 arc, J on G18, I on G19, says nothing
        # (a helix carries its pitch in the axis word), and LinuxCNC and Fanuc
        # refuse it. The plane follows G17 G18 G19 in the path and in the
        # text blocks the post emits as written; the default is G17.
        # An arc that lost its repeated G2 word is still an arc.
        normal_word = None
        motion = command_name or (self.machine_state.Motion if self.machine_state else None)
        if motion in Constants.GCODE_MOVE_ARC:
            plane = self.machine_state.Plane if self.machine_state else "G17"
            normal_word = Constants.ARC_CENTER_WORD_NORMAL_TO_PLANE.get(plane)

        words_emitted = 0
        for parameter in parameter_order:
            if parameter == normal_word or parameter in lead_params:
                continue
            if parameter in params:
                # Check if we should suppress duplicate parameters
                current_value = params[parameter]
                if (
                    parameter == "F"
                    and command_name in Constants.GCODE_MOVE_RAPID
                    and not self.values["F_FOR_RAPID_MOVES"]
                ):  # skip rapid F in command
                    continue

                formatted_value = self.format_parameter(parameter, current_value, command_name)
                command_line.append(f"{parameter}{formatted_value}")
                words_emitted += 1

        # Suppress commands where all parameters were removed by duplicate suppression
        # or parameter_order exclusion (e.g., Z suppression for wire EDM).
        # A bare move, canned cycle or dwell with no parameters is meaningless.
        if words_emitted == 0 and command_name in (
            Constants.GCODE_MOVE_LINE
            + Constants.GCODE_MOVE_ARC
            + Constants.GCODE_DRILL_COMMANDS
            + Constants.GCODE_DWELL
        ):
            return None

        # Nothing left to emit, e.g. a modal command whose parameters were all
        # suppressed as duplicates.
        if not command_line:
            return None

        # Format the command line
        formatted_line = format_command_line(self.values, command_line)

        # Combine block delete and formatted command (no line numbers)
        gcode_string = f"{block_delete_string}{formatted_line}"

        return gcode_string

    def _convert_rapid_move(self, command: Path.Command) -> str:
        """
        Converts a rapid move command to gcode.

        This method can be overridden by derived postprocessors to customize rapid move handling.
        """
        return self._convert_move(command)

    def _convert_linear_move(self, command: Path.Command) -> str:
        """
        Converts a linear move command to gcode.

        This method can be overridden by derived postprocessors to customize linear move handling.
        """
        return self._convert_move(command)

    def _convert_arc_move(self, command: Path.Command) -> str:
        """
        Converts an arc move command to gcode.

        This method can be overridden by derived postprocessors to customize arc move handling.
        """
        return self._convert_move(command)

    def _tapping_to_speed(self, command: Path.Command) -> Path.Command:
        """Updates F to the speed, not pitch, if appropriate
        Returns original command, or modified command
        Override in the PP if the logic is completely different
        """
        # Tapping F is pitch, convert to speed
        if (
            command.Name in Constants.GCODE_MOVE_TAP
            and "tapping" == command.Annotations.get("operation", "")
            and "F" in command.Parameters
        ):
            # we are still FreeCAD units: mm and secs, so mm/min -> mm/sec
            spindle_speed = command.Parameters.get("S", None)
            if spindle_speed is None:
                raise CAMAttributeError(
                    translate("CAM", "S parameter is required for a tapping operation"),
                    job=self._job,
                    operation=self._operation,
                    command=command,
                    pp=self.values["MACHINE_NAME"],
                )
            if spindle_speed <= 0:
                raise CAMValueError(
                    translate("CAM", "S parameter must be > 0 for a tapping operation"),
                    job=self._job,
                    operation=self._operation,
                    command=command,
                    pp=self.values["MACHINE_NAME"],
                )
            f = command.Parameters["F"] * spindle_speed / 60.0
            new_command = Path.Command(
                command.Name, {**command.Parameters, "F": f}, command.Annotations
            )
            return new_command
        else:
            return command

    def _convert_drill_cycle(self, command: Path.Command) -> str:
        """
        Converts a drill cycle command to gcode.

        This method can be overridden by derived postprocessors to customize drill cycle handling.
        """

        new_command = self._tapping_to_speed(command)

        return self._convert_move(new_command)

    def _convert_probe(self, command: Path.Command) -> str:
        """
        Converts a probe command to gcode.
        _convert_probe_open(command) is called to start the sequence
        _convert_probe_close(command) is called to end the sequence

        This method can be overridden by derived postprocessors to customize probe handling.
        """
        return self._convert_move(command)

    def _convert_probe_open(self, command: Path.Command) -> str:
        """Probe sequence is starting, do your prefix/setup
            command is a comment, already processed as a comment.
            command.Annotations["probe_open"] has the filename from the operation
                if the filename is "", generate something from the section_name, Postable.Name, "probe", and count

        This method can be overridden by derived postprocessors to customize handling.
        """
        return None

    def _convert_probe_close(self, command: Path.Command) -> str:
        """Probe sequence is ended, do your postfix
            command is a comment, already processed as a comment.

        This method can be overridden by derived postprocessors to customize handling.
        """
        return None

    def _convert_dwell(self, command: Path.Command) -> str:
        """
        Converts a dwell command to gcode.

        This method can be overridden by derived postprocessors to customize dwell handling.
        """
        return self._convert_move(command)

    def _format_tool_change(self, command: Path.Command, tool_change_format: str) -> str:
        """Write tool changes according to the machine's tool_change_format.
        M6_T             M6 T4   (T is the current tool)
        T_M6             T4 M6   (T is the current tool)
        M6_T_EARLY_PREP  M6 T6   (T is the NEXT tool; should be used with early tool prep)
        M6_ONLY          M6      (No T written. early tool prep will add a T before this line)
        NO_TOOL_CHANGE   (Tool change suppressed: M6 T4)

        The line is always assembled by _convert_move(), so the line number, block delete
        and COMMAND_SPACE are handled the same as for any other command.
        """
        try:
            fmt = Constants.ToolChangeFormat(tool_change_format)
        except ValueError:
            fmt = Constants.ToolChangeFormat.M6_T

        tool = command.Parameters.get("T")
        params = {k: v for k, v in command.Parameters.items() if k != "T"}
        annotations = command.Annotations

        if fmt == Constants.ToolChangeFormat.NO_TOOL_CHANGE:
            text = "M6" if tool is None else f"M6 T{int(tool)}"
            return self._convert_comment(Path.Command(f"(Tool change suppressed: {text})"))

        if fmt == Constants.ToolChangeFormat.T_M6 and tool is not None:
            # T leads the command name, after any line number: "N100 T4 M6"
            lead = {**annotations, Constants.ANNOT_LEAD_PARAMS: "T"}
            return self._convert_move(Path.Command(command.Name, command.Parameters, lead))

        if fmt == Constants.ToolChangeFormat.M6_T_EARLY_PREP:
            next_tool = annotations.get(Constants.ANNOT_NEXT_TOOL)
            if next_tool not in (None, ""):
                params["T"] = int(next_tool)
            return self._convert_move(Path.Command(command.Name, params, annotations))

        if fmt in (Constants.ToolChangeFormat.M6_ONLY, Constants.ToolChangeFormat.T_M6):
            # M6_ONLY, or T_M6 with no tool number: no T written
            return self._convert_move(Path.Command(command.Name, params, annotations))

        return self._convert_move(command)  # M6_T

    def _convert_tool_change(self, command: Path.Command) -> str:
        """
        Converts a tool change command to gcode.

        This method can be overridden by derived postprocessors to customize tool change handling.
        """
        tool_change_format = command.Annotations.get(Constants.ANNOT_TOOL_CHANGE_FORMAT)
        if tool_change_format is not None:
            result = self._format_tool_change(command, tool_change_format)
        else:
            result = self._convert_move(command)

        # Reset modal state after tool change so that subsequent commands
        # (M3 S..., G4 P..., G0 X... etc.) are not suppressed as duplicates.
        self.machine_state.setState(None)
        return result

    def _convert_spindle_command(self, command: Path.Command) -> str:
        """
        Converts a spindle command to gcode.

        This method can be overridden by derived postprocessors to customize spindle handling.
        """
        return self._convert_move(command)

    def _convert_coolant_command(self, command: Path.Command) -> str:
        """
        Converts a coolant command to gcode.

        This method can be overridden by derived postprocessors to customize coolant handling.
        """
        return self._convert_move(command)

    def _convert_program_control(self, command: Path.Command) -> str:
        """
        Converts a program control command to gcode.

        This method can be overridden by derived postprocessors to customize program control handling.
        """
        return self._convert_move(command)

    def _convert_fixture(self, command: Path.Command) -> str:
        """
        Converts a fixture command to gcode.

        This method can be overridden by derived postprocessors to customize fixture handling.
        """
        return self._convert_move(command)

    def _convert_modal_command(self, command: Path.Command) -> str:
        """
        Converts a modal command to gcode.

        This method can be overridden by derived postprocessors to customize modal handling.
        """
        return self._convert_move(command)

    def _convert_generic_command(self, command: Path.Command) -> str:
        """
        Converts a generic command to gcode.

        This method can be overridden by derived postprocessors to customize generic handling.
        """
        return self._convert_move(command)


class WrapperPost(PostProcessor):
    """Wrapper class for old post processors that are scripts."""

    def __init__(self, job, script_path, module_name, *args, **kwargs):
        super().__init__(job, *args, tooltip=None, tooltipargs=None, units=None, **kwargs)
        self.script_path = script_path
        self.module_name = module_name
        Path.Log.debug(f"WrapperPost.__init__({script_path})")
        self.load_script()

    def load_script(self):
        """Dynamically load the script as a module."""
        try:
            spec = importlib.util.spec_from_file_location(self.module_name, self.script_path)
            self.script_module = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(self.script_module)
        except Exception as e:
            raise ImportError(f"Failed to load script as module '{self.module_name}': {e}")

        if not hasattr(self.script_module, "export"):
            raise AttributeError("The script does not have an 'export' function.")

        # Set properties based on attributes of the module
        self._units = "Metric" if getattr(self.script_module, "UNITS", "G21") == "G21" else "Inch"
        self._tooltip = getattr(self.script_module, "TOOLTIP", "No tooltip provided")
        self._tooltipargs = getattr(self.script_module, "TOOLTIP_ARGS", [])

    def export(self):
        """Dynamically reload the module for the export to ensure up-to-date usage."""

        self._refuse_tilted_operations()
        postables = self._buildPostList()
        self._place_operations(postables, self._job)
        Path.Log.debug(f"postables count: {len(postables)}")

        g_code_sections = []
        for section in postables:
            partname, sublist = section

            gcode = self.script_module.export(sublist, "-", self._job.PostProcessorArgs)
            Path.Log.debug(f"Exported {partname}")
            g_code_sections.append((partname, gcode))
        return g_code_sections

    def _refuse_tilted_operations(self):
        """Legacy posts read world coordinates and never position a rotary
        machine. Multi-axis output is for post-processors of the current
        kind; an operation on a tilted work plane is refused here rather
        than posted unpositioned. A plane parallel to the table - a datum, a
        turned X - is fine: world coordinates are all it needs. Only the
        operations being posted count: a disabled one, or one left out of a
        selection, is no reason to refuse the rest."""
        import Path.Dressup.Utils as PathDressup

        for op in self._operations_to_post():
            base = PathDressup.baseOp(op)
            placement = getattr(base, "Placement", None)
            if placement is not None and _tool_axis_tilted(placement):
                raise CAMValueError(
                    translate(
                        "CAM",
                        "{op} is on a tilted work plane. Legacy post-processor '{post}' cannot "
                        "position a rotary machine; select a post-processor of the current kind.",
                    ).format(op=base.Label, post=self.module_name),
                    job=self._job,
                    operation=base,
                )

    @staticmethod
    def _place_operations(postables, job=None):
        """An operation on a work plane stores its path in the plane's frame;
        a legacy script reads the path it is given as program coordinates,
        measured from the Job's zero. Place each one, as the current posts do
        in _expand_workplane_frames."""
        for _, items in postables:
            for item in items:
                if item.item_type != "operation" or item.source is None:
                    continue
                placement = _program_placement(job, item.source)
                if not placement.isIdentity(1e-9):
                    item.path = PathUtil.applyPlacementToPath(placement, item.path)
                # placed, even where the zero cancels its Placement: the script is not to apply it
                item.data["placed"] = True

    @property
    def tooltip(self):
        return self._tooltip

    @property
    def tooltipArgs(self):
        return self._tooltipargs

    @property
    def units(self):
        return self._units
