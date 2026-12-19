# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2017 sliptonic <shopinthewoods@gmail.com>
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

from PySide import QtCore, QtGui
from collections import Counter
from contextlib import contextmanager
from pivy import coin
import FreeCAD
import FreeCADGui
import Path
import Path.Base.Gui.SetupSheet as PathSetupSheetGui
import Path.Base.Gui.Theme as PathGuiTheme
from Path.Base.Gui.Util import rowHover
import Path.Base.Util as PathUtil
import Path.GuiInit as PathGuiInit
import Path.Main.Gui.JobDlg as PathJobDlg
import Path.Main.Job as PathJob
import Path.Main.Stock as PathStock
import Path.Main.Workplane as PathWorkplane
import Path.Tool.Gui.Controller as PathToolControllerGui

# Must stay an eager, top-level import (not lazy/local): importing this
# module registers the document-load observer that prompts about stale
# tool updates on open, which must happen before any document opens.
import Path.Tool.Gui.UpdateDocumentToolsDlg as PathUpdateToolsGui
from PathScripts import PathUtils
from Path.Tool.docobject.ui.docobject import _get_label_text as _format_label
from Path.Tool.library.ui.dock import ToolBitLibraryDock
from Machine.models import MachineFactory
from Machine.ui.editor import MachineEditorDialog
import math
import os
import traceback
from PySide import QtWidgets

import MatGui
import Materials

# lazily loaded modules
from lazy_loader.lazy_loader import LazyLoader

Draft = LazyLoader("Draft", globals(), "Draft")
Part = LazyLoader("Part", globals(), "Part")
DraftVecUtils = LazyLoader("DraftVecUtils", globals(), "DraftVecUtils")

translate = FreeCAD.Qt.translate

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


def _OpenCloseResourceEditor(obj, vobj, edit):
    job = PathUtils.findParentJob(obj)
    if job and job.ViewObject and job.ViewObject.Proxy:
        if edit:
            job.ViewObject.Proxy.editObject(obj)
        else:
            job.ViewObject.Proxy.uneditObject(obj)
    else:
        missing = "Job"
        if job:
            missing = "ViewObject"
            if job.ViewObject:
                missing = "Proxy"
        Path.Log.warning(f"Cannot edit {obj.Label} - no {missing}")


@contextmanager
def selectionEx():
    sel = FreeCADGui.Selection.getSelectionEx()
    try:
        yield sel
    finally:
        FreeCADGui.Selection.clearSelection()
        for s in sel:
            if s.SubElementNames:
                FreeCADGui.Selection.addSelection(s.Object, s.SubElementNames)
            else:
                FreeCADGui.Selection.addSelection(s.Object)


class ViewProvider:
    def __init__(self, vobj):
        mode = 2
        vobj.setEditorMode("BoundingBox", mode)
        vobj.setEditorMode("DisplayMode", mode)
        vobj.setEditorMode("Selectable", mode)
        vobj.setEditorMode("ShapeAppearance", mode)
        vobj.setEditorMode("Transparency", mode)
        self.deleteOnReject = True

        # initialized later
        self.axs = None
        self.zeroTransform = None
        self.mat = None
        self.obj = None
        self.sca = None
        self.scs = None
        self.sep = None
        self.sph = None
        self.switch = None
        self.taskPanel = None
        self.vobj = None
        self.baseVisibility = {}
        self.stockVisibility = False

    def attach(self, vobj):
        self.vobj = vobj
        self.obj = vobj.Object
        self.taskPanel = None
        if not hasattr(self, "baseVisibility"):
            self.baseVisibility = {}
        if not hasattr(self, "stockVisibility"):
            self.stockVisibility = False

        # Setup the axis display at the Job's zero
        self.switch = coin.SoSwitch()
        self.sep = coin.SoType.fromName("So3DAnnotation").createInstance()
        # where the zero is: follows its work plane's own transform (followZero)
        self.zeroTransform = coin.SoTransform()
        self.sep.addChild(self.zeroTransform)

        self.axs = coin.SoType.fromName("SoFCPlacementIndicatorKit").createInstance()
        self.axs.axisLength.setValue(1.2)

        # enum values for SoFCPlacementIndicatorKit
        parts = FreeCADGui.PlacementIndicatorParts
        self.axs.parts.setValue(
            parts.Axes | parts.Labels | parts.ArrowHeads | parts.OriginIndicator
        )

        self.sep.addChild(self.axs)
        self.switch.addChild(self.sep)

        vobj.RootNode.addChild(self.switch)
        self.showOriginAxis(True)
        # the zero's view is made after the Job's while a document opens
        QtCore.QTimer.singleShot(0, self.followZero)

        for base in self.obj.Model.Group:
            Path.Log.debug(f"{base.Name}: {base.ViewObject.Visibility}")

    def onChanged(self, vobj, prop):
        if prop == "Visibility":
            self.showOriginAxis(vobj.Visibility)

            # if we're currently restoring the document we do NOT want to call
            # hideXXX as this would mark all currently hidden children as
            # explicitly hidden by the user and prevent showing them when
            # showing the job

            if self.obj.Document.Restoring:
                return

            if vobj.Visibility:
                self.restoreGroupsVisibility()
                self.restoreOperationsVisibility()
                self.restoreModelsVisibility()
                self.restoreStockVisibility()
                self.restoreToolsVisibility()
                self.restoreChildrenVisibility()
            else:
                self.hideOperations()
                self.hideModels()
                self.hideStock()
                self.hideTools()
                self.hideChildren()
                self.hideGroups()

    def hideOperations(self):
        self.operationsVisibility = {}
        for op in PathUtils.getOperations(self.obj):
            self.operationsVisibility[op.Name] = op.Visibility
            op.Visibility = False

    def restoreOperationsVisibility(self):
        if hasattr(self, "operationsVisibility"):
            for op in PathUtils.getOperations(self.obj):
                if self.operationsVisibility.get(op.Name, True):
                    op.Visibility = True
        else:
            for op in PathUtils.getOperations(self.obj):
                op.Visibility = True

    def hideModels(self):
        self.modelsVisibility = {}
        for model in self.obj.Model.Group:
            self.modelsVisibility[model.Name] = model.Visibility
            model.Visibility = False

    def restoreModelsVisibility(self):
        if hasattr(self, "modelsVisibility"):
            for model in self.obj.Model.Group:
                if self.modelsVisibility.get(model.Name, True):
                    model.Visibility = True
        else:
            for model in self.obj.Model.Group:
                model.Visibility = True

    # the groups hidden with the Job, so their eyes in the tree say so too; Model and Tools are
    # hidden anyway
    _groups = ("Operations", "Workplanes")
    # the groups whose members are hidden and shown again with the Job, as each was
    _childGroups = ("Workplanes",)

    def _group(self, name):
        group = getattr(self.obj, name, None)
        return group if group is not None and group.ViewObject is not None else None

    def _children(self, name):
        group = self._group(name)
        return [o for o in (getattr(group, "Group", None) or []) if o.ViewObject]

    def hideGroups(self):
        self.groupsVisibility = {}
        for name in self._groups:
            group = self._group(name)
            if group is not None:
                self.groupsVisibility[name] = group.Visibility
                group.Visibility = False

    def restoreGroupsVisibility(self):
        shown = getattr(self, "groupsVisibility", None) or {}
        for name in self._groups:
            group = self._group(name)
            if group is not None:
                # a group shown shows all its members: each is put back for its own restore
                members = [(o, o.Visibility) for o in group.Group]
                group.Visibility = shown.get(name, True)
                for member, visible in members:
                    member.Visibility = visible

    def hideChildren(self):
        """Hide the work planes, remembering which were shown."""
        self.childrenVisibility = {}
        for name in self._childGroups:
            for child in self._children(name):
                self.childrenVisibility[child.Name] = child.Visibility
                child.Visibility = False

    def restoreChildrenVisibility(self):
        """Show the work planes again as they were before the Job was hidden, all of them when
        that is not known, as the operations are."""
        shown = getattr(self, "childrenVisibility", None) or {}
        for name in self._childGroups:
            for child in self._children(name):
                child.Visibility = shown.get(child.Name, True)

    def hideStock(self):
        self.stockVisibility = self.obj.Stock.Visibility
        self.obj.Stock.Visibility = False

    def restoreStockVisibility(self):
        if hasattr(self, "stockVisibility") and self.stockVisibility:
            self.obj.Stock.Visibility = True

    def hideTools(self):
        self.toolsVisibility = {}
        for tc in self.obj.Tools.Group:
            self.toolsVisibility[tc.Tool.Name] = tc.Tool.Visibility
            tc.Tool.Visibility = False

    def restoreToolsVisibility(self):
        if hasattr(self, "toolsVisibility"):
            for tc in self.obj.Tools.Group:
                if self.toolsVisibility.get(tc.Tool.Name, True):
                    tc.Tool.Visibility = True

    def showOriginAxis(self, yes):
        sw = coin.SO_SWITCH_ALL if yes else coin.SO_SWITCH_NONE
        self.switch.whichChild = sw
        if yes:
            self.followZero()

    def followZero(self):
        """Draw the Job's origin marker at its zero: the marker's transform is tied to the zero
        work plane's own, so it moves whenever the zero does, shown or not. Until the zero has a
        view, the marker stays at the document's origin."""
        transform = getattr(self, "zeroTransform", None)
        try:
            zero = getattr(getattr(self, "obj", None), "Zero", None)
        except ReferenceError:
            # queued, and the Job deleted since
            return
        view = getattr(zero, "ViewObject", None) if zero is not None else None
        if transform is None or view is None:
            return
        # the marker stands for the zero: its own axes stay hidden, also in a document saved
        # with them shown
        PathWorkplane.configureZeroView(zero)
        source = None
        root = view.RootNode
        for i in range(root.getNumChildren()):
            child = root.getChild(i)
            if child.isOfType(coin.SoTransform.getClassTypeId()):
                source = child
                break
        if source is None:
            return
        transform.translation.connectFrom(source.translation)
        transform.rotation.connectFrom(source.rotation)
        PathWorkplane.showFromZero(self.obj)

    def dumps(self):
        return None

    def loads(self, state):
        return None

    def deleteObjectsOnReject(self):
        return hasattr(self, "deleteOnReject") and self.deleteOnReject

    def setEdit(self, vobj=None, mode=0):
        Path.Log.track(mode)
        if 0 == mode:
            job = self.vobj.Object
            if not job.Proxy.integrityCheck(job):
                return False
            self.openTaskPanel()
        return True

    def openTaskPanel(self, activate=None):
        self.taskPanel = TaskPanel(self.vobj, self.deleteObjectsOnReject())
        FreeCADGui.Control.closeDialog()
        FreeCADGui.Control.showDialog(self.taskPanel)
        self.taskPanel.setupUi(activate)
        self.showOriginAxis(True)
        self.deleteOnReject = False

    def resetTaskPanel(self):
        self.showOriginAxis(self.vobj.Visibility)
        self.taskPanel = None

    def unsetEdit(self, arg1, arg2):
        if self.taskPanel:
            self.taskPanel.reject(False)

    def editObject(self, obj):
        if obj:
            # Block editing for Boundary objects
            if hasattr(obj, "IsBoundary") and getattr(obj, "IsBoundary", False):
                return False
            if obj in self.obj.Model.Group:
                return self.openTaskPanel("Model")
            if obj == self.obj.Stock:
                return self.openTaskPanel("Stock")
            Path.Log.info(f"Expected a specific object to edit - {obj.Label} not recognized")
        return self.openTaskPanel()

    def uneditObject(self, obj=None):
        self.unsetEdit(None, None)

    def getIcon(self):
        return ":/icons/CAM_Job.svg"

    def claimChildren(self):
        children = []
        if hasattr(self.obj, "Operations"):
            children.append(self.obj.Operations)
        if hasattr(self.obj, "Model"):
            # unfortunately this function is called before the object has been fully loaded
            # which means we could be dealing with an old job which doesn't have the new Model
            # yet.
            children.append(self.obj.Model)
        if hasattr(self.obj, "Stock"):
            children.append(self.obj.Stock)
        if hasattr(self.obj, "SetupSheet"):
            # when loading a job that didn't have a setup sheet they might not've been created yet
            children.append(self.obj.SetupSheet)
        if hasattr(self.obj, "Tools"):
            children.append(self.obj.Tools)
        if getattr(self.obj, "Workplanes", None):
            children.append(self.obj.Workplanes)
        return children

    def onDelete(self, vobj, arg2=None):
        Path.Log.track(vobj.Object.Label, arg2)
        self.obj.Proxy.onDelete(self.obj, arg2)
        return True

    def updateData(self, obj, prop):
        Path.Log.track(obj.Label, prop)
        # the marker and the paths follow the Job's zero, also after a recompute, which a path
        # made or made again or a moved zero brings: the Job's group sets _GroupTouched on execute
        if prop in ("Zero", "_GroupTouched"):
            QtCore.QTimer.singleShot(0, self.followZero)
        # make sure the resource view providers are setup properly
        if prop == "Model" and self.obj.Model:
            for base in self.obj.Model.Group:
                if base.ViewObject and hasattr(base.ViewObject, "Proxy") and base.ViewObject.Proxy:
                    base.ViewObject.Proxy.onEdit(_OpenCloseResourceEditor)
        if (
            prop == "Stock"
            and self.obj.Stock
            and self.obj.Stock.ViewObject
            and self.obj.Stock.ViewObject.Proxy
        ):
            self.obj.Stock.ViewObject.Proxy.onEdit(_OpenCloseResourceEditor)

    def rememberBaseVisibility(self, obj, base):
        Path.Log.track()
        if base.ViewObject:
            orig = PathUtil.getPublicObject(obj.Proxy.baseObject(obj, base))
            self.baseVisibility[base.Name] = (
                base,
                base.ViewObject.Visibility,
                orig,
                orig.ViewObject.Visibility,
            )
            orig.ViewObject.Visibility = False
            base.ViewObject.Visibility = True

    def forgetBaseVisibility(self, obj, base):
        Path.Log.track()
        # if self.baseVisibility.get(base.Name):
        #     visibility = self.baseVisibility[base.Name]
        #     visibility[0].ViewObject.Visibility = visibility[1]
        #     visibility[2].ViewObject.Visibility = visibility[3]
        #     del self.baseVisibility[base.Name]

    def setupEditVisibility(self, obj):
        Path.Log.track()
        self.baseVisibility = {}
        for base in obj.Model.Group:
            self.rememberBaseVisibility(obj, base)

        self.stockVisibility = False
        if obj.Stock and obj.Stock.ViewObject:
            self.stockVisibility = obj.Stock.ViewObject.Visibility
            self.obj.Stock.ViewObject.Visibility = True

    def resetEditVisibility(self, obj):
        Path.Log.track()
        for base in obj.Model.Group:
            self.forgetBaseVisibility(obj, base)
        if obj.Stock and obj.Stock.ViewObject:
            obj.Stock.ViewObject.Visibility = self.stockVisibility

    def setupContextMenu(self, vobj, menu):
        Path.Log.track()
        for action in menu.actions():
            menu.removeAction(action)
        action = QtGui.QAction(translate("CAM_Job", "Edit"), menu)
        action.triggered.connect(self._editInContextMenuTriggered)
        menu.addAction(action)

        updateAction = QtGui.QAction(translate("CAM_Job", "Update Tools from Library"), menu)
        updateAction.setIcon(QtGui.QIcon(":/icons/CAM_UpdateDocumentTools.svg"))
        updateAction.triggered.connect(self._updateToolsFromLibraryTriggered)
        menu.addAction(updateAction)

    def _editInContextMenuTriggered(self, checked):
        self.setEdit()

    def _updateToolsFromLibraryTriggered(self, checked):
        PathUpdateToolsGui.update_tools_from_gui(self.obj)


