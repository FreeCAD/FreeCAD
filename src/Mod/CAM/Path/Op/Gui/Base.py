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

import FreeCAD
import FreeCADGui
import Path
import Path.Base.Gui.GetPoint as PathGetPoint
import Path.Base.Gui.Util as PathGuiUtil
import Path.Base.SetupSheet as PathSetupSheet
import Path.Base.Util as PathUtil
import Path.Dressup.Utils as PathDressupUtils
import Path.Main.Job as PathJob
import Path.Op.Base as PathOp
import Path.Op.Gui.Selection as PathSelection
import Path.Tool.Controller as PathToolController
from Path.Tool.library.ui.dock import ToolBitLibraryDock
from PathScripts import PathUtils
import importlib
from PySide.QtCore import QT_TRANSLATE_NOOP

from PySide import QtCore, QtGui, QtSvg, QtWidgets

__title__ = "CAM Operation UI base classes"
__author__ = "sliptonic (Brad Collette)"
__url__ = "https://www.freecad.org"
__doc__ = "Base classes and framework for CAM operation's UI"

translate = FreeCAD.Qt.translate

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


class ViewProvider:
    """
    Generic view provider for path objects.
    Deducts the icon name from operation name, brings up the TaskPanel
    with pages corresponding to the operation's opFeatures() and forwards
    property change notifications to the page controllers.
    """

    def __init__(self, vobj, resources):
        Path.Log.track()
        self.deleteOnReject = True
        self.OpIcon = f":/icons/{resources.pixmap}.svg"
        self.OpName = resources.name
        self.OpPageModule = resources.opPageClass.__module__
        self.OpPageClass = resources.opPageClass.__name__

        # initialized later
        self.vobj = vobj
        self.Object = None
        self.panel = None
        self._updating_workplane = False  # Guard against recursion
        self._selected = False  # Track selection state

    def attach(self, vobj):
        Path.Log.track()
        self.vobj = vobj
        self.Object = vobj.Object
        self.panel = None

        # Create workplane visualization (coordinate system)
        from pivy import coin

        self.workplane_switch = coin.SoSwitch()
        self.workplane_switch.whichChild = coin.SO_SWITCH_NONE  # Hidden by default

        # Create coordinate system visualization
        self.workplane_sep = coin.SoSeparator()
        self.workplane_transform = coin.SoTransform()

        # Create three axes (X=red, Y=green, Z=blue)
        axis_length = 50.0  # mm

        # X axis (red)
        x_sep = coin.SoSeparator()
        x_mat = coin.SoMaterial()
        x_mat.diffuseColor = (1, 0, 0)
        x_coords = coin.SoCoordinate3()
        x_coords.point.setValues(0, 2, [(0, 0, 0), (axis_length, 0, 0)])
        x_line = coin.SoLineSet()
        x_line.numVertices.setValue(2)
        x_sep.addChild(x_mat)
        x_sep.addChild(x_coords)
        x_sep.addChild(x_line)

        # Y axis (green)
        y_sep = coin.SoSeparator()
        y_mat = coin.SoMaterial()
        y_mat.diffuseColor = (0, 1, 0)
        y_coords = coin.SoCoordinate3()
        y_coords.point.setValues(0, 2, [(0, 0, 0), (0, axis_length, 0)])
        y_line = coin.SoLineSet()
        y_line.numVertices.setValue(2)
        y_sep.addChild(y_mat)
        y_sep.addChild(y_coords)
        y_sep.addChild(y_line)

        # Z axis (blue)
        z_sep = coin.SoSeparator()
        z_mat = coin.SoMaterial()
        z_mat.diffuseColor = (0, 0, 1)
        z_coords = coin.SoCoordinate3()
        z_coords.point.setValues(0, 2, [(0, 0, 0), (0, 0, axis_length)])
        z_line = coin.SoLineSet()
        z_line.numVertices.setValue(2)
        z_sep.addChild(z_mat)
        z_sep.addChild(z_coords)
        z_sep.addChild(z_line)

        # Assemble the coordinate system
        self.workplane_sep.addChild(self.workplane_transform)
        self.workplane_sep.addChild(x_sep)
        self.workplane_sep.addChild(y_sep)
        self.workplane_sep.addChild(z_sep)

        self.workplane_switch.addChild(self.workplane_sep)

        # Add to the scene graph via RootNode (not addDisplayMode)
        vobj.RootNode.addChild(self.workplane_switch)

        # Update the visualization
        self.updateWorkplaneVisualization()

    def isSelected(self):
        """Check if this operation is currently selected."""
        return getattr(self, "_selected", False)

    def updateWorkplaneVisualization(self):
        """Update the workplane coordinate system visualization based on the operation Placement."""
        # Guard against recursion
        if getattr(self, "_updating_workplane", False):
            return

        if not hasattr(self, "workplane_transform"):
            return

        if not hasattr(self.Object, "Placement"):
            return

        try:
            self._updating_workplane = True

            placement = self.Object.Placement
            if not placement:
                return

            from pivy import coin

            # The visualization should BE the placement, not be relative to it
            # Since this is attached to vobj.RootNode, the operation's Placement
            # already positions the entire scene graph. We just need to show the
            # coordinate system at the origin with identity rotation.
            self.workplane_transform.translation.setValue(0, 0, 0)
            self.workplane_transform.rotation.setValue(0, 0, 0, 1)  # Identity quaternion

            # Show/hide based on selection state and rotation
            # Check if rotation angle is non-zero
            rot = placement.Rotation
            if abs(rot.Angle) > 1e-6 and self.isSelected():
                self.workplane_switch.whichChild = coin.SO_SWITCH_ALL
            else:
                self.workplane_switch.whichChild = coin.SO_SWITCH_NONE
        finally:
            self._updating_workplane = False

    def deleteObjectsOnReject(self):
        """
        deleteObjectsOnReject() ... return true if all objects should
        be created if the user hits cancel. This is used during the initial
        edit session, if the user does not press OK, it is assumed they've
        changed their mind about creating the operation.
        """
        Path.Log.track()
        return hasattr(self, "deleteOnReject") and self.deleteOnReject

    def setDeleteObjectsOnReject(self, state=False):
        Path.Log.track()
        self.deleteOnReject = state
        return self.deleteOnReject

    def setEdit(self, vobj=None, mode=0):
        """setEdit(vobj, mode=0) ... initiate editing of receivers model."""
        Path.Log.track()
        if 0 == mode:
            if vobj is None:
                vobj = self.vobj
            proxy = getattr(vobj.Object, "Proxy", None)
            if isinstance(proxy, PathOp.RemovedOp):
                # The op's page module went with its implementation: show the notice instead.
                QtGui.QMessageBox.warning(
                    FreeCADGui.getMainWindow(),
                    translate("PathOp", "Operation Deleted"),
                    proxy.opDeprecationNotice(vobj.Object),
                )
                return False
            # Mark as selected and update workplane visualization
            self._selected = True
            self.updateWorkplaneVisualization()

            page = self.getTaskPanelOpPage(vobj.Object)
            page.setTitle(self.OpName)
            page.setIcon(self.OpIcon)
            selection = self.getSelectionFactory()
            self.setupTaskPanel(
                TaskPanel(vobj.Object, self.deleteObjectsOnReject(), page, selection)
            )
            self.deleteOnReject = False
            return True
        # no other editing possible
        return False

    def setupTaskPanel(self, panel):
        """setupTaskPanel(panel) ... internal function to start the editor."""
        self.panel = panel
        FreeCADGui.Control.closeDialog()
        FreeCADGui.Control.showDialog(panel)
        panel.setupUi()
        job = self.Object.Proxy.getJob(self.Object)
        if job:
            job.ViewObject.Proxy.setupEditVisibility(job)
        else:
            Path.Log.info("did not find no job")

    def clearTaskPanel(self):
        """clearTaskPanel() ... internal callback function when editing has finished."""
        self.panel = None
        job = self.Object.Proxy.getJob(self.Object)
        if job:
            job.ViewObject.Proxy.resetEditVisibility(job)

    def unsetEdit(self, arg1, arg2):
        # Mark as not selected and hide workplane visualization
        self._selected = False
        self.updateWorkplaneVisualization()

        if self.panel:
            self.panel.reject(False)

    def dumps(self):
        """dumps() ... callback before receiver is saved to a file.
        Returns a dictionary with the receiver's resources as strings."""
        Path.Log.track()
        state = {}
        state["OpName"] = self.OpName
        state["OpIcon"] = self.OpIcon
        state["OpPageModule"] = self.OpPageModule
        state["OpPageClass"] = self.OpPageClass
        return state

    def loads(self, state):
        """loads(state) ... callback on restoring a saved instance, pendant to dumps()
        state is the dictionary returned by dumps()."""
        self.OpName = state["OpName"]
        self.OpIcon = state["OpIcon"]
        self.OpPageModule = state["OpPageModule"]
        self.OpPageClass = state["OpPageClass"]

    def getIcon(self):
        """getIcon() ... the icon used in the object tree"""
        if self.Object.Active:
            return self.OpIcon
        else:
            return ":/icons/CAM_OpActive.svg"

    def getTaskPanelOpPage(self, obj):
        """getTaskPanelOpPage(obj) ... use the stored information to instantiate the receiver op's page controller."""
        mod = importlib.import_module(self.OpPageModule)
        cls = getattr(mod, self.OpPageClass)
        return cls(obj, 0)

    def getSelectionFactory(self):
        """getSelectionFactory() ... return a factory function that can be used to create the selection observer."""
        return PathSelection.select(self.OpName)

    def onChanged(self, vobj, prop):
        """onChanged(vobj, prop) ... callback when a view property changes."""

    def updateData(self, obj, prop):
        """updateData(obj, prop) ... callback whenever a property of the receiver's model is assigned.
        The callback is forwarded to the task panel - in case an editing session is ongoing."""
        # Path.Log.track(obj.Label, prop) # Creates a lot of noise
        if self.panel:
            self.panel.updateData(obj, prop)

        # Update workplane visualization when Placement property changes
        if prop == "Placement":
            self.updateWorkplaneVisualization()

    def onDelete(self, vobj, arg2=None):
        PathUtil.clearExpressionEngine(vobj.Object)
        return True

    def setupContextMenu(self, vobj, menu):
        Path.Log.track()
        for action in menu.actions():
            menu.removeAction(action)
        action = QtGui.QAction(translate("PathOp", "Edit"), menu)
        action.triggered.connect(self._editInContextMenuTriggered)
        menu.addAction(action)

        action = QtGui.QAction(translate("PathOp", "Set Work Plane from Face"), menu)
        action.triggered.connect(self._setWorkplaneFromFaceTriggered)
        menu.addAction(action)

    def _editInContextMenuTriggered(self, checked):
        self.setEdit()

    def _setWorkplaneFromFaceTriggered(self, checked):
        """Pick a planar face; create a shared work plane from it and link the
        operation to it. The same result as the CAM_Workplane command followed
        by choosing the plane on the Heights page."""
        operation = self.Object

        class FaceSelectionObserver:
            def __init__(self, operation):
                self.operation = operation
                self.active = True

            def addSelection(self, doc, objName, sub, pnt):
                if not self.active or not sub or not sub.startswith("Face"):
                    return
                try:
                    picked = FreeCAD.getDocument(doc).getObject(objName)
                    face = picked.Shape.getElement(sub)
                    if not PathUtil.isPlanarFace(face):
                        FreeCAD.Console.PrintWarning(
                            translate("PathOp", "Select a planar face to set a work plane from.")
                            + "\n"
                        )
                        return

                    import Path.Main.Workplane as PathWorkplane

                    job = PathUtils.findParentJob(self.operation)
                    workplane = PathWorkplane.createWorkplane(
                        job, picked, sub, label="f{picked.Label}.{sub}"
                    )
                    self.operation.Workplane = workplane
                    FreeCAD.ActiveDocument.recompute()
                    FreeCAD.Console.PrintMessage(
                        translate("PathOp", "Set %s to work plane %s")
                        % (self.operation.Label, workplane.Label)
                        + "\n"
                    )
                except Exception as e:
                    FreeCAD.Console.PrintError(f"Error setting work plane: {e}\n")
                finally:
                    self.active = False
                    FreeCADGui.Selection.removeObserver(self)

        FreeCADGui.Selection.addObserver(FaceSelectionObserver(operation))
        FreeCADGui.Selection.clearSelection()
        FreeCAD.Console.PrintMessage(
            translate("PathOp", "Click on a planar face to set the work plane for %s")
            % operation.Label
            + "\n"
        )


