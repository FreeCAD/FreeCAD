# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2014 Yorik van Havre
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

"""
These are common functions and classes for creating custom post processors.
"""

from Path.Base.MachineState import MachineState
from Path.Main.Gui.Editor import CodeEditor as CodeEditor
from Path.Main.Gui.Editor import create_code_editor
from Path.Geom import CmdMoveDrill
from Constants import ANNOT_RIGID_TAP_SPEED, GCODE_DRILL_EXTENDED, GCODE_MOVE_TAP

from PySide import QtGui

import FreeCAD
import Path
import os
import re

translate = FreeCAD.Qt.translate

debug = False
if debug:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

translate = FreeCAD.Qt.translate

FreeCADGui = None
if FreeCAD.GuiUp:
    import FreeCADGui


def apply_path_substitutions(file_path, job):
    """Substitute %D, %d, %j and %M in file_path.

    - %D: directory of the job's document
    - %d: label of the job's document
    - %j: label of the job
    - %M: user macro directory
    """
    substitutions = {
        "%D": os.path.dirname(job.Document.FileName or "."),
        "%d": job.Document.Label,
        "%j": job.Label,
        "%M": os.path.dirname(FreeCAD.getUserMacroDir()),
    }
    for key, value in substitutions.items():
        file_path = file_path.replace(key, value)

    Path.Log.debug(f"file_path: {file_path}")
    return file_path


class FilenameGenerator:
    def __init__(self, job, file_extension=None):
        self.job = job
        self._file_extension_override = file_extension
        self.subpartname = ""
        self.sequencenumber = 0
        self._warned_about_subpart = False
        path, filename, ext = self.get_path_and_filename_default()

        self.qualified_path = self._apply_path_substitutions(path)
        # The subpart substitutions are resolved in generate_filenames() because
        # the subpart name is only known once the output sections are built.
        self.filename_template = filename
        self.extension = ext

    def get_path_and_filename_default(self):
        outputpath = ""
        filename = ""
        ext = ""

        validPathSubstitutions = ["D", "d", "M", "j"]
        validFilenameSubstitutions = ["j", "d", "T", "t", "W", "O", "S"]

        if self.job.PostProcessorOutputFile:
            candidateOutputPath, candidateFilename = os.path.split(self.job.PostProcessorOutputFile)

            if candidateOutputPath:
                outputpath = candidateOutputPath

            if candidateFilename:
                filename, ext = os.path.splitext(candidateFilename)
        else:
            outputpath, filename = os.path.split(Path.Preferences.defaultOutputFile())
            filename, ext = os.path.splitext(filename)

        # Make sure we have something to work with
        if not filename:
            filename = FreeCAD.ActiveDocument.Label

        if not outputpath:
            outputpath, _ = os.path.split(FreeCAD.ActiveDocument.getFileName())

        if not outputpath:
            outputpath = (
                os.getcwd()
            )  ## TODO: This should be avoided as it gives the Freecad executable's path in some systems (e.g. Windows)

        if self._file_extension_override:
            ext = (
                f".{self._file_extension_override}"
                if not self._file_extension_override.startswith(".")
                else self._file_extension_override
            )
        elif not ext:
            ext = ".nc"

        # Check for invalid matches
        for match in re.findall(r"%(.)", outputpath):
            Path.Log.debug(f"match: {match}")
            if match not in validPathSubstitutions:
                outputpath = outputpath.replace(f"%{match}", "")
                FreeCAD.Console.PrintWarning(
                    "Invalid substitution strings will be ignored in output path: %s\n" % match
                )

        for match in re.findall(r"%(.)", filename):
            Path.Log.debug(f"match: {match}")
            if match not in validFilenameSubstitutions:
                filename = filename.replace(f"%{match}", "")
                FreeCAD.Console.PrintWarning(
                    "Invalid substitution strings will be ignored in file path: %s\n" % match
                )

        Path.Log.debug(f"outputpath: {outputpath} filename: {filename} ext: {ext}")
        return outputpath, filename, ext

    def set_subpartname(self, subpartname):
        self.subpartname = subpartname

    def _apply_path_substitutions(self, file_path):
        """Apply substitutions based on job settings and other parameters."""
        return apply_path_substitutions(file_path, self.job)

    def _apply_filename_substitutions(self, file_name):
        Path.Log.debug(f"file_name: {file_name}")
        """Apply substitutions based on job settings and other parameters."""
        substitutions = {
            "%d": self.job.Document.Label,
            "%j": self.job.Label,
            "%T": self.subpartname,  # Tool Number
            "%t": self.subpartname,  # Tool Controller Label
            "%W": self.subpartname,  # Fixture
            "%O": self.subpartname,  # Operation
        }
        for key, value in substitutions.items():
            file_name = file_name.replace(key, value)

        Path.Log.debug(f"file_name: {file_name}")
        return file_name

    def generate_filenames(self):
        """Yield filenames indefinitely with proper substitutions."""
        while True:
            temp_filename = self.filename_template
            Path.Log.debug(f"temp_filename: {temp_filename}")
            explicit_sequence = False
            matches = re.findall(r"%S", temp_filename)
            if matches:
                Path.Log.debug(f"matches: {matches}")
                temp_filename = re.sub(r"%S", str(self.sequencenumber), temp_filename)
                explicit_sequence = True

            explicit_subpart = bool(re.search(r"%[TtWO]", temp_filename))
            if explicit_subpart and not self.subpartname and not self._warned_about_subpart:
                self._warned_about_subpart = True
                FreeCAD.Console.PrintWarning(
                    translate(
                        "CAM_Post",
                        "The %T, %t, %W and %O substitutions name the section of a split "
                        "output. The job is not splitting its output, so they are ignored.\n",
                    )
                )
            temp_filename = self._apply_filename_substitutions(temp_filename)

            subpart = f"-{self.subpartname}" if self.subpartname and not explicit_subpart else ""
            sequence = (
                f"-{self.sequencenumber}" if not explicit_sequence and self.sequencenumber else ""
            )
            filename = f"{temp_filename}{subpart}{sequence}{self.extension}"

            # Trim leading dash if filename starts with one
            if filename.startswith("-"):
                filename = filename[1:]
            full_path = os.path.join(self.qualified_path, filename)

            self.sequencenumber += 1
            Path.Log.debug(f"yielding filename: {full_path}")
            yield os.path.normpath(full_path)


