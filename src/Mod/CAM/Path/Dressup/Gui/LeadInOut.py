# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2017 LTS <SammelLothar@gmx.de>
# SPDX-FileCopyrightText: 2020 Schildkroet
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

import Constants
import FreeCAD as App
import FreeCADGui
import Part
import Path
from Path.Base.Generator import leadinout
from Path.Base.Generator import linking
from Path.Base.Gui.Util import QuantitySpinBox
from Path.Base.Util import toolControllerForOp
from Path.Dressup import Utils as PathDressup
from PathPythonGui.simple_edit_panel import SimpleEditPanel
from PathScripts import PathUtils
from Path.Base.MachineState import MachineState

__doc__ = """LeadInOut Dressup USE ROLL-ON ROLL-OFF to profile"""

from PySide.QtCore import QT_TRANSLATE_NOOP

translate = App.Qt.translate

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

lead_styles = (
    # common options first
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Arc"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Line"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Perpendicular"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Tangent"),
    # additional options, alphabetical order
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Arc3d"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "ArcZ"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "ArcZFollow"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Helix"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Line3d"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "LineZ"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "LineZFollow"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "No Retract"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Vertical"),
)

lead_modes = (
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Use In values"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Use Out values"),
    QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Independent"),
)


class ObjectDressup:
    def __init__(self, obj, base):
        obj.addProperty(
            "App::PropertyLink",
            "Base",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The base toolpath to modify"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "LeadIn",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Modify lead in to toolpath"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "LeadOut",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Modify lead out from toolpath"),
        )
        obj.addProperty(
            "App::PropertyLength",
            "RetractThreshold",
            "Path",
            QT_TRANSLATE_NOOP(
                "App::Property", "Set distance which will attempts to avoid unnecessary retractions"
            ),
        )
        obj.addProperty(
            "App::PropertyEnumeration",
            "StyleIn",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The style of motion into the toolpath"),
        )
        obj.StyleIn = lead_styles
        obj.addProperty(
            "App::PropertyEnumeration",
            "StyleOut",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The style of motion out of the toolpath"),
        )
        obj.StyleOut = lead_styles
        obj.addProperty(
            "App::PropertyBool",
            "RapidPlunge",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Perform plunges with G0"),
        )
        obj.addProperty(
            "App::PropertyAngle",
            "AngleIn",
            "Path Lead-in",
            QT_TRANSLATE_NOOP("App::Property", "Angle of the Lead-In"),
        )
        obj.addProperty(
            "App::PropertyAngle",
            "AngleOut",
            "Path Lead-out",
            QT_TRANSLATE_NOOP("App::Property", "Angle of the Lead-Out"),
        )
        obj.addProperty(
            "App::PropertyLength",
            "RadiusIn",
            "Path Lead-in",
            QT_TRANSLATE_NOOP("App::Property", "Determine length of the Lead-In"),
        )
        obj.addProperty(
            "App::PropertyLength",
            "RadiusOut",
            "Path Lead-out",
            QT_TRANSLATE_NOOP("App::Property", "Determine length of the Lead-Out"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "InvertIn",
            "Path Lead-in",
            QT_TRANSLATE_NOOP("App::Property", "Invert Lead-In direction"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "InvertOut",
            "Path Lead-out",
            QT_TRANSLATE_NOOP("App::Property", "Invert Lead-Out direction"),
        )
        obj.addProperty(
            "App::PropertyDistance",
            "OffsetIn",
            "Path Lead-in",
            QT_TRANSLATE_NOOP("App::Property", "Move start point"),
        )
        obj.addProperty(
            "App::PropertyDistance",
            "OffsetOut",
            "Path Lead-out",
            QT_TRANSLATE_NOOP("App::Property", "Move end point"),
        )
        obj.addProperty(
            "App::PropertyLength",
            "ExtendIn",
            "Path Lead-in",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "Extends Lead-in distance\nOnly for styles: Arc, Line, Perpendicular and Tangent",
            ),
        )
        obj.addProperty(
            "App::PropertyLength",
            "ExtendOut",
            "Path Lead-out",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "Extends Lead-out distance\nOnly for styles: Arc, Line, Perpendicular and Tangent",
            ),
        )
        obj.addProperty(
            "App::PropertyEnumeration",
            "Mode",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Duplicate or use own parameters for leads"),
        )
        obj.Mode = lead_modes
        self.obj = obj
        obj.Proxy = self
        obj.Base = base

    def dumps(self):
        return None

    def loads(self, state):
        return None

    def onChanged(self, obj, prop):
        if not obj.Document.Restoring:
            self.setEditorModes(obj)

        if prop == "Path" and obj.ViewObject:
            obj.ViewObject.signalChangeIcon()

    def setup(self, obj):
        obj.LeadIn = True
        obj.LeadOut = True
        obj.AngleIn = 45
        obj.InvertIn = False
        obj.InvertOut = False
        obj.RapidPlunge = False
        obj.StyleIn = "Arc"
        obj.StyleOut = "Arc"
        obj.Mode = "Use In values"

        baseOp = PathDressup.baseOp(obj.Base)
        if baseOp and getattr(baseOp, "ToolController", None):
            expr = f"{baseOp.Name}.ToolController.Tool.Diameter.Value/2*1.5"
            obj.setExpression("RadiusIn", expr)
            obj.setExpression("RadiusOut", expr)
        else:
            obj.RadiusIn = 10

        for prop in ("Angle", "Extend", "Offset", "Radius"):
            obj.setExpression(prop + "Out", prop + "In")

    def onDocumentRestored(self, obj):
        """onDocumentRestored(obj) ... Called automatically when document is restored."""
        styleOn = styleOff = None
        if hasattr(obj, "StyleOn"):
            # Replace StyleOn by StyleIn
            styleOn = obj.StyleOn
            obj.addProperty(
                "App::PropertyEnumeration",
                "StyleIn",
                "Path",
                QT_TRANSLATE_NOOP("App::Property", "The style of motion into the toolpath"),
            )
            obj.StyleIn = lead_styles
            obj.removeProperty("StyleOn")
            # Set previous value if possible
            if styleOn in lead_styles:
                obj.StyleIn = styleOn
            elif styleOn == "Arc":
                obj.StyleIn = "Arc"
                obj.AngleIn = 90
        if hasattr(obj, "StyleOff"):
            # Replace StyleOff by StyleOut
            styleOff = obj.StyleOff
            obj.addProperty(
                "App::PropertyEnumeration",
                "StyleOut",
                "Path",
                QT_TRANSLATE_NOOP("App::Property", "The style of motion out of the toolpath"),
            )
            obj.StyleOut = lead_styles
            obj.removeProperty("StyleOff")
            # Set previous value if possible
            if styleOff in lead_styles:
                obj.StyleOut = styleOff
            elif styleOff == "Arc":
                obj.StyleOut = "Arc"
                obj.AngleOut = 90

        if not hasattr(obj, "AngleIn"):
            obj.addProperty(
                "App::PropertyAngle",
                "AngleIn",
                "Path Lead-in",
                QT_TRANSLATE_NOOP("App::Property", "Angle of the Lead-In (1..90)"),
            )
            obj.AngleIn = 90
        if not hasattr(obj, "AngleOut"):
            obj.addProperty(
                "App::PropertyAngle",
                "AngleOut",
                "Path Lead-out",
                QT_TRANSLATE_NOOP("App::Property", "Angle of the Lead-Out (1..90)"),
            )
            obj.AngleOut = 90

        if styleOn and styleOn == "Arc":
            obj.StyleIn = "Arc"
            obj.AngleIn = 90

        if styleOff and styleOff == "Arc":
            obj.StyleOut = "Arc"
            obj.AngleOut = 90

        for prop in ("Length", "LengthIn"):
            if hasattr(obj, prop):
                obj.renameProperty(prop, "RadiusIn")
                break

        if hasattr(obj, "LengthOut"):
            obj.renameProperty("LengthOut", "RadiusOut")

        if hasattr(obj, "PercentageRadiusIn") or hasattr(obj, "PercentageRadiusOut"):
            baseOp = PathDressup.baseOp(obj.Base)
            if hasattr(obj, "PercentageRadiusIn"):
                obj.addProperty(
                    "App::PropertyLength",
                    "RadiusIn",
                    "Path Lead-in",
                    QT_TRANSLATE_NOOP("App::Property", "Determine length of the Lead-In"),
                )
                if baseOp and getattr(baseOp, "ToolController", None):
                    valIn = obj.PercentageRadiusIn / 100
                    exprIn = f"{baseOp.Name}.ToolController.Tool.Diameter.Value/2*{valIn}"
                    obj.setExpression("RadiusIn", exprIn)
                else:
                    obj.RadiusIn = 10
                obj.removeProperty("PercentageRadiusIn")

            if hasattr(obj, "PercentageRadiusOut"):
                obj.addProperty(
                    "App::PropertyLength",
                    "RadiusOut",
                    "Path Lead-out",
                    QT_TRANSLATE_NOOP("App::Property", "Determine length of the Lead-Out"),
                )
                if baseOp and getattr(baseOp, "ToolController", None):
                    valOut = obj.PercentageRadiusOut / 100
                    exprOut = f"{baseOp.Name}.ToolController.Tool.Diameter.Value/2*{valOut}"
                    obj.setExpression("RadiusOut", exprOut)
                else:
                    obj.RadiusOut = 10
                obj.removeProperty("PercentageRadiusOut")

        if hasattr(obj, "IncludeLayers"):
            obj.removeProperty("IncludeLayers")

        if not hasattr(obj, "InvertIn"):
            obj.addProperty(
                "App::PropertyBool",
                "InvertIn",
                "Path Lead-in",
                QT_TRANSLATE_NOOP("App::Property", "Invert Lead-In direction"),
            )
        if not hasattr(obj, "InvertOut"):
            obj.addProperty(
                "App::PropertyBool",
                "InvertOut",
                "Path Lead-out",
                QT_TRANSLATE_NOOP("App::Property", "Invert Lead-Out direction"),
            )
        if not hasattr(obj, "OffsetIn"):
            obj.addProperty(
                "App::PropertyDistance",
                "OffsetIn",
                "Path Lead-in",
                QT_TRANSLATE_NOOP("App::Property", "Move start point"),
            )
        if not hasattr(obj, "OffsetOut"):
            obj.addProperty(
                "App::PropertyDistance",
                "OffsetOut",
                "Path Lead-out",
                QT_TRANSLATE_NOOP("App::Property", "Move end point"),
            )
        if not hasattr(obj, "RetractThreshold"):
            obj.addProperty(
                "App::PropertyLength",
                "RetractThreshold",
                "Path",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Set distance which will attempts to avoid unnecessary retractions",
                ),
            )
        if hasattr(obj, "KeepToolDown"):
            if obj.KeepToolDown:
                obj.RetractThreshold = 999999
            obj.removeProperty("KeepToolDown")
        if hasattr(obj, "ExtendLeadIn"):
            obj.renameProperty("ExtendLeadIn", "ExtendIn")
        if not hasattr(obj, "ExtendIn"):
            obj.addProperty(
                "App::PropertyLength",
                "ExtendIn",
                "Path Lead-in",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Extends Lead-in distance"
                    "\nOnly for styles: Arc, Line, Perpendicular and Tangent",
                ),
            )
        if hasattr(obj, "ExtendLeadOut"):
            obj.renameProperty("ExtendLeadOut", "ExtendOut")
        if not hasattr(obj, "ExtendOut"):
            obj.addProperty(
                "App::PropertyLength",
                "ExtendOut",
                "Path Lead-out",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Extends Lead-out distance"
                    "\nOnly for styles: Arc, Line, Perpendicular and Tangent",
                ),
            )
        if not hasattr(obj, "Mode"):
            obj.addProperty(
                "App::PropertyEnumeration",
                "Mode",
                "Path",
                QT_TRANSLATE_NOOP("App::Property", "Duplicate or use own parameters for leads"),
            )
            obj.Mode = lead_modes
            obj.Mode = "Independent"

        self.setEditorModes(obj)

    def getPathParams(self, obj):
        self.horizFeed = 0
        self.vertFeed = 0
        self.entranceFeed = 0
        self.exitFeed = 0
        self.clearanceHeight = None
        self.safeHeight = None
        self.startDepth = None

        baseOp = PathDressup.baseOp(obj.Base)

        if getattr(baseOp, "Side", None) in ("Inside", "Outside"):
            self.side = baseOp.Side
        else:
            self.side = "Inside"

        if getattr(baseOp, "Direction", None) in ("CW", "CCW"):
            self.direction = baseOp.Direction
        else:
            self.direction = "CCW"

        toolController = toolControllerForOp(obj)
        if toolController:
            self.horizFeed = toolController.HorizFeed.Value
            self.vertFeed = toolController.VertFeed.Value
            if hasattr(toolController, "LeadInFeed"):
                self.entranceFeed = toolController.LeadInFeed.Value
            if hasattr(toolController, "LeadOutFeed"):
                self.exitFeed = toolController.LeadOutFeed.Value

        if hasattr(baseOp, "ClearanceHeight"):
            self.clearanceHeight = baseOp.ClearanceHeight.Value

        if hasattr(baseOp, "SafeHeight"):
            self.safeHeight = baseOp.SafeHeight.Value

        if (
            self.clearanceHeight is None
            or self.safeHeight is None
            or not self.horizFeed
            or not self.vertFeed
        ):

            def _isVertical(currentposition, cmd):
                x = cmd.Parameters.get("X", currentposition.x)
                y = cmd.Parameters.get("Y", currentposition.y)
                z = cmd.Parameters.get("Z", currentposition.z)
                endpoint = App.Vector(x, y, z)
                if Path.Geom.pointsCoincide(currentposition, endpoint):
                    return True
                return Path.Geom.isVertical(Part.makeLine(currentposition, endpoint))

            machine = MachineState()
            rapidZ = []
            for cmd in baseOp.Path.Commands:
                if cmd.Name not in Constants.GCODE_MOVE_ALL:
                    continue
                if _isVertical(machine.getPosition(), cmd):
                    if cmd.Name in Constants.GCODE_MOVE_RAPID and len(rapidZ) < 2:
                        machine.addCommand(cmd)
                        rapidZ.append(machine.getPosition().z)
                        continue
                    if (
                        cmd.Name in Constants.GCODE_MOVE_MILL
                        and not self.vertFeed
                        and "F" in cmd.Parameters
                    ):
                        machine.addCommand(cmd)
                        self.vertFeed = machine.getState()["F"]
                        continue
                elif (
                    cmd.Name in Constants.GCODE_MOVE_MILL
                    and not self.horizFeed
                    and "F" in cmd.Parameters
                ):
                    machine.addCommand(cmd)
                    self.horizFeed = machine.getState()["F"]
                    continue
                if len(rapidZ) >= 2 and self.horizFeed and self.vertFeed:
                    break
                machine.addCommand(cmd)

            if len(rapidZ) >= 2:
                if self.clearanceHeight is None:
                    self.clearanceHeight = rapidZ[0]
                if self.safeHeight is None:
                    self.safeHeight = rapidZ[1]

        if hasattr(baseOp, "StartDepth"):
            self.startDepth = baseOp.StartDepth.Value
        else:
            self.startDepth = self.safeHeight

        if not self.entranceFeed:
            self.entranceFeed = self.vertFeed
        if not self.exitFeed:
            self.exitFeed = self.horizFeed

        self.clearanceHeightOut = self.clearanceHeight
        if hasattr(baseOp, "ClearanceHeightOut"):
            self.clearanceHeightOut = baseOp.ClearanceHeightOut.Value

        return self.clearanceHeight is not None and self.safeHeight is not None

    def setEditorModes(self, obj):
        # Use shared hideModes
        for k, v in hideModes.items():
            obj.setEditorMode(k + "In", 2 if obj.StyleIn in v else 0)
            obj.setEditorMode(k + "Out", 2 if obj.StyleOut in v else 0)

        modeIn = 2 if obj.Mode == "Use Out values" else 0
        modeOut = 2 if obj.Mode == "Use In values" else 0
        mode = {"In": modeIn, "Out": modeOut}
        for prop in ("Angle", "Extend", "Invert", "Lead", "Offset", "Radius", "Style"):
            for suffix in ("In", "Out"):
                obj.setEditorMode(prop + suffix, mode[suffix])

    def execute(self, obj):
        if not obj.Base or not obj.Base.isDerivedFrom("Path::Feature") or not obj.Base.Path:
            obj.Path = Path.Path()
            return

        if not PathDressup.baseOp(obj.Base).Active:
            obj.Path = Path.Path("(inactive operation)")
            return

        PathDressup.placeWithBase(obj)

        if not obj.LeadIn and not obj.LeadOut:
            obj.Path = obj.Base.Path

        if obj.RadiusIn <= 0:
            obj.RadiusIn = 1
        if obj.RadiusOut <= 0:
            obj.RadiusOut = 1

        nonZeroAngleStyles = ("Arc", "Arc3d", "ArcZ", "ArcZFollow", "Helix", "LineZ", "LineZFollow")
        limit_angle_in = 0.1 if obj.StyleIn in nonZeroAngleStyles else 0
        limit_angle_out = 0.1 if obj.StyleOut in nonZeroAngleStyles else 0

        if obj.AngleIn > 180:
            obj.AngleIn = 180
        if obj.AngleIn < limit_angle_in:
            obj.AngleIn = limit_angle_in

        if obj.StyleIn in ("ArcZ", "ArcZFollow") and obj.AngleIn > 179:
            obj.AngleIn = 179
        elif obj.StyleIn == "LineZFollow" and obj.AngleIn > 89:
            obj.AngleIn = 89

        if obj.AngleOut > 180:
            obj.AngleOut = 180
        if obj.AngleOut < limit_angle_out:
            obj.AngleOut = limit_angle_out

        if obj.StyleOut in ("ArcZ", "ArcZFollow") and obj.AngleOut > 179:
            obj.AngleOut = 179
        elif obj.StyleOut == "LineZFollow" and obj.AngleOut > 89:
            obj.AngleOut = 89

        job = PathUtils.findParentJob(obj)

        if not self.getPathParams(obj):
            obj.Path = Path.Path()
            Path.Log.warning(
                translate(
                    "CAM_DressupLeadInOut", "Can not get parameters from base operation and path"
                )
            )
            return

        args = {
            "path": obj.Base.Path,
            "side": self.side,
            "direction": self.direction,
            "invertAlt": getattr(obj, "InvertAlt", False),
            "rapidPlunge": obj.RapidPlunge,
            "retractThreshold": obj.RetractThreshold.Value,
            "horizFeed": self.horizFeed,
            "vertFeed": self.vertFeed,
            "entranceFeed": self.entranceFeed,
            "exitFeed": self.exitFeed,
            "clearanceHeight": self.clearanceHeight,
            "clearanceHeightOut": self.clearanceHeightOut,
            "safeHeight": self.safeHeight,
            "startDepth": self.startDepth,
            "tolerance": job.GeometryTolerance.Value if job else 0.01,
            "linkingArgs": linking.get_linking_args(PathDressup.baseOp(obj.Base), job),
        }

        sourceIn = "In" if obj.Mode != "Use Out values" else "Out"
        sourceOut = "Out" if obj.Mode != "Use In values" else "In"
        mode = {"In": sourceIn, "Out": sourceOut}

        for prop in ("angle", "extend", "invert", "lead", "offset", "radius", "style"):
            for suffix in ("In", "Out"):
                value = getattr(obj, prop[0].upper() + prop[1:] + mode[suffix])
                args[prop + suffix] = value.Value if hasattr(value, "Value") else value

        obj.Path = leadinout.LeadInOut(**args).generate()


