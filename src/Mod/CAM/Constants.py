# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText:  2025 sliptonic <shopinthewoods@gmail.com>
# SPDX-FileNotice: Part of the FreeCAD project.

"""
CAM Module Constants

This module contains centralized constants used throughout the CAM workbench,
including G-code commands, M-codes, and other standardized values.
"""

from enum import Enum

# =============================================================================
# G-Code Motion Commands
# =============================================================================

# Rapid positioning
GCODE_MOVE_RAPID = ["G0", "G00"]

# Linear interpolation (feed moves)
GCODE_MOVE_STRAIGHT = ["G1", "G01"]

# Linear interpolation (rapid and feed moves)
GCODE_MOVE_LINE = GCODE_MOVE_RAPID + GCODE_MOVE_STRAIGHT

# Circular interpolation - clockwise
GCODE_MOVE_CW = ["G2", "G02"]

# Circular interpolation - counter-clockwise
GCODE_MOVE_CCW = ["G3", "G03"]

# Arc moves (combined CW and CCW)
GCODE_MOVE_ARC = GCODE_MOVE_CW + GCODE_MOVE_CCW

# Canned drilling cycles
GCODE_MOVE_DRILL = ["G73", "G81", "G82", "G83", "G85"]
EXPANDABLE_DRILL_CYCLES = ["G73", "G81", "G82", "G83", "G85"]  # currently the same

# Additional drilling cycles
GCODE_DRILL_EXTENDED = ["G74", "G84", "G88", "G89"]

# Tapping cycles (F is the thread pitch, not a feed rate)
GCODE_MOVE_TAP = ["G74", "G84"]

# Cutting moves (feed moves and arcs)
GCODE_MOVE_MILL = GCODE_MOVE_STRAIGHT + GCODE_MOVE_ARC

# All cutting moves (feed moves, arcs, and drill cycles)
GCODE_MOVE = GCODE_MOVE_STRAIGHT + GCODE_MOVE_ARC + GCODE_MOVE_DRILL + GCODE_DRILL_EXTENDED

# All move commands (cutting moves + rapid)
GCODE_MOVE_ALL = GCODE_MOVE_LINE + GCODE_MOVE_ARC + GCODE_MOVE_DRILL + GCODE_DRILL_EXTENDED

# =============================================================================
# G-Code Modal Commands
# =============================================================================

# Units mode
GCODE_UNITS = ["G20", "G21"]
GCODE_UNITS_METRIC = ["G21"]
GCODE_UNITS_INCHES = ["G20"]

# Arc plane selection
GCODE_PLANE_XY = ["G17"]
GCODE_PLANE_XZ = ["G18"]
GCODE_PLANE_YZ = ["G19"]
GCODE_PLANE = GCODE_PLANE_XY + GCODE_PLANE_XZ + GCODE_PLANE_YZ

# The arc center word along each plane's normal. An arc in the plane has no
# use for it (a helix carries its pitch in the axis word), and LinuxCNC and
# Fanuc refuse it, so the post drops it.
ARC_CENTER_WORD_NORMAL_TO_PLANE = {"G17": "K", "G18": "J", "G19": "I"}

# Dwell
GCODE_DWELL = ["G4", "G04"]

# Commands whose P word is a dwell time in seconds, not a distance
GCODE_P_IS_DWELL = GCODE_DWELL + ["G73", "G74", "G76", "G82", "G83", "G84", "G86", "G88", "G89"]

GCODE_CUTTER_COMPENSATION = ["G40", "G41", "G42"]

# Canned cycle cancel
GCODE_CYCLE_CANCEL = ["G80"]

# Additional drilling cycles
GCODE_DRILL_COMMANDS = sorted(set(GCODE_MOVE_DRILL + GCODE_DRILL_EXTENDED + ["G85", "G87"]))

# Probing
GCODE_PROBE = ["G38.2"]

# Distance modes
GCODE_ABSOLUTE = ["G90"]
GCODE_INCREMENTAL = ["G91"]
GCODE_DISTANCE_MODE = GCODE_ABSOLUTE + GCODE_INCREMENTAL

# Coordinate system offset
GCODE_OFFSET = ["G92"]

# X, Y and Z on these are not points of the path but machine positions and work offsets, the same
# wherever the path is placed
GCODE_NOT_PATH_POINTS = ["G10", "G28", "G30", "G53"] + GCODE_OFFSET

# Tool length offset
GCODE_TOOL_LENGTH_OFFSET = ["G43"]

# Feed rate modes
GCODE_FEED_INVERSE_TIME = ["G93"]
GCODE_FEED_UNITS_PER_MIN = ["G94"]
GCODE_FEED_UNITS_PER_REV = ["G95"]

# Spindle control modes
GCODE_SPINDLE_CSS = ["G96"]  # Constant surface speed
GCODE_SPINDLE_RPM = ["G97"]  # RPM mode

