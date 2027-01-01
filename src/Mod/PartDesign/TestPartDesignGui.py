# SPDX-License-Identifier: LGPL-2.1-or-later

# **************************************************************************
#   Copyright (c) 2011 Juergen Riegel <FreeCAD@juergen-riegel.net>        *
#                                                                         *
#   This file is part of the FreeCAD CAx development system.              *
#                                                                         *
#   This program is free software; you can redistribute it and/or modify  *
#   it under the terms of the GNU Lesser General Public License (LGPL)    *
#   as published by the Free Software Foundation; either version 2 of     *
#   the License, or (at your option) any later version.                   *
#   for detail see the LICENCE text file.                                 *
#                                                                         *
#   FreeCAD is distributed in the hope that it will be useful,            *
#   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
#   GNU Library General Public License for more details.                  *
#                                                                         *
#   You should have received a copy of the GNU Library General Public     *
#   License along with FreeCAD; if not, write to the Free Software        *
#   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
#   USA                                                                   *
# **************************************************************************

import FreeCAD
import FreeCADGui
import os
import sys
import unittest
import Sketcher
import Part
import PartDesign
import PartDesignGui
import tempfile

from PySide import QtGui, QtCore
from PySide.QtGui import QApplication

from PartDesignTests.TestMaterial import TestMaterial
from PartDesignTests.TestActiveObject import TestActiveObject
from PartDesignTests.TestSuppressed import TestSuppressedStrikethrough
from PartDesignTests.TestTaskDialogAccept import TestTaskDialogAccept


# timer runs this class in order to access modal dialog
class CallableCheckWorkflow:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNotNone(dialog, "Dialog box could not be found")
        if dialog is not None:
            dialogcheck = CallableCheckDialogWasClosed(self.test)
            QtCore.QTimer.singleShot(500, dialogcheck)
            QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


class CallableCheckDialogWasClosed:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNone(dialog, "Dialog box was not closed by accept()")


class CallableCheckWarning:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNotNone(dialog, "Input dialog box could not be found")
        if dialog is not None:
            QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


class CallableComboBox:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNotNone(dialog, "Warning dialog box could not be found")
        if dialog is not None:
            cbox = dialog.findChild(QtGui.QComboBox)
            self.test.assertIsNotNone(cbox, "ComboBox widget could not be found")
            if cbox is not None:
                QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


class CallableCheckExemptionDialog:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        if dialog is not None:
            dialogcheck = CallableCheckExemptionDialogWasClosed(self.test)
            QtCore.QTimer.singleShot(100, dialogcheck)
            QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


class CallableCheckExemptionDialogWasClosed:
    def __init__(self, test):
        self.test = test

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        self.test.assertIsNone(dialog, "Dialog box was not closed by accept()")


class CallableRecordDialog:
    def __init__(self):
        self.dialogs = []

    def __call__(self):
        dialog = QApplication.activeModalWidget()
        if dialog is not None:
            self.dialogs.append(
                dialog.text() if isinstance(dialog, QtGui.QMessageBox) else dialog.windowTitle()
            )
            QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))


App = FreeCAD
Gui = FreeCADGui