def makeDeprecationBanner(parent=None):
    """makeDeprecationBanner(parent=None) ... a hidden QLabel styled as a deprecation banner.
    Fill it with setDeprecationBanner(label, notice)."""
    label = QtGui.QLabel(parent)
    label.setObjectName("deprecationWarning")
    label.setStyleSheet(
        "QLabel { background-color: #ffcc00; color: #000000; padding: 8px; "
        "border: 2px solid #ff9900; border-radius: 4px; font-weight: bold; }"
    )
    label.setWordWrap(True)
    label.setAlignment(QtCore.Qt.AlignCenter)
    label.hide()
    return label


def setDeprecationBanner(label, notice):
    """setDeprecationBanner(label, notice) ... show the banner with notice, or hide it if
    notice is None."""
    if notice:
        label.setText(translate("PathOp", "\u26a0 Deprecated: {}").format(notice))
        label.show()
    else:
        label.hide()


class TaskPanelPage:
    """Base class for all task panel pages."""

    # task panel interaction framework
    def __init__(self, obj, features):
        """__init__(obj, features) ... framework initialisation.
        Do not overwrite, implement initPage(obj) instead."""
        self.obj = obj
        self.job = PathUtils.findParentJob(obj)
        self.form = self.getForm()
        self.setToolTips(obj)
        self.setToolControllerMinWidth(self.form)
        self.signalDirtyChanged = None
        self.setClean()
        self.setTitle("-")
        self.setIcon(None)
        self.features = features
        self.isdirty = False
        self.parent = None
        self.panelTitle = "Operation"
        self.tcEditor = None
        self.combo = None

        if self._installTCUpdate():
            PathJob.Notification.updateTC.connect(self.resetToolController)
            self.form.toolController.currentIndexChanged.connect(self.tcComboChanged)

    def show_error_message(self, title, message):
        msg_box = QtGui.QMessageBox()
        msg_box.setIcon(QtGui.QMessageBox.Critical)
        msg_box.setWindowTitle(title)
        msg_box.setText(message)
        msg_box.setStandardButtons(QtGui.QMessageBox.Ok)
        msg_box.exec_()

    def _installTCUpdate(self):
        return hasattr(self.form, "toolController")

    def setParent(self, parent):
        """setParent() ... used to transfer parent object link to child class.
        Do not overwrite."""
        self.parent = parent

    def setToolControllerMinWidth(self, form):
        """If form has a widget named toolController, set its minimum width to 80 if possible."""
        if tc := getattr(form, "toolController", None):
            tc.setMinimumWidth(80)

    def onDirtyChanged(self, callback):
        """onDirtyChanged(callback) ... set callback when dirty state changes."""
        self.signalDirtyChanged = callback

    def setDirty(self):
        """setDirty() ... mark receiver as dirty, causing the model to be recalculated if OK or Apply is pressed."""
        self.isdirty = True
        if self.signalDirtyChanged:
            self.signalDirtyChanged(self)

    def setClean(self):
        """setClean() ... mark receiver as clean, indicating there is no need to recalculate the model even if the user presses OK or Apply."""
        self.isdirty = False
        if self.signalDirtyChanged:
            self.signalDirtyChanged(self)

    def pageGetFields(self):
        """pageGetFields() ... internal callback.
        Do not overwrite, implement getFields(obj) instead."""
        self.getFields(self.obj)
        self.setDirty()

    def pageSetFields(self):
        """pageSetFields() ... internal callback.
        Do not overwrite, implement setFields(obj) instead."""
        self.setFields(self.obj)

    def pageCleanup(self):
        """pageCleanup() ... internal callback.
        Do not overwrite, implement cleanupPage(obj) instead."""
        if self._installTCUpdate():
            PathJob.Notification.updateTC.disconnect(self.resetToolController)
        self.cleanupPage(self.obj)

    def pageRegisterSignalHandlers(self):
        """pageRegisterSignalHandlers() .. internal callback.
        Registers a callback for all signals returned by getSignalsForUpdate(obj).
        Do not overwrite, implement getSignalsForUpdate(obj) and/or registerSignalHandlers(obj) instead.
        """
        for signal in self.getSignalsForUpdate(self.obj):
            signal.connect(self.pageGetFields)
        self.registerSignalHandlers(self.obj)

    def pageUpdateData(self, obj, prop):
        """pageUpdateData(obj, prop) ... internal callback.
        Do not overwrite, implement updateData(obj) instead."""
        self.updateData(obj, prop)

    def setTitle(self, title):
        """setTitle(title) ... sets a title for the page."""
        self.title = title

    def getTitle(self, obj):
        """getTitle(obj) ... return title to be used for the receiver page.
        The default implementation returns what was previously set with setTitle(title).
        Can safely be overwritten by subclasses."""
        return self.title

    def setIcon(self, icon):
        """setIcon(icon) ... sets the icon for the page."""
        self.icon = icon

    def getIcon(self, obj):
        """getIcon(obj) ... return icon for page or None.
        Can safely be overwritten by subclasses."""
        return self.icon

    # subclass interface
    def initPage(self, obj):
        """initPage(obj) ... overwrite to customize UI for specific model.
        Note that this function is invoked after all page controllers have been created.
        Should be overwritten by subclasses."""

    def cleanupPage(self, obj):
        """cleanupPage(obj) ... overwrite to perform any cleanup tasks before page is destroyed.
        Can safely be overwritten by subclasses."""

    def modifyStandardButtons(self, buttonBox):
        """modifyStandardButtons(buttonBox) ... overwrite if the task panel standard buttons need to be modified.
        Can safely be overwritten by subclasses."""

    def getForm(self):
        """getForm() ... return UI form for this page.
        Must be overwritten by subclasses."""

    def getFields(self, obj):
        """getFields(obj) ... overwrite to transfer values from UI to obj's properties.
        Can safely be overwritten by subclasses."""

    def setFields(self, obj):
        """setFields(obj) ... overwrite to transfer obj's property values to UI.
        Can safely be overwritten by subclasses."""

    def getSignalsForUpdate(self, obj):
        """getSignalsForUpdate(obj) ... return signals which, when triggered, cause the receiver to update the model.
        See also registerSignalHandlers(obj)
        Can safely be overwritten by subclasses."""
        return []

    def registerSignalHandlers(self, obj):
        """registerSignalHandlers(obj) ... overwrite to register custom signal handlers.
        In case an update of a model is not the desired operation of a signal invocation
        (see getSignalsForUpdate(obj)) this function can be used to register signal handlers
        manually.
        Can safely be overwritten by subclasses."""

    def updateData(self, obj, prop):
        """updateData(obj, prop) ... overwrite if the receiver needs to react to property changes that might not have been caused by the receiver itself.
        Sometimes a model will recalculate properties based on a change of another property. In order to keep the UI up to date with such changes this
        function can be used.
        Please note that the callback is synchronous with the property assignment operation. Also note that the notification is invoked regardless of the
        actual value of the property assignment. In other words it also fires if a property gets assigned the same value it already has.
        Taking above observations into account the implementation has to take care that it doesn't overwrite modified UI values by invoking setFields(obj).
        This can happen if a subclass unconditionally transfers all values in getFields(obj) to the model and just calls setFields(obj) in this callback.
        In such a scenario the first property assignment will cause all changes in the UI of the other fields to be overwritten by setFields(obj).
        You have been warned."""

    def updateSelection(self, obj, sel):
        """updateSelection(obj, sel) ...
        overwrite to customize UI depending on current selection.
        Can safely be overwritten by subclasses."""

    def selectInComboBox(self, name, combo):
        """selectInComboBox(name, combo) ...
        helper function to select a specific value in a combo box."""
        try:
            combo.blockSignals(True)
            index = combo.currentIndex()  # Save initial index

            # Search using currentData and return if found
            newindex = combo.findData(name)
            if newindex >= 0:
                combo.setCurrentIndex(newindex)
                return

            # if not found, search using current text
            newindex = combo.findText(name, QtCore.Qt.MatchFixedString)
            if newindex >= 0:
                combo.setCurrentIndex(newindex)
                return

            # not found, return unchanged
            combo.setCurrentIndex(index)
        finally:
            combo.blockSignals(False)

    def populateCombobox(self, form, enumTups, comboBoxesPropertyMap):
        """populateCombobox(form, enumTups, comboBoxesPropertyMap) ... proxy for PathGuiUtil.populateCombobox()"""
        PathGuiUtil.populateCombobox(form, enumTups, comboBoxesPropertyMap)

    def tcComboChanged(self, newIndex):
        if self.obj is not None and self.tcEditor:
            if newIndex == self.combo.count() - 1:
                # Special entry: new tool controller. Show the tool dock and reset combo.
                # One toolbit at a time: the operation adopts the controller that gets
                # added, and it can only use one.
                dock = ToolBitLibraryDock(self.job, True, askToolNumber=True, singleSelection=True)
                dock.open()
                self.resetTCCombo()
            elif newIndex == self.combo.count() - 2:
                # Special entry: copy tool controller
                self.copyToolController()  # this function also rebuilds the combo
                self.resetTCCombo()
            else:
                tc = PathUtils.findToolController(
                    self.obj, self.obj.Proxy, self.form.toolController.currentText()
                )
                self.obj.ToolController = tc
                self.setupToolController()

    def resetToolController(self, job, tc):
        if self.obj is None:
            return
        if job != self.job:
            return
        self.obj.ToolController = tc
        self.setupToolController()

    def copyToolController(self):
        oldTc = self.tcEditor.obj
        self.tcEditor.updateToolController()
        job = self.obj.Proxy.getJob(self.obj)
        self.obj.ToolController = PathToolController.copyTC(oldTc, job)
        self.setupToolController()

    def tcEditorChanged(self):
        self.setDirty()
        self.resetTCCombo()

    def resetTCCombo(self):
        controllers = PathUtils.getToolControllers(self.obj)

        if self.obj.ToolController is None:
            self.obj.ToolController = PathUtils.findToolController(self.obj, self.obj.Proxy)
        if len(controllers) > 0 and not self.obj.Proxy.isToolSupported(
            self.obj, self.obj.ToolController.Tool
        ):
            self.obj.ToolController = controllers[0]

        tcName = self.obj.ToolController.Label if self.obj.ToolController else ""
        labels = [c.Label for c in controllers]
        labels.append(FreeCAD.Qt.translate("CAM_Operation", "Copy {0}…").format(tcName))
        labels.append(FreeCAD.Qt.translate("CAM_Operation", "New tool controller…"))
        self.combo.blockSignals(True)
        self.combo.clear()
        self.combo.addItems(labels)
        self.combo.insertSeparator(len(controllers))
        self.combo.blockSignals(False)

        if self.obj.ToolController is not None:
            self.selectInComboBox(self.obj.ToolController.Label, self.combo)

    def setupToolController(self, obj=None, combo=None):
        """setupToolController(obj, combo) ...
        helper function to setup obj's ToolController
        in the given combo box."""
        obj = obj or self.obj
        combo = combo or self.combo
        self.obj, self.combo = obj, combo

        self.resetTCCombo()

        layout = self.form.toolController.parent().layout()
        oldEditor = self.tcEditor

        # Count operations sharing this tool controller, unwrapping dressups since
        # Operations.Group holds the dressup, not the base op the TC lives on.
        tcCount = 0
        selfBase = PathDressupUtils.baseOp(self.obj)
        for job in PathUtils.GetJobs():
            for op in job.Operations.Group:
                opBase = PathDressupUtils.baseOp(op)
                if opBase == selfBase:
                    continue
                elif (
                    hasattr(opBase, "ToolController")
                    and opBase.ToolController == obj.ToolController
                ):
                    tcCount += 1

        self.tcEditor = Path.Tool.Gui.Controller.ToolControllerEditor(
            obj.ToolController,
            False,
            self.tcEditorChanged,
            True,
            True,
        )
        self.tcEditor.setupUi()

        if tcCount == 1:
            labelStr = FreeCAD.Qt.translate(
                "CAM_Operation", "This tool controller is used by 1 other operation."
            )
        else:
            labelStr = FreeCAD.Qt.translate(
                "CAM_Operation", "This tool controller is used by {0} other operations."
            ).format(tcCount)
        showCountLabel = tcCount > 0
        self.tcEditor.controller.tcOperationCountLabel.setWordWrap(True)
        self.tcEditor.controller.tcOperationCountLabel.setText(
            f'<img src=":/icons/Warning.svg" width="24" height="24" style="vertical-align: bottom;"> {labelStr}'
        )
        self.tcEditor.controller.tcOperationCountLabel.setVisible(showCountLabel)

        # add to layout -- requires a grid layout
        if isinstance(layout, QtWidgets.QGridLayout):
            layout.addWidget(
                self.tcEditor.controller, layout.rowCount(), 0, 1, layout.columnCount()
            )
        else:
            Path.Log.error(
                "Panel uses a layout incompatible with editing tool controllers."
                " Report a bug: it should be a QGridLayout"
            )

        self.tcEditor.controller.show()
        self.tcEditor.updateUi()

        if oldEditor:
            oldEditor.updateToolController()
            oldEditor.controller.hide()
            layout.removeWidget(oldEditor.controller)
            oldEditor.controller.setParent(None)
            oldEditor.controller.deleteLater()

    def updateToolController(self, obj, combo):
        """updateToolController(obj, combo) ...
        helper function to update obj's ToolController property if a different
        one has been selected in the combo box."""
        tc = PathUtils.findToolController(obj, obj.Proxy, combo.currentText())
        if obj.ToolController != tc:
            obj.ToolController = tc
        if self.tcEditor:
            self.tcEditor.updateToolController()

    def setupCoolant(self, obj, combo):
        """setupCoolant(obj, combo) ...
        helper function to setup obj's Coolant option."""
        job = PathUtils.findParentJob(obj)
        options = job.SetupSheet.CoolantModes
        combo.blockSignals(True)
        combo.clear()
        combo.addItems(options)
        combo.blockSignals(False)

        if hasattr(obj, "CoolantMode"):
            self.selectInComboBox(obj.CoolantMode, combo)

    def updateCoolant(self, obj, combo):
        """updateCoolant(obj, combo) ...
        helper function to update obj's Coolant property if a different
        one has been selected in the combo box."""
        option = combo.currentText()
        if hasattr(obj, "CoolantMode") and option and obj.CoolantMode != option:
            obj.CoolantMode = option

    def updatePanelVisibility(self, panelTitle, obj):
        """updatePanelVisibility(panelTitle, obj) ...
        Function to call the `updateVisibility()` GUI method of the
        page whose panel title is as indicated."""
        if (parent := getattr(self, "parent", None)) and hasattr(parent, "featurePages"):
            for page in parent.featurePages:
                if getattr(page, "panelTitle", None) == panelTitle and hasattr(
                    page, "updateVisibility"
                ):
                    page.updateVisibility()
                    break

    def getToolTipList(self):
        """getToolTipList() ... Collect list of tuples (widget_name: str, property_name: str)
        See also setToolTips(obj)
        Can safely be overwritten by subclasses."""
        return []

    def setToolTips(self, obj):
        """setToolTips(obj) ... set widgets tool tip from properties description"""
        for widName, propName in self.getToolTipList():
            if hasattr(self.form, widName) and hasattr(obj, propName):
                widget = self.form.findChild(QtGui.QWidget, widName)
                widget.setToolTip(
                    translate("App::Property", obj.getDocumentationOfProperty(propName))
                )