# Canned cycle return modes
GCODE_RETURN_INITIAL = ["G98"]  # Return to initial Z level
GCODE_RETURN_R = ["G99"]  # Return to R level
GCODE_RETURN_MODE = GCODE_RETURN_INITIAL + GCODE_RETURN_R

# =============================================================================
# Work Coordinate Systems (Fixtures)
# =============================================================================

GCODE_FIXTURES = [
    "G54",
    "G55",
    "G56",
    "G57",
    "G58",
    "G59",
    "G59.1",
    "G59.2",
    "G59.3",
    "G59.4",
    "G59.5",
    "G59.6",
    "G59.7",
    "G59.8",
    "G59.9",
]

# =============================================================================
# M-Codes (Machine Functions)
# =============================================================================

# Program control
MCODE_STOP = ["M0", "M00"]  # Program stop
MCODE_OPTIONAL_STOP = ["M1", "M01"]  # Optional program stop
MCODE_END = ["M2", "M02"]  # Program end
MCODE_END_RESET = ["M30"]  # Program end and reset

# Spindle control
MCODE_SPINDLE_CW = ["M3", "M03"]  # Spindle on clockwise
MCODE_SPINDLE_CCW = ["M4", "M04"]  # Spindle on counter-clockwise
MCODE_SPINDLE_ON = MCODE_SPINDLE_CW + MCODE_SPINDLE_CCW
MCODE_SPINDLE_OFF = ["M5", "M05"]  # Spindle off

# Tool change
MCODE_TOOL_CHANGE = ["M6", "M06"]

# Coolant control
MCODE_COOLANT_MIST = ["M7", "M07"]  # Mist coolant on
MCODE_COOLANT_FLOOD = ["M8", "M08"]  # Flood coolant on
MCODE_COOLANT_ON = MCODE_COOLANT_MIST + MCODE_COOLANT_FLOOD
MCODE_COOLANT_OFF = ["M9", "M09"]  # All coolant off

# =============================================================================
# Combined Lists for Post Processor Support
# =============================================================================

# All supported G-code commands for generic post processor
GCODE_SUPPORTED = (
    GCODE_MOVE_RAPID
    + GCODE_MOVE_STRAIGHT
    + GCODE_MOVE_ARC
    + GCODE_DWELL
    + GCODE_PLANE
    + GCODE_MOVE_DRILL
    + GCODE_DRILL_EXTENDED
    + GCODE_CYCLE_CANCEL
    + GCODE_PROBE
    + GCODE_ABSOLUTE
    + GCODE_INCREMENTAL
    + GCODE_OFFSET
    + GCODE_FEED_INVERSE_TIME
    + GCODE_FEED_UNITS_PER_MIN
    + GCODE_FEED_UNITS_PER_REV
    + GCODE_SPINDLE_CSS
    + GCODE_SPINDLE_RPM
    + GCODE_RETURN_INITIAL
    + GCODE_RETURN_R
    + GCODE_TOOL_LENGTH_OFFSET
)

# All supported M-codes for generic post processor
MCODE_SUPPORTED = (
    MCODE_STOP
    + MCODE_OPTIONAL_STOP
    + MCODE_SPINDLE_ON
    + MCODE_SPINDLE_OFF
    + MCODE_TOOL_CHANGE
    + MCODE_COOLANT_MIST
    + MCODE_COOLANT_FLOOD
    + MCODE_COOLANT_OFF
)

# All coolant M-codes
MCODE_COOLANT = MCODE_COOLANT_MIST + MCODE_COOLANT_FLOOD + MCODE_COOLANT_OFF

# =============================================================================
# Non-Conforming Commands (per ADR-002)
# =============================================================================

# generated by Processor._apply_tool_change_format() if processor._machine.processing.early_tool_prep
# NB, this is not a Path.Command.Name, it always has it's parameter value with it, e.g. T6
GCODE_BARE_T = ["T"]

# These commands should not be used in operations.  They follow a valid format and
# will be accepted by the Command system.  They are valid for use in post processing.

GCODE_NON_CONFORMING = (
    GCODE_CUTTER_COMPENSATION
    + GCODE_DISTANCE_MODE
    + GCODE_UNITS
    + GCODE_RETURN_MODE
    + GCODE_CYCLE_CANCEL
)
# Bare parameters that are allowed (with their value!)
GCODE_NON_CONFORMING_BARE = GCODE_BARE_T

# Axis sets

# Which Parameters can be deduplicated
AXIS_MODAL = list("XYZUVWABC")  # just motion axis
PARAMETER_MODAL = AXIS_MODAL + list("F")  # full candidate list

# But, for certain gcodes, you can't treat an axis as modal
NOT_PARAMETER_MODAL = {
    # canned drill doesn't allow any axis modal
    **{g: PARAMETER_MODAL for g in (GCODE_DRILL_EXTENDED + GCODE_MOVE_DRILL)},
}

# =============================================================================
# Parameter (axis)
# =============================================================================