# ---------------------------------------------------------------------------
# define the test cases to test the FreeCAD PartDesign module
# ---------------------------------------------------------------------------
class PartDesignGuiTestCases(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("SketchGuiTest")

    def testRefuseToMoveSingleFeature(self):
        FreeCAD.Console.PrintMessage(
            "Testing refuse to move the feature with dependencies from one body to another\n"
        )
        self.BodySource = self.Doc.addObject("PartDesign::Body", "Body")
        Gui.activateView("Gui::View3DInventor", True)
        Gui.activeView().setActiveObject("pdbody", self.BodySource)

        self.BoxObj = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        self.BoxObj.Length = 10.0
        self.BoxObj.Width = 10.0
        self.BoxObj.Height = 10.0
        self.BodySource.addObject(self.BoxObj)

        App.ActiveDocument.recompute()

        self.Sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        self.Sketch.AttachmentSupport = (self.BoxObj, ("Face3",))
        self.Sketch.MapMode = "FlatFace"
        self.BodySource.addObject(self.Sketch)

        geoList = []
        geoList.append(Part.LineSegment(App.Vector(2.0, 8.0, 0), App.Vector(8.0, 8.0, 0)))
        geoList.append(Part.LineSegment(App.Vector(8.0, 8.0, 0), App.Vector(8.0, 2.0, 0)))
        geoList.append(Part.LineSegment(App.Vector(8.0, 2.0, 0), App.Vector(2.0, 2.0, 0)))
        geoList.append(Part.LineSegment(App.Vector(2.0, 2.0, 0), App.Vector(2.0, 8.0, 0)))
        self.Sketch.addGeometry(geoList, False)
        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 0))
        conList.append(Sketcher.Constraint("Horizontal", 2))
        conList.append(Sketcher.Constraint("Vertical", 1))
        conList.append(Sketcher.Constraint("Vertical", 3))
        self.Sketch.addConstraint(conList)

        self.Pad = self.Doc.addObject("PartDesign::Pad", "Pad")
        self.Pad.Profile = self.Sketch
        self.Pad.Length = 10.000000
        self.Pad.Length2 = 100.000000
        self.Pad.Type = 0
        self.Pad.UpToFace = None
        self.Pad.Reversed = 0
        self.Pad.SideType = "One side"
        self.Pad.Offset = 0.000000

        self.BodySource.addObject(self.Pad)

        self.Doc.recompute()
        Gui.ActiveDocument.ActiveView.sendMessage("ViewFit")

        self.BodyTarget = self.Doc.addObject("PartDesign::Body", "Body")

        Gui.Selection.addSelection(App.ActiveDocument.Pad)
        cobj = CallableCheckWarning(self)
        QtCore.QTimer.singleShot(500, cobj)
        Gui.runCommand("PartDesign_MoveFeature")
        # assert dependencies of the Sketch
        self.assertEqual(len(self.BodySource.Group), 3, "Source body feature count is wrong")
        self.assertEqual(len(self.BodyTarget.Group), 0, "Target body feature count is wrong")

    def testMoveSingleFeature(self):
        FreeCAD.Console.PrintMessage("Testing moving one feature from one body to another\n")
        self.BodySource = self.Doc.addObject("PartDesign::Body", "Body")
        Gui.activateView("Gui::View3DInventor", True)
        Gui.activeView().setActiveObject("pdbody", self.BodySource)

        self.Sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        self.BodySource.addObject(self.Sketch)
        self.Sketch.AttachmentSupport = (self.BodySource.Origin.OriginFeatures[3], [""])
        self.Sketch.MapMode = "FlatFace"

        geoList = []
        geoList.append(
            Part.LineSegment(
                App.Vector(-10.000000, 10.000000, 0), App.Vector(10.000000, 10.000000, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(10.000000, 10.000000, 0), App.Vector(10.000000, -10.000000, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(10.000000, -10.000000, 0), App.Vector(-10.000000, -10.000000, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(-10.000000, -10.000000, 0), App.Vector(-10.000000, 10.000000, 0)
            )
        )
        self.Sketch.addGeometry(geoList, False)
        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 0))
        conList.append(Sketcher.Constraint("Horizontal", 2))
        conList.append(Sketcher.Constraint("Vertical", 1))
        conList.append(Sketcher.Constraint("Vertical", 3))
        self.Sketch.addConstraint(conList)

        self.Pad = self.Doc.addObject("PartDesign::Pad", "Pad")
        self.BodySource.addObject(self.Pad)
        self.Pad.Profile = self.Sketch
        self.Pad.Length = 10.000000
        self.Pad.Length2 = 100.000000
        self.Pad.Type = 0
        self.Pad.UpToFace = None
        self.Pad.Reversed = 0
        self.Pad.SideType = "One side"
        self.Pad.Offset = 0.000000

        self.Doc.recompute()
        Gui.ActiveDocument.ActiveView.sendMessage("ViewFit")

        self.BodyTarget = self.Doc.addObject("PartDesign::Body", "Body")

        Gui.Selection.addSelection(App.ActiveDocument.Pad)
        cobj = CallableComboBox(self)
        QtCore.QTimer.singleShot(500, cobj)
        Gui.runCommand("PartDesign_MoveFeature")
        # assert dependencies of the Sketch
        self.Doc.recompute()

        self.assertFalse(
            self.Sketch.AttachmentSupport[0][0] in self.BodySource.Origin.OriginFeatures
        )
        self.assertTrue(
            self.Sketch.AttachmentSupport[0][0] in self.BodyTarget.Origin.OriginFeatures
        )
        self.assertEqual(len(self.BodySource.Group), 0, "Source body feature count is wrong")
        self.assertEqual(len(self.BodyTarget.Group), 2, "Target body feature count is wrong")

    def tearDown(self):
        FreeCAD.closeDocument("SketchGuiTest")


class PartDesignTransformed(unittest.TestCase):
    def setUp(self):
        self.Doc = App.newDocument("PartDesignTransformed")
        self.Body = self.Doc.addObject("PartDesign::Body", "Body")
        self.BoxObj = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        self.BoxObj.Length = 10.0
        self.BoxObj.Width = 10.0
        self.BoxObj.Height = 10.0
        App.ActiveDocument.recompute()
        # not adding box to the body to imitate undertermined workflow
        tempDir = tempfile.gettempdir()
        self.TempDoc = os.path.join(tempDir, "PartDesignTransformed.FCStd")
        if os.path.exists(self.TempDoc):
            os.remove(self.TempDoc)
        App.ActiveDocument.saveAs(self.TempDoc)
        App.closeDocument("PartDesignTransformed")

    def tearDown(self):
        # closing doc
        if App.ActiveDocument is not None and App.ActiveDocument.Name == PartDesignTransformed:
            App.closeDocument("PartDesignTransformed")
        # print ("omit closing document for debugging")

    def testMultiTransformCase(self):
        App.Console.PrintMessage("Testing applying MultiTransform to the Box outside the body\n")
        App.open(self.TempDoc)
        App.setActiveDocument("PartDesignTransformed")
        Gui.Selection.addSelection(App.ActiveDocument.Box)

        workflowcheck = CallableCheckWorkflow(self)
        QtCore.QTimer.singleShot(500, workflowcheck)
        Gui.runCommand("PartDesign_MultiTransform")

        App.closeDocument("PartDesignTransformed")


class TestTransformOutsideBody(unittest.TestCase):
    def setUp(self):
        self.Doc = App.newDocument("TestTransformOutsideBody")
        self.Body = self.Doc.addObject("PartDesign::Body", "Body")
        self.Inside = self.Body.newObject("PartDesign::AdditiveBox", "Inside")
        self.Outside = self.Doc.addObject("PartDesign::AdditiveBox", "Outside")
        self.Doc.recompute()

    def tearDown(self):
        Gui.getDocument(self.Doc.Name).resetEdit()
        App.closeDocument(self.Doc.Name)

    def testTransformFeatureOutsideBody(self):
        guiDoc = Gui.getDocument(self.Doc.Name)
        self.assertTrue(guiDoc.setEdit(self.Outside.Name, 1))
        self.assertEqual(guiDoc.getInEdit().Object, self.Outside)

    def testTransformFeatureInsideBodyMovesBody(self):
        guiDoc = Gui.getDocument(self.Doc.Name)
        self.assertTrue(guiDoc.setEdit(self.Inside.Name, 1))
        self.assertEqual(guiDoc.getInEdit().Object, self.Body)


class CreateSketch(unittest.TestCase):

    def testPDCreateSketch(self):
        App.Console.PrintMessage("Testing the creation of a sketch\n")
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/PartDesign")
        useAttachmentSaved = param.GetBool("NewSketchUseAttachmentDialog", False)
        param.SetBool("NewSketchUseAttachmentDialog", False)
        App.newDocument()
        App.activeDocument().addObject("PartDesign::Body", "Body")
        App.ActiveDocument.getObject("Body").Label = "Body"
        App.ActiveDocument.getObject("Body").AllowCompound = True
        FreeCADGui.activateView("Gui::View3DInventor", True)
        FreeCADGui.activeView().setActiveObject("pdbody", App.activeDocument().Body)
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.runCommand("Std_OrthographicCamera", 1)
        workflowcheck = CallableCheckExemptionDialog(self)
        QtCore.QTimer.singleShot(100, workflowcheck)
        FreeCADGui.runCommand("PartDesign_CompSketches", 0)
        activeDialog = FreeCADGui.Control.activeDialog()
        self.assertIsNotNone(activeDialog)
        if activeDialog is not None:
            FreeCADGui.Control.closeDialog()
        App.closeDocument(App.ActiveDocument.Name)
        param.SetBool("NewSketchUseAttachmentDialog", useAttachmentSaved)


class TestBooleanSelection(unittest.TestCase):

    def testArrayOccurrencesSurviveCollapseInBothWorkbenches(self):
        doc = App.newDocument("BooleanArrayOccurrences")
        try:
            source = doc.addObject("Part::Box", "Source")
            source.Length, source.Width, source.Height = 1, 2, 2
            array = doc.addObject("App::Link", "Array")
            array.setLink(source)
            array.ElementCount = 4
            body = doc.addObject("PartDesign::Body", "Body")
            base = body.newObject("PartDesign::AdditiveBox", "BaseBox")
            base.Length = base.Width = base.Height = 10
            doc.recompute()
            for element, offset in zip(array.ElementList, (1, 3, 5, 7)):
                element.LinkPlacement.Base = App.Vector(offset, 0, 0)
            doc.recompute()
            Gui.Selection.clearSelection()
            for index in (0, 1, 2):
                Gui.Selection.addSelection(doc.Name, array.Name, f"{index}.Face1")
            Gui.runCommand("Part_Fuse")
            self.assertEqual(len(doc.Fusion.Shapes), 3)
            self.assertAlmostEqual(doc.Fusion.Shape.Volume, 12)

            array.ShowElement = False
            doc.recompute()
            self.assertFalse(array.ShowElement)
            self.assertAlmostEqual(doc.Fusion.Shape.Volume, 12)

            from BOPTools.SplitFeatures import cmdCreateBooleanFragmentsFeature

            Gui.Selection.clearSelection()
            for index in (0, 1, 2):
                Gui.Selection.addSelection(doc.Name, array.Name, f"{index}.Face1")
            cmdCreateBooleanFragmentsFeature("Fragments", "Standard")
            self.assertEqual(len(doc.Fragments.Objects), 3)
            self.assertAlmostEqual(doc.Fragments.Shape.Volume, 12)

            Gui.activeView().setActiveObject("pdbody", body)
            Gui.Selection.clearSelection()
            for index in (0, 1):
                Gui.Selection.addSelection(doc.Name, array.Name, f"{index}.Face1")
            Gui.runCommand("PartDesign_Boolean")
            window = Gui.getMainWindow()
            operation = window.findChild(QtGui.QComboBox, "comboType")
            operation.setCurrentIndex(1)
            window.findChild(QtGui.QToolButton, "buttonBodyAdd").click()
            Gui.Selection.addSelection(doc.Name, array.Name, "2.Face1")
            self.assertEqual(len(doc.Boolean.Group), 3)
            self.assertAlmostEqual(doc.Boolean.Shape.Volume, 988)

            window.findChild(QtGui.QToolButton, "buttonBodyRemove").click()
            Gui.Selection.addSelection(doc.Name, array.Name, "2.Face1")
            self.assertEqual(len(doc.Boolean.Group), 2)
            self.assertAlmostEqual(doc.Boolean.Shape.Volume, 992)
            window.findChild(QtGui.QToolButton, "buttonBodyAdd").click()
            Gui.Selection.addSelection(doc.Name, array.Name, "2.Face1")
            self.assertEqual(len(doc.Boolean.Group), 3)
            Gui.Control.activeTaskDialog().accept()

            with tempfile.TemporaryDirectory() as directory:
                path = os.path.join(directory, "ArrayOccurrences.FCStd")
                doc.saveAs(path)
                App.closeDocument(doc.Name)
                doc = App.openDocument(path)
                doc.recompute()
                self.assertFalse(doc.Array.ShowElement)
                self.assertAlmostEqual(doc.Fusion.Shape.Volume, 12)
                self.assertAlmostEqual(doc.Boolean.Shape.Volume, 988)
                doc.Array.ElementCount = 2
                doc.recompute()
                self.assertEqual(len(doc.Fusion.Shapes), 3)
                self.assertEqual(len(doc.Boolean.Group), 3)
                self.assertIn("Link broken", doc.Fusion.Shapes[2].getStatusString())
                self.assertIn("Link broken", doc.Boolean.Group[2].getStatusString())
        finally:
            Gui.Selection.clearSelection()
            if Gui.Control.activeDialog():
                Gui.Control.closeDialog()
            App.closeDocument(doc.Name)

    def testPreselectionUsesTipAndLinkTools(self):
        doc = App.newDocument("BooleanSelection")
        try:
            body = doc.addObject("PartDesign::Body", "Result")
            base = body.newObject("PartDesign::AdditiveBox", "EarlyFeature")
            base.Length = base.Width = base.Height = 10
            later = body.newObject("PartDesign::AdditiveBox", "LaterFeature")
            later.Placement.Base = App.Vector(5, 0, 0)
            source = doc.addObject("Part::Box", "ToolSource")
            source.Length, source.Width, source.Height = 1, 2, 2
            links = []
            for offset in (2, 4, 6):
                link = doc.addObject("App::Link", "ToolLink")
                link.setLink(source)
                link.LinkCopyOnChange = "Disabled"
                link.LinkPlacement.Base = App.Vector(offset, 0, 0)
                links.append(link)
            doc.recompute()

            Gui.activateView("Gui::View3DInventor", True)
            Gui.activeView().setActiveObject("pdbody", body)
            Gui.Selection.clearSelection()
            Gui.Selection.addSelection(links[0])
            Gui.Selection.addSelection(base)
            Gui.Selection.addSelection(links[1])
            Gui.runCommand("PartDesign_Boolean")

            boolean = doc.getObject("Boolean")
            self.assertIsNotNone(boolean)
            self.assertEqual(boolean.BaseFeature, later)
            self.assertEqual(later.BaseFeature, base)
            self.assertEqual(body.Tip, boolean)
            self.assertEqual(boolean.Group, links[:2])

            window = Gui.getMainWindow()
            operation = window.findChild(QtGui.QComboBox, "comboType")
            operation.setCurrentIndex(1)
            self.assertAlmostEqual(boolean.Shape.Volume, later.Shape.Volume - 8)
            add = window.findChild(QtGui.QToolButton, "buttonBodyAdd")
            remove = window.findChild(QtGui.QToolButton, "buttonBodyRemove")
            add.click()
            remove.click()
            self.assertFalse(add.isChecked())
            add.click()
            self.assertFalse(remove.isChecked())
            Gui.Selection.addSelection(doc.Name, links[2].Name, "Face1")
            self.assertEqual(boolean.Group, links)

            tools = window.findChild(QtGui.QListWidget, "listWidgetBodies")
            tools.setCurrentRow(1)
            tools.setFocus()
            Gui.updateGui()
            delete_key = (
                QtCore.Qt.Key_Backspace if sys.platform == "darwin" else QtCore.Qt.Key_Delete
            )
            event = QtGui.QKeyEvent(QtCore.QEvent.KeyPress, delete_key, QtCore.Qt.NoModifier)
            QApplication.sendEvent(tools, event)
            self.assertEqual(boolean.Group, [links[0], links[2]])
            self.assertAlmostEqual(boolean.Shape.Volume, later.Shape.Volume - 8)
            self.assertFalse(later.Shape.isNull())
            self.assertTrue(all(doc.getObject(link.Name) for link in links))

            Gui.Control.activeTaskDialog().accept()
            self.assertFalse(Gui.Control.activeDialog())
            self.assertEqual(boolean.Group, [links[0], links[2]])
        finally:
            Gui.Selection.clearSelection()
            if Gui.Control.activeDialog():
                Gui.Control.closeDialog()
            App.closeDocument(doc.Name)


class CreateBody(unittest.TestCase):
    def runCreateBody(self):
        recorder = CallableRecordDialog()
        timer = QtCore.QTimer()
        timer.setSingleShot(True)
        timer.timeout.connect(recorder)
        timer.start(500)
        Gui.runCommand("PartDesign_Body")
        timer.stop()
        return recorder.dialogs

    def testCreateBodyIgnoresSelectionInOtherDocument(self):
        docA = App.newDocument("CreateBodyDocA")
        box = docA.addObject("Part::Box", "Box")
        docA.recompute()
        Gui.Selection.clearSelection()
        Gui.Selection.addSelection(box)
        docB = App.newDocument("CreateBodyDocB")
        try:
            self.assertEqual(self.runCreateBody(), [])
            bodies = [obj for obj in docB.Objects if obj.isDerivedFrom("PartDesign::Body")]
            self.assertEqual(len(bodies), 1)
            self.assertIsNone(bodies[0].BaseFeature)
        finally:
            App.closeDocument(docB.Name)
            App.closeDocument(docA.Name)

    def testCreateBodyUsesSelectionInActiveDocument(self):
        doc = App.newDocument("CreateBodyDoc")
        box = doc.addObject("Part::Box", "Box")
        doc.recompute()
        Gui.Selection.clearSelection()
        Gui.Selection.addSelection(box)
        try:
            self.assertEqual(self.runCreateBody(), [])
            bodies = [obj for obj in doc.Objects if obj.isDerivedFrom("PartDesign::Body")]
            self.assertEqual(len(bodies), 1)
            self.assertEqual(bodies[0].BaseFeature, box)
        finally:
            App.closeDocument(doc.Name)


# class PartDesignGuiTestCases(unittest.TestCase):
#   def setUp(self):
#       self.Doc = FreeCAD.newDocument("SketchGuiTest")
#
#   def testBoxCase(self):
#       self.Box = self.Doc.addObject('PartDesign::SketchObject','SketchBox')
#       self.Box.addGeometry(Part.LineSegment(App.Vector(-99.230339,36.960674,0),App.Vector(69.432587,36.960674,0)))
#       self.Box.addGeometry(Part.LineSegment(App.Vector(69.432587,36.960674,0),App.Vector(69.432587,-53.196629,0)))
#       self.Box.addGeometry(Part.LineSegment(App.Vector(69.432587,-53.196629,0),App.Vector(-99.230339,-53.196629,0)))
#       self.Box.addGeometry(Part.LineSegment(App.Vector(-99.230339,-53.196629,0),App.Vector(-99.230339,36.960674,0)))
#
#   def tearDown(self):
#       #closing doc
#       FreeCAD.closeDocument("SketchGuiTest")


class TestShapeBinder(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestShapeBinder")

    def testDefaultColor(self):
        """
        A shape binder uses a different default color than a Part feature.
        This color must still be set after its creation.
        """
        self.Body = self.Doc.addObject("PartDesign::Body", "Body")
        self.Box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        self.Body.addObject(self.Box)
        self.Doc.recompute()
        binder = self.Doc.addObject("PartDesign::ShapeBinder", "ShapeBinder")
        binder.Support = [(self.Box, "Face1")]

        grp = App.ParamGet("User parameter:BaseApp/Preferences/Mod/PartDesign")
        packed_color = grp.GetUnsigned("DefaultDatumColor", 0xFFD70099)
        r, g, b, a = binder.ViewObject.ShapeColor
        color = (
            int(r * 255.0 + 0.5) << 24
            | int(g * 255.0 + 0.5) << 16
            | int(b * 255.0 + 0.5) << 8
            | int(a * 255.0 + 0.5)
        )

        self.assertEqual(packed_color, color)

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)


class TestSubShapeBinder(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestSubShapeBinder")

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)

    def testDefaultColor(self):
        """
        A sub-shape binder uses a different default color than a Part feature.
        This color must still be set after its creation.
        """
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        body.addObject(box)

        self.Doc.recompute()
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = [(box, ("Face1"))]

        grp = App.ParamGet("User parameter:BaseApp/Preferences/Mod/PartDesign")
        packed_color = grp.GetUnsigned("DefaultDatumColor", 0xFFD70099)
        r, g, b, a = binder.ViewObject.ShapeColor
        color = (
            int(r * 255.0 + 0.5) << 24
            | int(g * 255.0 + 0.5) << 16
            | int(b * 255.0 + 0.5) << 8
            | int(a * 255.0 + 0.5)
        )

        self.assertEqual(packed_color, color)


class TestHoleTaskPanel(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestHoleTaskPanel")
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = box.Width = box.Height = 20
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.Placement.Base = App.Vector(10, 10, 20)
        sketch.addGeometry(Part.Circle(App.Vector(0, 0, 0), App.Vector(0, 0, 1), 3), False)
        self.Hole = body.newObject("PartDesign::Hole", "Hole")
        self.Hole.Profile = sketch
        self.Hole.ThreadType = "ISOMetricProfile"
        self.Hole.ThreadSize = "M6x1.0"
        self.Hole.Threaded = True
        self.Doc.recompute()

    def tearDown(self):
        Gui.Control.closeDialog()
        FreeCAD.closeDocument(self.Doc.Name)

    def testCustomDrillDiameter(self):
        Gui.getDocument(self.Doc.Name).setEdit(self.Hole.Name)
        window = Gui.getMainWindow()
        checkBox = window.findChild(QtGui.QCheckBox, "UseCustomDrillDiameter")
        spinBox = window.findChild(QtGui.QAbstractSpinBox, "CustomDrillDiameter")

        self.assertFalse(spinBox.isEnabled())
        self.assertAlmostEqual(spinBox.property("rawValue"), 5.0)
        self.Hole.ThreadSize = "M8x1.25"
        self.assertAlmostEqual(spinBox.property("rawValue"), 6.8)
        self.Hole.ThreadSize = "M6x1.0"

        checkBox.setChecked(True)
        self.assertTrue(spinBox.isEnabled())
        spinBox.setProperty("rawValue", 5.3)
        self.assertAlmostEqual(self.Hole.CustomDrillDiameter.Value, 5.3)
        self.assertLess(spinBox.property("maximum"), 6.0)
        spinBox.setProperty("rawValue", 7.5)
        self.assertLess(self.Hole.CustomDrillDiameter.Value, 6.0)
        spinBox.setProperty("rawValue", 5.3)

        checkBox.setChecked(False)
        self.assertAlmostEqual(spinBox.property("rawValue"), 5.0)
        checkBox.setChecked(True)
        self.assertAlmostEqual(spinBox.property("rawValue"), 5.3)

    def testOkKeepsLowestDrillDiameter(self):
        self.Hole.ThreadSize = "M8x1.25"
        self.Hole.UseCustomDrillDiameter = True
        Gui.getDocument(self.Doc.Name).setEdit(self.Hole.Name)
        window = Gui.getMainWindow()
        window.findChild(QtGui.QAbstractSpinBox, "CustomDrillDiameter").stepBy(-100)
        lowest = self.Hole.CustomDrillDiameter.Value
        self.assertLess(lowest, 6.2)
        window.findChild(QtGui.QDialogButtonBox).button(QtGui.QDialogButtonBox.Ok).click()
        self.assertAlmostEqual(self.Hole.CustomDrillDiameter.Value, lowest)


class TestDatumPlane(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestDatumPlane")

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)

    datumTypes = ("Plane", "Line", "Point", "CoordinateSystem")

    def copyDatumFromOtherBody(self, datumType, option, subElement=""):
        other = self.Doc.addObject("PartDesign::Body", "Other")
        source = other.newObject("PartDesign::" + datumType, "Source")
        source.Placement = App.Placement(App.Vector(1, 2, 3), App.Rotation(10, 20, 30))
        body = self.Doc.addObject("PartDesign::Body", "Body")
        datum = body.newObject("PartDesign::CoordinateSystem", "Datum")
        datum.AttachmentSupport = [(source, subElement)]
        datum.MapMode = "ObjectXY"
        self.Doc.recompute()

        def choose():
            dialog = QApplication.activeModalWidget()
            if dialog is not None:
                button = dialog.findChild(QtGui.QRadioButton, option)
                if button is not None:
                    button.setChecked(True)
                QtCore.QTimer.singleShot(0, dialog, QtCore.SLOT("accept()"))

        Gui.getDocument(self.Doc.Name).setEdit(datum.Name)
        QtCore.QTimer.singleShot(500, choose)
        Gui.Control.activeTaskDialog().accept()
        self.Doc.recompute()

        copy = datum.AttachmentSupport[0][0]
        self.assertEqual(copy.TypeId, source.TypeId)
        self.assertIn(copy, body.Group)
        self.assertTrue(copy.isValid())
        self.assertTrue(copy.Placement.isSame(source.Placement, 1e-7))
        self.assertTrue(datum.Placement.isSame(source.Placement, 1e-7))
        return source, copy

    def testCopyDatumFromOtherBodyIndependent(self):
        for datumType in self.datumTypes:
            with self.subTest(datumType):
                _, copy = self.copyDatumFromOtherBody(datumType, "radioIndependent")
                self.assertEqual(copy.AttachmentSupport, [])

    def testCopyDatumFromOtherBodyDependent(self):
        for datumType in self.datumTypes:
            with self.subTest(datumType):
                source, copy = self.copyDatumFromOtherBody(datumType, "radioDependent")
                self.assertEqual(copy.AttachmentSupport[0][0], source)
                source.Placement = App.Placement(App.Vector(7, 8, 9), App.Rotation(5, 6, 7))
                self.Doc.recompute()
                self.assertTrue(copy.Placement.isSame(source.Placement, 1e-7))

    def testCopyDatumFromOtherBodySubElement(self):
        for datumType, subElement in (
            ("Plane", "Face1"),
            ("Line", "Edge1"),
            ("Point", "Vertex1"),
            ("CoordinateSystem", "X"),
        ):
            for option in ("radioIndependent", "radioDependent"):
                with self.subTest(datumType, option=option):
                    self.copyDatumFromOtherBody(datumType, option, subElement)

    def testCopyDatumFromOtherBodyReopen(self):
        pairs = []
        for datumType in self.datumTypes:
            for option in ("radioIndependent", "radioDependent"):
                source, copy = self.copyDatumFromOtherBody(datumType, option)
                pairs.append((source.Name, copy.Name))

        with tempfile.TemporaryDirectory() as tempDir:
            fileName = os.path.join(tempDir, "DatumCopy.FCStd")
            self.Doc.saveAs(fileName)
            FreeCAD.closeDocument(self.Doc.Name)
            self.Doc = FreeCAD.openDocument(fileName)

        for sourceName, copyName in pairs:
            with self.subTest(copyName):
                source = self.Doc.getObject(sourceName)
                copy = self.Doc.getObject(copyName)
                copy.touch()
                self.Doc.recompute()
                self.assertTrue(copy.isValid())
                self.assertTrue(copy.Placement.isSame(source.Placement, 1e-7))

    def testDefaultColor(self):
        """
        A datum object uses a different default color than a Part feature.
        This color must still be set after its creation.
        """
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        body.addObject(box)

        self.Doc.recompute()
        datum = body.newObject("PartDesign::Plane", "DatumPlane")
        datum.AttachmentSupport = [(box, "Face6")]
        datum.MapMode = "FlatFace"
        self.Doc.recompute()

        grp = App.ParamGet("User parameter:BaseApp/Preferences/Mod/PartDesign")
        packed_color = grp.GetUnsigned("DefaultDatumColor", 0xFFD70099)
        r, g, b, a = datum.ViewObject.ShapeColor
        color = (
            int(r * 255.0 + 0.5) << 24
            | int(g * 255.0 + 0.5) << 16
            | int(b * 255.0 + 0.5) << 8
            | int(a * 255.0 + 0.5)
        )

        self.assertEqual(packed_color, color)
