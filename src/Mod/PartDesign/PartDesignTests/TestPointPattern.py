# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD
import Part


class TestPointPattern(unittest.TestCase):
    def setUp(self):
        self.doc = FreeCAD.newDocument("PartDesignTestPointPattern")

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def testPatternReferenceProperties(self):
        for kind in ("PointPattern", "PathPattern"):
            with self.subTest(kind=kind):
                pattern = self.doc.addObject("PartDesign::" + kind, kind)
                self.assertIn("Reference", pattern.PropertiesList)
                self.assertIn("ReferenceMode", pattern.PropertiesList)
                for name in (
                    "RelativeToTarget",
                    "TargetPointIndex",
                    "RelativeToFirst",
                    "OriginPointIndex",
                ):
                    self.assertFalse(hasattr(pattern, name))

    def testPointPatternCreatesCopiesAtPointCoordinates(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound(
            [
                Part.Vertex(FreeCAD.Vector(5, 5, 10)),
                Part.Vertex(FreeCAD.Vector(10, 5, 5)),
                Part.Vertex(FreeCAD.Vector(5, 10, 5)),
            ]
        )

        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 2
        box.Width = 2
        box.Height = 2
        self.doc.recompute()

        pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        pattern.Originals = [box]
        pattern.PointObject = points
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertFalse(pattern.Shape.isNull())
        self.assertAlmostEqual(pattern.Shape.Volume, 3 * box.Shape.Volume)
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMin, 5)
        self.assertAlmostEqual(pattern.Shape.BoundBox.YMin, 5)
        self.assertAlmostEqual(pattern.Shape.BoundBox.ZMin, 5)
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMax, 12)
        self.assertAlmostEqual(pattern.Shape.BoundBox.YMax, 12)
        self.assertAlmostEqual(pattern.Shape.BoundBox.ZMax, 12)

    def testSuppressionFollowsDistanceBasedIndex(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound(
            [Part.Vertex(FreeCAD.Vector(x, 0, 0)) for x in (80, 20, 50)]
        )
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        self.doc.recompute()
        pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        pattern.Originals = [box]
        pattern.PointObject = points
        pattern.ReferenceMode = "All features"
        pattern.SuppressedIndices = [0]

        for by_distance, expected in ((False, [20, 50]), (True, [50, 80])):
            with self.subTest(by_distance=by_distance):
                pattern.DistanceBasedIndex = by_distance
                self.doc.recompute()
                self.assertEqual(pattern.getStatusString(), "Valid")
                centers = sorted(solid.CenterOfMass.x for solid in pattern.Shape.Solids)
                self.assertEqual(len(centers), 2)
                for actual, x in zip(centers, expected):
                    self.assertAlmostEqual(actual, x)

    def testPatternVolumeReferences(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound([Part.Vertex(FreeCAD.Vector(x, 0, 0)) for x in (50, 80)])
        first = body.newObject("PartDesign::AdditiveBox", "First")
        first.Length = 10
        first.Width = first.Height = 2
        self.doc.recompute()
        second = body.newObject("PartDesign::AdditiveBox", "Second")
        second.Length = 6
        second.Width = second.Height = 2
        second.Placement = FreeCAD.Placement(FreeCAD.Vector(8, 0, 0), FreeCAD.Rotation())
        self.doc.recompute()
        self.assertAlmostEqual(second.Shape.Volume, 56)

        pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        pattern.Originals = [second]
        pattern.PointObject = points
        # The second feature adds x=10..14. Its tool spans 8..14 and the body spans 0..14.
        pattern.Reference = (second, [])
        pattern.ReferenceMode = "Feature"
        self.doc.recompute()
        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMax, 82)

        pattern.Reference = None
        pattern.ReferenceMode = "Whole body"
        self.doc.recompute()
        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMax, 87)

        pattern.Originals = [first, second]
        pattern.ReferenceMode = "All features"
        self.doc.recompute()
        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMin, 43)
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMax, 87)

    def testSubtractiveReferenceUsesRemovedVolume(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound([Part.Vertex(FreeCAD.Vector(x, 1, 1)) for x in (2, 11)])
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 20
        box.Width = box.Height = 2
        self.doc.recompute()
        tool = body.newObject("PartDesign::SubtractiveBox", "Tool")
        tool.Length = 6
        tool.Width = tool.Height = 2
        tool.Placement = FreeCAD.Placement(FreeCAD.Vector(18, 0, 0), FreeCAD.Rotation())
        self.doc.recompute()
        self.assertAlmostEqual(tool.Shape.Volume, 72)

        pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        pattern.Originals = [tool]
        pattern.PointObject = points
        pattern.Reference = (tool, [])
        pattern.ReferenceMode = "Feature"
        self.doc.recompute()
        # The removed volume is centered at x=19, so the two cuts span 1..7 and 10..16.
        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.Volume, 32)
        self.assertAlmostEqual(pattern.Shape.BoundBox.XMin, 0)

    def testPointPatternPreservesSourceOrientation(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound(
            [Part.Vertex(FreeCAD.Vector(5, 5, 5)), Part.Vertex(FreeCAD.Vector(10, 5, 5))]
        )
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 2
        box.Width = 1
        box.Height = 1
        box.Placement = FreeCAD.Placement(
            FreeCAD.Vector(20, 30, 40), FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 90)
        )
        self.doc.recompute()
        pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        pattern.Originals = [box]
        pattern.PointObject = points
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.Volume, 2 * box.Shape.Volume)
        bounds = pattern.Shape.BoundBox
        #        print((bounds.XMin, bounds.YMin, bounds.ZMin, bounds.XMax, bounds.YMax, bounds.ZMax))
        for actual, expected in zip(
            (bounds.XMin, bounds.YMin, bounds.ZMin, bounds.XMax, bounds.YMax, bounds.ZMax),
            (4, 5, 5, 10, 7, 6),
        ):
            self.assertAlmostEqual(actual, expected)

    def testPointPatternInMultiTransform(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound(
            [
                Part.Vertex(FreeCAD.Vector(5, 5, 5)),
                Part.Vertex(FreeCAD.Vector(10, 5, 5)),
            ]
        )

        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 1
        box.Width = 1
        box.Height = 1
        self.doc.recompute()

        multi = body.newObject("PartDesign::MultiTransform", "MultiTransform")
        multi.Originals = [box]
        multi.Shape = box.Shape

        point_pattern = body.newObject("PartDesign::PointPattern", "PointPattern")
        point_pattern.PointObject = points
        multi.Transformations = [point_pattern]
        self.doc.recompute()

        self.assertEqual(multi.getStatusString(), "Valid")
        self.assertAlmostEqual(multi.Shape.Volume, 2 * box.Shape.Volume)
        self.assertAlmostEqual(multi.Shape.BoundBox.XMin, 5)
        self.assertAlmostEqual(multi.Shape.BoundBox.YMin, 5)
        self.assertAlmostEqual(multi.Shape.BoundBox.ZMin, 5)
        self.assertAlmostEqual(multi.Shape.BoundBox.XMax, 11)
        self.assertAlmostEqual(multi.Shape.BoundBox.YMax, 6)
        self.assertAlmostEqual(multi.Shape.BoundBox.ZMax, 6)

        # A later point within modeling tolerance of the origin reuses the source.
        points.Shape = Part.makeCompound(
            [
                Part.Vertex(FreeCAD.Vector(5, 5, 5)),
                Part.Vertex(FreeCAD.Vector(5e-8, 0, 0)),
            ]
        )
        self.doc.recompute()

        self.assertEqual(multi.getStatusString(), "Valid")
        self.assertAlmostEqual(multi.Shape.Volume, 2 * box.Shape.Volume)
        self.assertAlmostEqual(multi.Shape.BoundBox.XMin, 0, places=10)
        self.assertAlmostEqual(multi.Shape.BoundBox.XMax, 6)

    def testPointPatternInMultiTransformPreservesSourceOrientation(self):
        body = self.doc.addObject("PartDesign::Body", "Body")
        points = body.newObject("PartDesign::Feature", "Points")
        points.Shape = Part.makeCompound(
            [Part.Vertex(FreeCAD.Vector(5, 5, 5)), Part.Vertex(FreeCAD.Vector(10, 5, 5))]
        )
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 2
        box.Width = 1
        box.Height = 1
        box.Placement = FreeCAD.Placement(
            FreeCAD.Vector(20, 30, 40), FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 90)
        )
        self.doc.recompute()
        pattern = body.newObject("PartDesign::MultiTransform", "MultiTransform")
        pattern.Originals = [box]
        pattern.Shape = box.Shape
        helper = body.newObject("PartDesign::PointPattern", "PointPattern")
        helper.PointObject = points
        pattern.Transformations = [helper]
        self.doc.recompute()

        self.assertEqual(pattern.getStatusString(), "Valid")
        self.assertAlmostEqual(pattern.Shape.Volume, 2 * box.Shape.Volume)
        bounds = pattern.Shape.BoundBox
        #        print((bounds.XMin, bounds.YMin, bounds.ZMin, bounds.XMax, bounds.YMax, bounds.ZMax))
        for actual, expected in zip(
            (bounds.XMin, bounds.YMin, bounds.ZMin, bounds.XMax, bounds.YMax, bounds.ZMax),
            (4, 5, 5, 10, 7, 6),
        ):
            self.assertAlmostEqual(actual, expected)
