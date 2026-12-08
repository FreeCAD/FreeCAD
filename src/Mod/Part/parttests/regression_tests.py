# SPDX-License-Identifier: LGPL-2.1-or-later

import FreeCAD
from FreeCAD import Vector, Base, newDocument, closeDocument
import Part

import math
import os

if "BUILD_SKETCHER" in FreeCAD.__cmake__:
    import Sketcher

import unittest


def oriented_endpoints(edge):
    "(start, end) of an edge in the direction it is traversed, honoring its Orientation"
    start = edge.valueAt(edge.FirstParameter)
    end = edge.valueAt(edge.LastParameter)
    return (end, start) if edge.Orientation == "Reversed" else (start, end)


def make_line_edge_with_end_gap(start, end, end_gap):
    """Line edge from start to end whose curve overshoots the end vertex by end_gap.

    Both vertices keep a 1e-7 tolerance, so any larger end_gap leaves the edge BRepCheck-invalid.
    """
    direction = (end - start).normalize()
    curve_length = start.distanceToPoint(end) + end_gap
    brep = "\n".join(
        [
            "CASCADE Topology V1, (c) Matra-Datavision",
            "Locations 0",
            "Curve2ds 0",
            "Curves 1",
            f"1 {start.x} {start.y} {start.z} {direction.x} {direction.y} {direction.z}",
            "Polygon3D 0",
            "PolygonOnTriangulations 0",
            "Surfaces 0",
            "Triangulations 0",
            "TShapes 3",
            f"Ve 1e-07 {start.x} {start.y} {start.z} 0 0 0101101 *",
            f"Ve 1e-07 {end.x} {end.y} {end.z} 0 0 0101101 *",
            f"Ed 1e-07 1 1 0 1 1 0 0 {curve_length} 0 1101000",
            "+3 0 -2 0 *",
            "+1 0",
        ]
    )
    shape = Part.Shape()
    shape.importBrepFromString(brep)
    return shape.Edges[0]


