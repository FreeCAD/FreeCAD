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

import FreeCADGui
from PathScripts import PathUtils

import Path
import Path.Dressup.Utils as PathDressup


class ViewProvider:
    """Generic view provider for dressup path objects."""

    def __init__(self, vobj):
        self.obj = vobj.Object
        self.vobj = vobj
        vobj.Proxy = self
        self.init = True  # new object flag

    def attach(self, vobj):
        self.obj = vobj.Object
        self.vobj = vobj
        self.panel = None
        self.init = getattr(self, "init", False)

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
        self.init = False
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
