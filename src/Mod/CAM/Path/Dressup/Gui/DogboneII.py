# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2022 sliptonic <shopinthewoods@gmail.com>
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
import FreeCADGui
from PathPythonGui.simple_edit_panel import SimpleEditPanel
from PathScripts import PathUtils
from PySide import QtCore
from PySide.QtCore import QT_TRANSLATE_NOOP

import Path
import Path.Dressup.Gui.Base as PathDressupGui
import Path.Dressup.Utils as PathDressup
from Path.Dressup import DogboneII

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

translate = FreeCAD.Qt.translate


class Marker:
    def __init__(self, pt, r, h, enabled):
        if Path.Geom.isRoughly(h, 0):
            h = 0.1
        self.pt = pt
        self.r = r
        self.h = h
        self.enabled = enabled
        self.sep = coin.SoSeparator()
        self.pos = coin.SoTranslation()
        self.pos.translation = (pt.x, pt.y, pt.z + h / 2)
        self.rot = coin.SoRotationXYZ()
        self.rot.axis = self.rot.X
        self.rot.angle = DogboneII.PI / 2
        self.cyl = coin.SoCylinder()
        self.cyl.radius = r
        self.cyl.height = h
        # self.cyl.removePart(self.cyl.TOP)
        # self.cyl.removePart(self.cyl.BOTTOM)
        self.material = coin.SoMaterial()
        self.sep.addChild(self.pos)
        self.sep.addChild(self.rot)
        self.sep.addChild(self.material)
        self.sep.addChild(self.cyl)
        self.lowlight()

    def setSelected(self, selected):
        if selected:
            self.highlight()
        else:
            self.lowlight()

    def highlight(self):
        self.material.diffuseColor = self.color(1)
        self.material.transparency = 0.75

    def lowlight(self):
        self.material.diffuseColor = self.color(0)
        self.material.transparency = 0.90

    def _colorEnabled(self, id):
        if id == 1:
            return coin.SbColor(0.0, 0.9, 0.0)
        return coin.SbColor(0.0, 0.9, 0.0)

    def _colorDisabled(self, id):
        if id == 1:
            return coin.SbColor(0.9, 0.0, 0.0)
        return coin.SbColor(0.9, 0.0, 0.0)

    def color(self, id):
        if self.enabled:
            return self._colorEnabled(id)
        return self._colorDisabled(id)


class TaskPanel(SimpleEditPanel):
    _transaction_name = "Edit DressupDogbone"
    _ui_file = ":/panels/DogboneEdit.ui"

    DataIds = QtCore.Qt.ItemDataRole.UserRole
    DataState = QtCore.Qt.ItemDataRole.UserRole + 1

    def __init__(self, obj, viewProvider):
        self.s = None
        self.markers = []
        super().__init__(obj, viewProvider)

    def setupUi(self):
        self.setupWidgets()
        self.setFields(blockSignals=True)
        self.obj.Proxy.execute(self.obj)
        self.updateUI()
        self.viewProvider.showMarkers(True)
        self.pageRegisterSignalHandlers()

    def setupWidgets(self):
        self.connectWidget("Style", self.form.styleCombo, signal="currentIndexChanged")
        self.connectWidget("Side", self.form.sideCombo, signal="currentIndexChanged")
        self.connectWidget("Incision", self.form.incisionCombo, signal="currentIndexChanged")
        self.connectWidget("Custom", self.form.custom, signal="editingFinished")

    def cleanup(self, gui):
        self.viewProvider.showMarkers(False)
        for m in self.markers:
            self.viewProvider.switch.removeChild(m.sep)
        self.markers = []
        super().cleanup(gui)

    def getFields(self):
        blacklist = []
        for i in range(self.form.bones.count()):
            item = self.form.bones.item(i)
            if item.checkState() == QtCore.Qt.CheckState.Unchecked:
                blacklist.extend(item.data(self.DataIds))
        self.obj.BoneBlacklist = sorted(blacklist)
        super().getFields()

    def pageRegisterSignalHandlers(self):
        self.form.bones.itemChanged.connect(self.updateModel)
        self.form.bones.itemSelectionChanged.connect(self.updateMarkers)
        self.form.incisionCombo.currentIndexChanged.connect(self.updateUI)

    def updateModel(self):
        super().updateModel()
        self.updateUI()

    def updateUI(self):
        indexFromWidget = self.form.incisionCombo.currentIndex()
        indexFromProp = self.obj.getEnumerationsOfProperty("Incision").index("custom")
        custom = indexFromWidget == indexFromProp
        self.form.custom.setEnabled(custom)
        self.form.customLabel.setEnabled(custom)
        self.updateBoneList()

    def updateMarkers(self):
        index = self.form.bones.currentRow()
        for i, m in enumerate(self.markers):
            m.setSelected(i == index)

    def selectMarkerById(self, index):
        """Select marker in list by given index"""
        self.form.bones.setCurrentRow(index)

    def updateBoneList(self):
        itemList = []
        for state in self.obj.Proxy.boneStates(self.obj):
            pos = state.position()
            ids = ",".join([str(nr) for nr in state.boneIDs()])
            lbl = f"({pos.x:.2f}, {pos.y:.2f}): {ids}"
            item = QtGui.QListWidgetItem(lbl)
            if state.isEnabled():
                item.setCheckState(QtCore.Qt.CheckState.Checked)
            else:
                item.setCheckState(QtCore.Qt.CheckState.Unchecked)
            flags = QtCore.Qt.ItemFlag.ItemIsSelectable
            flags |= QtCore.Qt.ItemFlag.ItemIsEnabled
            flags |= QtCore.Qt.ItemFlag.ItemIsUserCheckable
            item.setFlags(flags)
            item.setData(self.DataIds, state.boneIDs())
            item.setData(self.DataState, state)
            itemList.append(item)

        markers = []
        self.form.bones.clear()
        for item in sorted(itemList, key=lambda item: item.data(self.DataState).boneIDs()[0]):
            self.form.bones.addItem(item)
            state = item.data(self.DataState)
            loc = state.boneTip()
            r = self.obj.Proxy.toolRadius(self.obj)
            zs = state.zLevels()
            markers.append(
                Marker(
                    FreeCAD.Vector(loc.x, loc.y, min(zs)),
                    r,
                    max(1, max(zs) - min(zs)),
                    state.isEnabled(),
                )
            )
        for m in self.markers:
            self.viewProvider.switch.removeChild(m.sep)
        for m in markers:
            self.viewProvider.switch.addChild(m.sep)
        self.markers = markers


