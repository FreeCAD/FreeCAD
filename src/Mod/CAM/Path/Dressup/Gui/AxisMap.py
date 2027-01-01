# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2018 sliptonic <shopinthewoods@gmail.com>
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
import math
import Path
from Path.Base.Gui.Util import QuantitySpinBox
import Path.Dressup.Utils as PathDressup
from Path.Main.Workplane import zeroPlacement
import Path.Post.Utils as PostUtils
from PathPythonGui.simple_edit_panel import SimpleEditPanel
from PathScripts import PathUtils
from PySide.QtCore import QT_TRANSLATE_NOOP
from Path.Base.MachineState import MachineState

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


if FreeCAD.GuiUp:
    import FreeCADGui

__doc__ = """Axis remapping Dressup object and FreeCAD command.
This dressup remaps one axis of motion to another.
For example, you can re-map the Y axis to A to control a 4th axis rotary."""


translate = FreeCAD.Qt.translate


class ObjectDressup:
    def __init__(self, obj):
        obj.addProperty(
            "App::PropertyLink",
            "Base",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The base path to modify"),
        )
        obj.addProperty(
            "App::PropertyEnumeration",
            "AxisMap",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The input mapping axis"),
        )
        obj.addProperty(
            "App::PropertyDistance",
            "Radius",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The radius of the wrapped axis"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "Reverse",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Reverse rotary axis direction"),
        )
        obj.addProperty(
            "App::PropertyVectorDistance",
            "Centre",
            "Path",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "The centre of rotation.\nAffects only to Path repesentation in 3d view.",
            ),
        )
        obj.addProperty(
            "App::PropertyAngle",
            "MinRotaryMove",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Minimum rotary movement in degrees"),
        )
        obj.addProperty(
            "App::PropertyEnumeration",
            "FeedBehavior",
            "Path",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "How feedrate is calculated for rotary movements",
            ),
        )

        obj.AxisMap = ("X->A", "Y->A", "X->B", "Y->B", "X->C", "Y->C")
        obj.AxisMap = "Y->A"
        obj.Radius = 45
        obj.Proxy = self
        obj.MinRotaryMove = 0.05
        obj.FeedBehavior = ("Rotary Only", "Rotary + Linear", "Inverse Time")
        obj.FeedBehavior = "Rotary + Linear"

        self.defineCylinder(obj)

    def defineCylinder(self, obj):
        """Set default Centre, Radius and AxisMap from surfaces in Job"""
        import Part

        if job := PathUtils.findParentJob(obj):
            cylinders = [
                f.Surface
                for m in job.Model.Group + [job.Stock]
                for f in m.Shape.Faces
                if isinstance(f.Surface, Part.Cylinder)
            ]
            if cylinders:
                cylinder = max(cylinders, key=lambda c: c.Radius)
                obj.Centre = zeroPlacement(job).inverse().multVec(cylinder.Center)
                obj.Radius = cylinder.Radius
                if Path.Geom.compareVecs(cylinder.Axis, FreeCAD.Vector(0, 1, 0)):
                    obj.AxisMap = "X->B"

    def dumps(self):
        return

    def loads(self, state):
        return

    def onChanged(self, obj, prop):
        if "Restore" not in obj.State and prop == "Radius":
            job = PathUtils.findParentJob(obj)
            if job:
                job.Proxy.setCenterOfRotation(obj.Centre)

        if prop == "Path" and obj.ViewObject:
            obj.ViewObject.signalChangeIcon()

    def onDocumentRestored(self, obj):
        if not hasattr(obj, "MinRotaryMove"):
            obj.addProperty(
                "App::PropertyAngle",
                "MinRotaryMove",
                "Path",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Minimum rotary movement in degrees",
                ),
            )
            obj.MinRotaryMove = 0.05
        if not hasattr(obj, "Reverse"):
            obj.addProperty(
                "App::PropertyBool",
                "Reverse",
                "Path",
                QT_TRANSLATE_NOOP("App::Property", "Reverse rotary axis direction"),
            )
        if not hasattr(obj, "Centre"):
            obj.addProperty(
                "App::PropertyVectorDistance",
                "Centre",
                "Path",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The centre of rotation.\nAffects only to Path repesentation in 3d view.",
                ),
            )
            obj.Centre = FreeCAD.Vector(0, 0, 0 - obj.Radius.Value)

        if not hasattr(obj, "FeedBehavior"):
            obj.addProperty(
                "App::PropertyEnumeration",
                "FeedBehavior",
                "Path",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "How feedrate is calculated for rotary movements",
                ),
            )
            obj.FeedBehavior = ("Rotary Only", "Rotary + Linear", "Inverse Time")
            obj.FeedBehavior = "Rotary + Linear"

    def execute(self, obj):

        inAxis = obj.AxisMap[0]
        outAxis = obj.AxisMap[3]

        feed_behavior = obj.FeedBehavior
        inverse_time = feed_behavior == "Inverse Time"

        if (
            not obj.Base
            or not obj.Base.isDerivedFrom("Path::Feature")
            or not obj.Base.Path
            or not obj.Base.Path.Commands
        ):
            obj.Path = Path.Path()
            return

        PathDressup.placeWithBase(obj)
        job = PathUtils.findParentJob(obj)
        deflection = job.GeometryTolerance.Value
        direction = -1 if obj.Reverse else 1

        path = obj.Base.Path
        path = PostUtils.splitArcs(path, deflection=deflection)

        machinestate = MachineState()

        newcommandlist = []

        # Track G93 transitions
        inverse_time_started = False
        last_inverse_move_index = None

        for cmd in path.Commands:

            last_pos = machinestate.getPosition()
            machinestate.addCommand(cmd)
            current_pos = machinestate.getPosition()

            length = (current_pos - last_pos).Length

            newparams = dict(cmd.Parameters)
            remapvar = newparams.pop(inAxis, None)

            rotary_delta = 0.0

            # Axis remapping
            if remapvar is not None:

                # Convert absolute input position to rotary degrees
                target_rotary = math.degrees(direction * remapvar / obj.Radius.Value)

                rotary_delta = abs(target_rotary - machinestate[outAxis])

                if rotary_delta >= obj.MinRotaryMove.Value:

                    newparams[outAxis] = target_rotary
                    setattr(machinestate, outAxis, target_rotary)

            # Feedrate calculations
            if cmd.Name == "G1" and length > Path.Geom.Tolerance:

                original_feed = machinestate["F"]

                if original_feed and original_feed > 0:

                    # Original move duration in seconds
                    move_time = length / original_feed

                    if feed_behavior == "Rotary Only" and remapvar is not None:

                        linear_delta = current_pos - last_pos

                        if inAxis == "X":
                            rotary_only = (
                                abs(linear_delta.y) < Path.Geom.Tolerance
                                and abs(linear_delta.z) < Path.Geom.Tolerance
                            )

                        elif inAxis == "Y":
                            rotary_only = (
                                abs(linear_delta.x) < Path.Geom.Tolerance
                                and abs(linear_delta.z) < Path.Geom.Tolerance
                            )

                        else:
                            rotary_only = (
                                abs(linear_delta.x) < Path.Geom.Tolerance
                                and abs(linear_delta.y) < Path.Geom.Tolerance
                            )

                        if rotary_only and rotary_delta >= obj.MinRotaryMove.Value:
                            newparams["F"] = rotary_delta / move_time

                    elif feed_behavior == "Rotary + Linear" and remapvar is not None:

                        if rotary_delta >= obj.MinRotaryMove.Value:
                            newparams["F"] = rotary_delta / move_time

                    elif inverse_time:

                        # Preserve the original CAM move duration
                        newparams["F"] = 1.0 / move_time

                        if not inverse_time_started:
                            newcommandlist.append(Path.Command("G93"))
                            inverse_time_started = True

            # Create transformed command
            if remapvar is not None or inverse_time:
                newcommand = Path.Command(cmd.Name, newparams)
                newcommand.Annotations = cmd.Annotations
            else:
                newcommand = cmd

            newcommandlist.append(newcommand)

            # Remember where the last inverse-time move was added
            if inverse_time_started and cmd.Name == "G1":
                last_inverse_move_index = len(newcommandlist) - 1

        # Restore normal feed mode
        if last_inverse_move_index is not None:
            newcommandlist.insert(last_inverse_move_index + 1, Path.Command("G94"))

        path = Path.Path(newcommandlist)
        path.Center = obj.Centre
        obj.Path = path


