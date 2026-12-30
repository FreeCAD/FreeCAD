# SPDX-License-Identifier: LGPL-2.1-or-later

# test for FreeCAD issue https://github.com/FreeCAD/FreeCAD/issues/22341

import unittest
import FreeCAD as App
from PySide.QtGui import QApplication

# check if GUI is available
try:
    import FreeCADGui as Gui
    from PySide import QtCore, QtWidgets

    GUI_AVAILABLE = Gui.getMainWindow() is not None
except (ImportError, AttributeError):
    GUI_AVAILABLE = False


class CallableAcceptDialog:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNotNone(dialog, "Dialog box could not be found")
        if dialog is not None:
            QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


class TestSketchAttachmentSupport(unittest.TestCase):
    """
    - Test that Sketch created on selected face of Link object will be supported on that Link object, instead pf original object.
    - Test that Sketch created on selected face of original object will be supported on original object.

    These tests require GUI and will be skipped with freecadcmd.
    """

    def _runCommand(self):
        QtCore.QTimer.singleShot(500, CallableAcceptDialog(self))

        # tested command -- start
        Gui.runCommand("Sketcher_NewSketch", 0)
        # tested command -- end
        Gui.ActiveDocument.resetEdit()

        self.sketchSupport = App.ActiveDocument.Sketch.AttachmentSupport

    def setUp(self):
        """
        Create a document.
        Add a single Box object in the document.
        Add an object of type Part, including a Box object.
        Then create objects of Link type pointed to original:
        - single Box object,
        - Box object inside Part object.
        Recompute document.
        """
        if not GUI_AVAILABLE:
            self.skipTest("GUI not available")

        self.doc = App.newDocument("TestSketchAttachmentSupport")

        # test_attachment_link_to_part, test_attachment_original_part, test_attachment_original_box
        self.box = self.doc.addObject("Part::Box", "Box")

        self.originalPart = self.doc.addObject("App::Part", "OriginalPart")
        self.boxInPart = self.doc.addObject("Part::Box", "BoxInPart")
        self.originalPart.addObject(self.boxInPart)

        self.linkToBox = self.doc.addObject("App::Link", "LinkToBox")
        self.linkToBox.setLink(self.box)

        self.partWithSketch = self.doc.addObject("App::Part", "PartWithSketch")
        self.linkToPart = self.doc.addObject("App::Link", "LinkToPart")
        self.linkToPart.setLink(self.originalPart)
        self.partWithSketch.addObject(self.linkToPart)

        # test_attachment_nested_part
        self.nestedBox = self.doc.addObject("Part::Box", "NestedBox")
        self.parentPart = self.doc.addObject("App::Part", "ParentPart")
        self.nestedPart = self.doc.addObject("App::Part", "NestedPart")
        self.parentPart.addObject(self.nestedPart)
        self.nestedPart.addObject(self.nestedBox)

        self.linkToNestedPart = self.doc.addObject("App::Link", "LinkToNestedPart")
        self.linkToNestedPart.setLink(self.parentPart)

        self.doc.recompute()
        Gui.Selection.clearSelection()

    def tearDown(self):
        if GUI_AVAILABLE and hasattr(self, "doc") and self.doc:
            App.closeDocument(self.doc.Name)

    @unittest.skipIf(not GUI_AVAILABLE, "GUI not available")
    def test_attachment_link_to_part(self):
        Gui.Selection.addSelection(
            self.doc.Name, self.linkToPart.Name, f"{self.boxInPart.Name}.Face6"
        )

        self._runCommand()

        self.assertTrue(App.ActiveDocument.Sketch.isValid())
        self.assertEqual(self.sketchSupport[0][0], self.linkToPart)  # compare support object
        self.assertEqual(self.sketchSupport[0][1][0], "BoxInPart.Face6")  # compare support face

    @unittest.skipIf(not GUI_AVAILABLE, "GUI not available")
    def test_attachment_original_part(self):
        Gui.Selection.addSelection(
            self.doc.Name, self.originalPart.Name, f"{self.boxInPart.Name}.Face6"
        )

        self._runCommand()

        self.assertTrue(App.ActiveDocument.Sketch.isValid())
        self.assertEqual(self.sketchSupport[0][0], self.boxInPart)  # compare support object
        self.assertEqual(self.sketchSupport[0][1][0], "Face6")  # compare support face

    @unittest.skipIf(not GUI_AVAILABLE, "GUI not available")
    def test_attachment_link_to_box(self):
        Gui.Selection.addSelection(self.doc.Name, self.linkToBox.Name, "Face6")

        self._runCommand()

        self.assertTrue(App.ActiveDocument.Sketch.isValid())
        self.assertEqual(self.sketchSupport[0][0], self.linkToBox)  # compare support object
        self.assertEqual(self.sketchSupport[0][1][0], "Face6")  # compare support face

    @unittest.skipIf(not GUI_AVAILABLE, "GUI not available")
    def test_attachment_original_box(self):
        Gui.Selection.addSelection(self.doc.Name, self.box.Name, "Face6")

        self._runCommand()

        self.assertTrue(App.ActiveDocument.Sketch.isValid())
        self.assertEqual(self.sketchSupport[0][0], self.box)  # compare support object
        self.assertEqual(self.sketchSupport[0][1][0], "Face6")  # compare support face

    @unittest.skipIf(not GUI_AVAILABLE, "GUI not available")
    def test_attachment_nested_part(self):
        Gui.Selection.addSelection(
            self.doc.Name,
            self.linkToNestedPart.Name,
            f"{self.nestedPart.Name}.{self.nestedBox.Name}.Face6",
        )

        self._runCommand()

        self.assertTrue(App.ActiveDocument.Sketch.isValid())
        self.assertEqual(self.sketchSupport[0][0], self.linkToNestedPart)  # compare support object
        self.assertEqual(
            self.sketchSupport[0][1][0], f"NestedPart.NestedBox.Face6"
        )  # compare support face