class ViewProviderDressup(PathDressupGui.ViewProvider):
    def attach(self, vobj):
        super().attach(vobj)
        self.switch = coin.SoSwitch()
        vobj.RootNode.addChild(self.switch)

    def setEdit(self, vobj, mode=0):
        if mode == 0:
            self.panel = TaskPanel(vobj.Object, self)
            FreeCADGui.Selection.addSelectionGate(self)
            FreeCADGui.Selection.addObserver(self)
            super().setEdit(vobj, mode)
        return True

    def clearTaskPanel(self):
        super().clearTaskPanel()
        FreeCADGui.Selection.removeSelectionGate()
        FreeCADGui.Selection.removeObserver(self)

    def showMarkers(self, on):
        """Highlight marker in 3d view, if selected in panel list"""
        sw = coin.SO_SWITCH_ALL if on else coin.SO_SWITCH_NONE
        self.switch.whichChild = sw

    def addSelection(self, doc, obj, sub, point):
        """Select marker in panel list, if selected in 3d view"""
        if getattr(self, "panel", None) and self.panel.markers:
            i = self.markerAtPoint(point)
            if i >= 0:
                self.panel.selectMarkerById(i)
                sel = FreeCAD.ActiveDocument.getObject(obj)
                FreeCADGui.Selection.addSelection(sel)
        FreeCADGui.updateGui()

    def markerAtPoint(self, point):
        """Returns index of marker from given point"""
        xy = Path.Geom.xy
        v = FreeCAD.Vector(*point[0:2], 0)
        candidates = [(i, (xy(m.pt) - v).Length) for i, m in enumerate(self.panel.markers)]
        candidate = min(candidates, key=lambda p: p[1])
        return candidate[0] if candidate[1] <= self.panel.markers[0].r else -1


def Create(base, name="DressupDogbone", mode=0):
    """
    Create(obj, name='DressupDogbone')… dresses the given Path.Op.Profile object with dogbones.
    """
    obj = DogboneII.Create(base, name)
    job = PathUtils.findParentJob(base)
    job.Proxy.addOperation(obj, base)

    ViewProviderDressup(obj.ViewObject)
    obj.Base.ViewObject.Visibility = False
    FreeCAD.ActiveDocument.recompute()
    obj.ViewObject.Document.setEdit(obj.ViewObject, mode)

    return obj


class CommandDressupDogboneII:
    def GetResources(self):
        return {
            "Pixmap": "CAM_Dressup",
            "MenuText": QT_TRANSLATE_NOOP("CAM_DressupDogbone", "Dogbone"),
            "ToolTip": QT_TRANSLATE_NOOP(
                "CAM_DressupDogbone",
                "Creates a dogbone dress-up object from a selected toolpath",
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
        FreeCAD.ActiveDocument.openTransaction("Create Dogbone Dress-up")
        FreeCADGui.addModule("Path.Dressup.Gui.DogboneII")
        FreeCADGui.doCommand(f"base = FreeCAD.ActiveDocument.getObject('{op.Name}')")
        FreeCADGui.doCommand("Path.Dressup.Gui.DogboneII.Create(base)")
        # FreeCAD.ActiveDocument.commitTransaction()  # Final `commitTransaction()` called via TaskPanel.accept()
        FreeCAD.ActiveDocument.recompute()


if FreeCAD.GuiUp:
    import FreeCADGui
    from pivy import coin
    from PySide import QtGui

    FreeCADGui.addCommand("CAM_DressupDogbone", CommandDressupDogboneII())

FreeCAD.Console.PrintLog("Loading DressupDogboneII… done\n")