class TaskDressupLeadInOut(SimpleEditPanel):
    _transaction_name = "Edit LeadInOut Dress-up"
    _ui_file = ":/panels/DressUpLeadInOutEdit.ui"

    def setupUi(self):
        self.setupWidgets()
        self.setupGroupBoxes()
        self.setGroupsEnabled()
        self.setupDynamicVisibility()
        self.setFields()
        self.pageRegisterSignalHandlers()

    def setupWidgets(self):
        self.connectWidget("Mode", self.form.cboMode)
        self.connectWidget("InvertIn", self.form.chkInvertDirectionIn)
        self.connectWidget("InvertOut", self.form.chkInvertDirectionOut)
        self.connectWidget("StyleIn", self.form.cboStyleIn)
        self.connectWidget("StyleOut", self.form.cboStyleOut)
        self.connectWidget("RapidPlunge", self.form.chkRapidPlunge)

        self.radiusIn = QuantitySpinBox(
            self.form.dspRadiusIn, self.obj, "RadiusIn", setToolTip=True
        )
        self.radiusOut = QuantitySpinBox(
            self.form.dspRadiusOut, self.obj, "RadiusOut", setToolTip=True
        )
        self.angleIn = QuantitySpinBox(self.form.dspAngleIn, self.obj, "AngleIn", setToolTip=True)
        self.angleOut = QuantitySpinBox(
            self.form.dspAngleOut, self.obj, "AngleOut", setToolTip=True
        )
        self.extendIn = QuantitySpinBox(
            self.form.dspExtendIn, self.obj, "ExtendIn", setToolTip=True
        )
        self.extendOut = QuantitySpinBox(
            self.form.dspExtendOut, self.obj, "ExtendOut", setToolTip=True
        )
        self.offsetIn = QuantitySpinBox(
            self.form.dspOffsetIn, self.obj, "OffsetIn", setToolTip=True
        )
        self.offsetOut = QuantitySpinBox(
            self.form.dspOffsetOut, self.obj, "OffsetOut", setToolTip=True
        )
        self.threshold = QuantitySpinBox(
            self.form.dspThreshold, self.obj, "RetractThreshold", setToolTip=True
        )
        self.updateQuantitySpinBoxes()

    def updateQuantitySpinBoxes(self):
        self.radiusIn.updateWidget()
        self.radiusOut.updateWidget()
        self.angleIn.updateWidget()
        self.angleOut.updateWidget()
        self.extendIn.updateWidget()
        self.extendOut.updateWidget()
        self.offsetIn.updateWidget()
        self.offsetOut.updateWidget()
        self.threshold.updateWidget()

    def setupGroupBoxes(self):
        self.form.groupBoxIn.setChecked(self.obj.LeadIn)
        self.form.groupBoxOut.setChecked(self.obj.LeadOut)
        self.form.groupBoxIn.clicked.connect(self.handleGroupBoxCheck)
        self.form.groupBoxOut.clicked.connect(self.handleGroupBoxCheck)

    def handleGroupBoxCheck(self):
        self.obj.LeadIn = self.form.groupBoxIn.isChecked()
        self.obj.LeadOut = self.form.groupBoxOut.isChecked()

    def setupDynamicVisibility(self):
        self.form.cboStyleIn.currentIndexChanged.connect(self.updateLeadInVisibility)
        self.form.cboStyleOut.currentIndexChanged.connect(self.updateLeadOutVisibility)
        self.updateLeadInVisibility()
        self.updateLeadOutVisibility()

    def getSignalsForUpdate(self):
        signals = []
        signals.append(self.form.cboMode.currentIndexChanged)
        signals.append(self.form.dspRadiusIn.editingFinished)
        signals.append(self.form.dspRadiusOut.editingFinished)
        signals.append(self.form.dspAngleIn.editingFinished)
        signals.append(self.form.dspAngleOut.editingFinished)
        signals.append(self.form.dspExtendIn.editingFinished)
        signals.append(self.form.dspExtendOut.editingFinished)
        signals.append(self.form.dspOffsetIn.editingFinished)
        signals.append(self.form.dspOffsetOut.editingFinished)
        signals.append(self.form.dspThreshold.editingFinished)
        signals.append(self.form.cboStyleIn.currentIndexChanged)
        signals.append(self.form.cboStyleOut.currentIndexChanged)
        signals.append(self.form.chkInvertDirectionIn.checkStateChanged)
        signals.append(self.form.chkInvertDirectionOut.checkStateChanged)
        return signals

    def pageGetFields(self):
        self.radiusIn.updateProperty()
        self.radiusOut.updateProperty()
        self.angleIn.updateProperty()
        self.angleOut.updateProperty()
        self.extendIn.updateProperty()
        self.extendOut.updateProperty()
        self.offsetIn.updateProperty()
        self.offsetOut.updateProperty()
        self.threshold.updateProperty()
        self.getFields()
        self.updateQuantitySpinBoxes()

    def pageRegisterSignalHandlers(self):
        self.form.cboMode.currentIndexChanged.connect(self.setGroupsEnabled)
        self.form.btnCopyIn.clicked.connect(self.copyOutIn)
        self.form.btnCopyOut.clicked.connect(self.copyInOut)
        for signal in self.getSignalsForUpdate():
            signal.connect(self.pageGetFields)

    def setGroupsEnabled(self):
        mode = self.form.cboMode.currentIndex()
        self.form.groupBoxIn.setEnabled(mode != 1)
        self.form.groupBoxOut.setEnabled(mode != 0)

    def updateLeadVisibility(self, style, inout):
        if inout == "in":
            angleField = self.form.dspAngleIn
            angleLabel = self.form.labelAngleIn
            extendField = self.form.dspExtendIn
            extendLabel = self.form.labelExtendIn
            invertWidget = self.form.chkInvertDirectionIn
            offsetField = self.form.dspOffsetIn
            offsetLabel = self.form.labelOffsetIn
            radiusField = self.form.dspRadiusIn
            radiusLabel = self.form.labelRadiusIn
        else:
            angleField = self.form.dspAngleOut
            angleLabel = self.form.labelAngleOut
            extendField = self.form.dspExtendOut
            extendLabel = self.form.labelExtendOut
            invertWidget = self.form.chkInvertDirectionOut
            offsetField = self.form.dspOffsetOut
            offsetLabel = self.form.labelOffsetOut
            radiusField = self.form.dspRadiusOut
            radiusLabel = self.form.labelRadiusOut

        # Angle
        if style in hideModes["Angle"]:
            angleField.hide()
            angleLabel.hide()
        else:
            angleField.show()
            angleLabel.show()

        # Extend
        if style in hideModes["Extend"]:
            extendField.hide()
            extendLabel.hide()
        else:
            extendField.show()
            extendLabel.show()

        # Invert Direction
        if style in hideModes["Invert"]:
            invertWidget.hide()
        else:
            invertWidget.show()

        # Offset
        if style in hideModes["Offset"]:
            offsetField.hide()
            offsetLabel.hide()
        else:
            offsetField.show()
            offsetLabel.show()

        # Radius
        if style in hideModes["Radius"]:
            radiusField.hide()
            radiusLabel.hide()
        else:
            radiusField.show()
            radiusLabel.show()

        # Dynamic label for Radius/Length
        if style in ("Arc", "Arc3d", "ArcZ", "ArcZFollow", "Helix"):
            radiusLabel.setText("Radius")
        else:
            radiusLabel.setText("Length")

    def updateLeadInVisibility(self):
        style = self.form.cboStyleIn.currentText()
        self.updateLeadVisibility(style, "in")

    def updateLeadOutVisibility(self):
        style = self.form.cboStyleOut.currentText()
        self.updateLeadVisibility(style, "out")

    def copyInOut(self):
        self.copy(True)

    def copyOutIn(self):
        self.copy(False)

    def copy(self, inOut=True):
        source = "In"
        dest = "Out"
        if not inOut:
            source, dest = dest, source

        expressions = dict(self.obj.ExpressionEngine)
        for prop in ("Angle", "Extend", "Offset", "Radius", "Invert", "Style"):
            propSource = prop + source
            propDest = prop + dest

            if expr := expressions.get(propSource):
                self.obj.setExpression(propDest, expr)
            else:
                self.obj.clearExpression(propDest)
                value = getattr(self.obj, propSource)
                setattr(self.obj, propDest, value)

            widgetName = propDest[0].lower() + propDest[1:]
            if hasattr(self, widgetName):  # widgets QuantitySpinBox
                widget = self.__getattribute__(widgetName)
                widget.refresh_expression_icon(bool(expr))
                widget.updateWidget()

        self.setFields()  # widgets from SimpleEditPanel


