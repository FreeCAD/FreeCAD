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
import time

from PySide import QtGui, QtCore
from PySide.QtGui import QApplication
from pivy import coin

from PartDesignTests.TestMaterial import TestMaterial
from PartDesignTests.TestActiveObject import TestActiveObject
from PartDesignTests.TestSuppressed import TestSuppressedStrikethrough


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


class TestDatumPlane(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestDatumPlane")

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)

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


class TestOffsetFacesGui(unittest.TestCase):
    """Command, task panel and gizmo of PartDesign::OffsetFaces; run in one GUI launch."""

    def setUp(self):
        self.Doc = App.newDocument("OffsetFacesGuiTest")
        self.Body = self.Doc.addObject("PartDesign::Body", "Body")
        self.Box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        self.Box.Length = 10.0
        self.Box.Width = 20.0
        self.Box.Height = 30.0
        self.Body.addObject(self.Box)
        self.Doc.recompute()
        Gui.activateView("Gui::View3DInventor", True)
        Gui.activeView().setActiveObject("pdbody", self.Body)
        Gui.activateWorkbench("PartDesignWorkbench")
        Gui.Selection.clearSelection()

    def tearDown(self):
        if Gui.Control.activeDialog():
            Gui.Control.closeDialog()
        Gui.Selection.clearSelection()
        if self.Doc is not None:
            App.closeDocument(self.Doc.Name)

    # helpers -------------------------------------------------------------
    def panel(self, name):
        return Gui.getMainWindow().findChild(QtGui.QWidget, name)

    def closePanel(self, button):  # button: QtGui.QDialogButtonBox.Ok or .Cancel
        QApplication.processEvents()
        boxes = [
            box
            for box in Gui.getMainWindow().findChildren(QtGui.QDialogButtonBox)
            if box.button(button) is not None
        ]
        # the task panel can still be hidden right after the command, so prefer visible boxes
        boxes.sort(key=lambda box: not box.isVisible())
        self.assertTrue(boxes, "No dialog button box found")
        boxes[0].button(button).click()
        QApplication.processEvents()

    def gizmos(self):
        action = coin.SoSearchAction()
        action.setType(coin.SoType.fromName("SoLinearDraggerContainer"))
        action.setInterest(coin.SoSearchAction.ALL)
        action.apply(Gui.ActiveDocument.ActiveView.getSceneGraph())
        return action.getPaths().getLength()

    def rejection(self, select, command="PartDesign_OffsetFaces"):
        select()
        recorder = CallableRecordDialog()
        timer = QtCore.QTimer()
        timer.setSingleShot(True)
        timer.timeout.connect(recorder)
        timer.start(500)
        Gui.runCommand(command)
        timer.stop()
        return recorder.dialogs

    def select(self, obj, *subs):
        for sub in subs:
            Gui.Selection.addSelection(self.Doc.Name, obj.Name, sub)

    def features(self, typeName="PartDesign::OffsetFaces"):
        return [o for o in self.Doc.Objects if o.isDerivedFrom(typeName)]

    def createOnFace6(self):
        self.select(self.Box, "Face6")
        Gui.runCommand("PartDesign_OffsetFaces")
        QApplication.processEvents()
        features = self.features()
        self.assertEqual(len(features), 1)
        return features[0]

    def setOffset(self, value):
        self.panel("Offset").setProperty("rawValue", value)
        QApplication.processEvents()

    def actionNames(self, widget):
        return [a.objectName() for a in widget.actions()]

    def assertAfterDefeaturing(self, names):
        self.assertIn("PartDesign_Defeaturing", names)
        index = names.index("PartDesign_Defeaturing")
        self.assertEqual(names[index + 1], "PartDesign_OffsetFaces")

    def testCommandInfo(self):
        cmd = Gui.Command.get("PartDesign_OffsetFaces")
        info = cmd.getInfo()
        self.assertEqual(info["menuText"], "Offset Faces")
        self.assertEqual(info["toolTip"], "Offsets selected faces of a solid")
        self.assertEqual(info["statusTip"], "Offsets selected faces of a solid")
        self.assertEqual(info["whatsThis"], "PartDesign_OffsetFaces")
        self.assertEqual(info["pixmap"], "PartDesign_OffsetFaces")
        self.assertTrue(cmd.isActive())

    def testCommandInactiveWithoutDocument(self):
        App.closeDocument(self.Doc.Name)
        self.Doc = None
        self.assertFalse(Gui.Command.get("PartDesign_OffsetFaces").isActive())

    def testIcon(self):
        icon = Gui.getIcon("PartDesign_OffsetFaces.svg")
        self.assertFalse(icon.isNull())
        feature = self.createOnFace6()
        self.assertEqual(
            feature.ViewObject.Icon.pixmap(64, 64).toImage(), icon.pixmap(64, 64).toImage()
        )

    def testCreateFromFaceThenCancel(self):
        feature = self.createOnFace6()
        self.assertEqual(self.Body.Tip, feature)
        self.assertEqual(feature.Base[0], self.Box)
        self.assertEqual(list(feature.Base[1]), ["Face6"])
        self.assertAlmostEqual(feature.Offset.Value, 1.0, delta=1e-9)
        self.assertAlmostEqual(feature.Shape.Volume, 6200.0, delta=1e-6)
        self.assertIsNotNone(self.panel("listWidgetReferences"))
        self.closePanel(QtGui.QDialogButtonBox.Cancel)
        self.assertEqual(self.features(), [])
        self.assertEqual(self.Body.Tip, self.Box)

    def testCreateFromFaceThenOkAndUndo(self):
        self.createOnFace6()
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertFalse(Gui.Control.activeDialog())
        self.assertEqual(len(self.features()), 1)
        self.Doc.undo()
        self.assertEqual(self.features(), [])
        self.assertEqual(self.Body.Tip, self.Box)

    def testEmptySelection(self):
        Gui.runCommand("PartDesign_OffsetFaces")
        QApplication.processEvents()
        features = self.features()
        self.assertEqual(len(features), 1)
        feature = features[0]
        self.assertEqual(list(feature.Base[1]), [])
        self.assertAlmostEqual(feature.Shape.Volume, 6000.0, delta=1e-6)
        self.assertTrue(self.panel("buttonRefSel").isChecked())

        with tempfile.TemporaryFile(mode="w+b") as log:
            saved = os.dup(2)
            os.dup2(log.fileno(), 2)
            try:
                self.closePanel(QtGui.QDialogButtonBox.Ok)
            finally:
                os.dup2(saved, 2)
                os.close(saved)
            log.seek(0)
            text = log.read().decode("utf-8", "replace")
        self.assertFalse(Gui.Control.activeDialog())
        self.assertNotIn("Invalid", feature.State)
        self.assertIn("Empty offset faces created", text)

    def testRejectsTwoObjects(self):
        outside = self.Doc.addObject("Part::Box", "Outside")
        self.Doc.recompute()

        def pick():
            self.select(self.Box, "Face6")
            self.select(outside, "Face1")

        dialogs = self.rejection(pick)
        self.assertEqual(dialogs, ["Select faces from a single body"])
        self.assertEqual(self.features(), [])
        self.assertEqual(self.Body.Tip, self.Box)

    def testRejectsObjectOutsideBody(self):
        outside = self.Doc.addObject("Part::Box", "Outside")
        self.Doc.recompute()
        dialogs = self.rejection(lambda: self.select(outside, "Face1"))
        self.assertEqual(dialogs, ["Select faces from the active body"])
        self.assertEqual(self.features(), [])
        self.assertEqual(self.Body.Tip, self.Box)

    def testRejectsEdge(self):
        dialogs = self.rejection(lambda: self.select(self.Box, "Edge1"))
        self.assertEqual(dialogs, ["Offset Faces works only on faces"])
        self.assertEqual(self.features(), [])
        self.assertEqual(self.Body.Tip, self.Box)

    def testMenuOrder(self):
        menus = [
            m
            for m in Gui.getMainWindow().findChildren(QtGui.QMenu)
            if "PartDesign_Thickness" in self.actionNames(m)
        ]
        self.assertTrue(menus)
        for menu in menus:
            self.assertAfterDefeaturing(self.actionNames(menu))

    def testToolbarOrder(self):
        bars = [
            b
            for b in Gui.getMainWindow().findChildren(QtGui.QToolBar)
            if "PartDesign_Thickness" in self.actionNames(b)
        ]
        self.assertTrue(bars)
        for bar in bars:
            self.assertAfterDefeaturing(self.actionNames(bar))

    def testDefeaturingStillRejectsEdge(self):
        dialogs = self.rejection(
            lambda: self.select(self.Box, "Edge1"), command="PartDesign_Defeaturing"
        )
        self.assertEqual(dialogs, ["Defeaturing works only on faces"])
        self.assertEqual(self.features("PartDesign::Defeaturing"), [])

    def testDefeaturingStillAcceptsFace(self):
        self.select(self.Box, "Face6")
        Gui.runCommand("PartDesign_Defeaturing")
        QApplication.processEvents()
        features = self.features("PartDesign::Defeaturing")
        self.assertEqual(len(features), 1)
        self.assertEqual(features[0].Base[0], self.Box)
        self.assertEqual(list(features[0].Base[1]), ["Face6"])

    def testViewProviderAndDoubleClick(self):
        feature = self.createOnFace6()
        self.assertEqual(feature.ViewObject.TypeId, "PartDesignGui::ViewProviderOffsetFaces")
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertFalse(Gui.Control.activeDialog())
        feature.ViewObject.doubleClicked()
        QApplication.processEvents()
        self.assertTrue(Gui.Control.activeDialog())
        self.assertIsNotNone(self.panel("listWidgetReferences"))
        self.assertIsNotNone(self.panel("Offset"))

    def testMissingBaseRefusesToOpen(self):
        orphan = self.Doc.addObject("PartDesign::OffsetFaces", "Orphan")
        recorder = CallableRecordDialog()
        timer = QtCore.QTimer()
        timer.setSingleShot(True)
        timer.timeout.connect(recorder)
        timer.start(500)
        orphan.ViewObject.doubleClicked()
        timer.stop()
        self.assertEqual(len(recorder.dialogs), 1)
        self.assertIn("misses a base feature", recorder.dialogs[0])
        self.assertFalse(Gui.Control.activeDialog())

    def testSelectionModeAddsAndRemovesFaces(self):
        feature = self.createOnFace6()
        lst = self.panel("listWidgetReferences")
        self.assertEqual([lst.item(i).text() for i in range(lst.count())], ["Face6"])
        self.assertFalse(self.panel("buttonRefSel").isChecked())
        self.panel("buttonRefSel").setChecked(True)
        QApplication.processEvents()
        Gui.Selection.clearSelection()
        self.select(self.Box, "Face2")
        self.assertEqual(list(feature.Base[1]), ["Face6", "Face2"])
        Gui.Selection.clearSelection()
        self.select(self.Box, "Face2")
        self.assertEqual(list(feature.Base[1]), ["Face6"])
        Gui.Selection.clearSelection()
        self.select(self.Box, "Edge1")
        self.assertEqual(list(feature.Base[1]), ["Face6"])

    def testRemoveActionDeletesRow(self):
        feature = self.createOnFace6()
        self.panel("buttonRefSel").setChecked(True)
        QApplication.processEvents()
        Gui.Selection.clearSelection()
        self.select(self.Box, "Face2")
        self.assertEqual(list(feature.Base[1]), ["Face6", "Face2"])
        lst = self.panel("listWidgetReferences")
        lst.item(1).setSelected(True)
        lst.actions()[0].trigger()
        QApplication.processEvents()
        self.assertEqual(list(feature.Base[1]), ["Face6"])

    def testOffsetFieldDrivesVolume(self):
        feature = self.createOnFace6()
        spin = self.panel("Offset")
        self.assertAlmostEqual(spin.property("rawValue"), 1.0, delta=1e-9)
        self.setOffset(3)
        self.assertAlmostEqual(feature.Offset.Value, 3.0, delta=1e-9)
        self.assertAlmostEqual(feature.Shape.Volume, 6600.0, delta=1e-6)
        self.setOffset(-3)
        self.assertAlmostEqual(feature.Shape.Volume, 5400.0, delta=1e-6)

    def testOkKeepsAndCancelRestoresOffset(self):
        feature = self.createOnFace6()
        self.setOffset(-3)
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertAlmostEqual(feature.Offset.Value, -3.0, delta=1e-9)
        feature.ViewObject.doubleClicked()
        QApplication.processEvents()
        self.setOffset(5)
        self.closePanel(QtGui.QDialogButtonBox.Cancel)
        self.assertAlmostEqual(feature.Offset.Value, -3.0, delta=1e-9)

    def testOkKeepsFullPrecisionOffset(self):
        feature = self.createOnFace6()
        self.setOffset(0.1234567)
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertAlmostEqual(feature.Offset.Value, 0.1234567, delta=1e-9)

    def testOffsetRecomputeIsFast(self):
        self.createOnFace6()
        start = time.perf_counter()
        self.setOffset(3)
        self.assertLessEqual(time.perf_counter() - start, 1.0)

    def testGizmoPresentWithFace(self):
        self.createOnFace6()
        self.assertEqual(self.gizmos(), 1)

    def testGizmoFollowsBase(self):
        Gui.runCommand("PartDesign_OffsetFaces")
        QApplication.processEvents()
        self.assertTrue(self.panel("buttonRefSel").isChecked())
        self.assertEqual(self.gizmos(), 0)
        Gui.Selection.clearSelection()
        self.select(self.Box, "Face6")
        self.assertEqual(self.gizmos(), 1)
        lst = self.panel("listWidgetReferences")
        lst.item(0).setSelected(True)
        lst.actions()[0].trigger()
        QApplication.processEvents()
        self.assertEqual(self.gizmos(), 0)

    def testGizmoRemovedOnOk(self):
        self.createOnFace6()
        self.assertEqual(self.gizmos(), 1)
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertEqual(self.gizmos(), 0)

    def testFailedRecomputeKeepsPanelOpenAndRecovers(self):
        feature = self.createOnFace6()
        self.setOffset(-30)
        self.assertIn("Invalid", feature.State)
        self.assertIn("edge inverts or collapses", feature.getStatusString())
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertTrue(Gui.Control.activeDialog())
        self.setOffset(2)
        self.assertNotIn("Invalid", feature.State)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)
        self.closePanel(QtGui.QDialogButtonBox.Ok)
        self.assertFalse(Gui.Control.activeDialog())
