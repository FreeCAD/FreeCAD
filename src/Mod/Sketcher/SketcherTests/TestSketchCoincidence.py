import unittest

import FreeCAD as App
import Part
import Sketcher


class TestSketchCoincidence(unittest.TestCase):
    def setUp(self):
        self.Doc = App.newDocument("TestSketchCoincidence")

    def tearDown(self):
        App.closeDocument(self.Doc.Name)

    def createSketch(self):
        return self.Doc.addObject("Sketcher::SketchObject", "Sketch")

    def addLine(self, sketch, start, end):
        return sketch.addGeometry(Part.LineSegment(App.Vector(*start), App.Vector(*end)))

    def assertCoincidenceGroups(self, sketch, expected):
        actual = [frozenset(group) for group in sketch.getCoincidenceGroups()]

        expected = [frozenset(group) for group in expected]

        self.assertCountEqual(actual, expected)

    def assertDirectlyCoincidentPoints(
        self,
        sketch,
        geoId1,
        geoId2,
        expected1,
        expected2,
        includePointOnObject=False,
        includeTangencies=True,
        verticesOnly=False,
        ignoreMidPoint=False,
    ):
        for first, second, expected in (
            (geoId1, geoId2, expected1),
            (geoId2, geoId1, expected2),
        ):
            with self.subTest(first=first, second=second):
                count, points = sketch.getDirectlyCoincidentPoints(
                    first,
                    second,
                    includePointOnObject,
                    includeTangencies,
                    verticesOnly,
                    ignoreMidPoint,
                )

                self.assertEqual(count, len(expected))
                self.assertCountEqual(points, expected)
                self.assertEqual(len(points), len(set(points)))

    def testDirectCoincidence(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 20, 0))

        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))

        self.assertCoincidenceGroups(
            sketch,
            [
                [(0, 2), (1, 1)],
            ],
        )

        for includeTangencies in (False, True):
            self.assertDirectlyCoincidentPoints(
                sketch,
                0,
                1,
                [(0, 2)],
                [(1, 1)],
                includeTangencies=includeTangencies,
            )

    def testEndpointTangencies(self):
        # Test all four endpoint combinations.
        for firstPos in (1, 2):
            for secondPos in (1, 2):
                with self.subTest(firstPos=firstPos, secondPos=secondPos):
                    sketch = self.createSketch()

                    first = [(10, 10, 0), (0, 10, 0)]
                    second = [(10, 10, 0), (20, 10, 0)]

                    if firstPos == 2:
                        first.reverse()
                    if secondPos == 2:
                        second.reverse()

                    self.addLine(sketch, *first)
                    self.addLine(sketch, *second)

                    sketch.addConstraint(Sketcher.Constraint("Tangent", 0, firstPos, 1, secondPos))

                    self.assertEqual(sketch.solve(), 0)

                    self.assertCoincidenceGroups(
                        sketch,
                        [
                            [(0, firstPos), (1, secondPos)],
                        ],
                    )

                    self.assertDirectlyCoincidentPoints(
                        sketch,
                        0,
                        1,
                        [(0, firstPos)],
                        [(1, secondPos)],
                    )

                    self.assertDirectlyCoincidentPoints(
                        sketch,
                        0,
                        1,
                        [],
                        [],
                        includeTangencies=False,
                    )

    def testIndirectCoincidences(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (20, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 20, 0))

        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 1, 2, 1))

        self.assertCoincidenceGroups(
            sketch,
            [
                [(0, 2), (1, 1), (2, 1)],
            ],
        )

        # Indirect coincidences must not count as direct coincidences.
        self.assertDirectlyCoincidentPoints(sketch, 0, 2, [(0, 2)], [(2, 1)])

    def testMixedCoincidenceGroup(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (20, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 20, 0))

        sketch.addConstraint(Sketcher.Constraint("Tangent", 0, 2, 1, 1))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 1, 2, 1))

        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [(0, 2)], [(1, 1)])
        self.assertDirectlyCoincidentPoints(sketch, 1, 2, [(1, 1)], [(2, 1)])
        self.assertDirectlyCoincidentPoints(sketch, 0, 2, [(0, 2)], [(2, 1)])

        # Disabling tangencies breaks the connection between geometries 0 and 1.
        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [], [], includeTangencies=False)

        # The explicit coincidence remains valid.
        self.assertDirectlyCoincidentPoints(
            sketch, 1, 2, [(1, 1)], [(2, 1)], includeTangencies=False
        )

        # The indirect connection through the tangency no longer exists.
        self.assertDirectlyCoincidentPoints(sketch, 0, 2, [], [], includeTangencies=False)

    def testMergeCoincidenceGroups(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 20, 0))
        self.addLine(sketch, (10, 10, 0), (20, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 0, 0))

        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 2, 1, 3, 1))

        self.assertCoincidenceGroups(
            sketch,
            [
                [(0, 2), (1, 1)],
                [(2, 1), (3, 1)],
            ],
        )

        self.assertDirectlyCoincidentPoints(sketch, 1, 3, [], [])

        sketch.addConstraint(Sketcher.Constraint("Tangent", 0, 2, 2, 1))

        # Both endpoints are now connected through the merged coincidence group.
        self.assertDirectlyCoincidentPoints(sketch, 1, 3, [(1, 1)], [(3, 1)])

        # Without tangencies, the two coincidence groups remain disconnected.
        self.assertDirectlyCoincidentPoints(sketch, 1, 3, [], [], includeTangencies=False)

    def testMultipleDirectCoincidences(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))

        sketch.addGeometry(
            Part.Arc(
                App.Vector(0, 10, 0),
                App.Vector(5, 15, 0),
                App.Vector(10, 10, 0),
            )
        )

        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 1, 1, 1))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 2))

        self.assertCoincidenceGroups(
            sketch,
            [
                [(0, 1), (1, 1)],
                [(0, 2), (1, 2)],
            ],
        )

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [(0, 1), (0, 2)],
            [(1, 1), (1, 2)],
        )

    def testUnrelatedConstraints(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (20, 10, 0))
        self.addLine(sketch, (20, 10, 0), (20, 20, 0))

        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 2, 1))

        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [], [])
        self.assertDirectlyCoincidentPoints(sketch, 0, 2, [], [])

        self.assertDirectlyCoincidentPoints(sketch, 1, 2, [(1, 2)], [(2, 1)])

        self.assertCoincidenceGroups(
            sketch,
            [
                [(1, 2), (2, 1)],
            ],
        )

    def testEdgeToEdgeTangency(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (20, 10, 0))

        sketch.addGeometry(
            Part.Circle(
                App.Vector(10, 15, 0),
                App.Vector(0, 0, 1),
                5,
            )
        )

        sketch.addConstraint(Sketcher.Constraint("Tangent", 0, 1))

        self.assertCoincidenceGroups(sketch, [])
        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [], [])

    def testEndpointToEdgeTangency(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))

        sketch.addGeometry(
            Part.Circle(
                App.Vector(10, 15, 0),
                App.Vector(0, 0, 1),
                5,
            )
        )

        sketch.addConstraint(Sketcher.Constraint("Tangent", 0, 2, 1))

        self.assertCoincidenceGroups(sketch, [])
        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [], [])

    def testPointOnObject(self):
        sketch = self.createSketch()

        self.addLine(sketch, (5, 0, 0), (5, 10, 0))
        self.addLine(sketch, (0, 10, 0), (10, 10, 0))

        sketch.addConstraint(Sketcher.Constraint("PointOnObject", 0, 2, 1))

        self.assertCoincidenceGroups(sketch, [])

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [],
            [],
            includePointOnObject=False,
        )

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [(0, 2)],
            [(1, 0)],
            includePointOnObject=True,
            verticesOnly=False,
        )

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [(0, 2)],
            [(0, 2)],
            includePointOnObject=True,
            verticesOnly=True,
        )

    def testIgnoreMidPoint(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))

        sketch.addGeometry(
            Part.Circle(
                App.Vector(10, 10, 0),
                App.Vector(0, 0, 1),
                5,
            )
        )

        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 3))

        self.assertCoincidenceGroups(
            sketch,
            [
                [(0, 2), (1, 3)],
            ],
        )

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [(0, 2)],
            [(1, 3)],
            ignoreMidPoint=False,
        )

        self.assertDirectlyCoincidentPoints(
            sketch,
            0,
            1,
            [],
            [],
            ignoreMidPoint=True,
        )

    def testUnconstrainedCoincidentEndpoints(self):
        sketch = self.createSketch()

        self.addLine(sketch, (0, 10, 0), (10, 10, 0))
        self.addLine(sketch, (10, 10, 0), (10, 20, 0))

        self.assertCoincidenceGroups(sketch, [])
        self.assertDirectlyCoincidentPoints(sketch, 0, 1, [], [])
