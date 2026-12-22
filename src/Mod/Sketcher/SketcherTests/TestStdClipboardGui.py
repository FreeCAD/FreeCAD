# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

"""Std_Cut, Std_Copy and Std_Paste in sketch edit mode."""

import FreeCAD
import Part

from SketcherTests.GuiTestCase import FreeCADGui, QtCore, QtGui, SketcherGuiTestCase

SKETCHER_DATA = "# Copied from sketcher."


class ForbidDocumentChangeDialog:
    """A task dialog that forbids changes of the document, like most edit dialogs do."""

    def isAllowedAlterDocument(self):
        return False

    def getStandardButtons(self):
        return 0


class TestStdClipboardGui(SketcherGuiTestCase):
    def setUp(self):
        super().setUp()
        FreeCADGui.activateWorkbench("SketcherWorkbench")
        self.doc = FreeCAD.newDocument("StdClipboardGuiTest")
        self.doc.UndoMode = 1
        self.sketch = self.doc.addObject("Sketcher::SketchObject", "Sketch")
        self.sketch.addGeometry(Part.LineSegment(FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(10, 0, 0)))
        self.sketch.addGeometry(
            Part.LineSegment(FreeCAD.Vector(10, 0, 0), FreeCAD.Vector(10, 10, 0))
        )
        self.sketch.addGeometry(Part.Circle(FreeCAD.Vector(30, 10, 0), FreeCAD.Vector(0, 0, 1), 4))
        self.doc.recompute()
        QtGui.QApplication.clipboard().clear()

    def tearDown(self):
        QtGui.QApplication.clipboard().clear()
        super().tearDown()

    def enter_edit(self):
        FreeCADGui.ActiveDocument.setEdit(self.sketch.Name)
        self.flush_gui(300)
        view = FreeCADGui.ActiveDocument.ActiveView
        view.viewTop()
        view.fitAll()
        self.flush_gui(200)
        return view

    def select_edges(self, *edge_numbers):
        FreeCADGui.Selection.clearSelection()
        for number in edge_numbers:
            FreeCADGui.Selection.addSelection(self.doc.Name, self.sketch.Name, f"Edge{number}")
        self.flush_gui(150)

    def action_enabled(self, command):
        """State of the real QAction, i.e. including the edit dialog gate of Command::testActive."""
        # The command states are refreshed from a timer, let it run
        self.pump(450)
        action = FreeCADGui.getMainWindow().findChild(QtGui.QAction, command)
        self.assertIsNotNone(action, command)
        return action.isEnabled()

    def clipboard_text(self):
        return QtGui.QApplication.clipboard().text()

    def press_shortcut(self, key):
        widget = FreeCADGui.ActiveDocument.ActiveView.graphicsView().viewport()
        widget.setFocus()
        self.pump(60)
        for event_type in (QtCore.QEvent.KeyPress, QtCore.QEvent.KeyRelease):
            event = QtGui.QKeyEvent(event_type, key, QtCore.Qt.ControlModifier, "")
            QtGui.QApplication.sendEvent(widget, event)
        self.pump(200)

    def test_std_commands_enabled_in_sketch_edit(self):
        self.enter_edit()
        self.select_edges(1, 2)
        self.assertTrue(self.action_enabled("Std_Copy"))
        self.assertTrue(self.action_enabled("Std_Cut"))
        # nothing to paste yet
        self.assertFalse(self.action_enabled("Std_Paste"))

        FreeCADGui.runCommand("Std_Copy", 0)
        self.flush_gui(100)
        self.assertIn(SKETCHER_DATA, self.clipboard_text())
        self.assertTrue(self.action_enabled("Std_Paste"))

    def test_std_commands_disabled_without_selection_in_sketch_edit(self):
        self.enter_edit()
        FreeCADGui.Selection.clearSelection()
        self.flush_gui(100)
        self.assertFalse(self.action_enabled("Std_Copy"))
        self.assertFalse(self.action_enabled("Std_Cut"))

    def test_std_paste_disabled_for_foreign_clipboard_data_in_sketch_edit(self):
        self.enter_edit()
        QtGui.QApplication.clipboard().setText("not from the sketcher")
        self.assertFalse(self.action_enabled("Std_Paste"))

    def test_std_copy_and_paste_copy_sketch_elements(self):
        self.enter_edit()
        self.select_edges(1, 2)
        count = self.sketch.GeometryCount

        FreeCADGui.runCommand("Std_Copy", 0)
        self.flush_gui(100)
        self.assertIn(SKETCHER_DATA, self.clipboard_text())
        self.assertEqual(self.sketch.GeometryCount, count)

        FreeCADGui.runCommand("Std_Paste", 0)
        self.flush_gui(200)
        self.assertEqual(self.sketch.GeometryCount, count + 2)

    def test_std_cut_removes_sketch_elements(self):
        self.enter_edit()
        self.select_edges(1, 2)
        count = self.sketch.GeometryCount

        FreeCADGui.runCommand("Std_Cut", 0)
        self.flush_gui(200)
        self.assertIn(SKETCHER_DATA, self.clipboard_text())
        self.assertEqual(self.sketch.GeometryCount, count - 2)

        FreeCADGui.runCommand("Std_Paste", 0)
        self.flush_gui(200)
        self.assertEqual(self.sketch.GeometryCount, count)

    def test_ctrl_c_and_ctrl_v_in_sketch_edit(self):
        self.enter_edit()
        self.select_edges(1, 2)
        count = self.sketch.GeometryCount

        self.press_shortcut(QtCore.Qt.Key_C)
        self.assertIn(SKETCHER_DATA, self.clipboard_text())
        self.press_shortcut(QtCore.Qt.Key_V)
        self.assertEqual(self.sketch.GeometryCount, count + 2)

    def test_ctrl_x_in_sketch_edit(self):
        self.enter_edit()
        self.select_edges(3)
        count = self.sketch.GeometryCount

        self.press_shortcut(QtCore.Qt.Key_X)
        self.assertIn(SKETCHER_DATA, self.clipboard_text())
        self.assertEqual(self.sketch.GeometryCount, count - 1)

    def test_std_copy_copies_document_objects_outside_edit(self):
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(self.sketch)
        self.flush_gui(150)
        self.assertTrue(self.action_enabled("Std_Copy"))
        self.assertFalse(self.action_enabled("Std_Cut"))

        FreeCADGui.runCommand("Std_Copy", 0)
        self.flush_gui(100)
        self.assertNotIn(SKETCHER_DATA, self.clipboard_text())
        self.assertTrue(
            QtGui.QApplication.clipboard().mimeData().hasFormat("application/x-documentobject")
        )

        objects = len(self.doc.Objects)
        self.assertTrue(self.action_enabled("Std_Paste"))
        FreeCADGui.runCommand("Std_Paste", 0)
        self.flush_gui(200)
        self.assertEqual(len(self.doc.Objects), objects + 1)

    def test_ctrl_c_ctrl_v_copy_document_objects_outside_edit(self):
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(self.sketch)
        self.flush_gui(150)
        objects = len(self.doc.Objects)

        self.press_shortcut(QtCore.Qt.Key_C)
        self.assertNotIn(SKETCHER_DATA, self.clipboard_text())
        self.press_shortcut(QtCore.Qt.Key_V)
        self.assertEqual(len(self.doc.Objects), objects + 1)

    def test_other_edit_dialog_still_disables_std_commands(self):
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(self.sketch)
        self.flush_gui(150)
        FreeCADGui.runCommand("Std_Copy", 0)
        self.assertTrue(self.action_enabled("Std_Copy"))
        self.assertTrue(self.action_enabled("Std_Paste"))

        FreeCADGui.Control.showDialog(ForbidDocumentChangeDialog())
        self.flush_gui(200)
        try:
            self.assertFalse(self.action_enabled("Std_Copy"))
            self.assertFalse(self.action_enabled("Std_Cut"))
            self.assertFalse(self.action_enabled("Std_Paste"))
        finally:
            FreeCADGui.Control.closeDialog()
            self.flush_gui(100)
        self.assertTrue(self.action_enabled("Std_Copy"))
