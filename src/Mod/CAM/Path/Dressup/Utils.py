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
from PathScripts import PathUtils

import Path
import Path.Base.Util as PathUtil

translate = FreeCAD.Qt.translate


def selection(verbose=False):
    """selection() ... return object if selected one operation or dressup.
    Allow to send error messages to Report view if verbose=True"""
    if FreeCAD.ActiveDocument and FreeCAD.GuiUp:
        import FreeCADGui

        selected = FreeCADGui.Selection.getSelection()
        if len(selected) != 1:
            if verbose:
                Path.Log.warning(translate("CAM_Dressup", "Select one toolpath object\n"))
            return None
        if not selected[0].isDerivedFrom("Path::Feature"):
            if verbose:
                Path.Log.warning(
                    translate("CAM_Dressup", "The selected object is not a toolpath\n")
                )
            return None
        if not isOp(selected[0]):
            if verbose:
                Path.Log.warning(
                    translate("CAM_Dressup", "The selected object is not an operation or dressup\n")
                )
            return None
        return selected[0]

    return None


def isOp(obj):
    """isOp(obj) ... return true if obj is operation or dressup."""
    if not getattr(obj, "Proxy", None):
        return False
    proxy = obj.Proxy.__module__
    return "Path.Op" in proxy or "Path.Dressup" in proxy


# The base of a dressup chain is found in Path.Base.Util, where the work
# plane accessor needs it; it stays reachable here as PathDressup.baseOp.
baseOp = PathUtil.baseOp


def placeWithBase(obj):
    """placeWithBase(obj) ... carry the base operation's frame.

    A dressup generates in the frame its base operation generates in: it
    reads the base's stored path, which is in the base's work plane's frame,
    and stores its own path in that frame. Its Placement positions it, as an
    operation's does, so the simulators, Inspect and the posts read a dressup
    exactly as they read an operation. The frame is never stored on the
    dressup: it is read through the base on every execute and written here."""
    placement = getattr(obj, "Placement", None)
    if placement is None:
        return  # a test double without one
    frame = PathUtil.workplaneForOp(obj)
    if not placement.isSame(frame, 1e-9):
        obj.Placement = frame
    if hasattr(obj, "setEditorMode"):
        obj.setEditorMode("Placement", 1)  # derived from the base operation


def toolController(path, default=None):
    """toolController(path) ... return the tool controller from the base op."""
    return getattr(baseOp(path), "ToolController", default)


def create(base, proxy, name="Dressup", obj=None, viewProvider=None):
    """Create(base, proxy, [name='Dressup', obj=None, viewProvider=None])
    Creates and returns a dressup for base operation"""
    if not base.isDerivedFrom("Path::Feature"):
        Path.Log.error(translate("CAM_Dressup", "Base object is not a path") + "\n")
        return
    if obj is None:
        obj = FreeCAD.ActiveDocument.addObject("Path::FeaturePython", name)
    if job := PathUtils.findParentJob(base):
        job.Proxy.addOperation(obj, before=base, removeBefore=True)
    obj.Proxy = proxy(obj, base)
    if viewProvider:
        obj.ViewObject.Proxy = viewProvider(obj.ViewObject)
        obj.ViewObject.Visibility = True
        obj.Base.Visibility = False
        if getattr(obj, "Stock", None):
            obj.Stock.ViewObject.Visibility = False
    return obj