class MaterialDialog(QtWidgets.QDialog):
    def __init__(self, parent=None, current_uuid=None):
        super().__init__(parent)

        self.setWindowTitle(translate("CAM_Job", "Assign Stock Material"))
        self.uuid = current_uuid

        self.materialTree = FreeCADGui.UiLoader().createWidget("MatGui::MaterialTreeWidget")
        self.materialTreeWidget = MatGui.MaterialTreeWidget(self.materialTree)

        material_filter = Materials.MaterialFilter()
        material_filter.Name = "Machining Materials"
        material_filter.RequiredModels = [Materials.UUIDs().Machinability]
        self.materialTreeWidget.setFilter(material_filter)
        self.materialTreeWidget.selectFilter("Machining Materials")

        if current_uuid:
            try:
                self.materialTreeWidget.UUID = current_uuid
            except Exception as e:
                Path.Log.debug(f"Could not preselect material {current_uuid}: {e}")

        # Create OK and Cancel buttons
        self.okButton = QtWidgets.QPushButton("OK")
        self.cancelButton = QtWidgets.QPushButton("Cancel")

        # Connect buttons to their actions
        self.okButton.clicked.connect(self.accept)
        self.cancelButton.clicked.connect(self.reject)

        # Layout setup
        layout = QtWidgets.QVBoxLayout()
        layout.addWidget(self.materialTree)

        buttonLayout = QtWidgets.QHBoxLayout()
        buttonLayout.addStretch()
        buttonLayout.addWidget(self.okButton)
        buttonLayout.addWidget(self.cancelButton)

        layout.addLayout(buttonLayout)
        self.setLayout(layout)
        self.materialTree.onMaterial.connect(self.onMaterial)

    def onMaterial(self, uuid):
        try:
            self.uuid = uuid
        except Exception as e:
            print(e)


class StockEdit:
    Index = -1
    StockType = PathStock.StockType.Unknown

    def __init__(self, obj, form, force):
        Path.Log.track(obj.Label, force)
        self.obj = obj
        self.form = form
        self.force = force
        self.setupUi(obj)

    @classmethod
    def IsStock(cls, obj):
        return PathStock.StockType.FromStock(obj.Stock) == cls.StockType

    def activate(self, obj, select=False):
        Path.Log.track(obj.Label, select)

        def showHide(widget, activeWidget):
            if widget == activeWidget:
                widget.show()
            else:
                widget.hide()

        if select:
            self.form.stock.setCurrentIndex(self.Index)
        editor = self.editorFrame()
        showHide(self.form.stockFromExisting, editor)
        showHide(self.form.stockFromBase, editor)
        showHide(self.form.stockCreateBox, editor)
        showHide(self.form.stockCreateCylinder, editor)
        self.setFields(obj)

    def setStock(self, obj, stock):
        Path.Log.track(obj.Label, stock)
        if obj.Stock:
            Path.Log.track(obj.Stock.Name)
            obj.Document.removeObject(obj.Stock.Name)
        Path.Log.track(stock.Name)
        obj.Stock = stock
        PathStock.ApplyStockViewDefaults(stock)
        if stock.ViewObject and stock.ViewObject.Proxy:
            stock.ViewObject.Proxy.onEdit(_OpenCloseResourceEditor)

    def setLengthField(self, widget, prop):
        quantity = FreeCAD.Units.Quantity(prop.Value, FreeCAD.Units.Length)
        widget.setProperty("unit", quantity.getUserPreferred()[2])
        widget.setProperty("rawValue", prop.Value)

    # the following members must be overwritten by subclasses
    def editorFrame(self):
        return None

    def setFields(self, obj):
        pass

    def setupUi(self, obj):
        pass


class StockFromBaseBoundBoxEdit(StockEdit):
    Index = 2
    StockType = PathStock.StockType.FromBase

    def __init__(self, obj, form, force):
        super().__init__(obj, form, force)

        self.trackXpos = None
        self.trackYpos = None
        self.trackZpos = None

    def editorFrame(self):
        Path.Log.track()
        return self.form.stockFromBase

    def getFieldsStock(self, stock, fields=None):
        if fields is None:
            fields = ["xneg", "xpos", "yneg", "ypos", "zneg", "zpos"]
        try:
            if "xneg" in fields:
                stock.ExtXneg = FreeCAD.Units.Quantity(
                    self.form.stockExtXneg.property("rawValue"), FreeCAD.Units.Length
                )
            if "xpos" in fields:
                stock.ExtXpos = FreeCAD.Units.Quantity(
                    self.form.stockExtXpos.property("rawValue"), FreeCAD.Units.Length
                )
            if "yneg" in fields:
                stock.ExtYneg = FreeCAD.Units.Quantity(
                    self.form.stockExtYneg.property("rawValue"), FreeCAD.Units.Length
                )
            if "ypos" in fields:
                stock.ExtYpos = FreeCAD.Units.Quantity(
                    self.form.stockExtYpos.property("rawValue"), FreeCAD.Units.Length
                )
            if "zneg" in fields:
                stock.ExtZneg = FreeCAD.Units.Quantity(
                    self.form.stockExtZneg.property("rawValue"), FreeCAD.Units.Length
                )
            if "zpos" in fields:
                stock.ExtZpos = FreeCAD.Units.Quantity(
                    self.form.stockExtZpos.property("rawValue"), FreeCAD.Units.Length
                )
        except Exception as e:
            Path.Log.debug(e)

    def getFields(self, obj, fields=None):
        if fields is None:
            fields = ["xneg", "xpos", "yneg", "ypos", "zneg", "zpos"]
        Path.Log.track(obj.Label, fields)
        if self.IsStock(obj):
            self.getFieldsStock(obj.Stock, fields)
        else:
            Path.Log.error("Stock not from Base bound box!")

    def setFields(self, obj):
        Path.Log.track()
        if self.force or not self.IsStock(obj):
            Path.Log.track()
            stock = PathStock.CreateFromBase(obj)
            if self.force and self.editorFrame().isVisible():
                self.getFieldsStock(stock)
            self.setStock(obj, stock)
            self.force = False
        self.setLengthField(self.form.stockExtXneg, obj.Stock.ExtXneg)
        self.setLengthField(self.form.stockExtXpos, obj.Stock.ExtXpos)
        self.setLengthField(self.form.stockExtYneg, obj.Stock.ExtYneg)
        self.setLengthField(self.form.stockExtYpos, obj.Stock.ExtYpos)
        self.setLengthField(self.form.stockExtZneg, obj.Stock.ExtZneg)
        self.setLengthField(self.form.stockExtZpos, obj.Stock.ExtZpos)

    def setupUi(self, obj):
        Path.Log.track()
        self.setFields(obj)
        self.checkXpos()
        self.checkYpos()
        self.checkZpos()
        self.form.stockExtXneg.textChanged.connect(self.updateXpos)
        self.form.stockExtYneg.textChanged.connect(self.updateYpos)
        self.form.stockExtZneg.textChanged.connect(self.updateZpos)
        self.form.stockExtXpos.textChanged.connect(self.checkXpos)
        self.form.stockExtYpos.textChanged.connect(self.checkYpos)
        self.form.stockExtZpos.textChanged.connect(self.checkZpos)
        if hasattr(self.form, "linkStockAndModel"):
            self.form.linkStockAndModel.setChecked(False)

    def checkXpos(self):
        self.trackXpos = self.form.stockExtXneg.property(
            "rawValue"
        ) == self.form.stockExtXpos.property("rawValue")
        self.getFields(self.obj, ["xpos"])

    def checkYpos(self):
        self.trackYpos = self.form.stockExtYneg.property(
            "rawValue"
        ) == self.form.stockExtYpos.property("rawValue")
        self.getFields(self.obj, ["ypos"])

    def checkZpos(self):
        self.trackZpos = self.form.stockExtZneg.property(
            "rawValue"
        ) == self.form.stockExtZpos.property("rawValue")
        self.getFields(self.obj, ["zpos"])

    def updateXpos(self):
        fields = ["xneg"]
        if self.trackXpos:
            self.form.stockExtXpos.setProperty(
                "rawValue", self.form.stockExtXneg.property("rawValue")
            )
            fields.append("xpos")
        self.getFields(self.obj, fields)

    def updateYpos(self):
        fields = ["yneg"]
        if self.trackYpos:
            self.form.stockExtYpos.setProperty(
                "rawValue", self.form.stockExtYneg.property("rawValue")
            )
            fields.append("ypos")
        self.getFields(self.obj, fields)

    def updateZpos(self):
        fields = ["zneg"]
        if self.trackZpos:
            self.form.stockExtZpos.setProperty(
                "rawValue", self.form.stockExtZneg.property("rawValue")
            )
            fields.append("zpos")
        self.getFields(self.obj, fields)


