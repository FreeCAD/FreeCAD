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

import Path.Dressup.Gui.Base as PathDressupGui
import Path.Dressup.Utils as PathDressup
from Path.Dressup.Array import DressupArray

translate = FreeCAD.Qt.translate


class DressupArrayViewProvider(PathDressupGui.ViewProvider):
    pass


def Create(base, name="DressupArray", obj=None):
    """Create(base, [name="DressupArray", obj=None])
    Creates and returns a dressup for base operation."""
    proxy = DressupArray
    viewProvider = DressupArrayViewProvider if FreeCAD.GuiUp else None
    return PathDressup.create(base, proxy, name, obj, viewProvider)


if FreeCAD.GuiUp:
    # register the FreeCAD command
    Command = PathDressupGui.SetupDressup(
        name="DressupArray",
        objFactory=Create,
        setEditMode=None,
        pixmap="CAM_Dressup",
        menuText=QT_TRANSLATE_NOOP("CAM_DressupArray", "Array"),
        toolTip=QT_TRANSLATE_NOOP("CAM_DressupArray", "Creates an array from a selected toolpath"),
    )
