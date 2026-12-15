# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD as App
import Part


class TestLinkArrayPoint(unittest.TestCase):
    def setUp(self):
        self.doc = App.newDocument("TestLinkArrayPoint")
        source = self.doc.addObject("Part::Box", "Source")
        self.points = self.doc.addObject("Part::Feature", "Points")
        self.points.Shape = Part.makeCompound(
            [
                Part.Vertex(App.Vector(2, 3, 4)),
                Part.Vertex(App.Vector(12, 3, 4)),
                Part.Vertex(App.Vector(12, 13, 4)),
            ]
        )
        self.array = self.doc.addObject("Part::LinkArrayPoint", "Array")
        self.array.LinkedObject = source
        self.array.ShowElement = False
        self.array.PointObject = self.points

    def tearDown(self):
        App.closeDocument(self.doc.Name)

    def testCopiesArePlacedAtPointCoordinates(self):
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 3)
        expected = [
            App.Vector(2, 3, 4),
            App.Vector(12, 3, 4),
            App.Vector(12, 13, 4),
        ]
        for placement, point in zip(self.array.PlacementList, expected):
            self.assertAlmostEqual((placement.Base - point).Length, 0)

    def testReferenceCentersLandOnTargets(self):
        source = self.array.LinkedObject
        self.doc.recompute()
        for name, reference in (
            ("Vertex1", source.Shape.Vertexes[0].Point),
            ("Edge2", source.Shape.Edges[1].CenterOfMass),
            ("Face3", source.Shape.Faces[2].CenterOfMass),
            ("Solid1", source.Shape.Solids[0].CenterOfMass),
        ):
            with self.subTest(name=name):
                self.array.Reference = (source, [name])
                self.array.ReferenceMode = "Solid" if name == "Solid1" else "Reference"
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                self.assertEqual(self.array.ElementCount, 3)
                for placement, target in zip(self.array.PlacementList, self.points.Shape.Vertexes):
                    self.assertLess((placement.multVec(reference) - target.Point).Length, 1e-7)

    def testWholeShapeUsesAllSolidVolumes(self):
        source = self.doc.addObject("Part::Feature", "Compound")
        source.Shape = Part.makeCompound(
            [Part.makeBox(2, 2, 2), Part.makeBox(4, 2, 2, App.Vector(8, 0, 0))]
        )
        self.array.LinkedObject = source
        self.array.ReferenceMode = "Whole shape"
        self.doc.recompute()

        # The solids have centers x=1 and x=10 and volumes 8 and 16.
        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 3)
        for placement, target in zip(self.array.PlacementList, self.points.Shape.Vertexes):
            center = placement.multVec(App.Vector(7, 1, 1))
            self.assertLess((center - target.Point).Length, 1e-7)

        self.array.LinkedObject = self.doc.Source
        self.doc.recompute()
        self.assertEqual(self.array.getStatusString(), "Valid")
        center = self.array.PlacementList[0].multVec(self.doc.Source.Shape.CenterOfMass)
        self.assertLess((center - self.points.Shape.Vertexes[0].Point).Length, 1e-7)

    def testDistanceBasedIndexOrdersReferenceCenters(self):
        self.points.Shape = Part.makeCompound([Part.Vertex(App.Vector(x, 0, 0)) for x in (8, 2, 5)])
        self.array.Reference = (self.array.LinkedObject, ["Solid1"])
        self.array.ReferenceMode = "Solid"
        self.array.DistanceBasedIndex = True
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 3)
        center = self.array.LinkedObject.Shape.Solids[0].CenterOfMass
        for placement, x in zip(self.array.PlacementList, (2, 5, 8)):
            self.assertLess((placement.multVec(center) - App.Vector(x, 0, 0)).Length, 1e-7)

    def testSuppressionFollowsDistanceBasedIndex(self):
        self.points.Shape = Part.makeCompound(
            [Part.Vertex(App.Vector(x, 0, 0)) for x in (80, 20, 50)]
        )
        self.array.ShowElement = True
        self.array.ReferenceMode = "Whole shape"
        self.doc.recompute()
        self.array.ElementList[0].Suppressed = True

        for by_distance, expected in ((False, [20, 50]), (True, [50, 80])):
            with self.subTest(by_distance=by_distance):
                self.array.DistanceBasedIndex = by_distance
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                centers = sorted(solid.CenterOfMass.x for solid in self.array.Shape.Solids)
                self.assertEqual(len(centers), 2)
                for actual, x in zip(centers, expected):
                    self.assertAlmostEqual(actual, x)

    def testPlacedSourceAndClearedReference(self):
        source = self.array.LinkedObject
        source.Placement = App.Placement(App.Vector(7, 4, 0), App.Rotation(App.Vector(0, 0, 1), 90))
        self.doc.recompute()
        self.array.Reference = (source, ["Solid1"])
        self.array.ReferenceMode = "Solid"
        self.doc.recompute()
        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(len(self.array.Shape.Solids), 3)
        for solid, target in zip(self.array.Shape.Solids, self.points.Shape.Vertexes):
            self.assertLess((solid.CenterOfMass - target.Point).Length, 1e-7)

        self.array.Reference = None
        self.doc.recompute()
        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ReferenceMode, "Origin")
        self.assertLess((self.array.PlacementList[0].Base - App.Vector(2, 3, 4)).Length, 1e-7)

    def testLinkTransformRespectsReferenceWithAndWithoutElements(self):
        source = self.array.LinkedObject
        source.Placement = App.Placement(App.Vector(7, 4, 0), App.Rotation(App.Vector(0, 0, 1), 90))
        self.array.LinkTransform = True
        self.array.Reference = (source, ["Solid1"])
        self.array.ReferenceMode = "Solid"
        for show in (False, True):
            with self.subTest(show=show):
                self.array.ShowElement = show
                self.doc.recompute()
                self.assertEqual(self.array.getStatusString(), "Valid")
                self.assertEqual(len(self.array.Shape.Solids), 3)
                for solid, target in zip(self.array.Shape.Solids, self.points.Shape.Vertexes):
                    expected = source.Placement.multVec(target.Point)
                    self.assertLess((solid.CenterOfMass - expected).Length, 1e-7)

    def testDuplicateVerticesAreIgnored(self):
        self.points.Shape = Part.makeCompound(
            [
                Part.Vertex(App.Vector(1, 2, 3)),
                Part.Vertex(App.Vector(1, 2, 3)),
                Part.Vertex(App.Vector(4, 5, 6)),
            ]
        )
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
        self.assertEqual(self.array.ElementCount, 2)

    def testMovingArrayTransformsCopies(self):
        self.doc.recompute()
        original_centers = [solid.CenterOfMass for solid in self.array.Shape.Solids]
        self.assertEqual(len(original_centers), 3)

        move = App.Placement(App.Vector(100, 20, 0), App.Rotation(App.Vector(0, 0, 1), 90))
        self.array.Placement = move
        self.array.touch()
        self.doc.recompute()

        centers = [solid.CenterOfMass for solid in self.array.Shape.Solids]
        self.assertEqual(len(centers), len(original_centers))
        for center, original in zip(centers, original_centers):
            self.assertAlmostEqual((center - move.multVec(original)).Length, 0)

    def testUnsetPointObjectIsSilent(self):
        self.array.PointObject = None
        self.doc.recompute()

        self.assertEqual(self.array.getStatusString(), "Valid")