class GCodeEditorDialog(QtGui.QDialog):
    def __init__(self, text="", parent=None, refactored=False):
        if parent is None:
            parent = FreeCADGui.getMainWindow()
        QtGui.QDialog.__init__(self, parent)
        self.setWindowTitle(translate("CAM", "CAM Export Gcode"))
        layout = QtGui.QVBoxLayout(self)

        self.editor = create_code_editor(self)
        self.editor.setPlainText(text)
        layout.addWidget(self.editor)

        buttonBox = QtGui.QDialogButtonBox
        self.buttons = buttonBox()
        ok_button = self.buttons.addButton(buttonBox.Ok)
        ok_button.setText(translate("CAM", "Save With Changes"))
        cancel_button = self.buttons.addButton(buttonBox.Cancel)
        # buttons depending on the post processor used
        if refactored:
            # Swap the button text as to not change the old cancel behaviour for the user
            discard_button = self.buttons.addButton(buttonBox.Discard)
            discard_button.setIcon(QtGui.QIcon())
            discard_button.setText(translate("CAM", "Save Without Changes"))
            cancel_button.setText(translate("CAM", "Abort"))
        else:
            cancel_button.setText(translate("CAM", "Save Without Changes"))

        ok_button.setDisabled(True)
        layout.addWidget(self.buttons)

        # restore placement and size
        self.paramKey = "User parameter:BaseApp/Values/Mod/CAM/GCodeEditor/"
        params = FreeCAD.ParamGet(self.paramKey)
        posX = params.GetInt("posX")
        posY = params.GetInt("posY")
        if posX > 0 and posY > 0:
            self.move(posX, posY)
        width = params.GetInt("width")
        height = params.GetInt("height")
        if width > 0 and height > 0:
            self.resize(width, height)

        # connect signals
        self.editor.textChanged.connect(self.text_changed)
        self.buttons.clicked.connect(self.clicked)

    def text_changed(self):
        self.buttons.button(QtGui.QDialogButtonBox.Ok).setDisabled(False)

    def clicked(self, button):
        match self.buttons.buttonRole(button):
            case QtGui.QDialogButtonBox.RejectRole:
                self.done(0)
            case QtGui.QDialogButtonBox.ApplyRole | QtGui.QDialogButtonBox.AcceptRole:
                self.done(1)
            case QtGui.QDialogButtonBox.DestructiveRole:
                self.done(2)

    def done(self, *args, **kwargs):
        params = FreeCAD.ParamGet(self.paramKey)
        params.SetInt("posX", self.x())
        params.SetInt("posY", self.y())
        params.SetInt("width", self.size().width())
        params.SetInt("height", self.size().height())
        return QtGui.QDialog.done(self, *args, **kwargs)


