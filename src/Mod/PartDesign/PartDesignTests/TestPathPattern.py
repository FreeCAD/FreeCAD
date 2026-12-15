# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD
import Part


class TestPathPattern(unittest.TestCase):
    def setUp(self):
        self.doc = FreeCAD.newDocument("PartDesignTestPathPattern")

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def testPathPatternCreatesCopiesAlongPath(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        path = self.doc.addObject("PartDesign::Feature", "Path")
        path.Shape = Part.makePolygon(
            [FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(4, 0, 0), FreeCAD.Vector(4, 4, 0)]
        )
        body.addObject(path)

        box = self.doc.addObject("PartDesign::AdditiveBox", "Box")
        body.addObject(box)
        box.Length = 2
        box.Width = 2
        box.Height = 2

        self.doc.recompute()

        pattern = self.doc.addObject("PartDesign::PathPattern", "PathPattern")
        pattern.Originals = [box]
        pattern.Path = (path, ["Edge1", "Edge2"])
        pattern.Count = 3
        body.addObject(pattern)
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertFalse(pattern.Shape.isNull())
        self.assertGreater(pattern.Shape.Volume, box.Shape.Volume)

    def testReverseAndAlignUseRelativePathFrames(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        path = self.doc.addObject("PartDesign::Feature", "Path")
        path.Shape = Part.makePolygon(
            [FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(10, 0, 0), FreeCAD.Vector(10, 10, 0)]
        )
        body.addObject(path)

        box = self.doc.addObject("PartDesign::AdditiveBox", "Box")
        body.addObject(box)
        box.Length = 1
        box.Width = 1
        box.Height = 1
        self.doc.recompute()

        pattern = self.doc.addObject("PartDesign::PathPattern", "PathPattern")
        pattern.Originals = [box]
        pattern.Path = (path, ["Edge1", "Edge2"])
        pattern.Count = 3
        pattern.ReversePath = True
        pattern.Align = True
        body.addObject(pattern)
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertFalse(pattern.Shape.isNull())

    def testAlignedReferenceOnRotatedTool(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        path = body.newObject("PartDesign::Feature", "Path")
        path.Shape = Part.makePolygon(
            [FreeCAD.Vector(40, 0, 0), FreeCAD.Vector(60, 0, 0), FreeCAD.Vector(60, 20, 0)]
        )
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 4
        box.Width = box.Height = 2
        box.Placement = FreeCAD.Placement(
            FreeCAD.Vector(7, 4, 0), FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 90)
        )
        self.doc.recompute()
        pattern = body.newObject("PartDesign::PathPattern", "PathPattern")
        pattern.Originals = [box]
        pattern.Path = (path, ["Edge1", "Edge2"])
        pattern.Count = 3
        pattern.Align = True
        pattern.Reference = (box, ["Solid1"])
        pattern.ReferenceMode = "Solid"
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertEqual(len(pattern.Shape.Solids), 3)
        for target in path.Shape.Vertexes:
            distance = min((s.CenterOfMass - target.Point).Length for s in pattern.Shape.Solids)
            self.assertLess(distance, 1e-7)

    def testProjectPointRotatesOffsetOnCircle(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        path = body.newObject("PartDesign::Feature", "Path")
        path.Shape = Part.makeCircle(10)
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = box.Width = box.Height = 2
        box.Placement = FreeCAD.Placement(FreeCAD.Vector(13, -1, 0), FreeCAD.Rotation())
        self.doc.recompute()

        pattern = body.newObject("PartDesign::PathPattern", "PathPattern")
        pattern.Originals = [box]
        pattern.Path = (path, ["Edge1"])
        pattern.ReferenceMode = "All features"
        pattern.ProjectPoint = True
        pattern.Align = True
        pattern.Count = 4
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertEqual(len(pattern.Shape.Solids), 4)
        for x, y in ((14, 0), (0, 14), (-14, 0), (0, -14)):
            expected = FreeCAD.Vector(x, y, 1)
            distance = min((s.CenterOfMass - expected).Length for s in pattern.Shape.Solids)
            self.assertLess(distance, 1e-7)

    def testSubShapeBinderCanProvidePath(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        path = body.newObject("PartDesign::Feature", "Path")
        path.Shape = Part.makePolygon(
            [FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(5, 0, 0), FreeCAD.Vector(5, 5, 5)]
        )
        binder = body.newObject("PartDesign::SubShapeBinder", "PathBinder")
        binder.Support = [(path, ("Edge1", "Edge2"))]

        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 1
        box.Width = 1
        box.Height = 1
        self.doc.recompute()

        pattern = body.newObject("PartDesign::PathPattern", "PathPattern")
        pattern.Originals = [box]
        pattern.Path = binder
        pattern.Count = 3
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertFalse(pattern.Shape.isNull())