class StockCreateBoxEdit(StockEdit):
    Index = 0
    StockType = PathStock.StockType.CreateBox

    def editorFrame(self):
        return self.form.stockCreateBox

    def getFields(self, obj, fields=None):
        if fields is None:
            fields = ["length", "width", "height"]
        try:
            if self.IsStock(obj):
                if "length" in fields:
                    obj.Stock.Length = FreeCAD.Units.Quantity(
                        self.form.stockBoxLength.property("rawValue"), FreeCAD.Units.Length
                    )
                if "width" in fields:
                    obj.Stock.Width = FreeCAD.Units.Quantity(
                        self.form.stockBoxWidth.property("rawValue"), FreeCAD.Units.Length
                    )
                if "height" in fields:
                    obj.Stock.Height = FreeCAD.Units.Quantity(
                        self.form.stockBoxHeight.property("rawValue"), FreeCAD.Units.Length
                    )
            else:
                Path.Log.error("Stock not a box!")
        except Exception as e:
            Path.Log.debug(e)

    def setFields(self, obj):
        if self.force or not self.IsStock(obj):
            self.setStock(obj, PathStock.CreateBox(obj))
            self.force = False
        self.setLengthField(self.form.stockBoxLength, obj.Stock.Length)
        self.setLengthField(self.form.stockBoxWidth, obj.Stock.Width)
        self.setLengthField(self.form.stockBoxHeight, obj.Stock.Height)

    def setupUi(self, obj):
        self.setFields(obj)
        self.form.stockBoxLength.textChanged.connect(lambda: self.getFields(obj, ["length"]))
        self.form.stockBoxWidth.textChanged.connect(lambda: self.getFields(obj, ["width"]))
        self.form.stockBoxHeight.textChanged.connect(lambda: self.getFields(obj, ["height"]))


class StockCreateCylinderEdit(StockEdit):
    Index = 1
    StockType = PathStock.StockType.CreateCylinder

    def editorFrame(self):
        return self.form.stockCreateCylinder

    def getFields(self, obj, fields=None):
        if fields is None:
            fields = ("axis", "radius", "height")
        try:
            if self.IsStock(obj):
                if "radius" in fields:
                    obj.Stock.Radius = FreeCAD.Units.Quantity(
                        self.form.stockCylinderRadius.property("rawValue"), FreeCAD.Units.Length
                    )
                if "height" in fields:
                    obj.Stock.Height = FreeCAD.Units.Quantity(
                        self.form.stockCylinderHeight.property("rawValue"), FreeCAD.Units.Length
                    )
                if "axis" in fields and hasattr(self.form, "stockCylinderAxis"):
                    obj.Stock.Axis = str(self.form.stockCylinderAxis.currentData())
            else:
                Path.Log.error(translate("CAM_Job", "Stock not a cylinder!"))
        except Exception as e:
            Path.Log.debug(e)

    def setFields(self, obj):
        if self.force or not self.IsStock(obj):
            self.setStock(obj, PathStock.CreateCylinder(obj, axis=self.axis))
            self.force = False
        self.setLengthField(self.form.stockCylinderRadius, obj.Stock.Radius)
        self.setLengthField(self.form.stockCylinderHeight, obj.Stock.Height)
        if hasattr(self.form, "stockCylinderAxis"):
            self.selectComboBoxText(self.form.stockCylinderAxis, obj.Stock.Axis)

    def setupUi(self, obj):
        if hasattr(self.form, "stockCylinderAxis"):
            self.axis = self.form.stockCylinderAxis.currentData()
            self.populateCombobox(self.form.stockCylinderAxis, ("X", "Y", "Z"))
        else:
            self.axis = "Z"
        self.setFields(obj)
        self.form.stockCylinderRadius.textChanged.connect(lambda: self.getFields(obj, ["radius"]))
        self.form.stockCylinderHeight.textChanged.connect(lambda: self.getFields(obj, ["height"]))
        if hasattr(self.form, "stockCylinderAxis"):
            self.form.stockCylinderAxis.currentIndexChanged.connect(
                lambda: self.getFields(obj, ["axis"])
            )

    def populateCombobox(self, widget, enumTups):
        widget.clear()
        for name in enumTups:
            widget.addItem(name, name)

    def selectComboBoxText(self, widget, text):
        newindex = widget.findData(text)
        if newindex >= 0:
            widget.blockSignals(True)
            widget.setCurrentIndex(newindex)
            widget.blockSignals(False)


class StockFromExistingEdit(StockEdit):
    Index = 3
    StockType = PathStock.StockType.Unknown
    StockLabelPrefix = "Stock"

    def editorFrame(self):
        return self.form.stockFromExisting

    def getFields(self, obj):
        stock = self.form.stockExisting.itemData(self.form.stockExisting.currentIndex())
        if not (
            hasattr(obj.Stock, "Objects")
            and len(obj.Stock.Objects) == 1
            and obj.Stock.Objects[0] == stock
            and stock
        ):
            stock = PathJob.createResourceClone(obj, stock, self.StockLabelPrefix, "Stock")
            stock.ViewObject.Visibility = True
            PathStock.SetupStockObject(stock, PathStock.StockType.Unknown)
            stock.Proxy.execute(stock)
            self.setStock(obj, stock)

    def candidates(self, obj):
        solids = [o for o in obj.Document.Objects if PathUtil.isSolid(o)]
        if hasattr(obj, "Model"):
            job = obj
        else:
            job = PathUtils.findParentJob(obj)
        for base in job.Model.Group:
            if base in solids and PathJob.isResourceClone(job, base, "Model"):
                solids.remove(base)
        if job.Stock in solids:
            # regardless, what stock is/was, it's not a valid choice
            solids.remove(job.Stock)
        excludeIndexes = []
        for index, model in enumerate(solids):
            if (
                any("Tools" in ob.Name for ob in model.InListRecursive)
                or hasattr(model, "PathResource")
                or (model.InList and hasattr(model.InList[0], "ToolBitID"))
                or hasattr(model, "ToolBitID")
                or model.TypeId == "App::DocumentObjectGroup"
                or hasattr(model, "StockType")
                or not model.ViewObject.ShowInTree
                or model.isDerivedFrom("PartDesign::Feature")
            ):
                excludeIndexes.append(index)

        for i in sorted(excludeIndexes, reverse=True):
            del solids[i]

        return sorted(solids, key=lambda c: c.Label)

    def setFields(self, obj):
        # Block signal propagation during stock dropdown population. This prevents
        # the `currentIndexChanged` signal from being emitted while populating the
        # dropdown list. This is important because the `currentIndexChanged` signal
        # will in the end result in the stock object being recreated in `getFields`
        # method, discarding any changes made (like position in respect to origin).
        self.form.stockExisting.blockSignals(True)
        self.form.stockExisting.clear()

        stockBaseName = obj.Stock.Objects[0].Name if getattr(obj.Stock, "Objects", None) else None
        index = 0
        for i, solid in enumerate(self.candidates(obj)):
            self.form.stockExisting.addItem(solid.Label, solid)
            if stockBaseName == solid.Name:
                index = i

        if self.force and self.IsStock(obj) and obj.Model.Group:  # set placement while refresh
            for model in obj.Model.Group:
                objects = getattr(model, "Objects", None)
                if objects and objects[0] == obj.Stock.Objects[0]:
                    obj.Stock.Placement = model.Placement
                    break
            else:
                obj.Stock.Placement = obj.Model.Group[0].Placement

        self.form.stockExisting.setCurrentIndex(index)
        self.form.stockExisting.blockSignals(False)

        if not self.IsStock(obj):
            self.getFields(obj)

    def setupUi(self, obj):
        self.setFields(obj)
        self.form.stockExisting.currentIndexChanged.connect(lambda: self.getFields(obj))