class TaskPanelBaseGeometryPage(TaskPanelPage):
    """Page controller for the base geometry."""

    DataObject = QtCore.Qt.ItemDataRole.UserRole
    DataObjectSub = QtCore.Qt.ItemDataRole.UserRole + 1

    def __init__(self, obj, features):
        super().__init__(obj, features)

        self.panelTitle = "Base Geometry"
        self.OpIcon = ":/icons/CAM_BaseGeometry.svg"
        self.setIcon(self.OpIcon)

    def getForm(self):
        panel = FreeCADGui.PySideUic.loadUi(":/panels/PageBaseGeometryEdit.ui")
        self.modifyPanel(panel)
        return panel

    def modifyPanel(self, panel):
        """modifyPanel(self, panel) ...
        Helper method to modify the current form immediately after
        it is loaded."""
        # Determine if Job operations are available with Base Geometry
        ops = self.job.Operations.Group
        availableOps = []
        for op in ops:
            if hasattr(op, "Base") and isinstance(op.Base, list) and op.Base:
                availableOps.append(op.Label)

        # Load available operations into combobox
        if len(availableOps) > 0:
            # Populate the operations list
            try:
                panel.geometryImportList.blockSignals(True)
                panel.geometryImportList.clear()
                availableOps.sort()
                for opLbl in availableOps:
                    panel.geometryImportList.addItem(opLbl)
                panel.geometryImportList.blockSignals(False)
            except (AttributeError, RuntimeError):
                # Widget doesn't exist in UI or C++ object already deleted
                pass
        else:
            try:
                panel.geometryImportList.hide()
                panel.geometryImportButton.hide()
            except (AttributeError, RuntimeError):
                # Widget doesn't exist in UI or C++ object already deleted
                pass

    def getTitle(self, obj):
        return translate("PathOp", "Base Geometry")

    def getFields(self, obj):
        pass

    def setFields(self, obj):
        self.form.baseList.blockSignals(True)
        self.form.baseList.clear()
        for base in self.obj.Base:
            for sub in base[1]:
                item = QtGui.QListWidgetItem(f"{base[0].Label}.{sub}")
                item.setData(self.DataObject, base[0])
                item.setData(self.DataObjectSub, sub)
                self.form.baseList.addItem(item)
        self.form.baseList.blockSignals(False)
        self.resizeBaseList()

    def itemActivated(self):
        FreeCADGui.Selection.clearSelection()
        for item in self.form.baseList.selectedItems():
            obj = item.data(self.DataObject)
            sub = item.data(self.DataObjectSub)
            if sub:
                FreeCADGui.Selection.addSelection(obj, sub)
            else:
                FreeCADGui.Selection.addSelection(obj)
        # FreeCADGui.updateGui()

    def supportsVertexes(self):
        return self.features & PathOp.FeatureBaseVertexes

    def supportsEdges(self):
        return self.features & PathOp.FeatureBaseEdges

    def supportsFaces(self):
        return self.features & PathOp.FeatureBaseFaces

    def supportsModels(self):
        return self.features & PathOp.FeatureBaseModels

    def featureName(self):
        if self.supportsEdges() and self.supportsFaces():
            return "features"
        if self.supportsFaces():
            return "faces"
        if self.supportsEdges():
            return "edges"
        return "nothing"

    def selectionSupportedAsBaseGeometry(self, sel, ignoreErrors):
        if sel.HasSubObjects:
            if not self.supportsVertexes() and sel.SubObjects[0].ShapeType == "Vertex":
                return False
            if not self.supportsEdges() and sel.SubObjects[0].ShapeType == "Edge":
                return False
            if not self.supportsFaces() and sel.SubObjects[0].ShapeType == "Face":
                return False
        else:
            if not self.supportsModels() and sel.Object.isDerivedFrom("Part::Feature"):
                return False
        return True

    def addBaseGeometry(self, selection):
        Path.Log.track(selection)
        added = False
        for sel in selection:
            if not hasattr(sel.Object, "Shape"):
                continue
            # check each selection
            if self.selectionSupportedAsBaseGeometry(sel, False):
                added = True
                if sel.SubElementNames:
                    for sub in sel.SubElementNames:
                        self.obj.Proxy.addBase(self.obj, sel.Object, sub)
                else:
                    self.obj.Proxy.addBase(self.obj, sel.Object, "")

        return added

    def addBase(self):
        Path.Log.track()
        if self.addBaseGeometry(FreeCADGui.Selection.getSelectionEx()):
            # self.obj.Proxy.execute(self.obj)
            self.setFields(self.obj)
            self.setDirty()
            self.updatePanelVisibility("Operation", self.obj)

    def deleteBase(self):
        Path.Log.track()
        selected = self.form.baseList.selectedItems()
        for item in selected:
            self.form.baseList.takeItem(self.form.baseList.row(item))
            self.setDirty()
        self.updateBase()
        self.updatePanelVisibility("Operation", self.obj)
        self.resizeBaseList()

    def updateBase(self):
        newlist = []
        for i in range(self.form.baseList.count()):
            item = self.form.baseList.item(i)
            obj = item.data(self.DataObject)
            sub = item.data(self.DataObjectSub)
            if sub:
                base = (obj, str(sub))
                newlist.append(base)
            else:
                newlist.append(obj)
        Path.Log.debug(f"Setting new base: {self.obj.Base} -> {newlist}")
        self.obj.Base = newlist

    def clearBase(self):
        self.obj.Base = []
        self.setDirty()
        self.updatePanelVisibility("Operation", self.obj)
        self.resizeBaseList()

    def importBaseGeometry(self):
        opLabel = str(self.form.geometryImportList.currentText())
        ops = FreeCAD.ActiveDocument.getObjectsByLabel(opLabel)
        if len(ops) > 1:
            msg = translate("PathOp", "Multiple operations are labeled as")
            msg += f" {opLabel}\n"
            FreeCAD.Console.PrintWarning(msg)
        for base, subList in ops[0].Base:
            FreeCADGui.Selection.clearSelection()
            FreeCADGui.Selection.addSelection(base, subList)
            self.addBase()

    def registerSignalHandlers(self, obj):
        self.form.baseList.itemSelectionChanged.connect(self.itemActivated)
        self.form.addBase.clicked.connect(self.addBase)
        self.form.deleteBase.clicked.connect(self.deleteBase)
        self.form.clearBase.clicked.connect(self.clearBase)
        self.form.geometryImportButton.clicked.connect(self.importBaseGeometry)

    def pageUpdateData(self, obj, prop):
        if prop in ["Base"]:
            self.setFields(obj)

    def updateSelection(self, obj, selection):
        for sel in selection:
            if self.selectionSupportedAsBaseGeometry(sel, True):
                self.form.addBase.setEnabled(True)
            else:
                self.form.addBase.setEnabled(False)

    def resizeBaseList(self):
        # Set base geometry list window to resize based on contents
        # Code reference:
        # https://stackoverflow.com/questions/6337589/qlistwidget-adjust-size-to-content
        # ml: disabling this logic because I can't get it to work on HPD monitor.
        #     On my systems the values returned by the list object are also incorrect on
        #     creation, leading to a list object of size 15. count() always returns 0 until
        #     the list is actually displayed. The same is true for sizeHintForRow(0), which
        #     returns -1 until the widget is rendered. The widget claims to have a size of
        #     (100, 30), once it becomes visible the size is (535, 192).
        #     Leaving the framework here in case somebody figures out how to set this up
        #     properly.
        qList = self.form.baseList
        row = (qList.count() + qList.frameWidth()) * 15
        # qList.setMinimumHeight(row)
        Path.Log.debug(
            f"baseList({qList.size()}, {row}) {qList.count()} * {qList.sizeHintForRow(0)}"
        )


