# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2021 Chris Hennes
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

# OpenSCAD Module GUI Tests

import unittest
import FreeCAD
import FreeCADGui
import OpenSCADCommands
import OpenSCADUtils


class TestAddElement(unittest.TestCase):

    MODULE = "test_add_element"


    def setUp(self):
        if not OpenSCADUtils.getopenscadexe():
            self.skipTest("OpenSCAD executable is required")
        self.assertFalse(FreeCADGui.Control.activeDialog())
        previous_document = FreeCAD.activeDocument()
        if previous_document is not None:
            self.addCleanup(FreeCAD.setActiveDocument, previous_document.Name)
        self.document = FreeCAD.newDocument("OpenSCADAddElementTest")
        self.addCleanup(FreeCAD.closeDocument, self.document.Name)

    def test_add_cube_as_solid(self):
        self.addCleanup(FreeCADGui.Control.closeDialog)
        FreeCADGui.runCommand("OpenSCAD_AddOpenSCADElement", 0)
        self.assertTrue(FreeCADGui.Control.activeDialog())
        forms = FreeCADGui.getMainWindow().findChildren(OpenSCADCommands.AddSCADWidget)
        self.assertEqual(len(forms), 1)
        form = forms[0]
        form.textEdit.setPlainText("cube([10,20,30]);")
        self.assertFalse(form.checkboxmesh.isChecked())
        form.buttonadd.click()
        self.document.recompute()

        self.assertEqual(form.textMsg.toPlainText(), "")
        self.assertEqual(len(self.document.Objects), 1)
        cube = self.document.Objects[0]
        self.assertTrue(cube.isDerivedFrom("Part::Feature"))
        self.assertFalse(cube.Shape.isNull())
        self.assertTrue(cube.Shape.isValid())
        self.assertEqual(len(cube.Shape.Solids), 1)
        self.assertAlmostEqual(cube.Shape.BoundBox.XLength, 10)
        self.assertAlmostEqual(cube.Shape.BoundBox.YLength, 20)
        self.assertAlmostEqual(cube.Shape.BoundBox.ZLength, 30)
        self.assertAlmostEqual(cube.Shape.Volume, 6000)