class ViewProviderDressup:
    def __init__(self, vobj):
        self.obj = vobj.Object
        vobj.Proxy = self

    def attach(self, vobj):
        self.obj = vobj.Object
        self.panel = None

        if self.obj and self.obj.Base:
            for i in self.obj.Base.InList:
                if hasattr(i, "Group") and self.obj.Base.Name in [o.Name for o in i.Group]:
                    i.Group = [o for o in i.Group if o.Name != self.obj.Base.Name]
            if self.obj.Base.ViewObject:
                self.obj.Base.ViewObject.Visibility = False

    def claimChildren(self):
        return [self.obj.Base]

    def setEdit(self, vobj, mode=0):
        if mode == 1:
            FreeCADGui.runCommand("Std_TransformManip")
        elif mode == 0:
            FreeCADGui.Control.closeDialog()
            panel = TaskDressupLeadInOut(vobj.Object, self)
            FreeCADGui.Control.showDialog(panel)
        return True

    def unsetEdit(self, vobj, mode=0):
        if mode == 0 and self.panel:
            self.panel.abort()

    def onDelete(self, vobj=None, args=None):
        """this makes sure that the base operation is added back to the project and visible"""
        Path.Log.debug("Deleting Dressup")
        if base := getattr(vobj.Object, "Base", None):
            base.Visibility = True
            if job := PathUtils.findParentJob(self.obj):
                before = None if "group_recursive_deletion" in args else vobj.Object
                job.Proxy.addOperation(base, before=before)
            base = None
        return True

    def dumps(self):
        return None

    def loads(self, state):
        return None

    def clearTaskPanel(self):
        self.panel = None

    def getIcon(self):
        if getattr(PathDressup.baseOp(self.obj), "Active", True):
            return ":/icons/CAM_Dressup.svg"
        else:
            return ":/icons/CAM_OpActive.svg"