class TaskPanelBaseLocationPage(TaskPanelPage):
    """Page controller for base locations. Uses PathGetPoint."""

    DataLocation = QtCore.Qt.ItemDataRole.UserRole

    def __init__(self, obj, features):
        super().__init__(obj, features)

        # members initialized later
        self.editRow = None
        self.panelTitle = "Base Location"
        self.OpIcon = ":/icons/grid.svg"
        self.setIcon(self.OpIcon)

    def getForm(self):
        self.formLoc = FreeCADGui.PySideUic.loadUi(":/panels/PageBaseLocationEdit.ui")
        if QtCore.qVersion()[0] == "4":
            self.formLoc.baseList.horizontalHeader().setResizeMode(QtGui.QHeaderView.Stretch)
        else:
            self.formLoc.baseList.horizontalHeader().setSectionResizeMode(QtGui.QHeaderView.Stretch)
        self.getPoint = PathGetPoint.TaskPanel(self.formLoc.addRemoveEdit)
        return self.formLoc

    def modifyStandardButtons(self, buttonBox):
        self.getPoint.buttonBox = buttonBox

    def getTitle(self, obj):
        return translate("PathOp", "Base Location")

    def getFields(self, obj):
        pass

    def setFields(self, obj):
        self.formLoc.baseList.blockSignals(True)
        self.formLoc.baseList.clearContents()
        self.formLoc.baseList.setRowCount(0)
        for location in self.obj.Locations:
            self.formLoc.baseList.insertRow(self.formLoc.baseList.rowCount())

            item = QtGui.QTableWidgetItem(f"{location.x:.2f}")
            item.setData(self.DataLocation, location.x)
            self.formLoc.baseList.setItem(self.formLoc.baseList.rowCount() - 1, 0, item)

            item = QtGui.QTableWidgetItem(f"{location.y:.2f}")
            item.setData(self.DataLocation, location.y)
            self.formLoc.baseList.setItem(self.formLoc.baseList.rowCount() - 1, 1, item)
        self.formLoc.baseList.resizeColumnToContents(0)
        self.formLoc.baseList.blockSignals(False)
        self.itemActivated()

    def removeLocation(self):
        deletedRows = []
        selected = self.formLoc.baseList.selectedItems()
        for item in selected:
            row = self.formLoc.baseList.row(item)
            if row not in deletedRows:
                deletedRows.append(row)
                self.formLoc.baseList.removeRow(row)
        self.updateLocations()
        FreeCAD.ActiveDocument.recompute()

    def updateLocations(self):
        Path.Log.track()
        locations = []
        for i in range(self.formLoc.baseList.rowCount()):
            x = self.formLoc.baseList.item(i, 0).data(self.DataLocation)
            y = self.formLoc.baseList.item(i, 1).data(self.DataLocation)
            location = FreeCAD.Vector(x, y, 0)
            locations.append(location)
        self.obj.Locations = locations

    def addLocation(self):
        self.getPoint.getPoint(self.addLocationAt, frame=PathUtil.workplaneForOp(self.obj))

    def addLocationAt(self, point, obj):
        if point:
            locations = self.obj.Locations
            # the point is the document's, the locations are in the operation's frame
            locations.append(PathUtil.workplaneForOp(self.obj).inverse().multVec(point))
            self.obj.Locations = locations
            FreeCAD.ActiveDocument.recompute()

    def editLocation(self):
        selected = self.formLoc.baseList.selectedItems()
        if selected:
            row = self.formLoc.baseList.row(selected[0])
            self.editRow = row
            x = self.formLoc.baseList.item(row, 0).data(self.DataLocation)
            y = self.formLoc.baseList.item(row, 1).data(self.DataLocation)
            frame = PathUtil.workplaneForOp(self.obj)
            start = frame.multVec(FreeCAD.Vector(x, y, 0))
            self.getPoint.getPoint(self.editLocationAt, start, frame)

    def editLocationAt(self, point, obj):
        if point:
            point = PathUtil.workplaneForOp(self.obj).inverse().multVec(point)
            self.formLoc.baseList.item(self.editRow, 0).setData(self.DataLocation, point.x)
            self.formLoc.baseList.item(self.editRow, 1).setData(self.DataLocation, point.y)
            self.updateLocations()
            FreeCAD.ActiveDocument.recompute()

    def itemActivated(self):
        if self.formLoc.baseList.selectedItems():
            self.form.removeLocation.setEnabled(True)
            self.form.editLocation.setEnabled(True)
        else:
            self.form.removeLocation.setEnabled(False)
            self.form.editLocation.setEnabled(False)

    def registerSignalHandlers(self, obj):
        self.form.baseList.itemSelectionChanged.connect(self.itemActivated)
        self.formLoc.addLocation.clicked.connect(self.addLocation)
        self.formLoc.removeLocation.clicked.connect(self.removeLocation)
        self.formLoc.editLocation.clicked.connect(self.editLocation)

    def pageUpdateData(self, obj, prop):
        if prop in ["Locations"]:
            self.setFields(obj)


