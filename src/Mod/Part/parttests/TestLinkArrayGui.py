# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD as App
import FreeCADGui as Gui
from PySide import QtWidgets


class TestLinkArrayGui(unittest.TestCase):
    def setUp(self):
        self.addCleanup(Gui.activateWorkbench, Gui.activeWorkbench().name())
        Gui.activateWorkbench("PartWorkbench")
        self.doc = App.newDocument("LinkArrayReference")
        self.source = self.doc.addObject("Part::Box", "Source")
        self.doc.recompute()
        Gui.Selection.clearSelection()

    def tearDown(self):
        if dialog := Gui.Control.activeTaskDialog():
            dialog.reject()
        Gui.Selection.clearSelection()
        App.closeDocument(self.doc.Name)

    def checkReference(self, command):
        Gui.Selection.addSelection(self.source)
        Gui.runCommand(command)
        Gui.updateGui()
        arrays = self.doc.findObjects("Part::LinkArray")
        self.assertEqual(len(arrays), 1)
        array = arrays[0]
        self.assertEqual(array.ReferenceMode, "Whole shape")
        combo = Gui.getMainWindow().findChild(QtWidgets.QComboBox, "referenceCombo")
        self.assertIsNotNone(combo)
        default = combo.currentIndex()
        self.assertGreaterEqual(default, 0)
        combo.activated.emit(combo.findData(0))  # Origin
        self.assertEqual(array.ReferenceMode, "Origin")
        combo.activated.emit(default)
        self.assertEqual(array.ReferenceMode, "Whole shape")

    def testCircularArrayReference(self):
        self.checkReference("Part_LinkArrayCircular")

    def testPathArrayReference(self):
        self.checkReference("Part_LinkArrayPath")

    def testProjectPointAcceptAndCancel(self):
        array = self.doc.addObject("Part::LinkArrayPath", "Array")
        array.LinkedObject = self.source
        array.Path = (self.source, ["Edge1"])
        array.ReferenceMode = "Whole shape"
        self.doc.recompute()

        def editProjection():
            self.assertTrue(array.ViewObject.doubleClicked())
            Gui.updateGui()
            return Gui.getMainWindow().findChild(QtWidgets.QCheckBox, "projectPoint")

        checkbox = editProjection()
        self.assertFalse(checkbox.isChecked())
        checkbox.click()
        Gui.Control.activeTaskDialog().accept()
        Gui.updateGui()
        self.assertTrue(array.ProjectPoint)

        checkbox = editProjection()
        self.assertTrue(checkbox.isChecked())
        checkbox.click()
        self.assertFalse(array.ProjectPoint)
        Gui.Control.activeTaskDialog().reject()
        Gui.updateGui()
        self.assertTrue(array.ProjectPoint)

    def testPointArrayReference(self):
        self.checkReference("Part_LinkArrayPoint")