def stringsplit(commandline):
    returndict = {
        "command": None,
        "X": None,
        "Y": None,
        "Z": None,
        "A": None,
        "B": None,
        "F": None,
        "T": None,
        "S": None,
        "I": None,
        "J": None,
        "K": None,
        "txt": None,
    }
    wordlist = [a.strip() for a in commandline.split(" ")]
    if wordlist[0][0] == "(":
        returndict["command"] = "message"
        returndict["txt"] = wordlist[0]
    else:
        returndict["command"] = wordlist[0]
    for word in wordlist[1:]:
        returndict[word[0]] = word[1:]

    return returndict


def fmt(num, dec, units):
    """Use to format axis moves, feedrate, etc for decimal places and units."""
    if units == "G21":  # metric
        fnum = "%.*f" % (dec, num)
    else:  # inch
        fnum = "%.*f" % (dec, num / 25.4)  # since FreeCAD uses metric units internally
    return fnum


def editor(gcode):
    """Pops up a handy little editor to look at the code output."""
    dia = GCodeEditorDialog(gcode)
    dia.buttons.button(QtGui.QDialogButtonBox.Ok).setDisabled(True)
    if dia.exec_():  # If user selected 'OK' get modified G Code
        final = dia.editor.toPlainText()
    else:
        final = gcode
    return final


def fcoms(string, commentsym):
    """Filter and rebuild comments with user preferred comment symbol."""
    if len(commentsym) == 1:
        s1 = string.replace("(", commentsym)
        comment = s1.replace(")", "")
    else:
        return string
    return comment


def splitArcs(path, deflection=None):
    """Filter a path object and replace all G2/G3 moves with discrete G1 moves.

    Args:
        path: Path.Path object to process
        deflection: Curve deflection tolerance (default: from preferences)

    Returns:
        Path.Path object with arcs replaced by G1 segments.
    """
    if not isinstance(path, Path.Path):
        raise TypeError("path must be a Path object")

    if not deflection:
        prefGrp = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        deflection = prefGrp.GetFloat("LibAreaCurveAccuracy", 0.01) or 0.01

    results = []
    machine = MachineState()

    for command in path.Commands:
        if command.Name not in Path.Geom.CmdMoveArc:
            results.append(command)
        else:
            # Discretize arc into line segments
            edge = Path.Geom.edgeForCmd(command, machine.getPosition())
            pts = edge.discretize(Deflection=deflection)

            # Convert points directly to G1 commands
            feed_params = {"F": command.Parameters["F"]} if "F" in command.Parameters else {}
            for pt in pts[1:]:  # Skip first point (already at that position)
                params = {"X": pt.x, "Y": pt.y, "Z": pt.z}
                params.update(feed_params)
                results.append(Path.Command("G1", params))

        machine.addCommand(command)

    return Path.Path(results)


