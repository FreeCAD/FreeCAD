# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 The FreeCAD Project
# SPDX-FileNotice: Part of the FreeCAD project.


import FreeCAD
import FreeCADGui
from PySide.QtCore import QT_TRANSLATE_NOOP


class BIM_Report:
    """The command to create a new BIM Report object."""

    def GetResources(self):
        return {
            "Pixmap": "BIM_Report",
            "MenuText": QT_TRANSLATE_NOOP("BIM_Report", "Report"),
            "ToolTip": QT_TRANSLATE_NOOP(
                "BIM_Report", "Creates a new BIM Report to query model data with SQL"
            ),
        }

    def Activated(self):
        FreeCADGui.addModule("Arch")
        FreeCADGui.doCommand("Arch.makeReport()")

    def IsActive(self):
        return FreeCAD.ActiveDocument is not None


FreeCADGui.addCommand("BIM_Report", BIM_Report())
