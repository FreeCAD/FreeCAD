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

__title__ = "CAM Dressup UI base classes"
__doc__ = "Base classes and framework for CAM dressup's UI"

import FreeCAD
import FreeCADGui
from PathScripts import PathUtils

import Path
import Path.Dressup.Utils as PathDressup

translate = FreeCAD.Qt.translate


class ViewProvider:
    """Generic view provider for dressup path objects."""

    def __init__(self, vobj):
        self.obj = vobj.Object
        self.vobj = vobj
        self.deleteOnReject = True

    def attach(self, vobj):
        self.obj = vobj.Object
        self.vobj = vobj
        self.deleteOnReject = getattr(self, "deleteOnReject", False)
        self.panel = None

        # Keep base op only inside Base link
        if getattr(self.obj, "Base", None):
            for i in self.obj.Base.InList:
                if self.obj.Base in getattr(i, "Group", []):
                    i.Group = [o for o in i.Group if o != self.obj.Base]
                    break
            if self.obj.Base.ViewObject:
                self.obj.Base.ViewObject.Visibility = False

    def claimChildren(self):
        return [self.obj.Base]

    def setEdit(self, vobj, mode=0):
        if mode == 0:
            FreeCADGui.Control.closeDialog()
            if self.panel:
                FreeCADGui.Control.showDialog(self.panel)
        if mode == 1:
            FreeCADGui.Control.closeDialog()
            FreeCADGui.runCommand("Std_TransformManip")
        self.deleteOnReject = False
        return True

    def unsetEdit(self, vobj, mode=0):
        if mode == 0 and hasattr(self.panel, "abort"):
            self.panel.abort()

    def onDelete(self, vobj=None, args=None):
        Path.Log.debug("Deleting Dressup")

        for attr, _ in getattr(vobj.Object, "ExpressionEngine", []):
            vobj.Object.clearExpression(attr)

        # Return back base op to the project and make visible
        if base := getattr(vobj.Object, "Base", None):
            base.Visibility = True
            if job := PathUtils.findParentJob(vobj.Object):
                before = None if args and "group_recursive_deletion" in args else vobj.Object
                job.Proxy.addOperation(base, before=before)
            vobj.Object.Base = None
        return True

    def dumps(self):
        return

    def loads(self, state):
        return

    def clearTaskPanel(self):
        self.panel = None

    def getIcon(self):
        if getattr(PathDressup.baseOp(self.obj), "Active", True):
            return ":/icons/CAM_Dressup.svg"
        else:
            return ":/icons/CAM_OpActive.svg"


def Create(res):
    """Create(res) ... generic implementation of a create function.
    res is an instance of CommandResources. It is not expected that the user invokes
    this function directly, but calls the Activated() function of the Command object
    that is created in each operations Gui implementation."""

    FreeCAD.ActiveDocument.openTransaction(f"Create {res.name}")
    obj = res.objFactory(res.base, res.name, obj=None)
    if res.setEditMode is not None:
        if res.setEditMode == 1:  # open Transform task panel
            FreeCAD.ActiveDocument.recompute()
            FreeCADGui.Selection.clearSelection()
            FreeCADGui.Selection.addSelection(obj)
        obj.ViewObject.Document.setEdit(obj.ViewObject, res.setEditMode)
    else:
        FreeCAD.ActiveDocument.recompute()
    FreeCAD.ActiveDocument.commitTransaction()

    return obj


class CommandPathDressup:
    """Generic, data driven implementation of a Path dressup creation command.
    Instances of this class are stored in all Path dressup Gui modules and can
    be used to create dressup with view providers and all."""

    def __init__(self, resources):
        self.res = resources

    def GetResources(self):
        ress = {
            "Pixmap": self.res.pixmap,
            "MenuText": self.res.menuText,
            "ToolTip": self.res.toolTip,
        }
        return ress

    def IsActive(self):
        sel = PathDressup.selection()
        return bool(sel)

    def Activated(self):
        self.res.base = PathDressup.selection(verbose=True)
        return Create(self.res)


class CommandResources:
    """POD class to hold command specific resources."""

    def __init__(self, name, objFactory, setEditMode, pixmap, menuText, toolTip):
        self.name = name
        self.objFactory = objFactory
        self.setEditMode = setEditMode
        self.pixmap = pixmap
        self.menuText = menuText
        self.toolTip = toolTip
        self.base = None


def SetupDressup(name, objFactory, setEditMode, pixmap, menuText, toolTip):
    """SetupDressup(name, objFactory, setEditMode, pixmap, menuText, toolTip)
    Creates an instance of CommandPathDressup with the given parameters and registers the command with FreeCAD.
    When activated it creates dressup for given operation with proxy (by invoking objFactory) and
    assigns a view provider to it.
    This is an internal function that is automatically called by the initialisation code for each dressup.
    It is not expected to be called manually.
    """
    res = CommandResources(name, objFactory, setEditMode, pixmap, menuText, toolTip)
    command = CommandPathDressup(res)
    FreeCADGui.addCommand(f"CAM_{name.replace(' ', '_')}", command)
    return command