class TaskPanelHeightsPage(TaskPanelPage):
    """Page controller for heights and depths."""

    def __init__(self, obj, features):
        super().__init__(obj, features)

        # members initialized later
        self.clearanceHeight = None
        self.safeHeight = None
        self.startDepth = None
        self.finalDepth = None
        self.finishDepth = None
        self.stepDown = None
        self.panelTitle = "Heights"
        self.OpIcon = ":/icons/CAM_Heights.svg"
        self.setIcon(self.OpIcon)

    def getForm(self):
        return FreeCADGui.PySideUic.loadUi(":/panels/PageHeightsEdit.ui")

    def haveStartDepth(self):
        return PathOp.FeatureDepths & self.features

    def haveFinalDepth(self):
        return (
            PathOp.FeatureDepths & self.features and not PathOp.FeatureNoFinalDepth & self.features
        )

    def haveFinishDepth(self):
        return PathOp.FeatureDepths & self.features and PathOp.FeatureFinishDepth & self.features

    def haveStepDown(self):
        return PathOp.FeatureStepDown & self.features

    def initPage(self, obj):
        self.safeHeight = PathGuiUtil.QuantitySpinBox(self.form.safeHeight, obj, "SafeHeight")
        self.clearanceHeight = PathGuiUtil.QuantitySpinBox(
            self.form.clearanceHeight, obj, "ClearanceHeight"
        )

        if self.haveStartDepth():
            self.startDepth = PathGuiUtil.QuantitySpinBox(self.form.startDepth, obj, "StartDepth")
        else:
            self.form.startDepth.hide()
            self.form.startDepthLabel.hide()
            self.form.startDepthSet.hide()

        if self.haveFinalDepth():
            self.finalDepth = PathGuiUtil.QuantitySpinBox(self.form.finalDepth, obj, "FinalDepth")
        else:
            if self.haveStartDepth():
                self.form.finalDepth.setEnabled(False)
                self.form.finalDepth.setToolTip(
                    translate(
                        "PathOp",
                        "FinalDepth cannot be modified for this operation.\nIf it is necessary to set the FinalDepth manually please select a different operation.",
                    )
                )
            else:
                self.form.finalDepth.hide()
                self.form.finalDepthLabel.hide()
            self.form.finalDepthSet.hide()

        if self.haveStepDown():
            self.stepDown = PathGuiUtil.QuantitySpinBox(self.form.stepDown, obj, "StepDown")
            for mode in ("Multi pass", "Multi pass with equal steps", "Single pass"):
                self.form.StepDownMode.addItem(translate("CAM_Operation", mode), mode)
        else:
            self.form.groupStepDown.hide()
            self.form.stepDown.hide()
            self.form.stepDownLabel.setEnabled(False)

        if self.haveFinishDepth():
            self.finishDepth = PathGuiUtil.QuantitySpinBox(
                self.form.finishDepth, obj, "FinishDepth"
            )
        else:
            self.form.finishDepth.hide()
            self.form.finishDepthLabel.hide()

        if PathOp.FeatureLinking & self.features:
            self.CollisionClearance = PathGuiUtil.QuantitySpinBox(
                self.form.CollisionClearance, obj, "CollisionClearance"
            )
            for mode in [
                "Clearance Height",
                "Retract Height",
                "Line of Sight",
                "Tool Diameter",
                "Tool Shape",
            ]:
                self.form.CollisionAvoidanceStrategy.addItem(translate("CAM_Operation", mode), mode)
        else:
            self.form.groupBoxLinking.hide()

        # Whether this page offers the work plane selector. An explicit flag,
        # not a question to Qt about the widget being visible: isVisible() is
        # false whenever any ancestor is not shown, which a task panel page
        # can be at the moment a signal fires, and a guard on it silently
        # drops the write. Every Job offers the selector; what a plane may be
        # on a machine without rotary axes is decided where it is created.
        self.hasWorkplaneSelector = True
        self.populateWorkplanes(obj)
        self.updateHeightsDiagram()

    def populateWorkplanes(self, obj):
        """Fill the work plane selector with the Job's named work planes.

        The data carried by each entry is the object Name, not the Label, so a
        rename does not break the association."""
        combo = self.form.workplane
        combo.blockSignals(True)
        try:
            combo.clear()
            combo.addItem(translate("CAM_Operation", "None (Job XY)"), "")
            job = PathUtils.findParentJob(obj)
            group = getattr(job, "Workplanes", None) if job else None
            # the Job's zero is what None measures from: offered only to an operation already on it
            zero = getattr(job, "Zero", None) if job else None
            for workplane in getattr(group, "Group", []) or []:
                if workplane == zero and getattr(obj, "Workplane", None) != zero:
                    continue
                combo.addItem(workplane.Label, workplane.Name)
        finally:
            combo.blockSignals(False)

    def updateHeightsDiagram(self):
        """Render the Clearance/Retract/Start/StepDown/FinishStepDown/Final callout graphic as
        a single fixed-size image, independent of the fields grid next to it."""
        haveFinish = self.haveFinishDepth()
        resource = (
            ":/icons/CAM_HeightsDiagram.svg"
            if haveFinish
            else ":/icons/CAM_HeightsDiagram_NoFinish.svg"
        )
        renderer = QtSvg.QSvgRenderer(resource)
        size = renderer.defaultSize()
        pixmap = QtGui.QPixmap(size)
        pixmap.fill(QtCore.Qt.transparent)
        painter = QtGui.QPainter(pixmap)
        renderer.render(painter, QtCore.QRectF(0, 0, size.width(), size.height()))
        painter.end()
        self.form.heightsDiagram.setPixmap(pixmap)

    def getTitle(self, obj):
        return translate("PathOp", "Heights")

    def getFields(self, obj):
        # The work plane first. Every property assignment below fires
        # updateData() synchronously, and pageUpdateData() answers it with
        # setFields(), which repopulates the selector from the model. Read
        # and write the selection before anything can reset it.
        if hasattr(obj, "Workplane") and getattr(self, "hasWorkplaneSelector", False):
            name = self.form.workplane.currentData()
            selected = obj.Document.getObject(name) if name else None
            current = obj.Workplane
            if (selected is None) != (current is None) or (
                selected is not None and current is not None and selected.Name != current.Name
            ):
                obj.Workplane = selected

        self.safeHeight.updateProperty()
        self.clearanceHeight.updateProperty()
        if self.haveStartDepth():
            self.startDepth.updateProperty()
        if self.haveFinalDepth():
            self.finalDepth.updateProperty()
        if self.haveStepDown():
            self.stepDown.updateProperty()
            mode = self.form.StepDownMode.currentData()
            if mode and obj.StepDownMode != mode:
                obj.StepDownMode = mode
        if self.haveFinishDepth():
            self.finishDepth.updateProperty()
        if PathOp.FeatureLinking & self.features:
            self.CollisionClearance.updateProperty()
            mode = self.form.CollisionAvoidanceStrategy.currentData()
            if mode and obj.CollisionAvoidanceStrategy != mode:
                obj.CollisionAvoidanceStrategy = mode

    def setFields(self, obj):
        self.safeHeight.updateWidget()
        self.clearanceHeight.updateWidget()
        if self.haveStartDepth():
            self.startDepth.updateWidget()
        if self.haveFinalDepth():
            self.finalDepth.updateWidget()
        if self.haveStepDown():
            self.stepDown.updateWidget()
            self.selectInComboBox(obj.StepDownMode, self.form.StepDownMode)
        if self.haveFinishDepth():
            self.finishDepth.updateWidget()
        if PathOp.FeatureLinking & self.features:
            self.CollisionClearance.updateWidget()
            index = self.form.CollisionAvoidanceStrategy.findData(obj.CollisionAvoidanceStrategy)
            if index >= 0:
                self.form.CollisionAvoidanceStrategy.blockSignals(True)
                self.form.CollisionAvoidanceStrategy.setCurrentIndex(index)
                self.form.CollisionAvoidanceStrategy.blockSignals(False)
        if hasattr(obj, "Workplane") and getattr(self, "hasWorkplaneSelector", False):
            self.populateWorkplanes(obj)
            linked = obj.Workplane
            index = self.form.workplane.findData(linked.Name if linked else "")
            if index >= 0:
                self.form.workplane.blockSignals(True)
                self.form.workplane.setCurrentIndex(index)
                self.form.workplane.blockSignals(False)

        self.updateSelection(obj, FreeCADGui.Selection.getSelectionEx())
        self.updateVisibility()

    def getSignalsForUpdate(self, obj):
        signals = []
        signals.append(self.form.safeHeight.editingFinished)
        signals.append(self.form.clearanceHeight.editingFinished)
        if self.haveStartDepth():
            signals.append(self.form.startDepth.editingFinished)
        if self.haveFinalDepth():
            signals.append(self.form.finalDepth.editingFinished)
        if self.haveStepDown():
            signals.append(self.form.stepDown.editingFinished)
            signals.append(self.form.StepDownMode.currentIndexChanged)
        if self.haveFinishDepth():
            signals.append(self.form.finishDepth.editingFinished)
        if PathOp.FeatureLinking & self.features:
            signals.append(self.form.CollisionClearance.editingFinished)
            signals.append(self.form.CollisionAvoidanceStrategy.currentIndexChanged)
        signals.append(self.form.workplane.currentIndexChanged)
        return signals

    def pageUpdateData(self, obj, prop):
        if prop in [
            "SafeHeight",
            "ClearanceHeight",
            "StartDepth",
            "FinalDepth",
            "StepDown",
            "StepDownMode",
            "FinishDepth",
            "CollisionAvoidanceStrategy",
            "CollisionClearance",
            "Workplane",
        ]:
            self.setFields(obj)

    def registerSignalHandlers(self, obj):
        if self.haveStartDepth():
            self.form.startDepthSet.clicked.connect(
                lambda: self.depthSet(obj, self.startDepth, "StartDepth")
            )
        if self.haveFinalDepth():
            self.form.finalDepthSet.clicked.connect(
                lambda: self.depthSet(obj, self.finalDepth, "FinalDepth")
            )
        self.form.resetDefaults.clicked.connect(lambda: self.resetDefaults(obj))
        self.form.StepDownMode.currentIndexChanged.connect(self.updateVisibility)

    def resetDefaults(self, obj):
        """Re-derive every height and depth for the operation's current work
        plane, stock and model, restoring the SetupSheet expressions so the
        fields track later changes as well."""
        if obj.Proxy.resetDepthDefaults(obj):
            self.setFields(obj)
            self.setDirty()

    def depthSet(self, obj, spinbox, prop):
        z = self.selectionZLevel(obj, FreeCADGui.Selection.getSelectionEx())
        if z is not None:
            Path.Log.debug(f"depthSet({obj.Label}, {prop}, {z:.2f})")
            if spinbox.expression():
                obj.setExpression(prop, None)
                self.setDirty()
            spinbox.updateWidget(FreeCAD.Units.Quantity(z, FreeCAD.Units.Length))
            if spinbox.updateProperty():
                self.setDirty()
        else:
            Path.Log.info("depthSet(-)")

    def selectionZLevel(self, obj, sel):
        """Depth named by the current selection, measured along this
        operation's tool axis. See PathUtil.depthOfFeature()."""
        if len(sel) != 1 or len(sel[0].SubObjects) != 1:
            return None
        frame = PathUtil.workplaneForOp(obj)
        return PathUtil.depthOfFeature(
            sel[0].SubObjects[0], frame.Rotation.multVec(FreeCAD.Vector(0, 0, 1)), frame.Base
        )

    def updateSelection(self, obj, sel):
        enabled = self.selectionZLevel(obj, sel) is not None
        self.form.startDepthSet.setEnabled(enabled)
        self.form.finalDepthSet.setEnabled(enabled)

    def updateVisibility(self):
        if self.haveStepDown():
            enabled = self.form.StepDownMode.currentIndex() < 2
            self.form.stepDown.setEnabled(enabled)
            self.form.stepDownLabel.setEnabled(enabled)
            if self.haveFinishDepth():
                self.form.finishDepthLabel.setEnabled(enabled)
                self.form.finishDepth.setEnabled(enabled)


