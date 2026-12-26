# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD as App
import Part


class TestLinkArrayPath(unittest.TestCase):
    def setUp(self):
        self.doc = App.newDocument("TestLinkArrayPath")
        source = self.doc.addObject("Part::Box", "Source")
        source.Length = 2
        source.Width = 2
        source.Height = 2
        self.path = self.doc.addObject("Part::Feature", "Path")
        self.path.Shape = Part.makePolygon(
            [App.Vector(0, 0, 0), App.Vector(10, 0, 0), App.Vector(10, 10, 0)]
        )
        self.array = self.doc.addObject("Part::LinkArrayPath", "Array")
        self.array.LinkedObject = source
        self.array.ShowElement = False
        self.array.Path = (self.path, ["Edge1", "Edge2"])

    def tearDown(self):
        App.closeDocument(self.doc.Name)

    def testFixedCountFollowsConnectedEdges(self):
        self.assertEqual(self.array.getTypeIdOfProperty("StartOffset"), "App::PropertyLength")
        self.assertEqual(self.array.getTypeIdOfProperty("EndOffset"), "App::PropertyLength")
        self.array.Count = 5
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 5)
        expected = [
            App.Vector(0, 0, 0),
            App.Vector(5, 0, 0),
            App.Vector(10, 0, 0),
            App.Vector(10, 5, 0),
            App.Vector(10, 10, 0),
        ]
        for placement, point in zip(self.array.PlacementList, expected):
            self.assertLess((placement.Base - point).Length, 1e-7)

    def testAlignRotatesAroundSelectedReference(self):
        self.array.Count = 3
        self.array.Align = True
        self.array.Reference = (self.array.LinkedObject, ["Solid1"])
        self.array.ReferenceMode = "Solid"
        self.doc.recompute()
        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 3)
        for placement, target in zip(self.array.PlacementList, self.path.Shape.Vertexes):
            center = placement.multVec(App.Vector(1, 1, 1))
            self.assertLess((center - target.Point).Length, 1e-7)
        direction = self.array.PlacementList[-1].Rotation.multVec(App.Vector(1, 0, 0))
        self.assertLess((direction - App.Vector(0, 1, 0)).Length, 1e-7)

    def testProjectPointPreservesReferenceOffset(self):
        self.array.Count = 3
        self.array.ReferenceMode = "Whole shape"
        self.assertFalse(self.array.ProjectPoint)
        # The box center (1, 1, 1) projects to (1, 0, 0) on the first edge.
        center = App.Vector(1, 1, 1)
        for project, align, expected in (
            (True, False, [(0, 1, 1), (10, 1, 1), (10, 11, 1)]),
            (True, True, [(0, 1, 1), (9, 0, 1), (9, 10, 1)]),
            (False, True, [(0, 0, 0), (10, 0, 0), (10, 10, 0)]),
        ):
            with self.subTest(project=project, align=align):
                self.array.ProjectPoint = project
                self.array.Align = align
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                self.assertEqual(self.array.ElementCount, 3)
                for placement, point in zip(self.array.PlacementList, expected):
                    self.assertLess((placement.multVec(center) - App.Vector(*point)).Length, 1e-7)

    def testProjectPointUsesSelectedEdgesInPlacedPart(self):
        part = self.doc.addObject("App::Part", "Part")
        part.addObject(self.path)
        part.Placement = App.Placement(App.Vector(5, -7, 0), App.Rotation(App.Vector(0, 0, 1), 90))
        self.array.Count = 2
        self.array.ReferenceMode = "Whole shape"
        self.array.ProjectPoint = True
        self.array.ReversePath = True
        # The second edge is closer. Excluding it changes the projection to (5, 1, 0).
        for edges, expected in (
            (["Edge1", "Edge2"], App.Vector(-5, 1, 1)),
            (["Edge1"], App.Vector(1, 3, 1)),
        ):
            with self.subTest(edges=edges):
                self.array.Path = (self.path, edges)
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                center = self.array.PlacementList[0].multVec(App.Vector(1, 1, 1))
                self.assertLess((center - expected).Length, 1e-7)

    def testWholeShapeCenterWithPlacedSource(self):
        source = self.array.LinkedObject
        source.Placement = App.Placement(App.Vector(7, 4, 0), App.Rotation(App.Vector(0, 0, 1), 90))
        self.array.Count = 3
        self.array.Align = True
        self.array.LinkTransform = True
        self.array.ReferenceMode = "Whole shape"
        for show in (False, True):
            with self.subTest(show=show):
                self.array.ShowElement = show
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                self.assertEqual(len(self.array.Shape.Solids), 3)
                for solid, target in zip(self.array.Shape.Solids, self.path.Shape.Vertexes):
                    expected = source.Placement.multVec(target.Point)
                    self.assertLess((solid.CenterOfMass - expected).Length, 1e-7)

    def testReversedPathWithOffsets(self):
        self.array.Count = 3
        self.array.StartOffset = 2
        self.array.EndOffset = 4
        self.array.ReversePath = True
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 3)
        for placement, (x, y) in zip(self.array.PlacementList, [(10, 6), (9, 0), (2, 0)]):
            self.assertLess((placement.Base - App.Vector(x, y, 0)).Length, 1e-7)

    def testClosedPathKeepsCyclicOffset(self):
        self.path.Shape = Part.makePolygon(
            [App.Vector(x, y, 0) for x, y in [(0, 0), (10, 0), (10, 10), (0, 10), (0, 0)]]
        )
        self.array.Path = (self.path, ["Edge1", "Edge2", "Edge3", "Edge4"])
        self.array.Count = 4
        self.array.CyclicOffset = 2
        self.array.Reference = (self.array.LinkedObject, ["Solid1"])
        self.array.ReferenceMode = "Solid"
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 4)
        expected = [(2, 0), (10, 2), (8, 10), (0, 8)]
        for placement, (x, y) in zip(self.array.PlacementList, expected):
            center = placement.multVec(App.Vector(1, 1, 1))
            self.assertLess((center - App.Vector(x, y, 0)).Length, 1e-7)

    def testFixedSpacingAndOffsets(self):
        self.array.SpacingMode = "Fixed spacing"
        self.array.Spacing = 4
        self.array.StartOffset = 2
        self.array.EndOffset = 3
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 4)
        expected = [
            App.Vector(2, 0, 0),
            App.Vector(6, 0, 0),
            App.Vector(10, 0, 0),
            App.Vector(10, 4, 0),
        ]
        for placement, point in zip(self.array.PlacementList, expected):
            self.assertLess((placement.Base - point).Length, 1e-7)

    def testReversePath(self):
        self.array.Count = 3
        self.array.ReversePath = True
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        expected = [
            App.Vector(10, 10, 0),
            App.Vector(10, 0, 0),
            App.Vector(0, 0, 0),
        ]
        for placement, point in zip(self.array.PlacementList, expected):
            self.assertAlmostEqual((placement.Base - point).Length, 0)

    def testAlignFollowsPathTangent(self):
        self.array.Count = 3
        self.array.Align = True
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        direction = self.array.PlacementList[-1].Rotation.multVec(App.Vector(1, 0, 0))
        self.assertLess((direction - App.Vector(0, 1, 0)).Length, 1e-7)

    def testReverseAndAlignFollowPathTogether(self):
        self.array.Count = 3
        self.array.ReversePath = True
        self.array.Align = True
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        expected = [
            App.Vector(10, 10, 0),
            App.Vector(10, 0, 0),
            App.Vector(0, 0, 0),
        ]
        for placement, point in zip(self.array.PlacementList, expected):
            self.assertAlmostEqual((placement.Base - point).Length, 0)

    def testUnsetPathIsSilent(self):
        self.array.Path = None
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
