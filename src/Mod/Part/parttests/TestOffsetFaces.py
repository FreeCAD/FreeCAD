# SPDX-License-Identifier: LGPL-2.1-or-later

import math
import unittest

import FreeCAD as App
import Part


def top_edges(shape, z):
    return [
        e
        for e in shape.Edges
        if abs(e.BoundBox.ZMin - z) < 1e-9 and abs(e.BoundBox.ZMax - z) < 1e-9
    ]


def face_with_normal(shape, normal, coordinate):
    """The planar face with the outward normal whose plane passes through coordinate along it."""
    for face in shape.Faces:
        if face.Surface.TypeId != "Part::GeomPlane":
            continue
        n = face.normalAt(0, 0)
        offset = face.CenterOfMass.dot(normal)
        if (n - normal).Length < 1e-9 and abs(offset - coordinate) < 1e-9:
            return face
    raise AssertionError("no face with the requested normal and position")


class OffsetFacesTest(unittest.TestCase):
    def setUp(self):
        self.doc = App.newDocument("OffsetFacesTest")
        self.box = Part.makeBox(10, 20, 30)
        self.top = face_with_normal(self.box, App.Vector(0, 0, 1), 30)
        self.side = face_with_normal(self.box, App.Vector(1, 0, 0), 10)

    def tearDown(self):
        App.closeDocument(self.doc.Name)

    def namedBox(self):
        """A 10 x 20 x 30 solid with element names: the common of two identical boxes."""
        boxes = []
        for name in ("A", "B"):
            box = self.doc.addObject("Part::Box", name)
            box.Length, box.Width, box.Height = 10, 20, 30
            boxes.append(box)
        common = self.doc.addObject("Part::Common", "Common")
        common.Base, common.Tool = boxes
        self.doc.recompute()
        return common.Shape.Solids[0]

    def rimBox(self, width, depth, height, radius, corner=App.Vector(0, 0, 0)):
        box = Part.makeBox(width, depth, height, corner)
        return box.makeFillet(radius, top_edges(box, corner.z + height)).Solids[0]

    def testRimBoxTopMovesToValidSolid(self):
        rim = self.rimBox(40, 30, 10, 2)
        top = face_with_normal(rim, App.Vector(0, 0, 1), 10)

        result = rim.offsetFaces((top,), 2)

        expected = self.rimBox(44, 34, 12, 4, App.Vector(-2, -2, 0))
        self.assertTrue(result.isValid())
        self.assertEqual(result.ShapeType, "Solid")
        self.assertEqual(len(result.Faces), 10)
        self.assertAlmostEqual(result.Volume, expected.Volume, delta=1e-3)
        self.assertGreater(result.Volume, rim.Volume + 1.0)

    def testTupleFormMovesTop(self):
        result = self.box.offsetFaces((self.top,), 2)

        self.assertAlmostEqual(result.Volume, 6400, delta=1e-6)
        self.assertAlmostEqual(result.BoundBox.ZMax, 32, delta=1e-6)
        self.assertAlmostEqual(result.BoundBox.ZMin, 0, delta=1e-6)

    def testDictFormTwoGroups(self):
        result = self.box.offsetFaces({self.side: 1.0, self.top: 2.0})

        self.assertAlmostEqual(result.Volume, 7040, delta=1e-6)
        self.assertTrue(result.isValid())

    def testRejectedCaseRaisesCADKernelError(self):
        with self.assertRaises(App.Base.CADKernelError) as context:
            self.box.offsetFaces((self.top,), -30)

        self.assertIn("edge inverts or collapses", str(context.exception))
        self.assertTrue(issubclass(App.Base.CADKernelError, App.Base.FreeCADError))
        self.assertFalse(issubclass(App.Base.CADKernelError, Part.OCCError))

    def testRejectedCaseLeavesSourceUnchanged(self):
        before = self.box.Volume

        with self.assertRaises(App.Base.CADKernelError):
            self.box.offsetFaces((self.top,), -30)

        self.assertAlmostEqual(self.box.Volume, before, delta=1e-9)
        self.assertEqual(len(self.box.Faces), 6)

    def testWrongArgumentRaisesTypeError(self):
        with self.assertRaises(TypeError):
            self.box.offsetFaces(5)
        with self.assertRaises(TypeError):
            self.box.offsetFaces("top", 1.0)

    def testNonFaceKeyRaisesTypeError(self):
        with self.assertRaises(TypeError):
            self.box.offsetFaces({self.box.Edges[0]: 1.0})
        with self.assertRaises(TypeError):
            self.box.offsetFaces((self.box.Edges[0],), 1.0)

    def testNonFiniteDistanceRaises(self):
        for distance in (float("nan"), float("inf"), -float("inf")):
            with self.assertRaises(App.Base.CADKernelError) as context:
                self.box.offsetFaces((self.top,), distance)
            self.assertIn("distance is not finite", str(context.exception))
        with self.assertRaises(App.Base.CADKernelError):
            self.box.offsetFaces({self.top: float("nan")})

    def testZeroDistanceKeepsVolume(self):
        result = self.box.offsetFaces((self.top,), 0)

        self.assertAlmostEqual(result.Volume, 6000, delta=1e-6)

    def testResultHasElementMap(self):
        source = self.namedBox()
        self.assertGreater(source.ElementMapSize, 0)
        top = face_with_normal(source, App.Vector(0, 0, 1), 30)

        result = source.offsetFaces((top,), 2)

        self.assertGreater(result.ElementMapSize, 0)
        self.assertAlmostEqual(result.Volume, 6400, delta=1e-6)

    def testElementNamesRepeatable(self):
        source = self.namedBox()
        top = face_with_normal(source, App.Vector(0, 0, 1), 30)
        expected = sorted(source.offsetFaces((top,), 2).ElementMap.items())
        self.assertTrue(expected)

        for _ in range(10):
            self.assertEqual(sorted(source.offsetFaces((top,), 2).ElementMap.items()), expected)

    def testElementNamesStableAcrossDistance(self):
        source = self.namedBox()
        top = face_with_normal(source, App.Vector(0, 0, 1), 30)

        two = source.offsetFaces((top,), 2)
        three = source.offsetFaces((top,), 3)

        self.assertEqual(sorted(two.ElementMap.items()), sorted(three.ElementMap.items()))
        self.assertAlmostEqual(three.Volume - two.Volume, 200, delta=1e-6)