class TaskPanelToolControllerPage(TaskPanelPage):
    """Page controller for tool controller, coolant and tool controller editing."""

    def __init__(self, obj, features):
        super().__init__(obj, features)

        self.panelTitle = "Tool Controller"
        self.OpIcon = ":/icons/CAM_ToolController.svg"
        self.setIcon(self.OpIcon)

    def getForm(self):
        return FreeCADGui.PySideUic.loadUi(":/panels/PageToolControllerEdit.ui")

    def haveCoolant(self):
        return PathOp.FeatureCoolant & self.features

    def initPage(self, obj):
        if not self.haveCoolant():
            self.form.coolantControllerLabel.hide()
            self.form.coolantController.hide()

    def getTitle(self, obj):
        return translate("PathOp", "Tool Controller")

    def getFields(self, obj):
        self.updateToolController(obj, self.form.toolController)
        if self.haveCoolant():
            self.updateCoolant(obj, self.form.coolantController)

    def setFields(self, obj):
        self.setupToolController(obj, self.form.toolController)
        if self.haveCoolant():
            self.setupCoolant(obj, self.form.coolantController)

    def getSignalsForUpdate(self, obj):
        signals = [self.form.toolController.currentIndexChanged]
        if self.haveCoolant():
            signals.append(self.form.coolantController.currentIndexChanged)
        return signals


class TaskPanelDiametersPage(TaskPanelPage):
    """Page controller for diameters."""

    def __init__(self, obj, features):
        super().__init__(obj, features)

        # members initialized later
        self.clearanceHeight = None
        self.safeHeight = None

    def getForm(self):
        return FreeCADGui.PySideUic.loadUi(":/panels/PageDiametersEdit.ui")

    def initPage(self, obj):
        self.minDiameter = PathGuiUtil.QuantitySpinBox(self.form.minDiameter, obj, "MinDiameter")
        self.maxDiameter = PathGuiUtil.QuantitySpinBox(self.form.maxDiameter, obj, "MaxDiameter")

    def getTitle(self, obj):
        return translate("PathOp", "Diameters")

    def getFields(self, obj):
        self.minDiameter.updateProperty()
        self.maxDiameter.updateProperty()

    def setFields(self, obj):
        self.minDiameter.updateWidget()
        self.maxDiameter.updateWidget()

    def getSignalsForUpdate(self, obj):
        signals = []
        signals.append(self.form.minDiameter.editingFinished)
        signals.append(self.form.maxDiameter.editingFinished)
        return signals

    def pageUpdateData(self, obj, prop):
        if prop in ["MinDiameter", "MaxDiameter"]:
            self.setFields(obj)