# Supported, and preferred order
PARAMETER_ORDER = "XYZABCUVWFSIJKTQRPDHL"

# =============================================================================
# Annotations
# Use constants for keys, comment here for values/semantics
# =============================================================================

# Two levels:
#   Path.Command.Annotations  information about one command
#   Path.Path.Annotations     information about the toolpath as a whole (operation level).
#                             An operation fills self.annotations in opExecute(). A post
#                             reads postable.data["annotations"] (machine pipeline) or
#                             obj.Path.Annotations (legacy pipeline).
# A value is a string or a number at both levels.

# For Path.Path (operation level)
# No keys are defined yet. Define each new key here.

# For Path.Command

# To skip Processor.py from checking a Path.Command against Supported & Non-Conforming
# i.e. allow any gcode
# absence for false; any non-false presence for true: use "True"
ANNOT_ALLOW_UNSUPPORTED = "allow_unsupported"

# G0 moves which can be replaced by G1 with No-Engagement Feed
# using the float-value of the annotation as the F parameter
# when Machine Postprocessor Option TRANSLATE_NO_ENGAGEMENT_FEED is true
ANNOT_NO_ENGAGEMENT_FEED = "NoEngagementFeed"

# When de-dup'ing, do not look back at this or previous commands in the stream
# True|absent|False
ANNOT_MODAL_BARRIER = "modal_barrier"

# Don't optimize this G0 into next/previous ones, the motion is salient
ANNOT_NO_COLLAPSE_G0 = "no_collapse_g0"

# Pass through string in annotation as command without any changes
ANNOT_AS_IS = "as-is"

# This tlo g-code was added due to option `output_tool_length_offset`
ANNOT_ADDED_TLO = "tool_length_offset"

# The block a post writes ahead of a rigid tap to carry the spindle speed
# ("M29 S500" on a Fanuc, a bare "S500" on a control with no mode word).
# The canned-cycle terminator keeps it directly before its tap.
ANNOT_RIGID_TAP_SPEED = "rigid_tap_speed"

# Postable.data key: the item is the setup of the operation that follows it
# (the fixture selection and the pose change of its work plane)
DATA_OPERATION_SETUP = "operation_setup"

# Moves from linking generator
ANNOT_LINKING = {"type": "linking"}

# =============================================================================
# Tool change format
# =============================================================================


class ToolChangeFormat(Enum):
    """Format of the tool change command sequence. Set by machine.processing.tool_change_format.

    The M6 Path.Command always keeps T<current tool> in its Parameters, so the
    G43 TLO and tool tracking keep working. The format is applied when the
    G-code text is written (Processor._format_tool_change).
    label and tooltip are used by the machine editor.
    """

    M6_T = "m6_t"  # M6 T# Change to Tool
    T_M6 = "t_m6"  # T# M6 Change to Tool
    M6_T_EARLY_PREP = "m6_t_early_prep"  # M6 T# Change to Prepped Tool, Prep Next Tool
    M6_ONLY = "m6_only"  # No T parameters are written when a tool change is hit.
    NO_TOOL_CHANGE = "no_tool_change"

    @property
    def label(self) -> str:
        return {
            ToolChangeFormat.M6_T: "M6 T#: Change to Tool",
            ToolChangeFormat.T_M6: "T# M6: Change to Tool",
            ToolChangeFormat.M6_T_EARLY_PREP: "M6 T#: Change to Prepped Tool, Prep Next Tool",
            ToolChangeFormat.M6_ONLY: "M6: No T Command Inline",
            ToolChangeFormat.NO_TOOL_CHANGE: "No M6 or T commands",
        }[self]

    @property
    def tooltip(self) -> str:
        return {
            ToolChangeFormat.M6_T: "T Specifies the tool to actively switch to",
            ToolChangeFormat.T_M6: "T Specifies the tool to actively switch to. Use with early tool prep is highly unusual.",
            ToolChangeFormat.M6_T_EARLY_PREP: "M6 changes to last prepped tool, T sets up the next tool. Use with early tool prep on",
            ToolChangeFormat.M6_ONLY: "No T parameters are written when a M6 tool change is hit.\n"
            "Can be used for machines that do not use T parameters, or with early tool prep to write \nT#\n...\nM6\nT#",
            ToolChangeFormat.NO_TOOL_CHANGE: "Ignore all generated M6 and T tool change commands in output",
        }[self]


# For the M6 Path.Command written by Processor._apply_tool_change_format
# Value is a ToolChangeFormat value
ANNOT_TOOL_CHANGE_FORMAT = "tool_change_format"

# The tool number of the NEXT tool change, as a string, e.g. "6"
# Used by ToolChangeFormat.M6_T_EARLY_PREP
ANNOT_NEXT_TOOL = "next_tool"

# String of parameter letters whose words are written BEFORE the command name,
# right after the line number, e.g. "T" turns M6 T4 into T4 M6
# Used by ToolChangeFormat.T_M6
ANNOT_LEAD_PARAMS = "lead_params"