class RegressionTests(unittest.TestCase):

    # pylint: disable=attribute-defined-outside-init

    def setUp(self):
        """Create a document for each test in the test suite"""
        self.Doc = newDocument("PartRegressionTest." + self._testMethodName)
        self.KeepTestDoc = False

    def test_issue_4456(self):
        """
        0004456: Regression : Part.Plane.Intersect does not accept plane as argument
        """
        p1 = Part.Plane()
        p2 = Part.Plane(Vector(0, 0, 0), Vector(1, 0, 0))

        result = p1.intersect(p2)
        line = result.pop()
        self.assertEqual(line.Location, Vector(0, 0, 0))
        self.assertEqual(line.Direction, Vector(0, 1, 0))
        # We should now have empty list...
        with self.assertRaises(IndexError):
            result.pop()

    def test_issue_15735(self):
        """
        15735: Point in sketch as loft profile won't work in dev, but works in stable
        The following test is a simplified version of the issue, but the outcome is the same
        """

        if "BUILD_SKETCHER" in FreeCAD.__cmake__:
            # Arrange
            ArcSketch = self.Doc.addObject("Sketcher::SketchObject", "ArcSketch")
            ArcSketch.Placement = Base.Placement(
                Base.Vector(0.000000, 0.000000, 0.000000),
                Base.Rotation(0.500000, 0.500000, 0.500000, 0.500000),
            )
            ArcSketch.MapMode = "Deactivated"

            geoList = []
            geoList.append(
                Part.ArcOfCircle(
                    Part.Circle(
                        Base.Vector(0.000000, 0.000000, 0.000000),
                        Base.Vector(0.000000, 0.000000, 1.000000),
                        10.000000,
                    ),
                    3.141593,
                    6.283185,
                )
            )
            ArcSketch.addGeometry(geoList, False)
            del geoList

            constraintList = []
            ArcSketch.addConstraint(Sketcher.Constraint("Radius", 0, 10.000000))
            constraintList.append(Sketcher.Constraint("Coincident", 0, 3, -1, 1))
            constraintList.append(Sketcher.Constraint("PointOnObject", 0, 2, -1))
            constraintList.append(Sketcher.Constraint("PointOnObject", 0, 1, -1))
            ArcSketch.addConstraint(constraintList)
            del constraintList

            self.Doc.recompute()

            PointSketch = self.Doc.addObject("Sketcher::SketchObject", "PointSketch")
            PointSketch.Placement = Base.Placement(
                Base.Vector(-10.000000, 0.000000, 0.000000),
                Base.Rotation(0.500000, 0.500000, 0.500000, 0.500000),
            )
            PointSketch.MapMode = "Deactivated"

            PointSketch.addGeometry(Part.Point(Base.Vector(0.000000, 0.000000, 0)))

            PointSketch.addConstraint(Sketcher.Constraint("Coincident", 0, 1, -1, 1))

            self.Doc.recompute()

            Loft = self.Doc.addObject("Part::Loft", "Loft")
            Loft.Sections = [
                ArcSketch,
                PointSketch,
            ]
            Loft.Solid = False
            Loft.Ruled = False
            Loft.Closed = False

            # Act
            self.Doc.recompute()

            # Assert
            self.assertTrue(Loft.isValid())
            self.KeepTestDoc = not Loft.isValid()

    def test_OptimalBox(self):
        box = Part.makeBox(1, 1, 1)
        self.assertTrue(box.optimalBoundingBox(True, False).isValid())

    def test_CircularReference(self):

        cube = self.Doc.addObject("Part::Box", "Cube")
        cube.setExpression("Length", "Width + 10mm")
        with self.assertRaises(RuntimeError) as context:
            cube.setExpression("Width", "Length + 10mm")
        assert "Width reference creates a cyclic dependency." in str(context.exception)

        cube.setExpression(".Placement.Base.x", ".Placement.Base.y + 10mm")
        with self.assertRaises(RuntimeError) as context:
            cube.setExpression(".Placement.Base.y", ".Placement.Base.x + 10mm")
        assert ".Placement.Base.y reference creates a cyclic dependency." in str(context.exception)

        cube.recompute()
        v1 = cube.Placement.Base
        cube.recompute()
        assert cube.Placement.Base.isEqual(v1, 1e-6)

    def test_TangentMode3_Issue24254(self):
        """In FreeCAD 1.1 we changed the behavior of the mmTangentPlane, but added code to handle old files
        that relied upon the original tangent plane behavior. This test ensures that old files open with the expected
        tangent plane setup."""

        location = os.path.dirname(os.path.realpath(__file__))
        FreeCAD.openDocument(os.path.join(location, "TestTangentMode3-0.21.FCStd"), True)

        def check_plane(name, expected_pos, expected_normal, expected_xaxis):
            obj = FreeCAD.ActiveDocument.getObject(name)
            if not obj:
                FreeCAD.Console.PrintError(f"{name}: object not found\n")
                return

            pos = obj.Placement.Base
            rot = obj.Placement.Rotation
            normal = rot.multVec(FreeCAD.Vector(0, 0, 1))
            xaxis = rot.multVec(FreeCAD.Vector(1, 0, 0))

            # position
            self.assertAlmostEqual((pos - expected_pos).Length, 0)

            # normal
            self.assertAlmostEqual(normal.getAngle(expected_normal), 0)

            # tangent x-axis
            self.assertAlmostEqual(xaxis.getAngle(expected_xaxis), 0)

        r = 10.0
        rad30 = math.radians(30)
        cos30 = math.cos(rad30)
        sin30 = math.sin(rad30)

        expected_planes = [
            (
                "Sketch001",
                FreeCAD.Vector(-1 * r, 0, 0),  # position
                FreeCAD.Vector(1, 0, 0),  # normal
                FreeCAD.Vector(0, -1, 0),
            ),  # tangent x-axis
            (
                "Sketch002",
                FreeCAD.Vector(sin30 * r, cos30 * cos30 * (-r), cos30 * sin30 * r),
                FreeCAD.Vector(sin30, cos30 * cos30 * (-1), cos30 * sin30),
                FreeCAD.Vector(0, sin30, cos30),
            ),
            (
                "Sketch003",
                FreeCAD.Vector(cos30 * cos30 * r, sin30 * r, cos30 * sin30 * r),
                FreeCAD.Vector(cos30 * cos30, sin30, cos30 * sin30),
                FreeCAD.Vector(sin30, 0, -cos30),
            ),
        ]

        for name, pos, normal, xaxis in expected_planes:
            check_plane(name, pos, normal, xaxis)

    def test_issue_29733_transformShape_bakes_in_transformation(self):
        """
        29733: transformShape(matrix, True) must bake the transformation into the
        underlying geometry, leaving the shape's Placement untouched. Part Explode
        Compound and many third-party addons depend on this behavior.
        """
        sphere = Part.makeSphere(5.0)
        move = FreeCAD.Placement(FreeCAD.Vector(10, 0, 0), FreeCAD.Rotation()).toMatrix()

        returned = sphere.transformShape(move, True)

        self.assertIs(returned, sphere)
        self.assertAlmostEqual(sphere.Placement.Base.x, 0.0)
        self.assertAlmostEqual(sphere.Placement.Base.y, 0.0)
        self.assertAlmostEqual(sphere.Placement.Base.z, 0.0)
        self.assertAlmostEqual(sphere.CenterOfGravity.x, 10.0, places=5)
        self.assertAlmostEqual(sphere.CenterOfGravity.y, 0.0, places=5)
        self.assertAlmostEqual(sphere.CenterOfGravity.z, 0.0, places=5)

    def test_transformed_returns_independent_baked_in_copy(self):
        """
        transformed() must return a new shape with the transformation baked into
        the geometry, leaving the original shape unchanged.
        """
        sphere = Part.makeSphere(5.0)
        move = FreeCAD.Placement(FreeCAD.Vector(10, 0, 0), FreeCAD.Rotation()).toMatrix()

        moved = sphere.transformed(move, copy=True)

        self.assertIsNot(moved, sphere)
        self.assertAlmostEqual(sphere.CenterOfGravity.x, 0.0, places=5)
        self.assertAlmostEqual(moved.Placement.Base.x, 0.0)
        self.assertAlmostEqual(moved.CenterOfGravity.x, 10.0, places=5)

    def test_issue_15716_AttacherEngine_sync(self):
        """
        15716: AttacherType and AttacherEngine property conflict

        When creating a Part2DObject (like a Sketch), the AttacherEngine property
        should be synchronized with AttacherType. Previously, AttacherType was
        correctly set to "Attacher::AttachEnginePlane" but AttacherEngine stayed
        at the default "Engine 3D" instead of "Engine Plane".
        """
        if "BUILD_SKETCHER" in FreeCAD.__cmake__:
            # Create a new sketch (which inherits from Part2DObject)
            sketch = self.Doc.addObject("Sketcher::SketchObject", "TestSketch")
            self.Doc.recompute()

            # The visible AttacherEngine property should match the actual engine type
            # AttacherType is the internal type name, AttacherEngine is the user-visible enum
            attacher_type = sketch.AttacherType
            attacher_engine = sketch.AttacherEngine

            # For a sketch, AttacherType should be AttachEnginePlane
            self.assertEqual(attacher_type, "Attacher::AttachEnginePlane")

            # AttacherEngine should show "Engine Plane" (not "Engine 3D")
            self.assertEqual(attacher_engine, "Engine Plane")

    def test_getSortedClusters(self):
        "Part.getSortedClusters() may crash with short edges"
        poly = self.Doc.addObject("Part::RegularPolygon", "RegularPolygon")
        poly.Circumradius = 1
        for i in range(3, 1004, 50):
            poly.Polygon = i
            poly.recompute()
            clusters = Part.getSortedClusters(poly.Shape.Edges)

            # should be only one cluster
            self.assertEqual(len(clusters), 1)

            # cluster should contain all edges
            self.assertEqual(len(clusters[0]), i)

    def test_sortEdges(self):
        "Part.__sortEdges__ outputs all edges in order, oriented, and marked Forward"
        p = [
            Vector(0, 0, 0),
            Vector(10, 0, 0),
            Vector(10, 10, 0),
            Vector(20, 10, 0),
            Vector(20, 20, 0),
            Vector(30, 20, 0),
        ]
        edges = [
            Part.makeLine(p[0], p[1]),  # forward, marked forward
            Part.makeLine(p[1], p[2]),  # forward, marked forward
            Part.makeLine(p[2], p[3]).reversed(),  # forward, marked reversed
            Part.makeLine(p[4], p[3]),  # reversed, marked forward
            Part.makeLine(p[5], p[4]).reversed(),  # reversed, marked reversed
        ]
        shuffled_edges = [edges[0], edges[3], edges[1], edges[4], edges[2]]

        def check(sortedEdges):
            self.assertEqual(len(sortedEdges), len(p) - 1)
            for i, e in enumerate(sortedEdges):
                # Check that the edge is marked as oriented forwards
                self.assertEqual(e.Orientation, "Forward", f"edge {i}")

                # Check that the first and last vertices are the correct points
                self.assertAlmostEqual(e.firstVertex().Point, p[i], f"edge {i}")
                self.assertAlmostEqual(e.lastVertex().Point, p[i + 1], f"edge {i}")

                # Check that the curve start and end are the correct points
                self.assertAlmostEqual(e.valueAt(e.FirstParameter), p[i], f"edge {i}")
                self.assertAlmostEqual(e.valueAt(e.LastParameter), p[i + 1], f"edge {i}")

        check(Part.__sortEdges__(edges))
        check(Part.__sortEdges__(shuffled_edges))

    def test_sortEdgesVertexStorageOrder(self):
        "Part.__sortEdges__ outputs edges marked Forward with the start vertex stored first"

        def line(a, b, reversed, endFirst):
            # Helper method to build a line from A to B, with options to mark it reversed or to
            # store the end vertex first in the vertex list
            u = (b - a).normalize()
            dist = a.distanceToPoint(b)
            brep = "\n".join(
                [
                    "CASCADE Topology V1, (c) Matra-Datavision",
                    "Locations 0",
                    "Curve2ds 0",
                    "Curves 1",
                    f"1 {a.x} {a.y} {a.z} {u.x} {u.y} {u.z}",  # line through a, direction u
                    "Polygon3D 0",
                    "PolygonOnTriangulations 0",
                    "Surfaces 0",
                    "Triangulations 0",
                    "TShapes 3",
                    # TShapes are referenced by index counting backwards: 3 = a, 2 = b, 1 = edge.
                    f"Ve 1e-07 {a.x} {a.y} {a.z} 0 0 0101101 *",  # vertex A
                    f"Ve 1e-07 {b.x} {b.y} {b.z} 0 0 0101101 *",  # vertex B
                    f"Ed 1e-07 1 1 0 1 1 0 0 {dist} 0 1101000",  # edge parameterized [0, dist]
                    # Vertex storage, as <orientation=+/-><TShape=A/B> <location=0>:
                    # + (Forward) marks the start vertex, - (Reversed) the end vertex.
                    "-2 0 +3 0 *" if endFirst else "+3 0 -2 0 *",  # [-B, +A] or [+A, -B]
                    "+1 0",  # final shape: the edge
                ]
            )
            e = Part.Shape()
            e.importBrepFromString(brep)
            e = e.Edges[0]
            return e.reversed() if reversed else e

        p = [Vector(0, 0, 0), Vector(10, 0, 0), Vector(10, 10, 0), Vector(0, 10, 0)]
        edges = [
            line(p[0], p[1], reversed=False, endFirst=True),
            line(p[1], p[2], reversed=True, endFirst=True),
            line(p[2], p[3], reversed=False, endFirst=False),
            line(p[3], p[0], reversed=True, endFirst=False),
        ]

        def kind(e):
            "(orientation, which curve end is stored first) of an edge"
            startFirst = e.Vertexes[0].Point.isEqual(e.valueAt(e.FirstParameter), 1e-7)
            return (e.Orientation, "start" if startFirst else "end")

        self.assertEqual(
            sorted(kind(e) for e in edges),
            [("Forward", "end"), ("Forward", "start"), ("Reversed", "end"), ("Reversed", "start")],
        )
        self.assertEqual(
            [kind(e) for e in Part.__sortEdges__(edges)], [("Forward", "start")] * len(edges)
        )

    def test_sortEdgesKeepsDirectionOfLoneReversedEdge(self):
        "Part.__sortEdges__ keeps the traversal direction of a single Reversed edge"
        edge = Part.makeLine(Vector(0, 0, 0), Vector(0, 0, 3)).reversed()
        (sorted_edge,) = Part.__sortEdges__([edge])
        self.assertEqual(oriented_endpoints(sorted_edge), oriented_endpoints(edge))

    def test_sortEdgesReversesEdgeWithVertexOutsideTolerance(self):
        "Part.__sortEdges__ returns every edge when one to be reversed has a vertex off its curve"
        p = [Vector(0, 0, 0), Vector(10, 0, 0), Vector(10, 10, 0)]
        loose_edge = make_line_edge_with_end_gap(p[2], p[1], end_gap=1e-4)
        self.assertFalse(loose_edge.isValid())
        edges = [Part.makeLine(p[0], p[1]), loose_edge]
        self.assertEqual(len(Part.__sortEdges__(edges)), len(edges))

    def tearDown(self):
        """Clean up our test, optionally preserving the test document"""
        # This flag allows doing something like this:
        #   self.KeepTestDoc = True
        #   import TestApp
        #   TestApp.Test("TestPartApp.RegressionTests.test_issue_15735")
        # to leave the test document(s) around for further examination in an interactive setting.
        if hasattr(self, "KeepTestDoc") and self.KeepTestDoc:
            return
        closeDocument(self.Doc.Name)