class TaskPanel:
    """
    Generic TaskPanel implementation handling the standard Path operation layout.
    This class only implements the framework and takes care of bringing all pages up and down in a controller fashion.
    It implements the standard editor behaviour for OK, Cancel and Apply and tracks if the model is still in sync with
    the UI.
    However, all display and processing of fields is handled by the page controllers which are managed in a list. All
    event callbacks and framework actions are forwarded to the page controllers in turn and each page controller is
    expected to process all events concerning the data it manages.
    """

    def __init__(self, obj, deleteOnReject, opPage, selectionFactory):
        Path.Log.track(obj.Label, deleteOnReject, opPage, selectionFactory)
        FreeCAD.ActiveDocument.openTransaction(translate("PathOp", "AreaOp Operation"))
        self.obj = obj
        self.deleteOnReject = deleteOnReject
        self.featurePages = []
        self.parent = None
        # Side, when offered from the selection, is judged in the work plane
        # the new operation inherited. See _reofferSide().
        self._sideOffered = False
        self._sideSetByUser = False
        self._reofferingSide = False

        # members initialized later
        self.clearanceHeight = None
        self.safeHeight = None
        self.startDepth = None
        self.finishDepth = None
        self.finalDepth = None
        self.stepDown = None
        self.buttonBox = None
        self.minDiameter = None
        self.maxDiameter = None

        features = obj.Proxy.opFeatures(obj)
        opPage.features = features

        if PathOp.FeatureBaseGeometry & features:
            if hasattr(opPage, "taskPanelBaseGeometryPage"):
                self.featurePages.append(opPage.taskPanelBaseGeometryPage(obj, features))
            else:
                self.featurePages.append(TaskPanelBaseGeometryPage(obj, features))

        if PathOp.FeatureLocations & features:
            if hasattr(opPage, "taskPanelBaseLocationPage"):
                self.featurePages.append(opPage.taskPanelBaseLocationPage(obj, features))
            else:
                self.featurePages.append(TaskPanelBaseLocationPage(obj, features))

        if PathOp.FeatureHeights & features:
            if hasattr(opPage, "taskPanelHeightsPage"):
                self.featurePages.append(opPage.taskPanelHeightsPage(obj, features))
            else:
                self.featurePages.append(TaskPanelHeightsPage(obj, features))

        if PathOp.FeatureDiameters & features:
            if hasattr(opPage, "taskPanelDiametersPage"):
                self.featurePages.append(opPage.taskPanelDiametersPage(obj, features))
            else:
                self.featurePages.append(TaskPanelDiametersPage(obj, features))

        if (PathOp.FeatureTool | PathOp.FeatureCoolant) & features:
            if hasattr(opPage, "taskPanelToolControllerPage"):
                self.featurePages.append(opPage.taskPanelToolControllerPage(obj, features))
            else:
                self.featurePages.append(TaskPanelToolControllerPage(obj, features))

        self.featurePages.append(opPage)

        for page in self.featurePages:
            page.parent = self  # save pointer to this current class as "parent"
            page.initPage(obj)
            page.onDirtyChanged(self.pageDirtyChanged)

        taskPanelLayout = Path.Preferences.defaultTaskPanelLayout()
        self.taskPanelLayout = taskPanelLayout

        if taskPanelLayout < 2:
            opTitle = opPage.getTitle(obj)
            opPage.setTitle(translate("PathOp", "Operation"))
            tabwidget = IconTabWidget()
            # tabwidget.setTabPosition(QtWidgets.QTabWidget.West)
            if taskPanelLayout == 0:
                for page in self.featurePages:
                    tabwidget.addTab(
                        page.form,
                        QtGui.QIcon(page.icon) if page.icon else QtGui.QIcon(),
                        page.getTitle(obj),
                    )
                tabwidget.setCurrentIndex(len(self.featurePages) - 1)
            else:
                for page in reversed(self.featurePages):
                    tabwidget.addTab(
                        page.form,
                        QtGui.QIcon(page.icon) if page.icon else QtGui.QIcon(),
                        page.getTitle(obj),
                    )
            tabwidget.setWindowTitle(opTitle)
            if opPage.getIcon(obj):
                tabwidget.setWindowIcon(QtGui.QIcon(opPage.getIcon(obj)))
            self.form = self._withDeprecationBanner(tabwidget)
        elif taskPanelLayout == 2:
            forms = []
            for page in self.featurePages:
                page.form.setWindowTitle(page.getTitle(obj))
                forms.append(page.form)
            # The banner sits in the first box: a box of its own stays visible when empty.
            forms[0] = self._withDeprecationBanner(forms[0])
            self.form = forms
        elif taskPanelLayout == 3:
            forms = []
            for page in reversed(self.featurePages):
                page.form.setWindowTitle(page.getTitle(obj))
                forms.append(page.form)
            forms[0] = self._withDeprecationBanner(forms[0])
            self.form = forms
        self.updateDeprecationBanner()

        self.selectionFactory = selectionFactory
        self.obj = obj
        self.isdirty = deleteOnReject
        self.visibility = obj.ViewObject.Visibility
        obj.ViewObject.Visibility = True

    def _withDeprecationBanner(self, widget):
        """_withDeprecationBanner(widget) ... wrap widget so the deprecation banner sits above it.
        The wrapper carries the window title and icon the task panel reads."""
        self.deprecationBanner = makeDeprecationBanner()
        wrapper = QtGui.QWidget()
        wrapper.setWindowTitle(widget.windowTitle())
        wrapper.setWindowIcon(widget.windowIcon())
        layout = QtGui.QVBoxLayout(wrapper)
        layout.setContentsMargins(0, 0, 0, 0)
        layout.addWidget(self.deprecationBanner)
        layout.addWidget(widget)
        return wrapper

    def updateDeprecationBanner(self):
        """updateDeprecationBanner() ... show or hide the banner from the op's
        opDeprecationNotice(obj), which may depend on the current property values."""
        proxy = getattr(self.obj, "Proxy", None)
        notice = None
        if hasattr(proxy, "opDeprecationNotice"):
            try:
                notice = proxy.opDeprecationNotice(self.obj)
            except Exception as e:
                Path.Log.debug(f"opDeprecationNotice failed: {e}")
        setDeprecationBanner(self.deprecationBanner, notice)

    def isDirty(self):
        """isDirty() ... returns true if the model is not in sync with the UI anymore."""
        for page in self.featurePages:
            if page.isdirty:
                return True
        return self.isdirty

    def setClean(self):
        """setClean() ... set the receiver and all its pages clean."""
        self.isdirty = False
        for page in self.featurePages:
            page.setClean()

    def accept(self, resetEdit=True):
        """accept() ... callback invoked when user presses the task panel OK button."""
        self.preCleanup()
        if self.isDirty():
            self.panelGetFields()
        FreeCAD.ActiveDocument.commitTransaction()
        self.cleanup(resetEdit)

    def reject(self, resetEdit=True):
        """reject() ... callback invoked when user presses the task panel Cancel button."""
        self.preCleanup()
        FreeCAD.ActiveDocument.abortTransaction()
        if self.deleteOnReject:
            FreeCAD.ActiveDocument.openTransaction(translate("PathOp", "Uncreate AreaOp Operation"))
            try:
                PathUtil.clearExpressionEngine(self.obj)
                FreeCAD.ActiveDocument.removeObject(self.obj.Name)
            except Exception as ee:
                Path.Log.debug("{}\n".format(ee))
            FreeCAD.ActiveDocument.commitTransaction()
        self.cleanup(resetEdit)
        return True

    def preCleanup(self):
        for page in self.featurePages:
            page.onDirtyChanged(None)
        PathSelection.clear()
        FreeCADGui.Selection.removeObserver(self)
        self.obj.ViewObject.Proxy.clearTaskPanel()
        self.obj.ViewObject.Visibility = self.visibility

    def cleanup(self, resetEdit):
        """cleanup() ... implements common cleanup tasks."""
        self.panelCleanup()
        FreeCADGui.Control.closeDialog()
        if resetEdit:
            FreeCADGui.ActiveDocument.resetEdit()
        FreeCAD.ActiveDocument.recompute()

    def pageDirtyChanged(self, page):
        """pageDirtyChanged(page) ... internal callback"""
        self.buttonBox.button(QtGui.QDialogButtonBox.Apply).setEnabled(self.isDirty())

    def clicked(self, button):
        """clicked(button) ... callback invoked when the user presses any of the task panel buttons."""
        if button == QtGui.QDialogButtonBox.Apply:
            self.panelGetFields()
            self.setClean()
            FreeCAD.ActiveDocument.recompute()

    def modifyStandardButtons(self, buttonBox):
        """modifyStandarButtons(buttonBox) ... callback in case the task panel buttons need to be modified."""
        self.buttonBox = buttonBox
        for page in self.featurePages:
            page.modifyStandardButtons(buttonBox)
        self.pageDirtyChanged(None)

    def panelGetFields(self):
        """panelGetFields() ... invoked to trigger a complete transfer of UI data to the model."""
        Path.Log.track()
        for page in self.featurePages:
            page.pageGetFields()

    def panelSetFields(self):
        """panelSetFields() ... invoked to trigger a complete transfer of the model's properties to the UI."""
        Path.Log.track()
        self.obj.Proxy.checkBase(self.obj)
        for page in self.featurePages:
            page.pageSetFields()

    def panelCleanup(self):
        """panelCleanup() ... invoked before the receiver is destroyed."""
        Path.Log.track()
        for page in self.featurePages:
            page.pageCleanup()

    def open(self):
        """open() ... callback invoked when the task panel is opened."""
        self.selectionFactory()
        FreeCADGui.Selection.addObserver(self)

    def getStandardButtons(self):
        """getStandardButtons() ... returns the Buttons for the task panel."""
        return (
            QtGui.QDialogButtonBox.Ok | QtGui.QDialogButtonBox.Apply | QtGui.QDialogButtonBox.Cancel
        )

    def setupUi(self):
        """setupUi() ... internal function to initialise all pages."""
        Path.Log.track(self.deleteOnReject)

        if self.deleteOnReject and PathOp.FeatureBaseGeometry & self.obj.Proxy.opFeatures(self.obj):
            sel = FreeCADGui.Selection.getSelectionEx()
            for page in self.featurePages:
                if getattr(page, "InitBase", True) and hasattr(page, "addBase"):
                    page.clearBase()
                    page.addBaseGeometry(sel)
            if hasattr(self.obj.Proxy, "initAfterBase"):
                self.obj.Proxy.initAfterBase(self.obj)
                self._sideOffered = hasattr(self.obj, "Side")
                self._sideSetByUser = False

        # Update properties based upon expressions in case expression value has changed
        for prp, expr in self.obj.ExpressionEngine:
            evalExpr = self.obj.evalExpression(expr)
            if not isinstance(evalExpr, (int, float, FreeCAD.Units.Quantity)):
                continue
            val = FreeCAD.Units.Quantity(evalExpr)
            value = val.Value if hasattr(val, "Value") else val
            prop = getattr(self.obj, prp)
            if hasattr(prop, "Value"):
                prop.Value = value
            else:
                prop = value

        self.panelSetFields()

        for page in self.featurePages:
            page.pageRegisterSignalHandlers()

    def updateData(self, obj, prop):
        """updateDate(obj, prop) ... callback invoked whenever a model's property is assigned a value."""
        # Path.Log.track(obj.Label, prop) # creates a lot of noise
        for page in self.featurePages:
            page.pageUpdateData(obj, prop)
        self.updateDeprecationBanner()
        if prop == "Side" and not self._reofferingSide:
            self._sideSetByUser = True
        elif prop == "Workplane" and self._sideOffered and not self._sideSetByUser:
            self._reofferSide()

    def _reofferSide(self):
        """_reofferSide() ... offer Side again for the work plane just chosen.

        A new operation's Side is offered from its selection when the panel
        opens, judged in the work plane the operation inherited from the one
        before it. Another plane turns that judgement around: a slot's walls
        are inside in the plane that faces them and outside in one that does
        not. So the side is offered again when the plane changes, until the
        user sets it by hand."""
        self._reofferingSide = True
        try:
            self.obj.Proxy.initAfterBase(self.obj)
            self.panelSetFields()
        finally:
            self._reofferingSide = False

    def needsFullSpace(self):
        return self.taskPanelLayout >= 2 or any(
            getattr(page, "needsFullSpace", False) for page in self.featurePages
        )

    def updateSelection(self):
        sel = FreeCADGui.Selection.getSelectionEx()
        for page in self.featurePages:
            page.updateSelection(self.obj, sel)

    # SelectionObserver interface
    def addSelection(self, doc, obj, sub, pnt):
        self.updateSelection()

    def removeSelection(self, doc, obj, sub):
        self.updateSelection()

    def setSelection(self, doc):
        self.updateSelection()

    def clearSelection(self, doc):
        self.updateSelection()


class CommandSetStartPoint:
    """Command to set the start point for an operation."""

    def GetResources(self):
        return {
            "Pixmap": "CAM_StartPoint",
            "MenuText": QT_TRANSLATE_NOOP("CAM_SetStartPoint", "Start Point Selection"),
            "ToolTip": QT_TRANSLATE_NOOP("CAM_SetStartPoint", "Selects the start point"),
        }

    def IsActive(self):
        if FreeCAD.ActiveDocument is None:
            return False
        sel = FreeCADGui.Selection.getSelection()
        if not sel:
            return False
        obj = sel[0]
        return obj and hasattr(obj, "StartPoint")

    def setpoint(self, point, o):
        FreeCADGui.Snapper.grid.off()
        obj = self.obj
        obj.StartPoint.x = point.x
        obj.StartPoint.y = point.y
        obj.StartPoint.z = obj.ClearanceHeight.Value
        obj.UseStartPoint = True
        obj.recompute()
        textPoint = f"{obj.StartPoint.x:.2f}, {obj.StartPoint.y:.2f}, {obj.StartPoint.z:.2f}"
        print(f"Set start point for operation {obj.Label} >>> {textPoint}")

    def Activated(self):
        self.obj = FreeCADGui.Selection.getSelection()[0]
        if not hasattr(FreeCADGui, "Snapper"):
            import DraftTools
        FreeCADGui.Snapper.getPoint(callback=self.setpoint)


