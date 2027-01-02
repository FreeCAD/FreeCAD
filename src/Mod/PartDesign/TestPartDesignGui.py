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


class TestFeaturePreview(unittest.TestCase):
    """Preview updates requested by the task panel of a feature."""

    class PreviewCounter:
        def __init__(self, feature):
            self.feature = feature
            self.count = 0

        def slotChangedObject(self, obj, prop):
            if obj == self.feature and prop == "PreviewShape":
                self.count += 1

    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignFeaturePreview")
        body = self.Doc.addObject("PartDesign::Body", "Body")
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(Part.Circle(FreeCAD.Vector(), FreeCAD.Vector(0, 0, 1), 5), False)
        self.Pad = body.newObject("PartDesign::Pad", "Pad")
        self.Pad.Profile = sketch
        self.Pad.Length = 10
        self.Doc.recompute()

    def tearDown(self):
        FreeCADGui.Control.closeDialog()
        FreeCAD.closeDocument(self.Doc.Name)

    def testParameterChangeComputesPreviewOnce(self):
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(self.Pad.Name))
        FreeCADGui.updateGui()
        edit = FreeCADGui.getMainWindow().findChild(QtGui.QWidget, "lengthEdit")
        self.assertIsNotNone(edit)

        counter = self.PreviewCounter(self.Pad)
        FreeCAD.addDocumentObserver(counter)
        self.addCleanup(FreeCAD.removeDocumentObserver, counter)
        edit.setProperty("rawValue", 20.0)
        FreeCADGui.updateGui()

        self.assertAlmostEqual(self.Pad.Length.Value, 20)
        self.assertAlmostEqual(self.Pad.PreviewShape.BoundBox.ZLength, 20, places=3)
        self.assertEqual(counter.count, 1)

    def testParameterChangeDuringRecompute(self):
        """The older of two nested recomputes must not determine the result."""

        class ChangeDuringRecompute:
            def __init__(self, feature, edit):
                self.feature = feature
                self.edit = edit
                self.states = []

            def slotBeforeChangeObject(self, obj, prop):
                # the result of the first recompute is complete, but not stored yet
                if obj == self.feature and prop == "Shape" and not self.states:
                    self.states = list(obj.State)
                    self.edit.setProperty("rawValue", 30.0)

        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(self.Pad.Name))
        FreeCADGui.updateGui()
        edit = FreeCADGui.getMainWindow().findChild(QtGui.QWidget, "lengthEdit")
        self.assertIsNotNone(edit)

        observer = ChangeDuringRecompute(self.Pad, edit)
        FreeCAD.addDocumentObserver(observer)
        self.addCleanup(FreeCAD.removeDocumentObserver, observer)
        edit.setProperty("rawValue", 20.0)
        FreeCADGui.updateGui()

        self.assertIn("Recompute", observer.states)
        self.assertAlmostEqual(self.Pad.Length.Value, 30)
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 30, places=3)
        self.assertAlmostEqual(self.Pad.PreviewShape.BoundBox.ZLength, 30, places=3)

    def startCounting(self):
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(self.Pad.Name))
        FreeCADGui.updateGui()
        counter = self.PreviewCounter(self.Pad)
        FreeCAD.addDocumentObserver(counter)
        self.addCleanup(FreeCAD.removeDocumentObserver, counter)
        return counter

    def testHiddenPreviewIsNotComputed(self):
        counter = self.startCounting()
        window = FreeCADGui.getMainWindow()
        box = window.findChild(QtGui.QCheckBox, "showTransparentPreviewCheckBox")
        edit = window.findChild(QtGui.QWidget, "lengthEdit")

        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(True)
        box.setChecked(False)
        edit.setProperty("rawValue", 20.0)
        FreeCADGui.updateGui()
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 20, places=3)
        self.assertEqual(counter.count, 0)

        box.setChecked(True)
        self.assertEqual(counter.count, 1)
        self.assertAlmostEqual(self.Pad.PreviewShape.BoundBox.ZLength, 20, places=3)

    class ShapeCounter:
        def __init__(self, *features):
            self.features = features
            self.shapes = 0
            self.previews = 0

        def slotChangedObject(self, obj, prop):
            if obj in self.features:
                self.shapes += prop == "Shape"
                self.previews += prop == "PreviewShape"

    def countShapes(self, *features):
        counter = self.ShapeCounter(*features)
        FreeCAD.addDocumentObserver(counter)
        self.addCleanup(FreeCAD.removeDocumentObserver, counter)
        return counter

    def changeLengthWithoutAnyView(self):
        """Issue 23505: neither the final result nor the preview is shown."""
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(self.Pad.Name))
        FreeCADGui.updateGui()
        window = FreeCADGui.getMainWindow()
        window.findChild(QtGui.QCheckBox, "showTransparentPreviewCheckBox").setChecked(False)
        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(False)
        counter = self.countShapes(self.Pad)
        window.findChild(QtGui.QWidget, "lengthEdit").setProperty("rawValue", 20.0)
        FreeCADGui.updateGui()
        self.assertAlmostEqual(self.Pad.Length.Value, 20)
        self.assertEqual((counter.shapes, counter.previews), (0, 0))
        return counter

    def testInvisibleFeatureIsComputedWhenShown(self):
        counter = self.changeLengthWithoutAnyView()
        window = FreeCADGui.getMainWindow()
        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(True)
        self.assertEqual(counter.shapes, 1)
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 20, places=3)

    def testInvisibleFeatureIsComputedWhenMadeVisible(self):
        self.changeLengthWithoutAnyView()
        self.Pad.ViewObject.Visibility = True
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 20, places=3)

    def testErrorOfInvisibleDressUpIsShownWithPreview(self):
        body = self.Pad.getParentGeoFeatureGroup()
        fillet = body.newObject("PartDesign::Fillet", "Fillet")
        edges = enumerate(self.Pad.Shape.Edges, 1)
        circle = next(f"Edge{i}" for i, edge in edges if edge.Curve.TypeId == "Part::GeomCircle")
        fillet.Base = (self.Pad, [circle])
        fillet.Radius = 1
        self.Doc.recompute()
        self.assertTrue(fillet.isValid())
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(fillet.Name))
        FreeCADGui.updateGui()
        window = FreeCADGui.getMainWindow()
        preview = window.findChild(QtGui.QCheckBox, "showTransparentPreviewCheckBox")
        preview.setChecked(False)
        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(False)
        window.findChild(QtGui.QWidget, "filletRadius").setProperty("rawValue", 50.0)
        FreeCADGui.updateGui()
        self.assertTrue(fillet.isValid())  # not computed yet

        color = fillet.ViewObject.PreviewShapeNode.getField("color")
        validColor = color.get()
        preview.setChecked(True)
        self.assertFalse(fillet.isValid())
        self.assertNotEqual(color.get(), validColor)

    def testInvisibleFeatureIsComputedForPreview(self):
        self.changeLengthWithoutAnyView()
        window = FreeCADGui.getMainWindow()
        window.findChild(QtGui.QCheckBox, "showTransparentPreviewCheckBox").setChecked(True)
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 20, places=3)
        self.assertAlmostEqual(self.Pad.PreviewShape.BoundBox.ZLength, 20, places=3)

    def testInvisibleFeatureIsComputedWhenAccepted(self):
        self.changeLengthWithoutAnyView()
        FreeCADGui.Control.activeTaskDialog().accept()
        FreeCADGui.updateGui()
        self.assertAlmostEqual(self.Pad.Shape.BoundBox.ZLength, 20, places=3)
        self.assertIn("Up-to-date", self.Pad.State)

    def testInvisiblePrimitiveIsComputedWhenShown(self):
        body = self.Pad.getParentGeoFeatureGroup()
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        self.Doc.recompute()
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(box.Name))
        window = FreeCADGui.getMainWindow()
        window.findChild(QtGui.QCheckBox, "showTransparentPreviewCheckBox").setChecked(False)
        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(False)
        counter = self.countShapes(box)
        window.findChild(QtGui.QWidget, "boxHeight").setProperty("rawValue", 20.0)
        FreeCADGui.updateGui()
        self.assertAlmostEqual(box.Height.Value, 20)
        self.assertEqual((counter.shapes, counter.previews), (0, 0))
        window.findChild(QtGui.QCheckBox, "showFinalCheckBox").setChecked(True)
        self.assertAlmostEqual(box.Shape.BoundBox.ZLength, 20, places=3)

    def checkNewFeatureIsNotPainted(self, command, item=0, select=None):
        """Issue 23505: the views must not be painted until the panel has hidden the result."""
        body = self.Pad.getParentGeoFeatureGroup()
        FreeCADGui.activeView().setActiveObject("pdbody", body)
        FreeCADGui.updateGui()
        view = FreeCADGui.getMainWindow().centralWidget().activeSubWindow().widget()
        existing = self.Doc.Objects
        states = []

        class Observer:
            def slotCreatedObject(self, obj):
                states.append(view.updatesEnabled())

            def slotChangedObject(self, obj, prop):
                if prop == "Shape" and obj not in existing and obj.ViewObject.Visibility:
                    states.append(view.updatesEnabled())

        observer = Observer()
        FreeCAD.addDocumentObserver(observer)
        self.addCleanup(FreeCAD.removeDocumentObserver, observer)
        FreeCADGui.Selection.clearSelection()
        if select:
            FreeCADGui.Selection.addSelection(select)
        FreeCADGui.runCommand(command, item)
        self.assertTrue(states)
        self.assertFalse(any(states))
        self.assertTrue(view.updatesEnabled())
        self.assertFalse(body.Tip.ViewObject.Visibility)

    def testNewPadIsNotShownBeforePreview(self):
        body = self.Pad.getParentGeoFeatureGroup()
        sketch = body.newObject("Sketcher::SketchObject", "Second")
        sketch.addGeometry(Part.Circle(FreeCAD.Vector(), FreeCAD.Vector(0, 0, 1), 7), False)
        self.Doc.recompute()
        self.checkNewFeatureIsNotPainted("PartDesign_Pad", select=sketch)

    def testNewPrimitiveIsNotShownBeforePreview(self):
        self.checkNewFeatureIsNotPainted("PartDesign_CompPrimitiveAdditive")

    def testNewPatternIsNotShownBeforePreview(self):
        self.checkNewFeatureIsNotPainted("PartDesign_PolarPattern", select=self.Pad)

    def makePattern(self, inMultiTransform):
        body = self.Pad.getParentGeoFeatureGroup()
        sketch = body.newObject("Sketcher::SketchObject", "Small")
        sketch.addGeometry(Part.Circle(FreeCAD.Vector(3, 0), FreeCAD.Vector(0, 0, 1), 0.5), False)
        pocket = body.newObject("PartDesign::Pocket", "Pocket")
        pocket.Profile = sketch
        pocket.Reversed = True
        pocket.Length = 5
        pattern = body.newObject("PartDesign::PolarPattern", "Pattern")
        pattern.Axis = (sketch, ["N_Axis"])
        pattern.Occurrences = 3
        top = pattern
        if inMultiTransform:
            top = body.newObject("PartDesign::MultiTransform", "MultiTransform")
            top.Transformations = [pattern]
        top.Originals = [pocket]
        body.Tip = top
        self.Doc.recompute()
        self.assertTrue(top.isValid())
        self.assertTrue(FreeCADGui.getDocument(self.Doc.Name).setEdit(top.Name))
        FreeCADGui.updateGui()
        if inMultiTransform:
            transforms = FreeCADGui.getMainWindow().findChild(
                QtGui.QListWidget, "listTransformFeatures"
            )
            transforms.setCurrentRow(0)
            transforms.activated.emit(transforms.model().index(0, 0))
            FreeCADGui.updateGui()
        return pattern, top

    def wait(self, ms):
        loop = QtCore.QEventLoop()
        QtCore.QTimer.singleShot(ms, loop.quit)
        loop.exec_()

    def checkUpdateViewOfPattern(self, inMultiTransform):
        """Issue 20185: nothing is updated while "Recompute on change" is off."""
        pattern, top = self.makePattern(inMultiTransform)
        window = FreeCADGui.getMainWindow()
        updateView = window.findChild(QtGui.QCheckBox, "checkBoxUpdateView")
        occurrences = window.findChild(QtGui.QAbstractSpinBox, "spinOccurrences")
        volume = top.Shape.Volume

        updateView.setChecked(False)
        counter = self.countShapes(top)
        occurrences.stepBy(1)
        self.wait(1000)  # the panel delays the recompute
        self.assertEqual(pattern.Occurrences, 4)
        self.assertEqual((counter.shapes, counter.previews), (0, 0))
        return pattern, top, updateView, volume

    def checkUpdateViewSwitchedOn(self, inMultiTransform):
        _, top, updateView, volume = self.checkUpdateViewOfPattern(inMultiTransform)
        updateView.setChecked(True)
        self.wait(1000)
        self.assertLess(top.Shape.Volume, volume - 1)

    def testUpdateViewOfPattern(self):
        self.checkUpdateViewSwitchedOn(inMultiTransform=False)

    def testUpdateViewOfMultiTransform(self):
        self.checkUpdateViewSwitchedOn(inMultiTransform=True)

    def checkAcceptWithoutUpdateView(self, inMultiTransform):
        _, top, _, volume = self.checkUpdateViewOfPattern(inMultiTransform)
        FreeCADGui.Control.activeTaskDialog().accept()
        FreeCADGui.updateGui()
        self.assertLess(top.Shape.Volume, volume - 1)
        self.assertIn("Up-to-date", top.State)

    def testPatternIsComputedWhenAccepted(self):
        self.checkAcceptWithoutUpdateView(inMultiTransform=False)

    def testMultiTransformIsComputedWhenAccepted(self):
        self.checkAcceptWithoutUpdateView(inMultiTransform=True)

    def testDefeaturingPreviewShowsRemovedFaces(self):
        """Issue 23254: the preview must not need another operation with the whole shape."""
        body = self.Pad.getParentGeoFeatureGroup()
        box = body.newObject("PartDesign::SubtractiveBox", "Notch")
        box.Length = box.Width = box.Height = 2
        self.Doc.recompute()
        names = [
            f"Face{i}"
            for i, face in enumerate(box.Shape.Faces, 1)
            if face.BoundBox.DiagonalLength < 4
        ]
        self.assertEqual(len(names), 5)
        defeaturing = body.newObject("PartDesign::Defeaturing", "Defeaturing")
        defeaturing.Base = (box, names)
        self.Doc.recompute()
        self.assertTrue(defeaturing.isValid())
        defeaturing.ViewObject.showPreview(True)
        self.assertEqual(len(defeaturing.PreviewShape.Faces), len(names))
        area = sum(box.Shape.getElement(name).Area for name in names)
        self.assertAlmostEqual(defeaturing.PreviewShape.Area, area, places=5)

    def testPendingPreviewIsDroppedWhenSwitchedOff(self):
        counter = self.startCounting()
        self.Pad.Length = 20
        self.Pad.ViewObject.showPreview(False)
        FreeCADGui.updateGui()
        self.assertEqual(counter.count, 0)
        self.assertFalse(self.Pad.isPreviewFresh())

    def testUnlockAfterLeakedProgressIndicator(self):
        counter = self.startCounting()
        progress = FreeCAD.Base.ProgressIndicator()
        self.addCleanup(progress.stop)
        progress.start("never stopped", 100)
        self.Pad.Length = 20
        FreeCADGui.updateGui()
        self.assertEqual(counter.count, 0)

        window = FreeCADGui.getMainWindow()
        # the unlock requires many events without any progress
        receiver = QtCore.QObject()
        for _ in range(60):
            QApplication.sendEvent(receiver, QtCore.QEvent(QtCore.QEvent.User))
        QApplication.sendEvent(
            window,
            QtGui.QKeyEvent(
                QtCore.QEvent.KeyPress, QtCore.Qt.Key_Escape, QtCore.Qt.ControlModifier
            ),
        )
        FreeCADGui.updateGui()
        self.assertEqual(counter.count, 1)