class CommandPathDressup:
    def GetResources(self):
        return {
            "Pixmap": "CAM_Dressup",
            "MenuText": QT_TRANSLATE_NOOP("CAM_DressupLeadInOut", "Lead In/Out"),
            "ToolTip": QT_TRANSLATE_NOOP(
                "CAM_DressupLeadInOut",
                "Creates entry and exit motions for a selected path",
            ),
        }

    def IsActive(self):
        return bool(PathDressup.selection())

    def Activated(self):
        # check that the selection contains exactly what we want
        op = PathDressup.selection(verbose=True)
        if not op:
            return

        # everything ok!
        App.ActiveDocument.openTransaction("Create LeadInOut Dressup")
        FreeCADGui.addModule("Path.Dressup.Gui.LeadInOut")
        FreeCADGui.doCommand(f"base = FreeCAD.ActiveDocument.getObject('{op.Name}')")
        FreeCADGui.doCommand("Path.Dressup.Gui.LeadInOut.Create(base)")
        # FreeCAD.ActiveDocument.commitTransaction()  # Final `commitTransaction()` called via TaskPanel.accept()
        App.ActiveDocument.recompute()


def Create(baseObject, name="DressupLeadInOut", mode=0):
    """
    Create(baseObject, name='DressupLeadInOut', mode=0) … create LeadInOut dressup object for the given base path.

    import Path.Dressup.Gui.LeadInOut as lead
    lead.Create(basePath)  # to show Task panel
    lead.Create(basePath, mode=2)  # to skip Task panel
    """
    if not baseObject.isDerivedFrom("Path::Feature"):
        Path.Log.error(
            translate("CAM_DressupLeadInOut", "The selected object is not a path") + "\n"
        )
        return None

    if baseObject.isDerivedFrom("Path::FeatureCompoundPython"):
        Path.Log.error(translate("CAM_DressupLeadInOut", "Select a profile object"))
        return None

    App.ActiveDocument.openTransaction("Create a DressupLeadInOut")
    obj = App.ActiveDocument.addObject("Path::FeaturePython", name)
    dbo = ObjectDressup(obj, baseObject)
    job = PathUtils.findParentJob(baseObject)
    job.Proxy.addOperation(obj, baseObject)
    dbo.setup(obj)
    ViewProviderDressup(obj.ViewObject)
    App.ActiveDocument.commitTransaction()
    obj.ViewObject.Document.setEdit(obj.ViewObject, mode)

    return obj


# Shared hideModes for both LeadIn and LeadOut
hideModes = {
    "Angle": ("No Retract", "Perpendicular", "Tangent", "Vertical"),
    "Invert": (
        "No Retract",
        "ArcZ",
        "ArcZFollow",
        "LineZ",
        "LineZFollow",
        "Vertical",
        "Tangent",
    ),
    "Offset": ("No Retract"),
    "Extend": (
        "No Retract",
        "Vertical",
        "Arc3d",
        "ArcZ",
        "ArcZFollow",
        "Line3d",
        "LineZ",
        "LineZFollow",
        "Helix",
    ),
    "Radius": ("No Retract", "Vertical"),
}


if App.GuiUp:
    # register the FreeCAD command
    FreeCADGui.addCommand("CAM_DressupLeadInOut", CommandPathDressup())

Path.Log.notice("Loading CAM_DressupLeadInOut… done\n")