def Create(res):
    """Create(res) ... generic implementation of a create function.
    res is an instance of CommandResources. It is not expected that the user invokes
    this function directly, but calls the Activated() function of the Command object
    that is created in each operations Gui implementation."""
    FreeCAD.ActiveDocument.openTransaction(f"Create {res.name}")
    if res.job is None:
        FreeCAD.ActiveDocument.abortTransaction()
        raise ValueError("No job selected. Operation creation aborted.")
    try:
        obj = res.objFactory(res.name, obj=None, parentJob=res.job)
        if obj.Proxy:
            obj.ViewObject.Proxy = ViewProvider(obj.ViewObject, res)
            obj.ViewObject.Visibility = True
            FreeCAD.ActiveDocument.commitTransaction()

            obj.ViewObject.Document.setEdit(obj.ViewObject, 0)
            return obj
    except PathUtils.PathNoTCExistsException:
        msg = translate("PathOp", "No suitable tool controller found.\nAborting op creation")
        diag = QtGui.QMessageBox(QtGui.QMessageBox.Warning, "Error", msg)
        diag.setWindowModality(QtCore.Qt.ApplicationModal)
        diag.exec_()
    except PathOp.PathNoTCException:
        Path.Log.warning(translate("PathOp", "No tool controller, aborting op creation"))

    FreeCAD.ActiveDocument.abortTransaction()
    FreeCAD.ActiveDocument.recompute()
    return None


class CommandPathOp:
    """Generic, data driven implementation of a Path operation creation command.
    Instances of this class are stored in all Path operation Gui modules and can
    be used to create said operations with view providers and all."""

    def __init__(self, resources):
        self.res = resources

    def GetResources(self):
        ress = {
            "Pixmap": self.res.pixmap,
            "MenuText": self.res.menuText,
            "ToolTip": self.res.toolTip,
        }
        if self.res.accelKey:
            ress["Accel"] = self.res.accelKey
        return ress

    def IsActive(self):
        if FreeCAD.ActiveDocument is not None:
            for o in FreeCAD.ActiveDocument.Objects:
                if o.Name[:3] == "Job":
                    return True
        return False

    def Activated(self):
        jobs = PathUtils.GetJobs()
        if not jobs:
            return
        job = PathUtils.UserInput.chooseJob(jobs)
        if job is None:
            return  # Abort if no job selected or canceled
        self.res.job = job
        return Create(self.res)

    def setJob(self, job):
        self.res.job = job
        return Create(self.res)


class CommandResources:
    """POD class to hold command specific resources."""

    def __init__(self, name, objFactory, opPageClass, pixmap, menuText, accelKey, toolTip):
        self.name = name
        self.objFactory = objFactory
        self.opPageClass = opPageClass
        self.pixmap = pixmap
        self.menuText = menuText
        self.accelKey = accelKey
        self.toolTip = toolTip
        self.job = None


def SetupOperation(name, objFactory, opPageClass, pixmap, menuText, toolTip, setupProperties=None):
    """SetupOperation(name, objFactory, opPageClass, pixmap, menuText, toolTip, setupProperties=None)
    Creates an instance of CommandPathOp with the given parameters and registers the command with FreeCAD.
    When activated it creates a model with proxy (by invoking objFactory), assigns a view provider to it
    (see ViewProvider in this module) and starts the editor specifically for this operation (driven by opPageClass).
    This is an internal function that is automatically called by the initialisation code for each operation.
    It is not expected to be called manually.
    """

    res = CommandResources(name, objFactory, opPageClass, pixmap, menuText, None, toolTip)

    command = CommandPathOp(res)
    FreeCADGui.addCommand(f"CAM_{name.replace(' ', '_')}", command)

    if setupProperties is not None:
        PathSetupSheet.RegisterOperation(name, objFactory, setupProperties)

    return command


class _AdaptiveTabBar(QtGui.QTabBar):
    """QTabBar that clamps the width of icon-only tabs (empty tabText) to
    iconOnlyMaxWidth. Tabs with a label are left at whatever the native
    style computes for them -- we only ever shrink the hint, never invent one,
    so icon+text tabs keep correct native layout."""

    # Extra width, beyond the icon itself, to accommodate the QSS padding/margin
    # set on QTabBar::tab in IconTabWidget (6px padding each side + ~2px border).
    ICON_PADDING = 14

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.iconOnlyMaxWidth = 24 + self.ICON_PADDING

    def tabSizeHint(self, index):
        size = super().tabSizeHint(index)
        if not self.tabText(index):
            size.setWidth(min(size.width(), self.iconOnlyMaxWidth))
        return size


class IconTabWidget(QtGui.QTabWidget):
    """Tab widget that shows every tab's icon + label when there's room; if the
    full set doesn't fit the available width, it falls back to icon-only tabs
    (label as tooltip) for everything except the active tab. Avoiding the tab
    bar's scroll (< >) buttons this way keeps every tab reachable at a glance.
    """

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.setStyleSheet("QTabWidget::tab-bar { alignment: left; }")
        self.setTabBar(_AdaptiveTabBar())
        tabbar = self.tabBar()
        tabbar.setUsesScrollButtons(False)
        tabbar.setElideMode(QtCore.Qt.ElideNone)
        iconSize = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/General").GetInt(
            "ToolbarIconSize", 24
        )
        tabbar.setIconSize(QtCore.QSize(iconSize, iconSize))
        tabbar.iconOnlyMaxWidth = iconSize + _AdaptiveTabBar.ICON_PADDING
        tabbar.setLayoutDirection(QtCore.Qt.LeftToRight)
        # Force padding and margin to make themes match.
        tabbar.setStyleSheet("""
            QTabBar::tab {
                min-width: 0px;
                padding: 6px;
                margin: 2px;
            }
            """)
        self._tabLabels = {}
        self._updatingLabels = False
        self._filteredAncestors = []
        self.currentChanged.connect(self._updateTabLabels)
        self.currentChanged.connect(self._resizeToCurrentPage)

    def sizeHint(self):
        return self._currentPageSize(super().sizeHint(), "sizeHint")

    def minimumSizeHint(self):
        return self._currentPageSize(super().minimumSizeHint(), "minimumSizeHint")

    def _currentPageSize(self, fallback, hintName):
        current = self.currentWidget()
        if current is None:
            return fallback
        pageSize = getattr(current, hintName)()
        tabBarSize = self.tabBar().sizeHint()
        height = pageSize.height() + tabBarSize.height()
        width = max(pageSize.width(), tabBarSize.width())
        return QtCore.QSize(width, height)

    def hasHeightForWidth(self):
        current = self.currentWidget()
        return current.hasHeightForWidth() if current is not None else False

    def heightForWidth(self, width):
        current = self.currentWidget()
        if current is None or not current.hasHeightForWidth():
            return super().heightForWidth(width)
        return current.heightForWidth(width) + self.tabBar().sizeHint().height()

    def _resizeToCurrentPage(self, _index):
        self.updateGeometry()
        target = self.sizeHint()
        parent = self.parentWidget()
        while parent is not None:
            if isinstance(parent, QtGui.QScrollArea):
                target = target.expandedTo(parent.viewport().size())
                break
            parent = parent.parentWidget()
        self.resize(target)

    def addTab(self, widget, icon, label):
        if self.tabPosition() == QtGui.QTabWidget.West and not icon.isNull():
            pixmap = icon.pixmap(32, 32)
            transform = QtGui.QTransform().rotate(90)
            rotated_pixmap = pixmap.transformed(transform, QtCore.Qt.SmoothTransformation)
            icon = QtGui.QIcon(rotated_pixmap)
        index = super().addTab(widget, icon, "")
        self._tabLabels[index] = label
        self.tabBar().setTabToolTip(index, label)
        self._updateTabLabels(self.currentIndex())
        return index

    def resizeEvent(self, event):
        super().resizeEvent(event)
        self._scheduleUpdate()

    def showEvent(self, event):
        super().showEvent(event)
        self._installAncestorFilters()
        self._scheduleUpdate()

    def hideEvent(self, event):
        self._removeAncestorFilters()
        super().hideEvent(event)

    def _installAncestorFilters(self):
        self._removeAncestorFilters()
        parent = self.parentWidget()
        while parent is not None:
            parent.installEventFilter(self)
            self._filteredAncestors.append(parent)
            parent = parent.parentWidget()

    def _removeAncestorFilters(self):
        for ancestor in self._filteredAncestors:
            try:
                ancestor.removeEventFilter(self)
            except RuntimeError:
                pass  # ancestor's c++ object was deleted before the timer fired
        self._filteredAncestors = []

    def eventFilter(self, obj, event):
        if not isinstance(event, QtCore.QEvent):
            return False
        if event.type() == QtCore.QEvent.Resize:
            self._scheduleUpdate()
        return super().eventFilter(obj, event)

    def _scheduleUpdate(self):
        # Defer until the event loop catches up so ancestor geometry (dock/
        # scroll area) has settled before we measure available width.
        def _deferredUpdate():
            try:
                self._updateTabLabels(self.currentIndex())
            except RuntimeError:
                pass  # widget's c++ object was deleed before the timer fired

        QtCore.QTimer.singleShot(0, _deferredUpdate)

    def _availableWidth(self):
        """Width to fit tabs into: the nearest ancestor QScrollArea's viewport
        if there is one (since that's what actually resizes with the dock),
        otherwise this widget's own width. Confirmed load-bearing: removing
        this in testing made tabs stop reflowing on resize entirely, so
        self.width() alone does not track the real available width here."""
        parent = self.parentWidget()
        while parent is not None:
            if isinstance(parent, QtGui.QScrollArea):
                return parent.viewport().width()
            parent = parent.parentWidget()
        return self.width()

    def _updateTabLabels(self, current):
        """Show every tab's label if they all fit; otherwise only the active tab."""
        if self._updatingLabels or not self._tabLabels:
            return
        self._updatingLabels = True
        try:
            tabbar = self.tabBar()
            for index, label in self._tabLabels.items():
                tabbar.setTabText(index, label)
            if tabbar.sizeHint().width() > self._availableWidth():
                for index, label in self._tabLabels.items():
                    if index != current:
                        tabbar.setTabText(index, "")
        finally:
            self._updatingLabels = False


FreeCADGui.addCommand("CAM_SetStartPoint", CommandSetStartPoint())

FreeCAD.Console.PrintLog("Loading PathOpGui… done\n")