class TestSpinBoxDuringOperation(unittest.TestCase):
    """Input of a spin box that is delivered while an operation is running."""

    def setUp(self):
        self.box = QtGui.QSpinBox()
        self.box.resize(200, 40)
        self.box.setRange(0, 1000)
        self.box.show()
        self.addCleanup(self.box.deleteLater)
        FreeCADGui.updateGui()

    def send(self, event):
        QApplication.sendEvent(self.box, event)

    def arrowEvent(self, kind, buttons):
        option = QtGui.QStyleOptionSpinBox()
        self.box.initStyleOption(option)
        rect = self.box.style().subControlRect(
            QtGui.QStyle.CC_SpinBox, option, QtGui.QStyle.SC_SpinBoxUp, self.box
        )
        return QtGui.QMouseEvent(
            kind,
            QtCore.QPointF(rect.center()),
            QtCore.QPointF(self.box.mapToGlobal(rect.center())),
            QtCore.Qt.LeftButton,
            buttons,
            QtCore.Qt.NoModifier,
        )

    def press(self):
        self.send(self.arrowEvent(QtCore.QEvent.MouseButtonPress, QtCore.Qt.LeftButton))

    def release(self):
        self.send(self.arrowEvent(QtCore.QEvent.MouseButtonRelease, QtCore.Qt.NoButton))

    def wheel(self):
        pos = QtCore.QPointF(self.box.rect().center())
        self.send(
            QtGui.QWheelEvent(
                pos,
                QtCore.QPointF(self.box.mapToGlobal(pos.toPoint())),
                QtCore.QPoint(0, 0),
                QtCore.QPoint(0, 120),
                QtCore.Qt.NoButton,
                QtCore.Qt.NoModifier,
                QtCore.Qt.NoScrollPhase,
                False,
            )
        )

    def wait(self, ms):
        loop = QtCore.QEventLoop()
        QtCore.QTimer.singleShot(ms, loop.quit)
        loop.exec_()

    def runOperation(self, action):
        progress = FreeCAD.Base.ProgressIndicator()
        progress.start("operation", 100)
        try:
            action()
        finally:
            progress.stop()

    def testReleaseEndsStepping(self):
        self.press()
        self.assertEqual(self.box.value(), 1)
        self.runOperation(self.release)
        self.wait(1000)
        self.assertEqual(self.box.value(), 1)

    def testHeldButtonDoesNotStepDuringOperation(self):
        self.press()
        self.runOperation(lambda: self.wait(1000))
        self.assertEqual(self.box.value(), 1)
        self.wait(1000)
        self.assertGreater(self.box.value(), 1)  # continues after the operation
        self.release()

    def testWheelIsIgnoredDuringOperation(self):
        # the wheel is ignored anyway without the focus
        self.box.activateWindow()
        self.box.setFocus()
        FreeCADGui.updateGui()
        self.assertTrue(self.box.hasFocus())
        self.runOperation(self.wheel)
        self.assertEqual(self.box.value(), 0)
        self.wheel()
        self.assertEqual(self.box.value(), 1)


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