class TaskPanel(SimpleEditPanel):
    _transaction_name = "Edit DressupAxisMap"
    _ui_file = ":/panels/AxisMapEdit.ui"

    def setupUi(self):
        self.setupSpinBoxes()
        self.setFields()
        self.pageRegisterSignalHandlers()

    def setupSpinBoxes(self):
        self.connectWidget("Reverse", self.form.reverse)
        self.connectWidget("AxisMap", self.form.axisMap)
        self.radius = QuantitySpinBox(self.form.radius, self.obj, "Radius", setToolTip=True)
        self.radius.updateWidget()

    def getSignalsForUpdate(self):
        signals = []
        signals.append(self.form.radius.editingFinished)
        return signals

    def pageGetFields(self):
        self.radius.updateProperty()

    def pageRegisterSignalHandlers(self):
        for signal in self.getSignalsForUpdate():
            signal.connect(self.pageGetFields)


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

    def unsetEdit(self, vobj, mode=0):
        if mode == 0 and self.panel:
            self.panel.abort()

    def setEdit(self, vobj, mode=0):
        if mode == 1:
            FreeCADGui.runCommand("Std_TransformManip")
        elif mode == 0:
            FreeCADGui.Control.closeDialog()
            panel = TaskPanel(vobj.Object, self)
            FreeCADGui.Control.showDialog(panel)
        return True

    def claimChildren(self):
        return [self.obj.Base]

    def dumps(self):
        return

    def loads(self, state):
        return

    def onDelete(self, vobj=None, args=None):
        """this makes sure that the base operation is added back to the project and visible"""
        Path.Log.debug("Deleting Dressup")
        if base := getattr(vobj.Object, "Base", None):
            base.Visibility = True
            if job := PathUtils.findParentJob(self.obj):
                before = None if "group_recursive_deletion" in args else vobj.Object
                job.Proxy.addOperation(base, before=before)
            vobj.Object.Base = None
        return True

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
            "MenuText": QT_TRANSLATE_NOOP("CAM_DressupAxisMap", "Axis Map"),
            "Accel": "",
            "ToolTip": QT_TRANSLATE_NOOP("CAM_DressupAxisMap", "Remaps one axis to another"),
        }

    def IsActive(self):
        return bool(PathDressup.selection())

    def Activated(self):
        # check that the selection contains exactly what we want
        op = PathDressup.selection(verbose=True)
        if not op:
            return

        # everything ok!
        FreeCAD.ActiveDocument.openTransaction("Create Dress-up")
        FreeCADGui.addModule("Path.Dressup.Gui.AxisMap")
        FreeCADGui.addModule("PathScripts.PathUtils")
        FreeCADGui.doCommand(
            'obj = FreeCAD.ActiveDocument.addObject("Path::FeaturePython", "AxisMapDressup")'
        )
        FreeCADGui.doCommand(f"base = FreeCAD.ActiveDocument.getObject('{op.Name}')")
        FreeCADGui.doCommand("job = PathScripts.PathUtils.findParentJob(base)")
        FreeCADGui.doCommand("job.Proxy.addOperation(obj, base)")
        FreeCADGui.doCommand("Path.Dressup.Gui.AxisMap.ObjectDressup(obj)")
        FreeCADGui.doCommand("obj.Base = base")
        FreeCADGui.doCommand("Path.Dressup.Gui.AxisMap.ViewProviderDressup(obj.ViewObject)")
        FreeCADGui.doCommand("base.Visibility = False")
        FreeCADGui.doCommand("obj.ViewObject.Document.setEdit(obj.ViewObject, 0)")
        # FreeCAD.ActiveDocument.commitTransaction()  # Final `commitTransaction()` called via TaskPanel.accept()
        FreeCAD.ActiveDocument.recompute()


if FreeCAD.GuiUp:
    # register the FreeCAD command
    FreeCADGui.addCommand("CAM_DressupAxisMap", CommandPathDressup())

FreeCAD.Console.PrintLog("Loading PathDressup… done\n")
