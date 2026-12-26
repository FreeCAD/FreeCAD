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

import FreeCAD
from PySide.QtCore import QT_TRANSLATE_NOOP

import Path
import Path.Base.Util as PathUtil
import Path.Dressup.Gui.Base as PathDressupGui
import Path.Dressup.Utils as PathDressup

__doc__ = """Transform Dressup object. This dressup changes placement of the path."""


translate = FreeCAD.Qt.translate


class ObjectDressup:
    def __init__(self, obj, base):
        obj.addProperty(
            "App::PropertyLink",
            "Base",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "The base path for transform"),
        )
        obj.addProperty(
            "App::PropertyPlacement",
            "LocalOffset",
            "Path",
            QT_TRANSLATE_NOOP("App::Property", "Local offset in workplane of the path"),
        )
        self.obj = obj
        obj.Proxy = self
        obj.Base = base
        self.setEditorModes(obj)

    def dumps(self):
        return

    def loads(self, state):
        return

    def onDocumentRestored(self, obj):
        self.setEditorModes(obj)

    def onChanged(self, obj, prop):
        if prop == "Path" and obj.ViewObject:
            obj.ViewObject.signalChangeIcon()

    def setEditorModes(self, obj):
        obj.setEditorMode("Placement", 0)

    def execute(self, obj):
        if not obj.Base:
            obj.Path = Path.Path()
            Path.Log.warning(translate("TransformDressup", "%s: No base operation") % obj.Label)
            return

        if not obj.Base.isDerivedFrom("Path::Feature"):
            obj.Path = Path.Path()
            Path.Log.warning(
                translate("TransformDressup", "%s: Base object is not derived from Path::Feature")
                % obj.Base.Label
            )
            return

        if not obj.Base.Path.Commands:
            obj.Path = Path.Path()
            Path.Log.warning(
                translate("TransformDressup", "%s: Base operation with empty path") % obj.Base.Label
            )
            return

        PathDressup.placeWithBase(obj)

        placement = obj.LocalOffset
        obj.Path = PathUtil.applyPlacementToPath(placement, obj.Base.Path)

        self.setEditorModes(obj)


class ViewProviderDressup(PathDressupGui.ViewProvider):
    def setEdit(self, vobj, mode=1):
        if mode == 0:
            mode = 1
        return super().setEdit(vobj, mode)

    def unsetEdit(self, vobj, mode=0):
        if mode in (0, 1):
            old_pl = self.obj.Base.Placement
            new_pl = self.obj.Placement
            offset_pl = self.obj.LocalOffset
            self.obj.LocalOffset = old_pl.inverse().multiply(new_pl).multiply(offset_pl)
        super().unsetEdit(vobj, mode)


def Create(base, name="DressupTransform", obj=None):
    """Create(base, [name="Dressup", obj=None])
    Creates and returns a dressup for base operation."""
    proxy = ObjectDressup
    viewProvider = ViewProviderDressup if FreeCAD.GuiUp else None
    return PathDressup.create(base, proxy, name, obj, viewProvider)


if FreeCAD.GuiUp:
    # register the FreeCAD command
    Command = PathDressupGui.SetupDressup(
        name="DressupTransform",
        objFactory=Create,
        setEditMode=1,
        pixmap="CAM_Dressup",
        menuText=QT_TRANSLATE_NOOP("CAM_DressupArray", "Transform"),
        toolTip=QT_TRANSLATE_NOOP("CAM_DressupArray", "Transform selected path"),
    )
