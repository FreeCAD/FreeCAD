# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2024 Yorik van Havre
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

"""Displays IfcOpenShell availability and external dependency management guidance."""

import FreeCAD
import FreeCADGui

translate = FreeCAD.Qt.translate
QT_TRANSLATE_NOOP = FreeCAD.Qt.QT_TRANSLATE_NOOP


class IFC_UpdateIOS:
    """Displays dependency information, retaining the existing command identifier."""

    def GetResources(self):
        return {
            "Pixmap": "IFC",
            "MenuText": QT_TRANSLATE_NOOP("IFC_UpdateIOS", "IfcOpenShell Information"),
            "ToolTip": QT_TRANSLATE_NOOP(
                "IFC_UpdateIOS", "Shows IfcOpenShell availability and installation instructions"
            ),
        }

    def Activated(self):
        """Shows dependency information without modifying the Python environment."""

        from PySide import QtGui

        try:
            import ifcopenshell
        except ImportError:
            text = translate("BIM", "IfcOpenShell is not available. IFC support is disabled.")
        else:
            text = translate("BIM", "IfcOpenShell version: %1").replace(
                "%1", str(ifcopenshell.version)
            )
        text += "\n\n" + translate(
            "BIM",
            "Install or update IfcOpenShell using the package manager for FreeCAD's Python environment, "
            "or update your FreeCAD distribution. Restart FreeCAD after changing its dependencies.",
        )
        text += "\n\nhttps://wiki.freecad.org/IfcOpenShell"
        QtGui.QMessageBox.information(
            FreeCADGui.getMainWindow(),
            translate("BIM", "IfcOpenShell Information"),
            text,
        )


FreeCADGui.addCommand("IFC_UpdateIOS", IFC_UpdateIOS())