class TaskPanel:
    DataObject = QtCore.Qt.ItemDataRole.UserRole
    DataProperty = QtCore.Qt.ItemDataRole.UserRole + 1

    def __init__(self, vobj, deleteOnReject):
        FreeCAD.ActiveDocument.openTransaction("Edit Job")
        self.vobj = vobj
        self.vproxy = vobj.Proxy
        self.obj = vobj.Object
        self.deleteOnReject = deleteOnReject
        self.form = FreeCADGui.PySideUic.loadUi(":/panels/PathEdit.ui")
        rowHover(self.form.operationsList)
        self.name = self.obj.Name

        vUnit = FreeCAD.Units.Quantity(1, FreeCAD.Units.Velocity).getUserPreferred()[2]
        self.form.toolControllerList.horizontalHeaderItem(1).setText("#")
        self.form.toolControllerList.horizontalHeaderItem(2).setText(
            translate("Path", "H", "H is horizontal feed rate. Must be as short as possible")
        )
        self.form.toolControllerList.horizontalHeaderItem(3).setText(
            translate("Path", "V", "V is vertical feed rate. Must be as short as possible")
        )
        self.form.toolControllerList.horizontalHeader().setResizeMode(0, QtGui.QHeaderView.Stretch)
        self.form.toolControllerList.horizontalHeaderItem(1).setToolTip(
            translate("Path", "Tool number") + " "
        )
        self.form.toolControllerList.horizontalHeaderItem(2).setToolTip(
            translate("Path", "Horizontal feedrate") + " " + vUnit
        )
        self.form.toolControllerList.horizontalHeaderItem(3).setToolTip(
            translate("Path", "Vertical feedrate") + " " + vUnit
        )
        self.form.toolControllerList.horizontalHeaderItem(4).setToolTip(
            translate("Path", "Spindle RPM") + " "
        )

        # ensure correct ellisis behaviour on tool controller names.
        self.form.toolControllerList.setWordWrap(False)

        self.form.toolControllerList.resizeColumnsToContents()

        currentPostProcessor = self.obj.PostProcessor
        postProcessors = Path.Preferences.allEnabledLegacyPostProcessors(["", currentPostProcessor])
        for post in postProcessors:
            self.form.postProcessor.addItem(post)
        # update the enumeration values, just to make sure all selections are valid
        self.obj.PostProcessor = postProcessors
        self.obj.PostProcessor = currentPostProcessor

        self.postProcessorDefaultTooltip = self.form.postProcessor.toolTip()
        self.postProcessorArgsDefaultTooltip = self.form.postProcessorArguments.toolTip()

        # Populate the other comboboxes with enums from the job class
        comboToPropertyMap = [("orderBy", "OrderOutputBy")]
        enumTups = PathJob.ObjectJob.propertyEnumerations(dataType="raw")
        self.populateCombobox(self.form, enumTups, comboToPropertyMap)

        self.vproxy.setupEditVisibility(self.obj)

        self.stockFromBase = None
        self.stockFromExisting = None
        self.stockCreateBox = None
        self.stockCreateCylinder = None
        self.stockEdit = None

        self.setupGlobal = PathSetupSheetGui.GlobalEditor(self.obj.SetupSheet, self.form)
        self.setupOps = PathSetupSheetGui.OpsDefaultEditor(self.obj.SetupSheet, self.form)

    def populateCombobox(self, form, enumTups, comboBoxesPropertyMap):
        """populateCombobox(form, enumTups, comboBoxesPropertyMap) ... populate comboboxes with translated enumerations
        ** comboBoxesPropertyMap will be unnecessary if UI files use strict combobox naming protocol.
        Args:
            form = UI form
            enumTups = list of (translated_text, data_string) tuples
            comboBoxesPropertyMap = list of (translated_text, data_string) tuples
        """
        # Load appropriate enumerations in each combobox
        for cb, prop in comboBoxesPropertyMap:
            box = getattr(form, cb)  # Get the combobox
            box.clear()  # clear the combobox
            for text, data in enumTups[prop]:  #  load enumerations
                box.addItem(text, data)

    def _currentStockMaterial(self):
        """Return the (uuid, name) of the stock's currently assigned material,
        or (None, None) if nothing is assigned."""
        stock = getattr(self.obj, "Stock", None)
        if stock is None:
            return (None, None)
        mat = getattr(stock, "ShapeMaterial", None)
        if mat is None:
            return (None, None)
        name = getattr(mat, "Name", "") or ""
        if name in ("", "Default"):
            return (None, None)
        return (getattr(mat, "UUID", None), name)

    def updateMaterialLabel(self):
        """Refresh the material label next to btnMaterial to reflect the
        currently assigned stock material."""
        label = getattr(self.form, "materialLabel", None)
        if label is None:
            return
        _, name = self._currentStockMaterial()
        if name:
            label.setText(_format_label(name, keep_case=True))
            label.setStyleSheet("")
        else:
            label.setText(translate("CAM_Job", "(none assigned)"))
            label.setStyleSheet("color: gray; font-style: italic;")

    def assignMaterial(self):
        current_uuid, _ = self._currentStockMaterial()
        dialog = MaterialDialog(current_uuid=current_uuid)
        result = dialog.exec_()

        if result == QtWidgets.QDialog.Accepted and dialog.uuid is not None:
            material_manager = Materials.MaterialManager()
            material = material_manager.getMaterial(dialog.uuid)
            self.obj.Stock.ShapeMaterial = material
            PathStock.ApplyStockViewDefaults(self.obj.Stock)
            self.updateMaterialLabel()

    def preCleanup(self):
        Path.Log.track()
        FreeCADGui.Selection.removeObserver(self)
        # Restore natural selectability: model selectable, stock non-selectable
        # and reset transparency after leaving the task panel.
        stock = self.obj.Stock
        if stock and stock.ViewObject:
            stock.ViewObject.Selectable = False
            stock.ViewObject.Transparency = 85
        for base in self.obj.Model.Group:
            if base and base.ViewObject:
                base.ViewObject.Selectable = True
                # base.ViewObject.Transparency = 0
        self.vproxy.resetEditVisibility(self.obj)
        self.vproxy.resetTaskPanel()

    def accept(self, resetEdit=True):
        Path.Log.track()
        self._jobIntegrityCheck()  # Check existence of Model and Tools
        self.preCleanup()
        self.getFields()
        self.setupGlobal.accept()
        self.setupOps.accept()
        FreeCAD.ActiveDocument.commitTransaction()
        self.cleanup(resetEdit)

    def reject(self, resetEdit=True):
        Path.Log.track()
        self.preCleanup()
        self.setupGlobal.reject()
        self.setupOps.reject()
        FreeCAD.ActiveDocument.abortTransaction()
        if self.deleteOnReject and FreeCAD.ActiveDocument.getObject(self.name):
            Path.Log.info("Uncreate Job")
            FreeCAD.ActiveDocument.openTransaction("Uncreate Job")
            if self.obj.ViewObject.Proxy.onDelete(self.obj.ViewObject, None):
                FreeCAD.ActiveDocument.removeObject(self.obj.Name)
            FreeCAD.ActiveDocument.commitTransaction()
        else:
            Path.Log.track(
                self.name,
                self.deleteOnReject,
                FreeCAD.ActiveDocument.getObject(self.name),
            )
        self.cleanup(resetEdit)
        return True

    def cleanup(self, resetEdit):
        Path.Log.track()
        FreeCADGui.Control.closeDialog()
        if resetEdit:
            FreeCADGui.ActiveDocument.resetEdit()
        FreeCAD.ActiveDocument.recompute()

    def updateTooltips(self):
        if (
            hasattr(self.obj, "Proxy")
            and hasattr(self.obj.Proxy, "tooltip")
            and self.obj.Proxy.tooltip
        ):
            self.form.postProcessor.setToolTip(self.obj.Proxy.tooltip)
            if hasattr(self.obj.Proxy, "tooltipArgs") and self.obj.Proxy.tooltipArgs:
                self.form.postProcessorArguments.setToolTip(self.obj.Proxy.tooltipArgs)
            else:
                self.form.postProcessorArguments.setToolTip(self.postProcessorArgsDefaultTooltip)
        else:
            self.form.postProcessor.setToolTip(self.postProcessorDefaultTooltip)
            self.form.postProcessorArguments.setToolTip(self.postProcessorArgsDefaultTooltip)

    def getFields(self):
        """sets properties in the object to match the form"""
        if self.obj:
            self.obj.PostProcessor = str(self.form.postProcessor.currentText())
            self.obj.PostProcessorArgs = str(self.form.postProcessorArguments.displayText())
            self.obj.PostProcessorOutputFile = str(self.form.postProcessorOutputFile.text())

            self.obj.Label = str(self.form.jobLabel.text())
            self.obj.Description = str(self.form.jobDescription.toPlainText())

            # assign top level of operations list
            objs = []
            for i in range(self.form.operationsList.topLevelItemCount()):
                obj = self.form.operationsList.invisibleRootItem().child(i).data(self.DataObject, 0)
                objs.append(obj)
            self.obj.Operations.Group = objs

            # assign sub groups of operations list
            for name, item in self.groups.items():
                objs = []
                for i in range(item.childCount()):
                    obj = item.child(i).data(self.DataObject, 0)
                    objs.append(obj)
                group = obj.Document.getObject(name)
                group.Group = objs

            try:
                self.obj.SplitOutput = self.form.splitOutput.isChecked()
                self.obj.OrderOutputBy = str(self.form.orderBy.currentData())

                flist = []
                for i in range(self.form.wcslist.count()):
                    if self.form.wcslist.item(i).checkState() == QtCore.Qt.CheckState.Checked:
                        flist.append(self.form.wcslist.item(i).text())
                self.obj.Fixtures = flist
            except Exception as e:
                Path.Log.debug(e)
                FreeCAD.Console.PrintWarning(
                    "The Job was created without fixture support.  Please delete and recreate the job\r\n"
                )

            self.updateTooltips()
            self.stockEdit.getFields(self.obj)

            self.obj.Proxy.execute(self.obj)

        self.setupGlobal.getFields()
        self.setupOps.getFields()

    def selectComboBoxText(self, widget, text):
        """selectInComboBox(name, combo) ...
        helper function to select a specific value in a combo box."""
        index = widget.currentIndex()  # Save initial index

        # Search using currentData and return if found
        newindex = widget.findData(text)
        if newindex >= 0:

            widget.blockSignals(True)
            widget.setCurrentIndex(newindex)
            widget.blockSignals(False)
            return

        # if not found, search using current text
        newindex = widget.findText(text, QtCore.Qt.MatchFixedString)
        if newindex >= 0:
            widget.blockSignals(True)
            widget.setCurrentIndex(newindex)
            widget.blockSignals(False)
            return

        widget.blockSignals(True)
        widget.setCurrentIndex(index)
        widget.blockSignals(False)
        return

    def updateToolController(self):
        tcRow = self.form.toolControllerList.currentRow()
        tcCol = self.form.toolControllerList.currentColumn()

        self.form.toolControllerList.blockSignals(True)
        self.form.toolControllerList.clearContents()
        self.form.toolControllerList.setRowCount(0)

        self.form.activeToolController.blockSignals(True)
        index = self.form.activeToolController.currentIndex()
        select = None if index == -1 else self.form.activeToolController.itemData(index)
        self.form.activeToolController.clear()

        vUnit = FreeCAD.Units.Quantity(1, FreeCAD.Units.Velocity).getUserPreferred()[2]

        for row, tc in enumerate(sorted(self.obj.Tools.Group, key=lambda tc: tc.Label)):
            self.form.activeToolController.addItem(tc.Label, tc)
            if tc == select:
                index = row

            self.form.toolControllerList.insertRow(row)

            item = QtGui.QTableWidgetItem(tc.Label)
            item.setData(self.DataObject, tc)
            item.setData(self.DataProperty, "Label")
            self.form.toolControllerList.setItem(row, 0, item)

            item = QtGui.QTableWidgetItem(f"{tc.ToolNumber}")
            item.setTextAlignment(QtCore.Qt.AlignRight)
            item.setData(self.DataObject, tc)
            item.setData(self.DataProperty, "Number")
            self.form.toolControllerList.setItem(row, 1, item)

            item = QtGui.QTableWidgetItem(f"{tc.HorizFeed.getValueAs(vUnit).Value:g}")
            item.setTextAlignment(QtCore.Qt.AlignRight)
            item.setData(self.DataObject, tc)
            item.setData(self.DataProperty, "HorizFeed")
            self.form.toolControllerList.setItem(row, 2, item)

            item = QtGui.QTableWidgetItem(f"{tc.VertFeed.getValueAs(vUnit).Value:g}")
            item.setTextAlignment(QtCore.Qt.AlignRight)
            item.setData(self.DataObject, tc)
            item.setData(self.DataProperty, "VertFeed")
            self.form.toolControllerList.setItem(row, 3, item)

            item = QtGui.QTableWidgetItem(
                f"{'+' if tc.SpindleDir.casefold() == 'forward' else '-'}{tc.SpindleSpeed:g}"
            )
            item.setTextAlignment(QtCore.Qt.AlignRight)
            item.setData(self.DataObject, tc)
            item.setData(self.DataProperty, "Spindle")
            self.form.toolControllerList.setItem(row, 4, item)

        if index != -1:
            self.form.activeToolController.setCurrentIndex(index)
        if tcRow != -1 and tcCol != -1:
            self.form.toolControllerList.setCurrentCell(tcRow, tcCol)

        self.form.activeToolController.blockSignals(False)
        self.form.toolControllerList.blockSignals(False)

    def getParent(self, obj):
        for candidate in obj.InList:
            if obj in getattr(candidate, "Group", []):
                return candidate.Name

    def setFields(self):
        """sets fields in the form to match the object"""

        self.form.jobLabel.setText(self.obj.Label)
        self.form.jobDescription.setPlainText(self.obj.Description)

        if hasattr(self.obj, "SplitOutput"):
            self.form.splitOutput.setChecked(self.obj.SplitOutput)
        if hasattr(self.obj, "OrderOutputBy"):
            self.selectComboBoxText(self.form.orderBy, self.obj.OrderOutputBy)

        if hasattr(self.obj, "Fixtures"):
            for f in self.obj.Fixtures:
                item = self.form.wcslist.findItems(f, QtCore.Qt.MatchExactly)[0]
                item.setCheckState(QtCore.Qt.Checked)

        self.form.postProcessorOutputFile.setText(self.obj.PostProcessorOutputFile)
        self.selectComboBoxText(self.form.postProcessor, self.obj.PostProcessor)
        self.form.postProcessorArguments.setText(self.obj.PostProcessorArgs)
        # self.obj.Proxy.onChanged(self.obj, "PostProcessor")
        self.updateTooltips()

        col_label = 0
        col_num = 1
        col_tool_number = 2
        col_tc = 3
        col_coolant = 4
        col_time = 5

        tree = self.form.operationsList
        tree.blockSignals(True)
        tree.setTextElideMode(QtCore.Qt.ElideMiddle)
        tree.setWordWrap(False)
        tree.clear()

        self.groups = {}
        index = 1
        for obj in PathUtils.getOperations(self.obj, addGroups=True):
            parentName = self.getParent(obj)
            item = QtGui.QTreeWidgetItem([obj.Label])
            item.setData(self.DataObject, 0, obj)
            item.setText(col_label, obj.Label)
            if isinstance(obj, FreeCAD.DocumentObjectGroup):
                self.groups[obj.Name] = item
            if parentName == self.obj.Operations.Name or not parentName:
                tree.addTopLevelItem(item)
            else:
                parentItem = self.groups.get(parentName)
                parentItem.addChild(item)
                parentItem.setExpanded(True)

            if hasattr(obj, "Path"):
                item.setText(col_num, str(index))
                if tc := PathUtil.toolControllerForOp(obj):
                    tcLabel = tc.Label
                    toolNumber = str(tc.ToolNumber)
                else:
                    tcLabel = "???"
                    toolNumber = ""
                item.setText(col_tool_number, toolNumber)
                item.setTextAlignment(col_tool_number, QtCore.Qt.AlignCenter)
                item.setText(col_tc, tcLabel)
                coolant = PathUtil.coolantModeForOp(obj)
                coolantString = coolant if coolant != "None" else ""
                item.setText(col_coolant, coolantString)
                item.setText(col_time, getattr(obj, "CycleTime", ""))
                index += 1

        for column in range(tree.columnCount()):
            tree.resizeColumnToContents(column)

        tree.resizeColumnToContents(0)
        tree.blockSignals(False)

        self.form.jobModel.clear()
        for name, count in Counter(
            [self.obj.Proxy.baseObject(self.obj, o).Label for o in self.obj.Model.Group]
        ).items():
            if count == 1:
                self.form.jobModel.addItem(name)
            else:
                self.form.jobModel.addItem(f"{name} ({count})")

        self.updateToolController()
        self.stockEdit.setFields(self.obj)
        self.setupGlobal.setFields()
        self.setupOps.setFields()
        self.populateMachineCombo()

    def setPostProcessorOutputFile(self):
        from Path.Post.Utils import FilenameGenerator

        generator = FilenameGenerator(job=self.vobj.Object)
        gen_filenames = generator.generate_filenames()
        resolved_path = next(gen_filenames)
        if not os.path.exists(resolved_path) and not os.path.exists(os.path.dirname(resolved_path)):
            resolved_path = os.path.dirname(FreeCAD.activeDocument().FileName)
        filename = QtGui.QFileDialog.getSaveFileName(
            self.form,
            translate("CAM_Job", "Select Output File"),
            resolved_path,
            translate("CAM_Job", "All Files (*)"),
        )
        if filename and filename[0]:
            msgBox = QtGui.QMessageBox()
            msgBox.setWindowTitle("Warning")
            msgBox.setText("<p align='center'>This will replace filename template</p>")
            msgBox.setInformativeText("<p align='center'>Are you sure?</p>")
            msgBox.findChild(QtGui.QGridLayout).setColumnMinimumWidth(1, 250)
            btn1 = msgBox.addButton("Ok", QtGui.QMessageBox.ButtonRole.YesRole)
            _ = msgBox.addButton("Cancel", QtGui.QMessageBox.ButtonRole.RejectRole)
            msgBox.exec()
            if msgBox.clickedButton() == btn1:
                self.obj.PostProcessorOutputFile = str(filename[0])
                self.setFields()

    def operationSelect(self):
        tree = self.form.operationsList
        if tree.selectedItems():
            self.form.operationModify.setEnabled(True)
            self.form.operationMove.setEnabled(True)
            selected_item = tree.currentItem()
            if selected_item:
                if selected_item.parent() is None:  # Top-level item
                    i = tree.indexOfTopLevelItem(selected_item)
                    maxi = tree.topLevelItemCount() - 1
                else:
                    i = selected_item.parent().indexOfChild(selected_item)
                    maxi = selected_item.parent().childCount() - 1
                self.form.operationUp.setEnabled(i > 0)
                self.form.operationDown.setEnabled(i < maxi)
        else:
            self.form.operationModify.setEnabled(False)
            self.form.operationMove.setEnabled(False)

    def objectDelete(self, widget):
        def delete(obj):
            if getattr(obj.ViewObject, "Proxy", None) and hasattr(obj.ViewObject.Proxy, "onDelete"):
                proceed = obj.ViewObject.Proxy.onDelete(obj.ViewObject, ())
            else:
                proceed = True
            if proceed:
                PathUtil.clearExpressionEngine(obj)
                obj.Document.removeObject(obj.Name)

        for item in widget.selectedItems():
            if isinstance(widget, QtGui.QTreeWidget):  # operationsList
                obj = item.data(self.DataObject, 0)
            else:  # toolControllerList
                obj = item.data(self.DataObject)

            if hasattr(obj, "Group"):
                while PathUtils.getOperations(obj, addGroups=True):
                    delete(PathUtils.getOperations(obj, addGroups=True)[-1])
                obj.Document.removeObject(obj.Name)
            else:
                delete(obj)

        self.setFields()

    def operationDelete(self):
        self.objectDelete(self.form.operationsList)

    def operationMoveUp(self):
        tree = self.form.operationsList
        selected_item = tree.currentItem()
        parent = selected_item.parent()
        if parent is None:  # top-level item
            i = tree.indexOfTopLevelItem(selected_item)
            if i > 0:
                item = tree.takeTopLevelItem(i)
                tree.insertTopLevelItem(i - 1, item)
                tree.setCurrentItem(item)
                self.getFields()
        else:
            i = selected_item.parent().indexOfChild(selected_item)
            if i > 0:
                item = parent.takeChild(i)
                parent.insertChild(i - 1, item)
                tree.setCurrentItem(item)
                self.getFields()

    def operationMoveDown(self):
        tree = self.form.operationsList
        selected_item = tree.currentItem()
        parent = selected_item.parent()
        if parent is None:  # Top-level item
            i = tree.indexOfTopLevelItem(selected_item)
            if i < tree.topLevelItemCount() - 1:
                item = tree.takeTopLevelItem(i)
                tree.insertTopLevelItem(i + 1, item)
                tree.setCurrentItem(item)
                self.getFields()
        else:
            i = selected_item.parent().indexOfChild(selected_item)
            if i < parent.childCount():
                item = parent.takeChild(i)
                parent.insertChild(i + 1, item)
                tree.setCurrentItem(item)
                self.getFields()

    def toolControllerSelect(self):
        def canDeleteTC(tc):
            # if the TC is referenced anywhere but the job we don't want to delete it
            return len(tc.InList) == 1

        # if anything is selected it can be edited
        edit = bool(self.form.toolControllerList.selectedItems())
        self.form.toolControllerEdit.setEnabled(edit)

        # can only delete what is selected
        delete = edit
        # ... but we want to make sure there's at least one TC left
        if len(self.obj.Tools.Group) == len(self.form.toolControllerList.selectedItems()):
            delete = False
        # ... also don't want to delete any TCs that are already used
        if delete:
            for item in self.form.toolControllerList.selectedItems():
                if not canDeleteTC(item.data(self.DataObject)):
                    delete = False
                    break
        self.form.toolControllerDelete.setEnabled(delete)

    def toolControllerEdit(self):
        for item in self.form.toolControllerList.selectedItems():
            tc = item.data(self.DataObject)
            dlg = PathToolControllerGui.DlgToolControllerEdit(tc)
            dlg.exec_()
        self.setFields()
        self.toolControllerSelect()

    def toolControllerAdded(self, job, tc):
        """Refreshes the tool table whenever a controller is added to our job."""
        if job is self.obj:
            self.updateToolController()

    def toolControllerAdd(self):
        # Listen while the dock is open so tools appear in the table as they
        # are added, rather than only once the dock is closed.
        PathJob.Notification.updateTC.connect(self.toolControllerAdded)
        try:
            dock = ToolBitLibraryDock(self.obj)
            dock.open()
        finally:
            PathJob.Notification.updateTC.disconnect(self.toolControllerAdded)
        self.updateToolController()

    def toolControllerDelete(self):
        self.objectDelete(self.form.toolControllerList)

    def toolControllerChanged(self, item):
        tc = item.data(self.DataObject)
        prop = item.data(self.DataProperty)
        if "Label" == prop:
            tc.Label = item.text()
            item.setText(tc.Label)
        elif "Number" == prop:
            try:
                toolNumber = int(item.text())
            except Exception:
                toolNumber = tc.ToolNumber
            if toolNumber != tc.ToolNumber:
                # Two different tools on one number would emit the same tool
                # change for both, so refuse the edit and put the old one back.
                owner = PathToolControllerGui.findConflictingToolController(
                    self.obj.Tools.Group, toolNumber, getattr(tc.Tool, "ToolBitID", None), tc
                )
                if owner is None:
                    tc.ToolNumber = toolNumber
                else:
                    QtGui.QMessageBox.warning(
                        self.form,
                        translate("CAM_Job", "Tool Number In Use"),
                        translate("CAM_Job", "Tool number {} is already used by {}.").format(
                            toolNumber, owner.Label
                        ),
                    )
            item.setText(f"{tc.ToolNumber}")
        elif "Spindle" == prop:
            try:
                speed = float(item.text())
                rot = "Forward"
                if speed < 0:
                    rot = "Reverse"
                    speed = -speed
                tc.SpindleDir = rot
                tc.SpindleSpeed = speed
            except Exception as e:
                Path.Log.debug(e)
            item.setText(
                f"{'+' if tc.SpindleDir.casefold() == 'forward' else '-'}{tc.SpindleSpeed:g}"
            )
        elif "HorizFeed" == prop or "VertFeed" == prop:
            vUnit = FreeCAD.Units.Quantity(1, FreeCAD.Units.Velocity).getUserPreferred()[2]
            try:
                val = FreeCAD.Units.Quantity(item.text())
                if FreeCAD.Units.Velocity == val.Unit:
                    setattr(tc, prop, val)
                elif FreeCAD.Units.Unit() == val.Unit:
                    val = FreeCAD.Units.Quantity(item.text() + vUnit)
                    setattr(tc, prop, val)
            except Exception as e:
                Path.Log.debug(e)
            item.setText(f"{getattr(tc, prop).getValueAs(vUnit).Value:g}")
        else:
            try:
                val = FreeCAD.Units.Quantity(item.text())
                setattr(tc, prop, val)
            except Exception as e:
                Path.Log.debug(e)
            item.setText(f"{getattr(tc, prop).Value:g}")

    def modelSetAxis(self, axis):
        Path.Log.track(axis)

        def alignSel(sel, normal, flip=False):
            Path.Log.track(f"Vector({normal.x:.2f}, {normal.y:.2f}, {normal.z:.2f})", flip)
            v = axis
            if flip:
                v = axis.negative()

            if Path.Geom.pointsCoincide(abs(v), abs(normal)):
                # Selection is already aligned with the axis of rotation leading
                # to a (0,0,0) cross product for rotation.
                # --> Need to flip the object around one of the "other" axis.
                # Simplest way to achieve that is to rotate the coordinate system
                # of the axis and use that to rotate the object.
                r = FreeCAD.Vector(v.y, v.z, v.x)
                a = 180
            else:
                r = v.cross(normal)  # rotation axis
                a = DraftVecUtils.angle(normal, v, r) * 180 / math.pi
            Path.Log.debug(
                f"oh boy: ({v.x:.2f}, {v.y:.2f}, {v.z:.2f}) x ({normal.x:.2f}, {normal.y:.2f}, {normal.z:.2f}) -> ({r.x:.2f}, {r.y:.2f}, {r.z:.2f}) -> {a:.2f}"
            )
            Draft.rotate(sel.Object, a, axis=r)

        selObject = None
        selFeature = None
        with selectionEx() as selection:
            for sel in selection:
                selObject = sel.Object
                for feature in sel.SubElementNames:
                    selFeature = feature
                    Path.Log.track(selObject.Label, feature)
                    sub = sel.Object.Shape.getElement(feature)

                    if "Face" == sub.ShapeType:
                        normal = sub.normalAt(0, 0)
                        if sub.Orientation == "Reversed":
                            normal = FreeCAD.Vector() - normal
                            Path.Log.debug(
                                f"({normal.x:.2f}, {normal.y:.2f}, {normal.z:.2f}) -> reversed ({sub.Orientation})"
                            )
                        else:
                            Path.Log.debug(
                                f"({normal.x:.2f}, {normal.y:.2f}, {normal.z:.2f}) -> forward  ({sub.Orientation})"
                            )

                        if Path.Geom.pointsCoincide(axis, normal):
                            alignSel(sel, normal, True)
                        elif Path.Geom.pointsCoincide(axis, FreeCAD.Vector() - normal):
                            alignSel(sel, FreeCAD.Vector() - normal, True)
                        else:
                            alignSel(sel, normal)

                    elif "Edge" == sub.ShapeType:
                        normal = (sub.Vertexes[1].Point - sub.Vertexes[0].Point).normalize()
                        if Path.Geom.pointsCoincide(axis, normal) or Path.Geom.pointsCoincide(
                            axis, FreeCAD.Vector() - normal
                        ):
                            # Don't really know the orientation of an edge, so let's just flip the object
                            # and if the user doesn't like it they can flip again
                            alignSel(sel, normal, True)
                        else:
                            alignSel(sel, normal)

                    else:
                        Path.Log.track(sub.ShapeType)

        if selObject and selFeature:
            FreeCADGui.Selection.clearSelection()
            FreeCADGui.Selection.addSelection(selObject, selFeature)

    def restoreSelection(self, selection):
        FreeCADGui.Selection.clearSelection()
        for sel in selection:
            FreeCADGui.Selection.addSelection(sel.Object, sel.SubElementNames)

    def modelSet0(self, axis):
        Path.Log.track(axis)
        with selectionEx() as selection:
            for sel in selection:
                selObject = sel.Object
                Path.Log.track(selObject.Label)
                for name in sel.SubElementNames:
                    Path.Log.track(selObject.Label, name)
                    feature = selObject.Shape.getElement(name)
                    bb = feature.BoundBox
                    offset = FreeCAD.Vector(axis.x * bb.XMax, axis.y * bb.YMax, axis.z * bb.ZMax)
                    Path.Log.track(feature.BoundBox.ZMax, offset)
                    if self.form.linkStockAndModel.isChecked():
                        # the whole setup: nothing moves, the Job's zero is set on that axis
                        self.setZero(
                            -offset.x if axis.x else None,
                            -offset.y if axis.y else None,
                            -offset.z if axis.z else None,
                        )
                        continue
                    # the object alone: that side is put on the Job's zero, as Move to origin does
                    zero = PathWorkplane.zeroPlacement(self.obj).Base
                    offset += FreeCAD.Vector(
                        zero.x if axis.x else 0, zero.y if axis.y else 0, zero.z if axis.z else 0
                    )
                    p = selObject.Placement
                    p.move(offset)
                    selObject.Placement = p

    def modelMove(self, axis):
        scale = self.form.modelMoveValue.property("rawValue")
        with selectionEx() as selection:
            for sel in selection:
                offset = axis * scale
                Draft.move(sel.Object, offset)

    def modelRotateAxis(self):
        """Returns the unit vector of the rotation axis selected in the axis combo."""
        axes = [
            FreeCAD.Vector(1, 0, 0),
            FreeCAD.Vector(0, 1, 0),
            FreeCAD.Vector(0, 0, 1),
        ]
        index = self.form.modelRotateAxis.currentIndex()
        if index < 0 or index >= len(axes):
            index = 2  # default to Z
        return axes[index]

    def modelRotate(self, direction):
        axis = self.modelRotateAxis() * direction
        angle = self.form.modelRotateValue.value()
        with selectionEx() as selection:
            if self.form.modelRotateCompound.isChecked() and len(selection) > 1:
                bb = PathStock.shapeBoundBox([sel.Object for sel in selection])
                for sel in selection:
                    Draft.rotate(sel.Object, angle, bb.Center, axis)
            else:
                for sel in selection:
                    Draft.rotate(sel.Object, angle, sel.Object.Shape.BoundBox.Center, axis)

    def populateMachineCombo(self):
        """Populate jobMachine combo from MachineFactory and select current Job.Machine."""
        combo = self.form.jobMachine
        combo.blockSignals(True)
        combo.clear()
        combo.addItem(translate("CAM_Post", "(Legacy post-processor)"), "")
        try:
            entries = MachineFactory.list_configuration_files()
        except Exception as e:
            Path.Log.warning(f"Failed to list machines: {e}")
            entries = []
        for display, filename in entries:
            combo.addItem(display, filename)
        current = getattr(self.obj, "Machine", "") or ""
        idx = combo.findText(current) if current else -1
        idx = max(0, idx)
        combo.setCurrentIndex(idx)
        combo.blockSignals(False)
        self.updatePostProcessorVisibility()

    def machineSelected(self):
        """Return True when a machine configuration (not legacy post) is selected."""
        return bool(self.form.jobMachine.currentData())

    def updatePostProcessorVisibility(self):
        """Show the post processor / arguments rows only when no machine is selected.
        A machine configuration carries its own post processor settings."""
        noMachine = not self.machineSelected()
        for widget in (
            self.form.label_10,
            self.form.postProcessor,
            self.form.label_11,
            self.form.postProcessorArguments,
        ):
            widget.setVisible(noMachine)

    def machineChanged(self):
        """Write the selected machine name back to Job.Machine."""
        self.updatePostProcessorVisibility()
        if not hasattr(self.obj, "Machine"):
            return
        self.obj.Machine = self.form.jobMachine.currentText() if self.machineSelected() else ""

    def newMachine(self):
        """Open the Machine Editor to create a new machine, then refresh the combo."""
        try:
            editor = MachineEditorDialog()
            if editor.exec_() == QtWidgets.QDialog.Accepted:
                new_filename = getattr(editor, "filename", None)
                self.populateMachineCombo()
                if new_filename:
                    idx = self.form.jobMachine.findData(new_filename)
                    if idx >= 0:
                        self.form.jobMachine.setCurrentIndex(idx)
        except Exception as e:
            Path.Log.error(f"Failed to open Machine Editor: {e}")

    def togglePickTarget(self, modelTarget):
        """Set whether origin/axis picks target the Model or the Stock.
        When modelTarget is True: model selectable, stock non-selectable.
        When modelTarget is False: stock selectable, model non-selectable."""
        stock = self.obj.Stock
        if stock and stock.ViewObject:
            stock.ViewObject.Selectable = not modelTarget
            stock.ViewObject.Transparency = 95 if modelTarget else 85
        for base in self.obj.Model.Group:
            if base and base.ViewObject:
                base.ViewObject.Selectable = modelTarget
                # base.ViewObject.Transparency = 0 if modelTarget else 95
        self.form.pickTargetModel.setChecked(modelTarget)
        self.form.pickTargetStock.setChecked(not modelTarget)
        # Apply explicit highlight so the active button is visible regardless of theme.
        pal = self.form.pickTargetModel.palette()
        hl_color = pal.highlight().color().name()
        hl_text = pal.highlightedText().color().name()
        active_style = f"background-color: {hl_color}; color: {hl_text};"
        self.form.pickTargetModel.setStyleSheet(active_style if modelTarget else "")
        self.form.pickTargetStock.setStyleSheet("" if modelTarget else active_style)

    def keepingPoints(self, action):
        """keepingPoints(action) ... action wrapped so that what is placed on the model goes with
        it when action changes the Job's origin or moves the model.

        Work planes set where they are and the shapes operations are made from, text and
        sketches, not attached to the model, are moved as the model was. Anything the action
        moved itself is left as it put it. The stock is left to the action, so the model can
        move inside it.

        The operations' points, such as their start points, stay where they are on the model,
        and the heights typed in for them go up and down with it. Only when the models moved as
        one: an operation is not told which model it is on, so when they move apart the points
        and heights are left alone and a warning says so."""

        def run(*args):
            if getattr(self, "_keepingPoints", False):
                return action(*args)
            models = list(self.obj.Model.Group)
            before = [FreeCAD.Placement(m.Placement) for m in models]
            carried = PathJob.objectsInModelFrame(self.obj)
            carried = [(o, FreeCAD.Placement(o.Placement)) for o in carried]
            self._keepingPoints = True
            try:
                result = action(*args)
            finally:
                self._keepingPoints = False
            moves = [
                model.Placement.multiply(placement.inverse())
                for model, placement in zip(models, before)
                if not model.Placement.isSame(placement, 1e-9)
            ]
            if not moves:
                return result
            move = moves[0]
            # what went with the model: nothing measured in a work plane among them has moved
            withModel = []
            for obj, placement in carried:
                if obj.Placement.isSame(placement, 1e-9):
                    obj.Placement = move.multiply(placement)
                if obj.Placement.isSame(move.multiply(placement), 1e-9):
                    withModel.append(obj)
            if len(moves) < len(models) or any(not m.isSame(move, 1e-9) for m in moves[1:]):
                Path.Log.warning(
                    translate(
                        "CAM_Job",
                        "The models did not move together, so the operations' points and "
                        "heights were left where they were. Check them.",
                    )
                )
                PathJob.touchOperations(self.obj)
                return result
            PathJob.carryOperationPoints(self.obj, move, withModel)
            PathJob.carryOperationHeights(self.obj, move, withModel)
            return result

        return run

    def setZero(self, x=None, y=None, z=None):
        """Put the Job's zero at x, y, z in the document; an axis given as None keeps where the
        zero is on it. Nothing else moves."""
        zero = PathWorkplane.setupZero(self.obj)
        placement = FreeCAD.Placement(zero.Placement)
        base = placement.Base
        placement.Base = FreeCAD.Vector(
            base.x if x is None else x,
            base.y if y is None else y,
            base.z if z is None else z,
        )
        if not placement.isSame(zero.Placement, 1e-9):
            move = placement.inverse().multiply(zero.Placement)
            zero.Placement = placement
            PathJob.carryOperationsToZero(self.obj, move)
            PathWorkplane.showFromZero(self.obj)

    def pickedPoint(self):
        """Return the point picked for the origin, in the document; None if none is picked."""
        for sel in FreeCADGui.Selection.getSelectionEx():
            for feature in sel.SubElementNames:
                point = self.datumPoint(sel.Object.Shape.getElement(feature))
                if point is not None:
                    return point
        return None

    def alignSetOrigin(self):
        """Put the Job's zero on the point picked. The model, the stock and the workholding stay
        where they are on the table: only what the program is measured from changes."""
        point = self.pickedPoint()
        if point is None:
            return
        self.setZero(point.x, point.y, point.z)
        FreeCADGui.Selection.clearSelection()

    def alignMoveToOrigin(self):
        """Move the picked object so the point picked on it lands on the Job's zero, which
        the program is measured from."""
        point = self.pickedPoint()
        if point is None:
            return
        # the button is on for a single pick only
        sel = FreeCADGui.Selection.getSelectionEx()[0]
        Draft.move(sel.Object, PathWorkplane.zeroPlacement(self.obj).Base - point)
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(sel.Object, sel.SubElementNames[0])

    def updateStockEditor(self, index, force=False):
        def setupFromBaseEdit():
            Path.Log.track(index, force)
            if force or not self.stockFromBase:
                self.stockFromBase = StockFromBaseBoundBoxEdit(self.obj, self.form, force)
            self.stockEdit = self.stockFromBase

        def setupCreateBoxEdit():
            Path.Log.track(index, force)
            if force or not self.stockCreateBox:
                self.stockCreateBox = StockCreateBoxEdit(self.obj, self.form, force)
            self.stockEdit = self.stockCreateBox

        def setupCreateCylinderEdit():
            Path.Log.track(index, force)
            if force or not self.stockCreateCylinder:
                self.stockCreateCylinder = StockCreateCylinderEdit(self.obj, self.form, force)
            self.stockEdit = self.stockCreateCylinder

        def setupFromExisting():
            Path.Log.track(index, force)
            if force or not self.stockFromExisting:
                self.stockFromExisting = StockFromExistingEdit(self.obj, self.form, force)
            if self.stockFromExisting.candidates(self.obj):
                self.stockEdit = self.stockFromExisting
                return True
            return False

        if index == -1:
            if self.obj.Stock is None or StockFromBaseBoundBoxEdit.IsStock(self.obj):
                setupFromBaseEdit()
            elif StockCreateBoxEdit.IsStock(self.obj):
                setupCreateBoxEdit()
            elif StockCreateCylinderEdit.IsStock(self.obj):
                setupCreateCylinderEdit()
            elif StockFromExistingEdit.IsStock(self.obj):
                setupFromExisting()
            else:
                Path.Log.error(
                    translate("CAM_Job", "Unsupported stock object %s") % self.obj.Stock.Label
                )
        else:
            if index == StockFromBaseBoundBoxEdit.Index:
                setupFromBaseEdit()
            elif index == StockCreateBoxEdit.Index:
                setupCreateBoxEdit()
            elif index == StockCreateCylinderEdit.Index:
                setupCreateCylinderEdit()
            elif index == StockFromExistingEdit.Index:
                if not setupFromExisting():
                    setupFromBaseEdit()
                    index = -1
            else:
                Path.Log.error(
                    translate("CAM_Job", "Unsupported stock type %s (%d)")
                    % (self.form.stock.currentText(), index)
                )
        self.stockEdit.activate(self.obj, index == -1)

    def refreshStock(self):
        self.updateStockEditor(self.form.stock.currentIndex(), True)
        self.togglePickTarget(self.form.pickTargetModel.isChecked())

    def alignCenterInStock(self):
        bbs = self.obj.Stock.Shape.BoundBox
        for sel in FreeCADGui.Selection.getSelectionEx():
            bbb = sel.Object.Shape.BoundBox
            by = bbs.Center - bbb.Center
            Draft.move(sel.Object, by)

    def alignCenterInStockXY(self):
        bbs = self.obj.Stock.Shape.BoundBox
        for sel in FreeCADGui.Selection.getSelectionEx():
            bbb = sel.Object.Shape.BoundBox
            by = bbs.Center - bbb.Center
            by.z = 0
            Draft.move(sel.Object, by)

    def isValidDatumSelection(self, sel):
        return sel.ShapeType in ("Vertex", "Edge", "Face")

    def datumPoint(self, sub):
        """Return the point a picked vertex, edge or face stands for: the vertex, a circle's
        center or an edge's middle, a face's center; None for anything else."""
        if "Vertex" == sub.ShapeType:
            return sub.Point
        if "Edge" == sub.ShapeType:
            if isinstance(sub.Curve, Part.Circle):
                return sub.Curve.Location
            return sub.valueAt((sub.FirstParameter + sub.LastParameter) / 2)
        if "Face" == sub.ShapeType:
            return sub.BoundBox.Center
        return None

    def isValidAxisSelection(self, sel):
        if sel.ShapeType in ("Vertex", "Edge", "Face"):
            if hasattr(sel, "Curve") and isinstance(sel.Curve, Part.Circle):
                return False
            return not (hasattr(sel, "Surface") and sel.Surface.curvature(0, 0, "Max") != 0)

        # no valid selection
        return False

    def updateSelection(self):
        # Remove Job object if present in Selection: source of phantom paths
        if self.obj in FreeCADGui.Selection.getSelection():
            FreeCADGui.Selection.removeSelection(self.obj)

        sel = FreeCADGui.Selection.getSelectionEx()

        self.form.setOrigin.setEnabled(False)
        self.form.moveToOrigin.setEnabled(False)
        self.form.modelSetXAxis.setEnabled(False)
        self.form.modelSetYAxis.setEnabled(False)
        self.form.modelSetZAxis.setEnabled(False)

        if len(sel) == 1 and len(sel[0].SubObjects) == 1:
            subObj = sel[0].SubObjects[0]
            if self.isValidDatumSelection(subObj):
                self.form.setOrigin.setEnabled(True)
                self.form.moveToOrigin.setEnabled(True)
            if self.isValidAxisSelection(subObj):
                self.form.modelSetXAxis.setEnabled(True)
                self.form.modelSetYAxis.setEnabled(True)
                self.form.modelSetZAxis.setEnabled(True)

        if len(sel) == 0 or self.obj.Stock in [s.Object for s in sel]:
            self.form.centerInStock.setEnabled(False)
            self.form.centerInStockXY.setEnabled(False)
        else:
            self.form.centerInStock.setEnabled(True)
            self.form.centerInStockXY.setEnabled(True)

        if len(sel) > 0:
            self.form.modelSetX0.setEnabled(True)
            self.form.modelSetY0.setEnabled(True)
            self.form.modelSetZ0.setEnabled(True)
            self.form.modelMoveGroup.setEnabled(True)
            # self.form.modelRotateGroup.setEnabled(True)
            # Compound only has an effect with multiple objects selected, but keep it
            # clickable so the setting can be made before the selection is complete.
            self.form.modelRotateCompound.setEnabled(True)
        else:
            self.form.modelSetX0.setEnabled(False)
            self.form.modelSetY0.setEnabled(False)
            self.form.modelSetZ0.setEnabled(False)
            self.form.modelMoveGroup.setEnabled(False)
            # self.form.modelRotateGroup.setEnabled(False)

    def jobModelEdit(self):
        dialog = PathJobDlg.JobCreate()
        dialog.setupTitle(translate("CAM_Job", "Model Selection"))
        dialog.setupModel(self.obj)
        if dialog.exec_() == 1:
            models = dialog.getModels()
            if models:
                obj = self.obj
                proxy = obj.Proxy

                want = Counter(models)
                have = Counter([proxy.baseObject(obj, o) for o in obj.Model.Group])

                obsolete = have - want
                additions = want - have

                # first remove all obsolete base models
                for model, count in obsolete.items():
                    for i in range(count):
                        # it seems natural to remove the last of all the base objects for a given model
                        base = [b for b in obj.Model.Group if proxy.baseObject(obj, b) == model][-1]
                        if not self.confirmModelRemoval(model, base):
                            continue
                        self.vproxy.forgetBaseVisibility(obj, base)
                        self.obj.Proxy.removeBase(obj, base, True)
                # do not access any of the retired objects after this point, they don't exist anymore

                # then add all rookie base models, taking up what linked them when taken out
                for model, count in additions.items():
                    for i in range(count):
                        base = proxy.addModel(obj, model)
                        self.vproxy.rememberBaseVisibility(obj, base)

                # refresh the view
                if obsolete or additions:
                    self.setFields()
                else:
                    Path.Log.track("no changes to model")

    def confirmModelRemoval(self, model, base):
        """confirmModelRemoval(model, base) ... whether to take model out of the Job, asked when
        operations or work planes are made from it: their links to it go with it, taken up again
        if it is added back."""
        records = self.obj.Proxy.modelLinks(self.obj, base)
        if not records:
            return True
        doc = self.obj.Document
        names = {r["obj"] for r in records}
        objs = [doc.getObject(n) for n in names]
        planes = sum(1 for o in objs if o and o.TypeId == "Part::LocalCoordinateSystem")
        ops = sum(1 for o in objs if o and hasattr(o, "Path"))
        others = len(objs) - planes - ops
        message = translate(
            "CAM_Job",
            "Taking {model} out of the Job unlinks what is made from it: the base geometry of {ops} "
            "operations, the attachments of {planes} work planes and {others} other links. They are "
            "linked again if {model} is added back to this Job.\n\nTake it out?",
        ).format(model=model.Label, ops=ops, planes=planes, others=others)
        answer = QtGui.QMessageBox.question(
            self.form,
            translate("CAM_Job", "Take the model out"),
            message,
            QtGui.QMessageBox.Yes | QtGui.QMessageBox.No,
            QtGui.QMessageBox.No,
        )
        return answer == QtGui.QMessageBox.Yes

    def tabPageChanged(self, index):
        if index == 0:
            self.getFields()
            self.setupGlobal.accept()
            self.setupOps.accept()
            self.obj.Document.recompute()

    def setupUi(self, activate):
        self.setupGlobal.setupUi()
        try:
            self.setupOps.setupUi()
        except Exception as ee:
            Path.Log.error(str(ee))
        self.updateStockEditor(-1, False)
        self.setFields()
        FreeCADGui.Selection.clearSelection()

        # Info
        self.form.jobLabel.editingFinished.connect(self.getFields)
        self.form.jobModelEdit.clicked.connect(self.jobModelEdit)

        # Machine
        self.form.jobMachine.currentIndexChanged.connect(self.machineChanged)
        self.form.jobMachineNew.clicked.connect(self.newMachine)

        # Post Processor
        self.form.postProcessor.currentIndexChanged.connect(self.getFields)
        self.form.postProcessorArguments.editingFinished.connect(self.getFields)
        self.form.postProcessorOutputFile.editingFinished.connect(self.getFields)
        self.form.postProcessorSetOutputFile.clicked.connect(self.setPostProcessorOutputFile)

        # Workplan
        self.form.operationsList.itemSelectionChanged.connect(self.operationSelect)
        self.form.operationsList.itemChanged.connect(self.getFields)
        self.form.operationDelete.clicked.connect(self.operationDelete)
        self.form.operationUp.clicked.connect(self.operationMoveUp)
        self.form.operationDown.clicked.connect(self.operationMoveDown)

        self.form.operationEdit.hide()  # not supported yet
        self.form.activeToolGroup.hide()  # not supported yet

        # Tool controller
        self.form.toolControllerList.itemSelectionChanged.connect(self.toolControllerSelect)
        self.form.toolControllerList.itemChanged.connect(self.toolControllerChanged)
        self.form.toolControllerEdit.clicked.connect(self.toolControllerEdit)
        self.form.toolControllerDelete.clicked.connect(self.toolControllerDelete)
        self.form.toolControllerAdd.clicked.connect(self.toolControllerAdd)

        self.operationSelect()
        self.toolControllerSelect()

        # Stock, Orientation and Alignment
        self.form.btnMaterial.clicked.connect(self.assignMaterial)
        self.updateMaterialLabel()
        # what changes the origin or moves the model keeps the operations' points where they
        # are on the model
        for name in (
            "alignCenterInStock",
            "alignCenterInStockXY",
            "modelSetAxis",
            "modelSet0",
            "modelMove",
            "modelRotate",
            "alignMoveToOrigin",
        ):
            setattr(self, name, self.keepingPoints(getattr(self, name)))
        self.form.centerInStock.clicked.connect(self.alignCenterInStock)
        self.form.centerInStockXY.clicked.connect(self.alignCenterInStockXY)

        self.form.stock.currentIndexChanged.connect(self.updateStockEditor)
        self.form.refreshStock.clicked.connect(self.refreshStock)

        self.form.modelSetXAxis.clicked.connect(lambda: self.modelSetAxis(FreeCAD.Vector(1, 0, 0)))
        self.form.modelSetYAxis.clicked.connect(lambda: self.modelSetAxis(FreeCAD.Vector(0, 1, 0)))
        self.form.modelSetZAxis.clicked.connect(lambda: self.modelSetAxis(FreeCAD.Vector(0, 0, 1)))
        self.form.modelSetX0.clicked.connect(lambda: self.modelSet0(FreeCAD.Vector(-1, 0, 0)))
        self.form.modelSetY0.clicked.connect(lambda: self.modelSet0(FreeCAD.Vector(0, -1, 0)))
        self.form.modelSetZ0.clicked.connect(lambda: self.modelSet0(FreeCAD.Vector(0, 0, -1)))

        self.form.setOrigin.clicked.connect(self.alignSetOrigin)
        self.form.moveToOrigin.clicked.connect(self.alignMoveToOrigin)
        self.form.pickTargetModel.clicked.connect(lambda: self.togglePickTarget(True))
        self.form.pickTargetStock.clicked.connect(lambda: self.togglePickTarget(False))
        self.togglePickTarget(True)  # default: Model

        _moveUnit = FreeCAD.Units.Quantity(1, FreeCAD.Units.Length).getUserPreferred()[2]
        if _moveUnit in ("in", '"'):
            self.form.modelMoveValue.setProperty("unit", "in")
            self.form.modelMoveValue.setProperty("rawValue", 2.54)  # 0.100"
        else:
            self.form.modelMoveValue.setProperty("unit", "mm")
            self.form.modelMoveValue.setProperty("rawValue", 1.0)

        # self.form.modelMoveLeftUp.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(-1, 1, 0)))
        self.form.modelMoveLeft.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(-1, 0, 0)))
        # self.form.modelMoveLeftDown.clicked.connect(
        #    lambda: self.modelMove(FreeCAD.Vector(-1, -1, 0))
        # )

        self.form.modelMoveUp.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(0, 1, 0)))
        self.form.modelMoveDown.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(0, -1, 0)))

        self.form.modelMoveZUp.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(0, 0, 1)))
        self.form.modelMoveRight.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(1, 0, 0)))
        self.form.modelMoveZDown.clicked.connect(lambda: self.modelMove(FreeCAD.Vector(0, 0, -1)))

        self.form.modelRotateAxis.setCurrentIndex(2)  # default: Z
        self.form.modelRotateAxis.currentIndexChanged.connect(self._updateRotateIcons)
        self._updateRotateIcons()
        self.form.modelRotateLeft.clicked.connect(lambda: self.modelRotate(1))
        self.form.modelRotateRight.clicked.connect(lambda: self.modelRotate(-1))

        self.updateSelection()

        # set active page
        if activate in ("Layout", "Stock"):
            self.form.setCurrentIndex(0)
        if activate in ("General", "Model"):
            self.form.setCurrentIndex(1)
        if activate in ("Output", "Post Processor"):
            self.form.setCurrentIndex(2)
        if activate in ("Tools", "Tool Controller"):
            self.form.setCurrentIndex(3)
        if activate in ("Workplan", "Operations"):
            self.form.setCurrentIndex(4)

        self.form.currentChanged.connect(self.tabPageChanged)

        self._applyButtonIcons()

    def _updateRotateIcons(self):
        """Color the rotate arrows to match the axis selected in the axis combo."""
        axis = ["x", "y", "z"][max(0, min(2, self.form.modelRotateAxis.currentIndex()))]
        self.form.modelRotateLeft.setIcon(QtGui.QIcon(f":/icons/arrow-ccw-{axis}.svg"))
        self.form.modelRotateRight.setIcon(QtGui.QIcon(f":/icons/arrow-cw-{axis}.svg"))

    def _applyButtonIcons(self):
        """Set button icons with original SVG colors, adapting monochrome icons to the
        current theme (white on dark, black on light).  The XYZ axis buttons always
        keep their fixed Red / Green / Blue stroke colors."""

        is_dark = PathGuiTheme.is_dark_theme()

        def _adaptive_icon(resource_path, size=16):
            """Load a monochrome SVG icon (#111111 stroke/fill) and invert to white
            when running under a dark theme. Also sets a proper disabled pixmap for button tinting.
            """

            from PySide import QtSvg

            f = QtCore.QFile(resource_path)
            if not f.open(QtCore.QFile.ReadOnly):
                return QtGui.QIcon(resource_path)
            content = bytes(f.readAll())
            f.close()

            if is_dark:
                # #d33d3d is a placehole color to avoid #111111 -> #ffffff replacement affecting the original black strokes in the SVG
                content = content.replace(b"#111111", b"#d33d3d")
                content = content.replace(b"#ffffff", b"#111111")
                content = content.replace(b"#d33d3d", b"#ffffff")

            ba = QtCore.QByteArray(content)
            renderer = QtSvg.QSvgRenderer(ba)
            pixmap = QtGui.QPixmap(size, size)
            pixmap.fill(QtCore.Qt.transparent)
            painter = QtGui.QPainter(pixmap)
            renderer.render(painter)
            painter.end()

            icon = QtGui.QIcon(pixmap)
            # Disabled pixmap: faded version of the already-correct color
            disabled_pixmap = pixmap.copy()
            painter = QtGui.QPainter(disabled_pixmap)
            painter.setCompositionMode(QtGui.QPainter.CompositionMode_DestinationIn)
            painter.fillRect(disabled_pixmap.rect(), QtGui.QColor(0, 0, 0, 100))
            painter.end()
            icon.addPixmap(disabled_pixmap, QtGui.QIcon.Disabled, QtGui.QIcon.Off)
            return icon

        # Monochrome (theme-adaptive) icons
        self.form.moveToOrigin.setIcon(_adaptive_icon(":/icons/move-to-origin.svg"))
        self.form.setOrigin.setIcon(_adaptive_icon(":/icons/set-origin.svg"))
        self.form.pickTargetModel.setIcon(_adaptive_icon(":/icons/model.svg"))
        self.form.pickTargetStock.setIcon(_adaptive_icon(":/icons/stock.svg"))
        self.form.centerInStock.setIcon(_adaptive_icon(":/icons/center-in-stock.svg"))
        self.form.centerInStockXY.setIcon(_adaptive_icon(":/icons/xy-in-stock.svg"))

    def open(self):
        FreeCADGui.Selection.addObserver(self)

    def _jobIntegrityCheck(self):
        """_jobIntegrityCheck() ... Check Job object for existence of Model and Tools
        If either Model or Tools is empty, change GUI tab, issue appropriate warning,
        and offer chance to add appropriate item."""

        def _displayWarningWindow(msg):
            """Display window with warning message and Add action button.
            Return action state."""
            txtHeader = translate("CAM_Job", "Warning")
            txtPleaseAddOne = translate("CAM_Job", "Add one.")
            txtOk = translate("CAM_Job", "Ok")
            txtAdd = translate("CAM_Job", "Add")

            msgbox = QtGui.QMessageBox(
                QtGui.QMessageBox.Warning, txtHeader, msg + " " + txtPleaseAddOne
            )
            msgbox.addButton(txtOk, QtGui.QMessageBox.AcceptRole)  # Add 'Ok' button
            msgbox.addButton(txtAdd, QtGui.QMessageBox.ActionRole)  # Add 'Add' button
            return msgbox.exec_()

        # Check if at least on base model is present
        if len(self.obj.Model.Group) == 0:
            self.form.setCurrentIndex(1)  # Change tab to General tab
            no_model_txt = translate("CAM_Job", "This job has no base model.")
            if _displayWarningWindow(no_model_txt) == 1:
                self.jobModelEdit()

        # Check if at least one tool is present
        if len(self.obj.Tools.Group) == 0:
            self.form.setCurrentIndex(3)  # Change tab to Tools tab
            no_tool_txt = translate("CAM_Job", "This job has no tool.")
            if _displayWarningWindow(no_tool_txt) == 1:
                self.toolControllerAdd()

    # SelectionObserver interface
    def addSelection(self, doc, obj, sub, pnt):
        self.updateSelection()

    def removeSelection(self, doc, obj, sub):
        self.updateSelection()

    def setSelection(self, doc):
        self.updateSelection()

    def clearSelection(self, doc):
        self.updateSelection()


def Create(base, template=None, openTaskPanel=True):
    """Create(base, template) ... creates a job instance for the given base object
    using template to configure it."""
    FreeCADGui.addModule("Path.Main.Job")
    FreeCAD.ActiveDocument.openTransaction("Create Job")
    try:
        obj = PathJob.Create("Job", base, template)
        obj.ViewObject.Proxy = ViewProvider(obj.ViewObject)
        obj.ViewObject.addExtension("Gui::ViewProviderGroupExtensionPython")
        FreeCAD.ActiveDocument.commitTransaction()
        obj.Document.recompute()
        if openTaskPanel:
            obj.ViewObject.Proxy.editObject(obj.Stock)
        else:
            obj.ViewObject.Proxy.deleteOnReject = False
        return obj
    except Exception as exc:
        Path.Log.error(exc)
        traceback.print_exc()
        FreeCAD.ActiveDocument.abortTransaction()


# make sure the UI has been initialized
PathGuiInit.Startup()
