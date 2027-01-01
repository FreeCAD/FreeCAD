# SPDX-License-Identifier: LGPL-2.1-or-later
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
import FreeCAD
import Part
from PySide.QtCore import QT_TRANSLATE_NOOP

import Path
import Path.Dressup.Gui.Base as PathDressupGui
import Path.Dressup.Utils as PathDressup
from Path.Base.Generator import drill
from Path.Base.MachineState import MachineState

__doc__ = """Plunge Milling Dressup object"""


translate = FreeCAD.Qt.translate


class ObjectDressup:
    def __init__(self, obj, base):
        obj.addProperty(
            "App::PropertyLink",
            "Base",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The base path"),
        )
        obj.addProperty(
            "App::PropertyLength",
            "StepOver",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Distance between passes"),
        )
        obj.addProperty(
            "App::PropertyBool",
            "UseDrillingCycle",
            "Drill",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "Use drilling cycles instead of G1 moves",
            ),
        )
        obj.addProperty(
            "App::PropertyBool",
            "ChipBreak",
            "Drill",
            QT_TRANSLATE_NOOP(
                "App::Property", "Use chipbreaking\nCan be used only if Peck Depth not a zero"
            ),
        )
        obj.addProperty(
            "App::PropertyLength",
            "PeckDepth",
            "Drill",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "Incremental Drill depth before retracting to clear chips"
                "\nSet 0 to disable pecking",
            ),
        )
        obj.addProperty(
            "App::PropertyDistance",
            "PeckRetract",
            "Drill",
            QT_TRANSLATE_NOOP("App::Property", "R value: height the tool retracts between pecks"),
        )
        obj.addProperty(
            "App::PropertyFloat",
            "DwellTime",
            "Drill",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "The time to dwell between peck cycles"
                "\nSet 0 to disable dwell"
                "\nCan be used only if Peck Depth is zero",
            ),
        )
        obj.Proxy = self
        obj.Base = base

        baseOp = PathDressup.baseOp(obj.Base)
        expr = f"0.2 * {baseOp.Name}.ToolController.Tool.Diameter.Value"
        obj.setExpression("StepOver", expr)
        expr = f"{baseOp.Name}.StartDepth.Value"
        obj.setExpression("PeckRetract", expr)

        self.opUpdateEditorModes(obj)

    def dumps(self):
        return

    def loads(self, state):
        return

    def onDocumentRestored(self, obj):
        self.opUpdateEditorModes(obj)

    def onChanged(self, obj, prop):
        if prop in ("UseDrillingCycle", "PeckDepth"):
            self.opUpdateEditorModes(obj)

        if prop == "Path" and obj.ViewObject:
            obj.ViewObject.signalChangeIcon()

    def opUpdateEditorModes(self, obj):
        drillMode = 0 if obj.UseDrillingCycle else 2
        obj.setEditorMode("PeckDepth", drillMode)

        peckMode = 0 if obj.UseDrillingCycle and obj.PeckDepth else 2
        obj.setEditorMode("PeckRetract", peckMode)
        obj.setEditorMode("ChipBreak", peckMode)

        dwellMode = 0 if obj.UseDrillingCycle and not obj.PeckDepth else 2
        obj.setEditorMode("DwellTime", dwellMode)

    def execute(self, obj):
        if not obj.Base:
            obj.Path = Path.Path()
            Path.Log.warning(translate("CAM_DressupPlungeMilling", "No base operation"))
            return

        if not obj.Base.isDerivedFrom("Path::Feature"):
            obj.Path = Path.Path()
            Path.Log.warning(
                translate(
                    "CAM_DressupPlungeMilling", "Base object '%s' is not derived from Path::Feature"
                )
                % obj.Base.Label
            )
            return

        if not obj.Base.Path.Commands:
            obj.Path = Path.Path()
            Path.Log.warning(
                translate("CAM_DressupPlungeMilling", "Base operation '%s' with empty path")
                % obj.Base.Label
            )
            return

        if obj.StepOver.Value < 0 or Path.Geom.isRoughly(obj.StepOver.Value, 0):
            obj.Path = Path.Path()
            Path.Log.warning(translate("CAM_DressupPlungeMilling", "Negative or zero stepover"))
            return

        PathDressup.placeWithBase(obj)
        baseOp = PathDressup.baseOp(obj)
        peck_retract = obj.PeckRetract.Value if obj.PeckDepth else baseOp.SafeHeight.Value
        toolController = baseOp.ToolController
        step = obj.StepOver.Value
        step_min = step / 2
        vert_feed = toolController.VertFeed.Value
        machine = MachineState()

        commands = []
        last = None
        for cmd in obj.Base.Path.Commands:
            if cmd.Annotations.get("type") == Constants.ANNOT_LINKING["type"]:
                # linking moves are travel, not a profile to plunge along
                machine.addCommand(cmd)
                continue
            if cmd.Name not in Constants.GCODE_MOVE_MILL:
                commands.append(cmd)

            else:
                position = machine.getPosition()
                edge = Path.Geom.edgeForCmd(cmd, position)
                if not edge:
                    continue

                if Path.Geom.isVertical(edge):
                    machine.addCommand(cmd)
                    continue

                number = Path.Geom.ceil(edge.Length / step) + 1
                points = edge.discretize(Number=number)
                for p in points:
                    if last and Path.Geom.pointsCoincide(p, last, step_min):
                        # skip too close point
                        continue
                    commands.append(Path.Command("G0", {"X": p.x, "Y": p.y}))
                    if obj.UseDrillingCycle:
                        v1 = FreeCAD.Vector(p.x, p.y, baseOp.StartDepth.Value)
                        v2 = p
                        drillCmds = drill.generate(
                            edge=Part.makeLine(v1, v2),
                            dwelltime=obj.DwellTime,
                            peckdepth=obj.PeckDepth.Value,
                            retractheight=peck_retract,
                            chipBreak=obj.ChipBreak,
                        )
                        commands.extend(drillCmds)
                    else:
                        commands.append(Path.Command("G1", {"Z": p.z, "F": vert_feed}))
                        commands.append(Path.Command("G0", {"Z": baseOp.SafeHeight.Value}))
                    last = p

            machine.addCommand(cmd)

        obj.Path = Path.Path(commands)


class ViewProviderDressup(PathDressupGui.ViewProvider):
    pass


def Create(base, name="DressupPlungeMilling", obj=None):
    """Create(base, [name="DressupPlungeMilling", obj=None])
    Creates and returns a dressup for base operation."""
    proxy = ObjectDressup
    viewProvider = ViewProviderDressup if FreeCAD.GuiUp else None
    return PathDressup.create(base, proxy, name, obj, viewProvider)


if FreeCAD.GuiUp:
    # register the FreeCAD command
    Command = PathDressupGui.SetupDressup(
        name="DressupPlungeMilling",
        objFactory=Create,
        setEditMode=None,
        pixmap="CAM_Dressup",
        menuText=QT_TRANSLATE_NOOP("CAM_DressupPlungeMilling", "Plunge Milling"),
        toolTip=QT_TRANSLATE_NOOP(
            "CAM_DressupPlungeMilling", "Creates plunge milling for a selected path"
        ),
    )
