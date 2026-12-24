# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2014 sliptonic <shopinthewoods@gmail.com>               *
# *   Copyright (c) 2022 - 2025 Larry Woestman <LarryWoestman2@gmail.com>   *
# *   Copyright (c) 2024 Ondsel <development@ondsel.com>                    *
# *   Copyright (c) 2024 Carl Slater <CandLWorkshopLLC@gmail.com>           *
# *                                                                         *
# *   This file is part of the FreeCAD CAx development system.              *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful,            *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Lesser General Public License for more details.                   *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with FreeCAD; if not, write to the Free Software        *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************


from typing import Any, Dict

import FreeCAD

translate = FreeCAD.Qt.translate
import Path
from Path.Post.Processor import PostProcessor, SCOPE_JOB, SCOPE_MACHINE, _tool_axis_tilted
from Path.Post.TiltedWorkPlane import PlaneCommand
import Constants
from Machine.models.machine import OutputUnits, RotationStrategy
from PathScripts.PathUtils import getOperations

DEBUG = False
if DEBUG:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

# Define some types that are used throughout this file.
Values = Dict[str, Any]

POST_TYPE = "machine"


class Linuxcnc(PostProcessor):
    """
    The LinuxCNC post processor class.
    LinuxCNC supports various trajectory control methods (path blending) as
    described at https://linuxcnc.org/docs/2.4/html/common_User_Concepts.html#r1_1_2

    This post processor implements the following trajectory control methods:
    - Exact Path (G61)
    - Exact Stop (G61.1)
    - Blend (G64)

    Tilted work planes follow the syntax of LinuxCNC pull request #4374
    (https://github.com/LinuxCNC/linuxcnc/pull/4374), which is where the
    control's multi-axis work is being done and is a draft at the time of
    writing: `G68.2 X Y Z I J K` in its default form, Euler angles about Z,
    then the new X, then the newest Z, exactly Fanuc's; `G53.1` to point the
    tool along the plane's normal, with `P` choosing between the two poses
    and `Q` letting the table take part; `G69` to cancel. The control
    refuses a change of coordinate system while a plane is active, so the
    plane is cancelled before every fixture and tool change.

    LinuxCNC has no dynamic work offset word (G254, G54.2). Under DWO the
    machine's Post-Rotary Move holds the call to a remap or O-word macro that
    recomputes the work offset for the table's angle. Under post transform
    nothing follows the table: the path is rotated about the work offset's
    zero, which has to lie on the rotary axes, the way a 4th axis is run on
    PathPilot. The sanity check says so.
    """

    ROTATION_STRATEGIES = ("dwo", "post_transform", "twp")
    PLANE_COMMAND = PlaneCommand.G68_2

    @classmethod
    def get_common_property_schema(cls):
        """Override common properties with LinuxCNC-specific defaults."""
        common_props = super().get_common_property_schema()

        # Override defaults for LinuxCNC
        for prop in common_props:
            if prop["name"] == "file_extension":
                prop["default"] = "ngc"
            elif prop["name"] == "supports_tool_radius_compensation":
                prop["default"] = True
            elif prop["name"] == "preamble":
                prop["default"] = "G17 G54 G40 G49 G80 G90"
            elif prop["name"] == "postamble":
                prop["default"] = "M05\nG17 G54 G90 G80 G40\nM2"
            elif prop["name"] == "safetyblock":
                prop["default"] = "G40 G49 G80"
            elif prop["name"] == "pre_rotary_move":
                prop["help"] = translate(
                    "CAM",
                    "G-code inserted before the rotary axes move, and before a tilted work "
                    "plane is aligned to with G53.1. Put the moves that bring the tool clear "
                    "of the part here, in machine coordinates: G53 G0 Z0 lifts the tool tip to "
                    "machine Z zero; on the kinematics of LinuxCNC pull request #4374, "
                    "G53.5 G0 Z0 parks the Z slide whatever the head is doing. Left empty, "
                    "nothing clears the part before the table turns, and the sanity check "
                    "says so.",
                )
            elif prop["name"] == "post_rotary_move":
                prop["help"] = translate(
                    "CAM",
                    "G-code inserted after the rotary axes have moved. Under the DWO rotation "
                    "strategy this is where the work offset is recomputed for the new table "
                    "angle: the call to the remap or O-word macro that does it. Under TWP and "
                    "post transform it is usually empty.",
                )
            elif prop["name"] == "twp_align":
                prop["help"] = translate(
                    "CAM",
                    "The line that points the tool along a declared plane's normal. Empty is "
                    "G53.1, which moves the rotaries alone and lets the tool tip swing: "
                    "G53.1 P1 or P2 names which of the two poses, Q1 lets the table take "
                    "part. G53.6 keeps the tool center point where it is instead.",
                )

        return common_props

    @classmethod
    def get_property_schema(cls):
        """Return schema for LinuxCNC-specific configurable properties."""
        return [
            {
                "name": "blend_mode",
                "scope": SCOPE_JOB,
                "type": "choice",
                "label": translate("CAM", "Path Blending Mode"),
                "default": "BLEND",
                "choices": ["EXACT_PATH", "EXACT_STOP", "BLEND"],
                "help": translate(
                    "CAM",
                    "Path blending mode: EXACT_PATH (G61) stops at each point, "
                    "EXACT_STOP (G61.1) stops at path ends, BLEND (G64) allows smooth motion",
                ),
            },
            {
                "name": "blend_tolerance",
                "scope": SCOPE_JOB,
                "type": "float",
                "label": translate("CAM", "Blend Tolerance"),
                "default": 0.0,
                "min": 0.0,
                "max": 10.0,
                "decimals": 4,
                "help": translate(
                    "CAM",
                    "Tolerance for BLEND mode (P value): 0 = no tolerance (G64), "
                    ">0 = tolerance (G64 P-), in current units",
                ),
            },
            {
                "name": "twp_kinematics_select",
                "scope": SCOPE_MACHINE,
                "type": "string",
                "label": translate("CAM", "Tilted work plane: kinematics select"),
                "default": "",
                "help": translate(
                    "CAM",
                    "A line emitted after the preamble when the job has an operation on a "
                    "tilted work plane. G53.1 needs a kinematics type whose frames describe "
                    "the machine; on a switchable module that starts in identity kinematics "
                    "this is where G12.1 P1 goes.",
                ),
            },
        ]

    def __init__(
        self,
        job,
        tooltip=translate("CAM", "LinuxCNC post processor"),
        tooltipargs=[],
        units="Metric",
    ) -> None:
        super().__init__(
            job=job,
            tooltip=tooltip,
            tooltipargs=tooltipargs,
            units=units,
        )
        Path.Log.debug("LinuxCNC post processor initialized.")

    def init_values(self, values: Values) -> None:
        """Initialize values that are used throughout the postprocessor."""
        #
        super().init_values(values)
        #
        # Set any values here that need to override the default values set
        # in the parent routine.
        #
        values["ENABLE_COOLANT"] = True
        values["POSTPROCESSOR_FILE_NAME"] = __name__

        # Path blending mode configuration (LinuxCNC-specific)
        # Load from machine configuration if available, otherwise use defaults
        #
        if self._machine and hasattr(self._machine, "postprocessor_properties"):
            props = self._machine.postprocessor_properties
            values["BLEND_MODE"] = props.get("blend_mode", "BLEND")
            values["BLEND_TOLERANCE"] = props.get("blend_tolerance", 0.0)
        else:
            # Fallback to defaults if no machine configuration
            values["BLEND_MODE"] = "BLEND"
            values["BLEND_TOLERANCE"] = 0.0

    def _expand_prefix(self, postables):
        """inject blend command, and the kinematics select when a plane needs it"""
        blend = self._get_blend_command()

        preamble = self.values["PREAMBLE"] or ""
        # Separate the blend command from whatever the preamble ends with,
        # otherwise "... G80 G90" + "G64 P0.0010" runs together as "G90G64".
        if preamble and not preamble[-1].isspace():
            preamble += " "
        preamble += blend

        select = (self.values.get("TWP_KINEMATICS_SELECT") or "").strip()
        twp = self._rotation_strategy() == RotationStrategy.TWP
        if select and twp and self._job_has_tilted_operation():
            preamble += "\n" + select
        self.values["PREAMBLE"] = preamble

        super()._expand_prefix(postables)

    def _job_has_tilted_operation(self):
        import Path.Dressup.Utils as PathDressup

        for op in getOperations(self._job):
            placement = getattr(PathDressup.baseOp(op), "Placement", None)
            if placement is not None and _tool_axis_tilted(placement):
                return True
        return False

    def _get_blend_command(self) -> str:
        """Generate the path blending G-code command based on current settings.

        Reads from postprocessor_properties if available, otherwise falls back to values dict.
        """
        mode = self.values["BLEND_MODE"]
        tolerance = self.values["BLEND_TOLERANCE"]

        if mode == "EXACT_PATH":
            return "G61"
        elif mode == "EXACT_STOP":
            return "G61.1"
        else:  # BLEND
            if tolerance > 0:
                return f"G64 P{tolerance:.4f}"
            else:
                return "G64"

    # Property tooltip is inherited from base class

    def _convert_drill_cycle(self, command):
        """
        Convert drill cycle commands to G-code.

        For G84/G74 tapping cycles, check for 'rigid' annotation and convert
        to G33.1 rigid tapping if present. Otherwise use standard conversion.
        """

        # Check if this is a tapping cycle with rigid annotation

        if (
            command.Name in Constants.GCODE_MOVE_TAP
            and command.Annotations.get("rigid", "False") == "True"
        ):
            # Rigid tapping - convert to G33.1, K is pitch
            annotations = command.Annotations

            params = command.Parameters.copy()

            if "F" not in params:
                Path.Log.warning(f"Rigid tapping {command.Name} missing F (pitch) parameter")
                return super()._convert_drill_cycle(command)

            # Extract pitch from F parameter
            pitch = params["F"]

            # Get unit conversion function
            def get_value(val):
                if self.values["OUTPUT_UNITS"] == OutputUnits.IMPERIAL:
                    return val / 25.4
                return val

            pitch = get_value(pitch)

            # Build output commands
            output = []
            block_delete = "/" if annotations.get("blockdelete") else ""

            # Initial G33.1 command (in)
            cmd_line = ["G33.1"]
            cmd_line.append(f"K{pitch:.4f}")

            if "Z" in params:
                z_val = get_value(params["Z"])
                cmd_line.append(f"Z{z_val:.4f}")

            if "X" in params:
                x_val = get_value(params["X"])
                cmd_line.append(f"X{x_val:.4f}")

            if "Y" in params:
                y_val = get_value(params["Y"])
                cmd_line.append(f"Y{y_val:.4f}")

            output.append(f"{block_delete}{' '.join(cmd_line)}")

            # Handle dwell if P parameter present
            if "P" in params:
                output.append(f"{block_delete}M5")
                output.append(f"{block_delete}G04 P{params['P']:.2f}")

            # Reverse out
            if command.Name == "G84":
                # Right-hand tap: reverse spindle (M4), retract, restore (M3)
                output.append(f"{block_delete}M4")

                # Retract to R height
                retract_line = ["G33.1", f"K{pitch:.4f}"]
                if "R" in params:
                    r_val = get_value(params["R"])
                    retract_line.append(f"Z{r_val:.4f}")
                output.append(f"{block_delete}{' '.join(retract_line)}")

                output.append(f"{block_delete}M3")

            elif command.Name == "G74":
                # Left-hand tap: forward spindle (M3), retract, restore (M4)
                output.append(f"{block_delete}M3")

                # Retract to R height
                retract_line = ["G33.1", f"K{pitch:.4f}"]
                if "R" in params:
                    r_val = get_value(params["R"])
                    retract_line.append(f"Z{r_val:.4f}")
                output.append(f"{block_delete}{' '.join(retract_line)}")

                output.append(f"{block_delete}M4")

            return "\n".join(output)

        # Not rigid tapping use parent implementation
        return super()._convert_drill_cycle(command)

    def _convert_modal_command(self, command):
        """
        Convert modal commands to G-code.

        Suppress G80, G98, G99 if they're part of a rigid tapping operation.
        """
        # Check if this is G80/G98/G99 with tapping annotation
        if command.Name in ["G80", "G98", "G99"]:
            annotations = command.Annotations
            # Check if this is part of a tapping operation with rigid annotation
            if annotations.get("operation") == "tapping":
                is_rigid = annotations.get("rigid", "False") == "True"
                if is_rigid:
                    # Suppress these commands for rigid tapping
                    return None

        # Use parent implementation for other modal commands
        return super()._convert_modal_command(command)

    def get_sanity_checks(self, job):
        """LinuxCNC specific sanity checks, plus the machine-level checks."""
        Path.Log.track("LinuxCNC.get_sanity_checks() called")
        squawks = super().get_sanity_checks(job)

        # Check blend tolerance vs operation precision
        Path.Log.track("Checking blend tolerance")
        blend_tolerance = self.values.get("BLEND_TOLERANCE", 0.0)
        Path.Log.track(f"blend_tolerance: {blend_tolerance}")
        if blend_tolerance > 0.1:  # 0.1mm threshold for precision work
            Path.Log.track("Adding NOTE for high blend tolerance")
            squawks.append(
                self._create_squawk(
                    "NOTE",
                    f"High blend tolerance ({blend_tolerance}mm) may affect precision - consider reducing for tight tolerances",
                )
            )
        elif blend_tolerance > 0.5:  # Very high tolerance
            Path.Log.track("Adding CAUTION for very high blend tolerance")
            squawks.append(
                self._create_squawk(
                    "CAUTION",
                    f"Very high blend tolerance ({blend_tolerance}mm) will significantly affect part accuracy",
                )
            )

        # Check for unsupported G-codes in operations
        Path.Log.track("Checking for unsupported G-codes")
        supported_commands = set()
        if self.values.get("SUPPORTED_COMMANDS"):
            supported_commands = set(
                cmd.strip()
                for cmd in self.values.get("SUPPORTED_COMMANDS", "").split("\n")
                if cmd.strip()
            )
        Path.Log.track(f"supported_commands: {supported_commands}")

        # Check operations for potentially problematic commands
        operations = getOperations(job)
        Path.Log.track(f"Found {len(operations)} operations to check")
        for i, op in enumerate(operations):
            Path.Log.track(f"Checking operation {i}: {getattr(op, 'Label', 'unnamed')}")
            if hasattr(op, "Path") and op.Path:
                Path.Log.track(f"Operation has Path with {len(op.Path.Commands)} commands")
                for j, cmd in enumerate(op.Path.Commands):
                    if hasattr(cmd, "Name"):
                        gcode = cmd.Name
                        # Check for commands that might need special handling in LinuxCNC
                        if gcode.startswith("G") and gcode not in [
                            "G0",
                            "G1",
                            "G2",
                            "G3",
                            "G17",
                            "G18",
                            "G19",
                            "G20",
                            "G21",
                            "G40",
                            "G41",
                            "G42",
                            "G43",
                            "G49",
                            "G54",
                            "G55",
                            "G56",
                            "G57",
                            "G58",
                            "G59",
                            "G80",
                            "G90",
                            "G91",
                            "G93",
                            "G94",
                            "G98",
                            "G99",
                        ]:
                            if supported_commands and gcode not in supported_commands:
                                Path.Log.track(f"Adding WARNING for unsupported command {gcode}")
                                squawks.append(
                                    self._create_squawk(
                                        "WARNING",
                                        f"Potentially unsupported command '{gcode}' in operation '{op.Label}' - verify LinuxCNC compatibility",
                                    )
                                )

        # Check for G41/G42 usage with tool radius compensation
        Path.Log.track("Checking tool radius compensation usage")
        supports_tool_radius_comp = self.values.get("SUPPORTS_TOOL_RADIUS_COMPENSATION", False)
        Path.Log.track(f"supports_tool_radius_comp: {supports_tool_radius_comp}")
        if not supports_tool_radius_comp:
            for i, op in enumerate(operations):
                Path.Log.track(
                    f"Checking G41/G42 for operation {i}: {getattr(op, 'Label', 'unnamed')}"
                )
                if hasattr(op, "Path") and op.Path:
                    g41_g42_found = False
                    for cmd in op.Path.Commands:
                        if hasattr(cmd, "Name") and cmd.Name in ["G41", "G42"]:
                            Path.Log.track(f"Found {cmd.Name} in operation")
                            squawks.append(
                                self._create_squawk(
                                    "WARNING",
                                    f"Tool radius compensation ({cmd.Name}) used in '{op.Label}' but not supported by configuration",
                                )
                            )
                            g41_g42_found = True
                            break
                    if not g41_g42_found:
                        Path.Log.track("No G41/G42 found in operation")
                else:
                    Path.Log.track("Operation has no Path")

        Path.Log.track(f"LinuxCNC.get_sanity_checks() returning {len(squawks)} squawks")
        return squawks

    @property
    def tooltip(self):
        tooltip: str = """
        This is a postprocessor file for the CAM workbench.
        It is used to take a pseudo-gcode fragment from a CAM object
        and output 'real' GCode suitable for a linuxcnc 3 axis mill.

        Supports rigid tapping via G33.1 when the 'rigid' annotation is present
        on G84/G74 tapping cycles.

        Includes machine-specific sanity checks for:
        - Blend tolerance validation
        - Command compatibility verification
        - Feed and spindle speed limits
        - Tool radius compensation support
        """
        return tooltip