def cannedCycleTerminator(path):
    """iterate through a Path object and insert G80 commands to terminate canned cycles at the correct time"""

    # Canned cycles terminate if any parameter change other than XY coordinates.
    # - if Z depth changes
    # - if feed rate changes
    # - if retract plane changes
    # - if retract mode (G98/G99) changes

    # Inserted G98/G99/G80 carry the cycle's annotations so posts that key on
    # them (e.g. linuxcnc rigid tapping on "operation") still recognize them.
    def modal(name, annotations):
        cmd = Path.Command(name)
        if annotations:
            # Not addAnnotations(): it rejects the numeric values some posts use.
            cmd.Annotations = dict(annotations)
        return cmd

    result = []
    cycle_active = False
    last_cycle_params = {}
    last_cycle_annotations = {}
    last_retract_mode = None
    explicit_retract_mode_set = False
    # Last literal G98/G99 in the path, kept until a G80. Cycles without a
    # RetractMode annotation (e.g. the deprecated Tapping op) fall back to it.
    path_retract_mode = None

    for command in path.Commands:
        if (
            command.Name == "G80"
        ):  # This shouldn't happen because cycle generators shouldn't be inserting it. Be safe anyway.
            # G80 is already a cycle terminator, don't terminate before it
            # Just mark cycle as inactive and pass it through
            cycle_active = False
            last_retract_mode = None
            explicit_retract_mode_set = False
            path_retract_mode = None
            result.append(command)
        elif command.Name in ["G98", "G99"]:
            # Explicit retract mode in the path - track it
            if cycle_active and last_retract_mode and command.Name != last_retract_mode:
                # Mode changed while cycle active - terminate
                result.append(modal("G80", last_cycle_annotations))
                cycle_active = False
            last_retract_mode = command.Name
            explicit_retract_mode_set = True
            path_retract_mode = command.Name
            result.append(command)
        elif command.Name in CmdMoveDrill + GCODE_DRILL_EXTENDED:
            # Check if this cycle has different parameters than the last one
            current_params = {k: v for k, v in command.Parameters.items() if k not in ["X", "Y"]}

            # Get retract mode from annotations
            current_retract_mode = command.Annotations.get(
                "RetractMode", path_retract_mode or "G98"
            )

            # Check if we need to terminate the previous cycle
            if cycle_active and (
                current_params != last_cycle_params or current_retract_mode != last_retract_mode
            ):
                # Parameters or retract mode changed, terminate previous cycle
                result.append(modal("G80", last_cycle_annotations))
                cycle_active = False
                explicit_retract_mode_set = False

            # Insert retract mode command if starting a new cycle or mode changed
            # But only if it wasn't already explicitly set in the path
            if (
                not cycle_active or current_retract_mode != last_retract_mode
            ) and not explicit_retract_mode_set:
                retract = modal(current_retract_mode, command.Annotations)
                if (
                    command.Name in GCODE_MOVE_TAP
                    and result
                    and (
                        result[-1].Name == "M29"
                        or result[-1].Annotations.get(ANNOT_RIGID_TAP_SPEED, False)
                    )
                ):
                    # Rigid tap: keep the post's speed block (M29 S<rpm>, or
                    # whatever its control uses) directly before its tap.
                    result.insert(len(result) - 1, retract)
                else:
                    result.append(retract)

            # Add the cycle command
            result.append(command)
            cycle_active = True
            last_cycle_params = current_params
            last_cycle_annotations = command.Annotations
            last_retract_mode = current_retract_mode
            explicit_retract_mode_set = False  # Reset for next cycle
        else:
            # Non-cycle command (not G80 or drill cycle)
            if cycle_active:
                # Terminate active cycle
                result.append(modal("G80", last_cycle_annotations))
                cycle_active = False
                last_retract_mode = None
            explicit_retract_mode_set = False
            result.append(command)

    # If cycle is still active at the end, terminate it
    if cycle_active:
        result.append(modal("G80", last_cycle_annotations))

    return Path.Path(result)
