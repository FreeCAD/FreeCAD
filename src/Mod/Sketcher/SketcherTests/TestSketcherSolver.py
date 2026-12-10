# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2011 Juergen Riegel
# SPDX-FileNotice: Part of the FreeCAD project.

################################################################################
#                                                                              #
#   FreeCAD is free software: you can redistribute it and/or modify            #
#   it under the terms of the GNU Lesser General Public License as             #
#   published by the Free Software Foundation, either version 2.1              #
#   of the License, or (at your option) any later version.                     #
#                                                                              #
#   FreeCAD is distributed in the hope that it will be useful,                 #
#   but WITHOUT ANY WARRANTY; without even the implied warranty                #
#   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                    #
#   See the GNU Lesser General Public License for more details.                #
#                                                                              #
#   You should have received a copy of the GNU Lesser General Public           #
#   License along with FreeCAD. If not, see https://www.gnu.org/licenses       #
#                                                                              #
################################################################################


import os, re, tempfile, unittest, zipfile
import FreeCAD, Part, Sketcher
from Part import Precision

App = FreeCAD

xy_normal = FreeCAD.Vector(0, 0, 1)


def vec(x, y):
    """Shorthand to create a vector in the XY-plane"""
    return FreeCAD.Vector(x, y, 0)


def signedDistanceToLine(line, point):
    """Distance from point to line, positive when the point is counter-clockwise from the line"""
    start = line.StartPoint
    delta = line.EndPoint - start
    return (delta.x * (point.y - start.y) - delta.y * (point.x - start.x)) / delta.Length


def makeDocumentLookLegacy(path):
    """Rewrite an FCStd in place so that its sketches look like they predate signed constraints.

    Strips every constraint Orientation attribute and the whole ExternalGeo property, which is
    exactly what a document saved by FreeCAD 0.21 and earlier looks like.
    """
    archive = zipfile.ZipFile(path)
    members = {name: archive.read(name) for name in archive.namelist()}
    archive.close()

    document = members["Document.xml"].decode("utf-8")
    document = re.sub(
        r"<Constrain [^>]*/>",
        lambda m: re.sub(r'\s*Orientation="\d+"', "", m.group(0)),
        document,
    )

    def dropExternalGeo(match):
        body, removed = re.subn(
            r'[ \t]*<Property name="ExternalGeo" .*?</Property>\n',
            "",
            match.group("body"),
            flags=re.DOTALL,
        )
        count = int(match.group("count")) - removed
        return '<Properties Count="%d"%s>%s</Properties>' % (count, match.group("rest"), body)

    document = re.sub(
        r'<Properties Count="(?P<count>\d+)"(?P<rest>[^>]*)>(?P<body>.*?)</Properties>',
        dropExternalGeo,
        document,
        flags=re.DOTALL,
    )

    members["Document.xml"] = document.encode("utf-8")
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as rewritten:
        for name, data in members.items():
            rewritten.writestr(name, data)


def CreateRectangleSketch(SketchFeature, corner, lengths):
    hmin, hmax = corner[0], corner[0] + lengths[0]
    vmin, vmax = corner[1], corner[1] + lengths[1]

    # add the geometry and grab the count offset
    i = int(SketchFeature.GeometryCount)
    SketchFeature.addGeometry(
        Part.LineSegment(FreeCAD.Vector(hmin, vmax), FreeCAD.Vector(hmax, vmax, 0))
    )
    SketchFeature.addGeometry(
        Part.LineSegment(FreeCAD.Vector(hmax, vmax, 0), FreeCAD.Vector(hmax, vmin, 0))
    )
    SketchFeature.addGeometry(
        Part.LineSegment(FreeCAD.Vector(hmax, vmin, 0), FreeCAD.Vector(hmin, vmin, 0))
    )
    SketchFeature.addGeometry(
        Part.LineSegment(FreeCAD.Vector(hmin, vmin, 0), FreeCAD.Vector(hmin, vmax, 0))
    )

    # add the rectangular constraints
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", i + 0, 2, i + 1, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", i + 1, 2, i + 2, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", i + 2, 2, i + 3, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", i + 3, 2, i + 0, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", i + 0))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", i + 2))
    SketchFeature.addConstraint(Sketcher.Constraint("Vertical", i + 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Vertical", i + 3))

    # Fix the bottom left corner of the rectangle
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceX", i + 2, 2, corner[0]))
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceY", i + 2, 2, corner[1]))

    # add dimensions
    if lengths[0] == lengths[1]:
        SketchFeature.addConstraint(Sketcher.Constraint("Equal", i + 2, i + 3))
        SketchFeature.addConstraint(Sketcher.Constraint("Distance", i + 0, hmax - hmin))
    else:
        SketchFeature.addConstraint(Sketcher.Constraint("Distance", i + 1, vmax - vmin))
        SketchFeature.addConstraint(Sketcher.Constraint("Distance", i + 0, hmax - hmin))


def CreateCircleSketch(SketchFeature, center, radius):
    i = int(SketchFeature.GeometryCount)
    SketchFeature.addGeometry(Part.Circle(App.Vector(*center), App.Vector(0, 0, 1), radius), False)
    SketchFeature.addConstraint(Sketcher.Constraint("Radius", i, radius))
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceX", i, 3, center[0]))
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceY", i, 3, center[1]))


def CreateBoxSketchSet(SketchFeature):
    SketchFeature.addGeometry(
        Part.LineSegment(
            FreeCAD.Vector(-99.230339, 36.960674, 0),
            FreeCAD.Vector(69.432587, 36.960674, 0),
        )
    )
    SketchFeature.addGeometry(
        Part.LineSegment(
            FreeCAD.Vector(69.432587, 36.960674, 0),
            FreeCAD.Vector(69.432587, -53.196629, 0),
        )
    )
    SketchFeature.addGeometry(
        Part.LineSegment(
            FreeCAD.Vector(69.432587, -53.196629, 0),
            FreeCAD.Vector(-99.230339, -53.196629, 0),
        )
    )
    SketchFeature.addGeometry(
        Part.LineSegment(
            FreeCAD.Vector(-99.230339, -53.196629, 0),
            FreeCAD.Vector(-99.230339, 36.960674, 0),
        )
    )
    # add the constraints
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 0))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 2))
    SketchFeature.addConstraint(Sketcher.Constraint("Vertical", 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Vertical", 3))
    # add dimensions
    SketchFeature.addConstraint(Sketcher.Constraint("Distance", 1, 81.370787))
    SketchFeature.addConstraint(Sketcher.Constraint("Distance", 0, 187.573036))


def CreateSlotPlateSet(SketchFeature):
    SketchFeature.addGeometry(
        Part.LineSegment(
            App.Vector(60.029362, -30.279360, 0), App.Vector(-120.376335, -30.279360, 0)
        )
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 0))
    SketchFeature.addGeometry(
        Part.LineSegment(
            App.Vector(-120.376335, -30.279360, 0), App.Vector(-70.193062, 38.113884, 0)
        )
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
    SketchFeature.addGeometry(
        Part.LineSegment(App.Vector(-70.193062, 38.113884, 0), App.Vector(60.241116, 37.478645, 0))
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 2))
    SketchFeature.addGeometry(
        Part.ArcOfCircle(
            Part.Circle(App.Vector(60.039921, 3.811391, 0), App.Vector(0, 0, 1), 35.127132),
            -1.403763,
            1.419522,
        )
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Tangent", 2, 2, 3, 2))
    SketchFeature.addConstraint(Sketcher.Constraint("Tangent", 0, 1, 3, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Angle", 0, 2, 1, 1, 0.947837))
    SketchFeature.addConstraint(Sketcher.Constraint("Distance", 0, 184.127425))
    SketchFeature.setDatum(7, 200.000000)
    SketchFeature.addConstraint(Sketcher.Constraint("Radius", 3, 38.424808))
    SketchFeature.setDatum(8, 40.000000)
    SketchFeature.setDatum(6, 0.872665)
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceX", 0, 2, 0.0))
    SketchFeature.setDatum(9, 0.000000)
    SketchFeature.moveGeometry(0, 2, App.Vector(-0.007829, -33.376450, 0))
    SketchFeature.moveGeometry(0, 2, App.Vector(-0.738149, -10.493386, 0))
    SketchFeature.moveGeometry(0, 2, App.Vector(-0.007829, 2.165328, 0))
    SketchFeature.addConstraint(Sketcher.Constraint("DistanceY", 0, 2, 2.165328))
    SketchFeature.setDatum(10, 0.000000)


def CreateSlotPlateInnerSet(SketchFeature):
    SketchFeature.addGeometry(
        Part.Circle(App.Vector(195.055893, 39.562252, 0), App.Vector(0, 0, 1), 29.846098)
    )
    SketchFeature.addGeometry(
        Part.LineSegment(App.Vector(150.319031, 13.449363, 0), App.Vector(36.700474, 13.139774, 0))
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 5))
    SketchFeature.addGeometry(
        Part.LineSegment(App.Vector(36.700474, 13.139774, 0), App.Vector(77.566010, 63.292927, 0))
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 5, 2, 6, 1))
    SketchFeature.addGeometry(
        Part.LineSegment(App.Vector(77.566010, 63.292927, 0), App.Vector(148.151917, 63.602505, 0))
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 6, 2, 7, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Horizontal", 7))
    SketchFeature.addConstraint(Sketcher.Constraint("Parallel", 1, 6))
    SketchFeature.addGeometry(
        Part.ArcOfCircle(
            Part.Circle(App.Vector(192.422913, 38.216347, 0), App.Vector(0, 0, 1), 45.315174),
            2.635158,
            3.602228,
        )
    )
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 7, 2, 8, 1))
    SketchFeature.addConstraint(Sketcher.Constraint("Coincident", 8, 2, 5, 1))


def CreateThreeLinesWithCommonPoint(SketchFeature):
    SketchFeature.addGeometry(
        Part.LineSegment(
            App.Vector(-55.965607, -9.864289, 0), App.Vector(-55.600571, -9.387639, 0)
        ),
        False,
    )
    SketchFeature.addGeometry(
        Part.LineSegment(
            App.Vector(-55.735817, -9.067246, 0), App.Vector(-55.600571, -9.387639, 0)
        ),
        False,
    )
    SketchFeature.addGeometry(
        Part.LineSegment(
            App.Vector(-55.600571, -9.387639, 0), App.Vector(-55.058266, -9.677831, 0)
        ),
        False,
    )


# ---------------------------------------------------------------------------
# define the test cases to test the FreeCAD Sketcher module
# ---------------------------------------------------------------------------


class TestSketcherSolver(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("SketchSolverTest")

    def testPositionDatumAllowsSlidingAlongGuide(self):
        for subject in ("point", "circle", "circle with coincident point"):
            with self.subTest(subject=subject):
                sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
                guide = sketch.addGeometry(Part.LineSegment(vec(0, 0), vec(100, 0)))
                sketch.addConstraint(Sketcher.Constraint("Horizontal", guide))
                sketch.addConstraint(Sketcher.Constraint("Distance", guide, 100.0))
                if subject == "point":
                    moving = sketch.addGeometry(Part.Point(vec(20, 0)))
                    pos = 1
                else:
                    moving = sketch.addGeometry(Part.Circle(vec(20, 0), App.Vector(0, 0, 1), 3))
                    pos = 3
                if subject == "circle with coincident point":
                    companion = sketch.addGeometry(Part.Point(vec(20, 0)))
                    sketch.addConstraint(
                        Sketcher.Constraint("Coincident", moving, pos, companion, 1)
                    )
                sketch.addConstraint(Sketcher.Constraint("PointOnObject", moving, pos, guide))
                x = sketch.addConstraint(Sketcher.Constraint("DistanceX", moving, pos, 20.0))
                self.Doc.recompute()
                sketch.setDatum(x, App.Units.Quantity("60 mm"))
                self.Doc.recompute()
                self.assertSuccessfulSolve(sketch)
                self.assertVectorAlmostEqual(sketch.getPoint(moving, pos), vec(60, 0))
                self.assertVectorAlmostEqual(sketch.getPoint(guide, 1), vec(0, 0))
                self.assertVectorAlmostEqual(sketch.getPoint(guide, 2), vec(100, 0))
                if subject == "circle with coincident point":
                    self.assertVectorAlmostEqual(sketch.getPoint(companion, 1), vec(60, 0))

    def testPositionDatumOnFreeEndpoint(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        line = sketch.addGeometry(Part.LineSegment(vec(0, 0), vec(10, 8)))
        x = sketch.addConstraint(Sketcher.Constraint("DistanceX", line, 2, 10.0))
        self.Doc.recompute()
        sketch.setDatum(x, App.Units.Quantity("20 mm"))
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)
        self.assertVectorAlmostEqual(sketch.getPoint(line, 1), vec(0, 0))
        self.assertVectorAlmostEqual(sketch.getPoint(line, 2), vec(20, 8))

    def testPositionDatumMovesSharedJoint(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(Part.LineSegment(vec(0, 0), vec(10, 8)))
        sketch.addGeometry(Part.LineSegment(vec(10, 8), vec(30, 16)))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        x = sketch.addConstraint(Sketcher.Constraint("DistanceX", 0, 2, 10.0))
        self.Doc.recompute()
        sketch.setDatum(x, App.Units.Quantity("20 mm"))
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)
        self.assertVectorAlmostEqual(sketch.getPoint(0, 1), vec(0, 0))
        self.assertVectorAlmostEqual(sketch.getPoint(0, 2), vec(20, 8))
        self.assertVectorAlmostEqual(sketch.getPoint(1, 1), vec(20, 8))
        self.assertVectorAlmostEqual(sketch.getPoint(1, 2), vec(30, 16))

    def testPolygonHeightPreservesVertices(self):
        from ProfileLib.RegularPolygon import makeRegularPolygon

        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        center = vec(0, 100)
        makeRegularPolygon(sketch, 6, center, vec(5, 100))
        sketch.addConstraint(Sketcher.Constraint("PointOnObject", 6, 3, -2))
        height = sketch.addConstraint(Sketcher.Constraint("DistanceY", 6, 3, 100.0))
        sketch.addConstraint(Sketcher.Constraint("Radius", 6, 5.0))
        sketch.addConstraint(Sketcher.Constraint("Horizontal", 6, 3, 5, 2))
        self.Doc.recompute()
        offsets = [sketch.getPoint(i, 1) - center for i in range(6)]
        for y in (0, 200, -200):
            sketch.setDatum(height, App.Units.Quantity(f"{y} mm"))
            self.Doc.recompute()
            self.assertEqual(sketch.solve(), 0)
            for i, offset in enumerate(offsets):
                self.assertTrue(sketch.getPoint(i, 1).isEqual(vec(0, y) + offset, 1e-6))

    def testRejectCollapsedSegment(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(Part.LineSegment(vec(0, 0), vec(10, 0)))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 0, 1, -1, 1))
        sketch.addConstraint(Sketcher.Constraint("Horizontal", 0))
        x = sketch.addConstraint(Sketcher.Constraint("DistanceX", 0, 2, 10.0))
        self.Doc.recompute()
        with self.assertRaises(ValueError):
            sketch.setDatum(x, App.Units.Quantity("0 mm"))
        self.Doc.recompute()
        self.assertAlmostEqual(sketch.Constraints[x].Value, 10)
        self.assertTrue(sketch.getPoint(0, 2).isEqual(vec(10, 0), 1e-6))
        sketch.setDatum(x, App.Units.Quantity("-20 mm"))
        self.Doc.recompute()
        self.assertTrue(sketch.getPoint(0, 2).isEqual(vec(-20, 0), 1e-6))

    def testFlatteningClosedAndOpenLineProfiles(self):
        for closed in (False, True):
            with self.subTest(closed=closed):
                sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
                a, b, tip = vec(0, 0), vec(10, 0), vec(5, 8)
                sketch.addGeometry(Part.LineSegment(a, b))
                sketch.addGeometry(Part.LineSegment(b, tip))
                c = Sketcher.Constraint
                sketch.addConstraint(c("Coincident", 0, 2, 1, 1))
                if closed:
                    sketch.addGeometry(Part.LineSegment(tip, a))
                    sketch.addConstraint([c("Coincident", 1, 2, 2, 1), c("Coincident", 2, 2, 0, 1)])
                sketch.addConstraint(
                    [
                        c("Coincident", 0, 1, -1, 1),
                        c("Horizontal", 0),
                        c("Distance", 0, 10.0),
                        c("DistanceX", 1, 2, 5.0),
                    ]
                )
                height = sketch.addConstraint(c("DistanceY", 1, 2, 8.0))
                self.Doc.recompute()
                zero = App.Units.Quantity("0 mm")
                if closed:
                    with self.assertRaises(ValueError):
                        sketch.setDatum(height, zero)
                else:
                    sketch.setDatum(height, zero)
                self.Doc.recompute()
                self.assertTrue(sketch.getPoint(1, 2).isEqual(tip if closed else vec(5, 0), 1e-6))
                sketch.setDatum(height, App.Units.Quantity("-8 mm"))
                self.Doc.recompute()
                self.assertTrue(sketch.getPoint(1, 2).isEqual(vec(5, -8), 1e-6))

    def testClosedLinkageFoldsFlat(self):
        from math import atan2, cos, radians, sin

        sketch = self.Doc.addObject("Sketcher::SketchObject", "FourBar")
        base, arm = vec(10, 0), vec(4.8, 3.6)
        corners = [vec(0, 0), base, base + arm, arm]
        sketch.addGeometry(
            [Part.LineSegment(p, q) for p, q in zip(corners, corners[1:] + corners[:1])]
        )
        center = sketch.addGeometry(Part.Point((base + arm) * 0.5), True)
        c = Sketcher.Constraint
        sketch.addConstraint([c("Coincident", i, 2, (i + 1) % 4, 1) for i in range(4)])
        sketch.addConstraint(
            [
                c("Coincident", 0, 1, -1, 1),
                c("Horizontal", 0),
                c("Distance", 0, 10.0),
                c("Distance", 1, 6.0),
                c("Symmetric", 0, 1, 2, 1, center, 1),
                c("Symmetric", 1, 1, 3, 1, center, 1),
            ]
        )
        angle = sketch.addConstraint(c("Angle", 1, atan2(arm.y, arm.x)))
        self.Doc.recompute()
        for degrees in (5, 0, -5, 0, 30):
            sketch.setDatum(angle, App.Units.Quantity(f"{degrees} deg"))
            self.Doc.recompute()
            self.assertEqual(sketch.solve(), 0)
            arm = vec(6 * cos(radians(degrees)), 6 * sin(radians(degrees)))
            for i, point in enumerate([vec(0, 0), base, base + arm, arm]):
                self.assertTrue(sketch.getPoint(i, 1).isEqual(point, 1e-6))

    def testClosedProfileKeepsNonadjacentCorners(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        corners = [vec(0, 0), vec(10, 2), vec(0, 8), vec(-5, 10), vec(-10, 0)]
        for a, b in zip(corners, corners[1:] + corners[:1]):
            sketch.addGeometry(Part.LineSegment(a, b))
        c = Sketcher.Constraint
        for i, p in enumerate(corners):
            sketch.addConstraint(c("Coincident", i, 2, (i + 1) % len(corners), 1))
            sketch.addConstraint(c("DistanceX", i, 1, p.x))
            height = sketch.addConstraint(c("DistanceY", i, 1, p.y))
            if i == 2:
                tipHeight = height
        self.Doc.recompute()
        with self.assertRaises(ValueError):
            sketch.setDatum(tipHeight, App.Units.Quantity("0 mm"))
        self.Doc.recompute()
        for i, p in enumerate(corners):
            self.assertTrue(sketch.getPoint(i, 1).isEqual(p, 1e-6))

    def testBoxCase(self):
        self.Box = self.Doc.addObject("Sketcher::SketchObject", "SketchBox")
        CreateBoxSketchSet(self.Box)
        self.Doc.recompute()
        # moving a point of the sketch
        self.Box.moveGeometry(0, 2, App.Vector(88.342697, 28.174158, 0))
        # fully constrain
        self.Box.addConstraint(Sketcher.Constraint("DistanceX", 1, 2, 90.0))
        self.Box.addConstraint(Sketcher.Constraint("DistanceY", 1, 2, -50.0))
        self.Doc.recompute()

    def testSlotCase(self):
        self.Slot = self.Doc.addObject("Sketcher::SketchObject", "SketchSlot")
        CreateSlotPlateSet(self.Slot)
        self.Doc.recompute()
        # test if all edges created
        self.assertTrue(len(self.Slot.Shape.Edges) == 4)
        CreateSlotPlateInnerSet(self.Slot)
        self.Doc.recompute()
        self.assertTrue(len(self.Slot.Shape.Edges) == 9)

    def testIssue3245(self):
        self.Doc2 = FreeCAD.newDocument("Issue3245")
        self.Doc2.addObject("Sketcher::SketchObject", "Sketch")
        self.Doc2.Sketch.Placement = App.Placement(
            App.Vector(0.000000, 0.000000, 0.000000),
            App.Rotation(0.000000, 0.000000, 0.000000, 1.000000),
        )
        self.Doc2.Sketch.MapMode = "Deactivated"
        self.Doc2.Sketch.addGeometry(
            Part.LineSegment(
                App.Vector(-1.195999, 56.041161, 0), App.Vector(60.654316, 56.382877, 0)
            ),
            False,
        )
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("PointOnObject", 0, 1, -2))
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("Horizontal", 0))
        self.Doc2.Sketch.addGeometry(
            Part.LineSegment(
                App.Vector(0.512583, 32.121155, 0), App.Vector(60.654316, 31.779440, 0)
            ),
            False,
        )
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("Horizontal", 1))
        self.Doc2.Sketch.addGeometry(
            Part.LineSegment(
                App.Vector(0.170867, 13.326859, 0), App.Vector(61.679455, 13.326859, 0)
            ),
            False,
        )
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("PointOnObject", 2, 1, -2))
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("Horizontal", 2))
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("PointOnObject", 1, 1, -2))
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("DistanceX", 0, 1, 0, 2, 60.654316))
        self.Doc2.Sketch.setExpression("Constraints[6]", "60")
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("DistanceX", 1, 1, 1, 2, 60.654316))
        self.Doc2.Sketch.setExpression("Constraints[7]", "65")
        self.Doc2.Sketch.addConstraint(Sketcher.Constraint("DistanceX", 2, 1, 2, 2, 61.679455))
        self.Doc2.Sketch.setExpression("Constraints[8]", "70")
        self.Doc2.recompute()
        self.Doc2.Sketch.delGeometry(2)
        values = d = {key: value for (key, value) in self.Doc2.Sketch.ExpressionEngine}
        self.assertTrue(values["Constraints[4]"] == "60")
        self.assertTrue(values["Constraints[5]"] == "65")
        FreeCAD.closeDocument("Issue3245")

    def testIssue3245_2(self):
        self.Doc2 = FreeCAD.newDocument("Issue3245")
        ActiveSketch = self.Doc2.addObject("Sketcher::SketchObject", "Sketch")
        ActiveSketch.Placement = App.Placement(
            App.Vector(0.000000, 0.000000, 0.000000),
            App.Rotation(0.000000, 0.000000, 0.000000, 1.000000),
        )
        ActiveSketch.MapMode = "Deactivated"
        geoList = []
        geoList.append(
            Part.LineSegment(
                App.Vector(-23.574591, 42.399727, 0),
                App.Vector(81.949776, 42.399727, 0),
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(81.949776, 42.399727, 0),
                App.Vector(81.949776, -19.256901, 0),
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(81.949776, -19.256901, 0),
                App.Vector(-23.574591, -19.256901, 0),
            )
        )
        geoList.append(
            Part.LineSegment(
                App.Vector(-23.574591, -19.256901, 0),
                App.Vector(-23.574591, 42.399727, 0),
            )
        )
        ActiveSketch.addGeometry(geoList, False)
        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 0))
        conList.append(Sketcher.Constraint("Horizontal", 2))
        conList.append(Sketcher.Constraint("Vertical", 1))
        conList.append(Sketcher.Constraint("Vertical", 3))
        ActiveSketch.addConstraint(conList)
        ActiveSketch.addConstraint(Sketcher.Constraint("DistanceX", 0, 1, 0, 2, 105.524367))
        ActiveSketch.setExpression("Constraints[8]", "10 + 10")
        ActiveSketch.addConstraint(Sketcher.Constraint("DistanceY", 3, 1, 3, 2, 61.656628))
        ActiveSketch.setDatum(9, App.Units.Quantity("5.000000 mm"))
        ActiveSketch.delConstraint(8)
        values = d = {key: value for (key, value) in self.Doc2.Sketch.ExpressionEngine}
        self.Doc2.recompute()
        self.assertTrue(len(values) == 0)
        FreeCAD.closeDocument("Issue3245")

    def testPointGeometryExtension(self):
        """Reading point geometry must preserve extensions and return a copy (#15545)."""
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(Part.Point(vec(1, 2)))
        geometry = sketch.Geometry
        geometry[0].setExtension(Part.GeometryStringExtension("point-uuid", "uuid"))
        tag = geometry[0].Tag
        sketch.Geometry = geometry
        self.Doc.recompute()

        point = sketch.Geometry[0]
        self.assertTrue(point.hasExtensionOfName("uuid"))
        self.assertEqual(point.getExtensionOfName("uuid").Value, "point-uuid")
        self.assertEqual(point.Tag, tag)
        self.assertEqual((point.X, point.Y, point.Z), (1, 2, 0))

        point.X = 10
        point.deleteExtensionOfName("uuid")
        unchanged = sketch.Geometry[0]
        self.assertEqual(unchanged.X, 1)
        self.assertEqual(unchanged.getExtensionOfName("uuid").Value, "point-uuid")

    def testBlockConstraintEllipse(self):
        self.Doc3 = FreeCAD.newDocument("BlockConstraintTests")
        ActiveSketch = self.Doc3.addObject("Sketcher::SketchObject", "Sketch")
        ActiveSketch.Placement = App.Placement(
            App.Vector(0.000000, 0.000000, 0.000000),
            App.Rotation(0.000000, 0.000000, 0.000000, 1.000000),
        )
        ActiveSketch.MapMode = "Deactivated"
        ActiveSketch.addGeometry(
            Part.Ellipse(
                App.Vector(-19.129438, 14.345055, 0),
                App.Vector(-33.806261, 12.085921, 0),
                App.Vector(-30.689360, 7.107538, 0),
            ),
            False,
        )
        ActiveSketch.solve()
        ActiveSketch.exposeInternalGeometry(0)
        ActiveSketch.solve()
        ActiveSketch.moveGeometry(0, 0, App.Vector(-26.266434, 14.345055, 0), 0)
        ActiveSketch.solve()
        ActiveSketch.addConstraint(Sketcher.Constraint("Block", 0))  # Block the Ellipse in place
        ActiveSketch.addConstraint(
            Sketcher.Constraint("Block", 1)
        )  # Block the major axis in place (on purpose)
        status = ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        ActiveSketch.addConstraint(
            Sketcher.Constraint("Distance", 1, 27.277350)
        )  # Length of major axis
        ActiveSketch.setDriving(
            6, True
        )  # ensure length is driving (because pre-existing block constraint on major axis)
        ActiveSketch.setDatum(6, App.Units.Quantity("28.000000 mm"))
        status = ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        ActiveSketch.addConstraint(
            Sketcher.Constraint("Distance", 2, 11.747233)
        )  # Length of minor axis
        ActiveSketch.setDatum(7, App.Units.Quantity("15.000000 mm"))
        ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        ActiveSketch.addConstraint(Sketcher.Constraint("Block", 2))
        ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        ActiveSketch.addConstraint(
            Sketcher.Constraint("Horizontal", 1)
        )  # Make major axis horizontal (together with horizontal and length driving constraints)
        ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        ActiveSketch.addConstraint(
            Sketcher.Constraint("DistanceX", 0, 3, -1, 1, 27.655024)
        )  # Locate Ellipse center
        ActiveSketch.addConstraint(Sketcher.Constraint("DistanceY", 0, 3, -1, 1, -20.877021))
        ActiveSketch.setDatum(10, App.Units.Quantity("25.000000 mm"))
        ActiveSketch.setDatum(11, App.Units.Quantity("-20.000000 mm"))
        ActiveSketch.solve()
        self.assertTrue(status == 0)  # no redundants/conflicts/convergence issues
        FreeCAD.closeDocument(self.Doc3.Name)

    def testMissingVerticalHorizontalConstraints(self):
        """Validation must not duplicate existing constraints (issue #21396)."""
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(
            [
                Part.LineSegment(vec(0, 0), vec(10, 0)),
                Part.LineSegment(vec(20, 0), vec(20, 10)),
            ]
        )
        sketch.addConstraint(
            [
                Sketcher.Constraint("Horizontal", 0),
                Sketcher.Constraint("Vertical", 1),
            ]
        )
        self.assertEqual(sketch.detectMissingVerticalHorizontalConstraints(0.1), 0)
        sketch.makeMissingVerticalHorizontal(False)
        self.assertEqual(sketch.ConstraintCount, 2)
        self.assertEqual(sketch.solve(), 0)

        sketch.delConstraint(1)
        sketch.delConstraint(0)
        self.assertEqual(sketch.detectMissingVerticalHorizontalConstraints(0.1), 2)
        sketch.makeMissingVerticalHorizontal(False)
        self.assertEqual(sketch.ConstraintCount, 2)
        self.assertEqual(sketch.solve(), 0)
        self.assertEqual(sketch.detectMissingVerticalHorizontalConstraints(0.1), 0)

        sketch.setActive(0, False)
        self.assertEqual(sketch.detectMissingVerticalHorizontalConstraints(0.1), 1)
        sketch.makeMissingVerticalHorizontal(False)
        self.assertEqual(sketch.ConstraintCount, 3)
        self.assertEqual(sketch.solve(), 0)
        self.assertEqual(sketch.detectMissingVerticalHorizontalConstraints(0.1), 0)

    def testThreeLinesWithCoincidences_1(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        CreateThreeLinesWithCommonPoint(sketch)
        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 0, 2))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 2, 1, 0, 2))
        self.assertEqual(sketch.detectMissingPointOnPointConstraints(0.0001), 0)

    # Same as in testThreeLinesWithCoincidences_1 but set the constraints on
    # different lines
    def testThreeLinesWithCoincidences_2(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        CreateThreeLinesWithCommonPoint(sketch)
        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 0, 2))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 2, 1, 1, 2))
        self.assertEqual(sketch.detectMissingPointOnPointConstraints(0.0001), 0)

    def testCircleToLineDistance_Driving_Passant(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        radius = 20
        circle = Part.Circle(vec(0, 0), xy_normal, radius)
        line = Part.LineSegment(vec(-radius, 2 * radius), vec(radius, 2 * radius))
        c_idx = sketch.addGeometry(circle)
        l_idx = sketch.addGeometry(line)
        # use a positive distance, other than the initial distance of the line
        wanted_distance = radius / 2
        sketch.addConstraint(Sketcher.Constraint("Distance", c_idx, l_idx, wanted_distance))
        self.assertSuccessfulSolve(sketch)
        c_shape = sketch.Geometry[c_idx].toShape()
        l_shape = sketch.Geometry[l_idx].toShape()
        self.assertShapeDistance(c_shape, l_shape, wanted_distance)

    @unittest.skip("Support for secants still under discussion, see comments in PR 9044")
    def testCircleToLineDistance_Driving_Secant(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        radius = 20
        c_idx = sketch.addGeometry(Part.Circle(vec(0, 0), xy_normal, radius))
        l_idx = sketch.addGeometry(
            Part.LineSegment(vec(-radius, 2 * radius), vec(radius, 2 * radius))
        )
        # use a negative distance to tell "line is within the circle"
        wanted_distance = -radius / 2
        sketch.addConstraint(Sketcher.Constraint("Distance", c_idx, l_idx, wanted_distance))
        self.assertSuccessfulSolve(sketch)
        c_shape = sketch.Geometry[c_idx].toShape()
        l_shape = sketch.Geometry[l_idx].toShape()
        self.assertShapeDistance(c_shape, l_shape, 0)  # secant intersects circle, thus no distance

    def testCircleToLineDistance_Reference_Secant(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        radius = 20
        c_idx = sketch.addGeometry(Part.Circle(vec(0, 0), xy_normal, radius))
        l_idx = sketch.addGeometry(
            Part.LineSegment(vec(-radius, radius / 2), vec(radius, radius / 2))
        )
        # The block constraints are required to ensure the geometry does not move.
        # Without this, the solver may find another valid solution than what we assert.
        sketch.addConstraint(
            [Sketcher.Constraint("Block", c_idx), Sketcher.Constraint("Block", l_idx)]
        )
        expected_distance = radius / 2  # note that we don't set this in the constraint below!
        # TODO: addConstraint(constraint) triggers a solve (for good reasons) however, this way
        # one cannot add non-driving constraints. In contrast, addConstraint(list(constraint))
        # does not solve automatically, thus we use this "overload".
        # Much nicer would be an addConstraint(constraint, isReference=False), like addGeometry
        dist_idx = sketch.addConstraint([Sketcher.Constraint("Distance", c_idx, l_idx, 0)])[0]
        sketch.setDriving(dist_idx, False)
        self.assertSuccessfulSolve(sketch)
        actual_distance = sketch.Constraints[dist_idx].Value
        self.assertAlmostEqual(
            expected_distance,
            actual_distance,
            delta=Precision.confusion(),
            msg="Reference constraint did not return the expected distance.",
        )

    def testCircleToLineDistance_Legacy_Negative(self):
        # TestSketcherApp.TestSketcherSolver.testCircleToLineDistance_Legacy_Negative
        # compare a driving negative distance to an expected positive reference one
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        radius = 20
        c_idx = sketch.addGeometry(Part.Circle(vec(0, 0), xy_normal, radius))
        l_idx = sketch.addGeometry(
            Part.LineSegment(vec(-radius, radius / 2), vec(radius, radius / 2))
        )
        sketch.addConstraint(
            [Sketcher.Constraint("Block", c_idx), Sketcher.Constraint("Block", l_idx)]
        )
        expected_distance = radius / 2
        ref_idx = sketch.addConstraint(
            [
                Sketcher.Constraint("Distance", c_idx, l_idx, -expected_distance),
                Sketcher.Constraint("Distance", c_idx, l_idx, 0),
            ]
        )[1]
        sketch.setDriving(ref_idx, False)
        self.assertSuccessfulSolve(sketch)
        actual_distance = sketch.Constraints[ref_idx].Value
        self.assertAlmostEqual(
            expected_distance,
            actual_distance,
            delta=Precision.confusion(),
            msg="Negative length constraint did not return the expected distance.",
        )

    def testCircleToLineDistanceOriented(self):
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        radius = 20

        c_idx = sketch.addGeometry(Part.Circle(vec(0, 0), xy_normal, radius))
        l_left_ext = sketch.addGeometry(
            Part.LineSegment(vec(-2 * radius, -20), vec(-2 * radius, 20))
        )
        l_left_int = sketch.addGeometry(
            Part.LineSegment(vec(-0.5 * radius, -20), vec(-0.5 * radius, 20))
        )
        l_right_ext = sketch.addGeometry(
            Part.LineSegment(vec(2 * radius, -20), vec(2 * radius, 20))
        )
        l_right_int = sketch.addGeometry(
            Part.LineSegment(vec(0.5 * radius, -20), vec(0.5 * radius, 20))
        )

        radius_idx = sketch.addConstraint(
            [
                Sketcher.Constraint("Coincident", c_idx, 3, -1, 1),  # constrain circle to origin
                Sketcher.Constraint("Vertical", l_left_ext),
                Sketcher.Constraint("Vertical", l_left_int),
                Sketcher.Constraint("Vertical", l_right_ext),
                Sketcher.Constraint("Vertical", l_right_int),
                Sketcher.Constraint("Distance", c_idx, l_left_ext, 0.25 * radius),
                Sketcher.Constraint("Distance", c_idx, l_left_int, 0.25 * radius),
                Sketcher.Constraint("Distance", c_idx, l_right_ext, 0.25 * radius),
                Sketcher.Constraint("Distance", c_idx, l_right_int, 0.25 * radius),
                Sketcher.Constraint("Radius", c_idx, radius),
            ]
        )[-1]

        self.assertSuccessfulSolve(sketch)

        self.assertLess(sketch.Geometry[l_left_ext].StartPoint.x, -radius)
        self.assertLess(sketch.Geometry[l_left_int].StartPoint.x, 0)
        self.assertGreater(sketch.Geometry[l_left_int].StartPoint.x, -radius)

        self.assertGreater(sketch.Geometry[l_right_ext].StartPoint.x, radius)
        self.assertGreater(sketch.Geometry[l_right_int].StartPoint.x, 0)
        self.assertLess(sketch.Geometry[l_right_int].StartPoint.x, radius)

        # Try to flip the sketch
        radius = 200.0
        sketch.setDatum(radius_idx, App.Units.Quantity("{} mm".format(radius)))

        self.assertSuccessfulSolve(sketch)

        self.assertLess(sketch.Geometry[l_left_ext].StartPoint.x, -radius)
        self.assertLess(sketch.Geometry[l_left_int].StartPoint.x, 0)
        self.assertGreater(sketch.Geometry[l_left_int].StartPoint.x, -radius)

        self.assertGreater(sketch.Geometry[l_right_ext].StartPoint.x, radius)
        self.assertGreater(sketch.Geometry[l_right_int].StartPoint.x, 0)
        self.assertLess(sketch.Geometry[l_right_int].StartPoint.x, radius)

    def testPointToLineDistanceSigned(self):
        # Test the signed p2l constraint by trying to flip the sketch
        # with a big constraint datum change

        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")

        lv_idx = sketch.addGeometry(Part.LineSegment(vec(0, -25), vec(0, 0)))
        lh_idx = sketch.addGeometry(Part.LineSegment(vec(0, 0), vec(25, 0)))
        ln_idx = sketch.addGeometry(Part.LineSegment(vec(0, -25), vec(25, 0)))
        pt_idx = sketch.addGeometry(Part.Point(vec(20, -20)))

        linepose_idx = sketch.addConstraint(
            [
                Sketcher.Constraint("PointOnObject", lv_idx, 1, -2),
                Sketcher.Constraint("Coincident", lv_idx, 2, -1, 1),
                Sketcher.Constraint("Coincident", lh_idx, 1, lv_idx, 2),
                Sketcher.Constraint("PointOnObject", lh_idx, 2, -1),
                Sketcher.Constraint("Coincident", ln_idx, 1, lv_idx, 1),
                Sketcher.Constraint("Coincident", ln_idx, 2, lh_idx, 2),
                Sketcher.Constraint("Equal", lv_idx, lh_idx),
                Sketcher.Constraint("DistanceX", lh_idx, 1, lh_idx, 2, 25.0),
                Sketcher.Constraint("Distance", pt_idx, 1, ln_idx, 5.0),
            ]
        )[7]

        self.assertSuccessfulSolve(sketch)

        sketch.setDatum(linepose_idx, App.Units.Quantity("100.000000 mm"))

        self.assertSuccessfulSolve(sketch)

        A = sketch.Geometry[pt_idx]
        ln = sketch.Geometry[ln_idx]
        B = ln.StartPoint
        C = ln.EndPoint

        ccw = B.x * C.y - B.y * C.x - A.X * C.y + A.Y * C.x + A.X * B.y - A.Y * B.x > 0.0

        self.assertEqual(ccw, False)

    def testCircleToCircleDistanceOriented(self):
        # Make a set of two circles a small and a big
        # the small is fully contained in the big
        # add a distance between the small and the big
        # then set the small's diameter to a big value
        # it should remain smaller
        # tests concentric and non concentric and both distance orders (small-big, big-small)

        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")

        sm1_idx = sketch.addGeometry(
            Part.Circle(App.Vector(-27.105705, 20.597332, 0.000000), xy_normal, 9.964653)
        )
        bg1_idx = sketch.addGeometry(
            Part.Circle(App.Vector(-27.105705, 20.597332, 0.000000), xy_normal, 19.924598)
        )

        sm2_idx = sketch.addGeometry(
            Part.Circle(App.Vector(-21.745829, -21.056572, 0.000000), xy_normal, 9.019634)
        )
        bg2_idx = sketch.addGeometry(
            Part.Circle(App.Vector(-27.871407, -22.434828, 0.000000), xy_normal, 18.524801)
        )

        sm3_idx = sketch.addGeometry(
            Part.Circle(App.Vector(27.565046, 20.750475, 0.000000), xy_normal, 12.809815)
        )
        bg3_idx = sketch.addGeometry(
            Part.Circle(App.Vector(27.565046, 20.750475, 0.000000), xy_normal, 22.553629)
        )

        sm4_idx = sketch.addGeometry(
            Part.Circle(App.Vector(20.980043, -21.822269, 0.000000), xy_normal, 10.010452)
        )
        bg4_idx = sketch.addGeometry(
            Part.Circle(App.Vector(29.249569, -24.272499, 0.000000), xy_normal, 22.875263)
        )

        sm_diam = sketch.addConstraint(
            [
                Sketcher.Constraint("Coincident", bg1_idx, 3, sm1_idx, 3),
                Sketcher.Constraint("Coincident", sm3_idx, 3, bg3_idx, 3),
                Sketcher.Constraint("Equal", sm1_idx, sm2_idx),
                Sketcher.Constraint("Equal", sm2_idx, sm3_idx),
                Sketcher.Constraint("Equal", sm3_idx, sm4_idx),
                Sketcher.Constraint("Diameter", sm1_idx, 20.0),
                Sketcher.Constraint("Distance", sm2_idx, bg2_idx, 3.0),
                Sketcher.Constraint("Distance", sm4_idx, bg4_idx, 4.0),
                Sketcher.Constraint("Distance", bg3_idx, sm3_idx, 5.0),
                Sketcher.Constraint("Distance", bg1_idx, sm1_idx, 6.0),
            ]
        )[5]

        self.assertSuccessfulSolve(sketch)

        # Change the small radiuses by a big amount

        sketch.setDatum(sm_diam, App.Units.Quantity("100.00 mm"))

        self.assertSuccessfulSolve(sketch)

        sm1 = sketch.Geometry[sm1_idx]
        bg1 = sketch.Geometry[bg1_idx]

        sm2 = sketch.Geometry[sm2_idx]
        bg2 = sketch.Geometry[bg2_idx]

        sm3 = sketch.Geometry[sm3_idx]
        bg3 = sketch.Geometry[bg3_idx]

        sm4 = sketch.Geometry[sm4_idx]
        bg4 = sketch.Geometry[bg4_idx]

        self.assertGreater(bg1.Radius, sm1.Radius)
        self.assertGreater(bg2.Radius, sm2.Radius)
        self.assertGreater(bg3.Radius, sm3.Radius)
        self.assertGreater(bg4.Radius, sm4.Radius)

    def testCircleLineTangentOriented(self):
        # Test to ratchet issue https://github.com/FreeCAD/FreeCAD/issues/29007

        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        arc_q1_idx = sketch.addGeometry(
            Part.ArcOfCircle(
                Part.Circle(App.Vector(25, 25, 0), App.Vector(0, 0, 1), 10),
                -1.403763,
                1.419522,
            )
        )
        arc_q2_idx = sketch.addGeometry(
            Part.ArcOfCircle(
                Part.Circle(App.Vector(-25, 25, 0), App.Vector(0, 0, 1), 10),
                -1.403763,
                1.419522,
            )
        )
        circle_q3_idx = sketch.addGeometry(Part.Circle(App.Vector(-25.0, -25.0), xy_normal, 10))
        circle_q4_idx = sketch.addGeometry(Part.Circle(App.Vector(25.0, -25.0), xy_normal, 10))

        sketch.addConstraint(
            [
                Sketcher.Constraint("Tangent", arc_q1_idx, -2),  # with vertical axis
                Sketcher.Constraint("Tangent", arc_q2_idx, -2),  # with vertical axis
                Sketcher.Constraint("Tangent", circle_q3_idx, -1),  # with horizontal axis
                Sketcher.Constraint("Tangent", circle_q4_idx, -1),  # with horizontal axis
            ]
        )

        self.assertSuccessfulSolve(sketch)

        # should still be in q1
        self.assertGreater(sketch.Geometry[arc_q1_idx].Location.x, 0)
        self.assertGreater(sketch.Geometry[arc_q1_idx].Location.y, 0)

        # should still be in q2
        self.assertLess(sketch.Geometry[arc_q2_idx].Location.x, 0)
        self.assertGreater(sketch.Geometry[arc_q2_idx].Location.y, 0)

        # should still be in q3
        self.assertLess(sketch.Geometry[circle_q3_idx].Location.x, 0)
        self.assertLess(sketch.Geometry[circle_q3_idx].Location.y, 0)

        # should still be in q4
        self.assertGreater(sketch.Geometry[circle_q4_idx].Location.x, 0)
        self.assertLess(sketch.Geometry[circle_q4_idx].Location.y, 0)

    def buildSketchOnProjectedEdge(self):
        """Attach a sketch to the top face of a box and dimension a circle against a borrowed edge.

        Returns the sketch, the index of a borrowed edge that projects to a line segment, and the
        index of the circle constrained against it. The circle sits on the counter-clockwise side
        of that line, which is the side an unsigned constraint gets mirrored away from.

        The borrowed edge is chosen to run through the sketch origin, so that reversing the sketch
        plane turns the projection around without also displacing it. That keeps the circle's
        stored position a valid solution afterwards, and therefore keeps "the sketch must not move"
        a meaningful thing to assert.
        """
        box = self.Doc.addObject("Part::Box", "Box")
        box.Length = 20
        box.Width = 20
        box.Height = 5
        self.Doc.recompute()

        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        sketch.AttachmentSupport = [(box, "Face6")]
        sketch.MapMode = "FlatFace"
        self.Doc.recompute()

        # Edges perpendicular to the sketch plane project to points, so look for one that comes
        # back as a line segment through the sketch origin.
        external_index = None
        for number in range(1, 13):
            sketch.addExternal("Box", "Edge%d" % number)
            self.Doc.recompute()
            projected = sketch.ExternalGeo[-1]
            if isinstance(projected, Part.LineSegment) and projected.StartPoint.Length < 1e-7:
                external_index = len(sketch.ExternalGeo) - 1
                break
            sketch.delExternal(len(sketch.ExternalGeometry) - 1)
            self.Doc.recompute()
        self.assertIsNotNone(external_index, "no box edge projected to a line through the origin")
        # Anything the two sketch axes already occupy would resolve without a rebuilt projection.
        self.assertGreaterEqual(external_index, 2)

        # Put the circle on the counter-clockwise side of the borrowed edge, whichever way round
        # that edge happened to project. A constraint left unsigned defaults to the clockwise side,
        # so a circle that started clockwise would be unaffected and prove nothing.
        line = sketch.ExternalGeo[external_index]
        direction = line.EndPoint - line.StartPoint
        direction.normalize()
        outward = FreeCAD.Vector(-direction.y, direction.x, 0)
        centre = (line.StartPoint + line.EndPoint) * 0.5 + outward * 5.0

        external_geo_id = -external_index - 1
        circle = sketch.addGeometry(Part.Circle(centre, xy_normal, 2), False)
        sketch.addConstraint(Sketcher.Constraint("Radius", circle, 2.0))
        sketch.addConstraint(Sketcher.Constraint("Distance", circle, 3, external_geo_id, 5.0))
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)

        self.assertAlmostEqual(
            signedDistanceToLine(
                sketch.ExternalGeo[external_index], sketch.Geometry[circle].Center
            ),
            5.0,
            delta=Precision.confusion(),
            msg="the circle is meant to sit 5 mm counter-clockwise of the borrowed edge",
        )

        return sketch, external_index, circle

    def testLegacyExternalGeometryOrientationMigration(self):
        # A document written before signed constraints existed stores neither a constraint
        # Orientation nor an ExternalGeo property. The orientation then has to be recovered from
        # the geometry in the file, which is only possible once the projected external geometry
        # has been rebuilt. Deriving it any earlier leaves the constraint unsigned, the solver
        # reads that as clockwise, and every such sketch that sat on the counter-clockwise side is
        # silently mirrored on load.
        sketch, external_index, circle = self.buildSketchOnProjectedEdge()
        expected = App.Vector(sketch.Geometry[circle].Center)

        # Name the file after the document so that reopening it keeps the name tearDown expects.
        path = os.path.join(tempfile.mkdtemp(), self.Doc.Name + ".FCStd")
        self.Doc.saveAs(path)
        FreeCAD.closeDocument(self.Doc.Name)
        makeDocumentLookLegacy(path)

        self.Doc = FreeCAD.openDocument(path)
        self.Doc.recompute()
        sketch = self.Doc.getObject("Sketch")
        self.assertSuccessfulSolve(sketch)
        self.assertVectorAlmostEqual(sketch.Geometry[circle].Center, expected)

    def testSymmetricKeepsConstraintOnTheMirroredSide(self):
        # Mirroring reverses handedness, so a copied signed constraint has to be re-derived from
        # the mirrored geometry. Carrying the original side over pins the copy to the wrong side
        # of the mirrored line.
        sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
        line = sketch.addGeometry(Part.LineSegment(vec(3, -10), vec(3, 10)), False)
        circle = sketch.addGeometry(Part.Circle(vec(-2, 0), xy_normal, 5), False)
        sketch.addConstraint(Sketcher.Constraint("Distance", circle, 3, line, 5.0))
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)

        before = signedDistanceToLine(sketch.Geometry[line], sketch.Geometry[circle].Center)

        # Mirror about the sketch vertical axis.
        sketch.addSymmetric([line, circle], -2)
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)

        after = signedDistanceToLine(sketch.Geometry[2], sketch.Geometry[3].Center)
        self.assertAlmostEqual(after, -before, delta=Precision.confusion())

    def testReversedExternalGeometryLeavesSketchInPlace(self):
        # A signed constraint records the side of a line relative to the line direction. Reversing
        # the sketch plane reverses the direction the borrowed edge projects in, so the recorded
        # side has to be re-derived or the geometry gets dragged across the line.
        sketch, external_index, circle = self.buildSketchOnProjectedEdge()
        expected = App.Vector(sketch.Geometry[circle].Center)
        before = App.Vector(sketch.ExternalGeo[external_index].EndPoint)

        sketch.AttachmentOffset = App.Placement(
            App.Vector(0, 0, 0), App.Rotation(App.Vector(1, 0, 0), 180)
        )
        self.Doc.recompute()
        self.assertSuccessfulSolve(sketch)

        # The projection has to have turned around for this test to be exercising anything.
        after = sketch.ExternalGeo[external_index].EndPoint
        self.assertLess(after.dot(before), 0, "the borrowed edge did not reverse")
        self.assertVectorAlmostEqual(sketch.Geometry[circle].Center, expected)

    def testRemovedExternalGeometryReference(self):
        if "BUILD_PART_DESIGN" in FreeCAD.__cmake__:
            body = self.Doc.addObject("PartDesign::Body", "Body")
            sketch = body.newObject("Sketcher::SketchObject", "Sketch")
            CreateRectangleSketch(sketch, (0, 0), (30, 30))
            pad = body.newObject("PartDesign::Pad", "Pad")
            pad.Profile = sketch
            sketch1 = body.newObject("Sketcher::SketchObject", "Sketch1")
            CreateCircleSketch(sketch1, (15, 15), 0.25)
            self.Doc.recompute()
            self.assertEqual(len(pad.Shape.Edges), 12)

            hole = self.Doc.addObject("PartDesign::Hole", "Hole")
            hole.Refine = True
            hole.Reversed = True
            body.addObject(hole)
            hole.Profile = sketch1
            hole.DrillPointAngle = 118.000000
            hole.Diameter = 6.000000
            hole.TaperedAngle = 90.000000
            hole.Tapered = 0
            hole.Depth = 8.000000
            hole.Threaded = 1
            hole.ModelThread = 0
            hole.ThreadDepthType = 0
            hole.ThreadType = 1
            hole.ThreadSize = 16
            hole.ThreadClass = 0
            hole.ThreadDirection = 0
            hole.HoleCutType = 0
            hole.DepthType = 0
            hole.DrillPoint = 1
            hole.DrillForDepth = 0
            self.Doc.recompute()
            # 15 edges if it's passthrough-flat 17 if DrillPoint = 1
            self.assertEqual(len(hole.Shape.Edges), 17)

            hole.ModelThread = 1
            sketch2 = body.newObject("Sketcher::SketchObject", "Sketch2")
            CreateRectangleSketch(sketch2, (0, 0), (3, 3))
            self.Doc.recompute()
            self.assertGreater(len(hole.Shape.Edges), 17)
            # 77 edges for basic profile
            self.assertEqual(len(hole.Shape.Edges), 77)

            # Edges in the thread should disappear when we stop modeling thread
            thread_edge = next(
                i
                for i, edge in enumerate(hole.Shape.Edges, 1)
                if isinstance(edge.Curve, Part.BSplineCurve)
            )
            sketch2.addExternal("Hole", f"Edge{thread_edge}")
            hole.ModelThread = 0
            hole.Refine = 1
            self.Doc.recompute()
            self.assertEqual(len(hole.Shape.Edges), 17)
            self.assertEqual(len(sketch2.ExternalGeometry), 0)

    def testSaveLoadWithExternalGeometryReference(self):
        if "BUILD_PART_DESIGN" in FreeCAD.__cmake__:
            # Arrange
            body = self.Doc.addObject("PartDesign::Body", "Body")
            sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
            CreateRectangleSketch(sketch, (0, 0), (30, 30))
            pad = self.Doc.addObject("PartDesign::Pad", "Pad")
            pad.Profile = sketch
            sketch1 = self.Doc.addObject("Sketcher::SketchObject", "Sketch1")
            body.addObject(sketch)
            body.addObject(pad)
            body.addObject(sketch1)
            self.Doc.recompute()
            sketch1.addExternal("Pad", "Edge12")
            self.Doc.recompute()

            # Act: Try changing sketch before the save
            sketch = self.Doc.getObject("Sketch")
            g1 = sketch.Constraints[11].First
            d1 = sketch.Constraints[11].Value
            sketch.delConstraint(11)
            sketch.addConstraint(Sketcher.Constraint("Distance", g1, d1 - 1.0))
            self.Doc.recompute()

            # Act: Save and reload the file
            filename = tempfile.gettempdir() + os.sep + self.Doc.Name + ".FCStd"
            self.Doc.saveAs(filename)
            FreeCAD.closeDocument(self.Doc.Name)
            self.Doc = FreeCAD.openDocument(filename)
            pad = self.Doc.getObject("Pad")
            sketch1 = self.Doc.getObject("Sketch1")
            self.Doc.recompute()

            # Act:  change sketch after restore ( trigger missing references if there is a bug )
            sketch = self.Doc.getObject("Sketch")
            g1 = sketch.Constraints[11].First
            d1 = sketch.Constraints[11].Value
            sketch.delConstraint(11)
            sketch.addConstraint(Sketcher.Constraint("Distance", g1, d1 - 1.0))
            self.Doc.recompute()

            # Assert
            self.assertEqual(pad.Shape.ElementMapSize, 30)
            self.assertIn("Edge12", pad.Shape.ElementReverseMap)
            self.assertIn((pad, ("Edge12",)), sketch1.ExternalGeometry)  # Not "?Edge12"

    def testTNPExternalGeometryStored(self):
        # Arrange
        if "BUILD_PART_DESIGN" in FreeCAD.__cmake__:
            import xml.etree.ElementTree as ET

            sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
            CreateRectangleSketch(sketch, (0, 0), (30, 30))
            sketch1 = self.Doc.addObject("Sketcher::SketchObject", "Sketch1")
            pad = self.Doc.addObject("PartDesign::Pad", "Pad")
            pad.Profile = sketch
            self.Doc.recompute()
            sketch1.addExternal("Pad", "Edge12")
            self.Doc.recompute()
            # Act
            root = ET.fromstring("<all>" + sketch1.Content + "</all>")
            # Can't use != in an xpath because it wasn't added until python 3.10.
            # "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref!='']"
            extRefs = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref='']"
            )
            extRefsAll = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref]"
            )
            # Assert
            self.assertEqual(len(extRefs), 2)
            self.assertEqual(len(extRefsAll), 3)
            self.assertEqual(root.tag, "all")
            # Act
            filename = tempfile.gettempdir() + os.sep + self.Doc.Name + ".FCStd"
            self.Doc.saveAs(filename)
            FreeCAD.closeDocument(self.Doc.Name)
            self.Doc = FreeCAD.openDocument(filename)
            # Assert
            root = ET.fromstring("<all>" + self.Doc.getObject("Sketch1").Content + "</all>")
            extRefs = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref='']"
            )
            extRefsAll = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref]"
            )
            self.assertEqual(len(extRefs), 2)
            self.assertEqual(len(extRefsAll), 3)
            self.assertEqual(root.tag, "all")
            # Act to change the constraint
            sketch = self.Doc.getObject("Sketch")
            g1 = sketch.Constraints[11].First
            d1 = sketch.Constraints[11].Value
            sketch.delConstraint(11)
            sketch.addConstraint(Sketcher.Constraint("Distance", g1, d1 - 1.0))
            self.Doc.recompute()
            # Assert
            root = ET.fromstring("<all>" + self.Doc.getObject("Sketch1").Content + "</all>")
            extRefs = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref='']"
            )
            extRefsAll = root.findall(
                "*/*[@name='ExternalGeo']//*/[@type='Sketcher::ExternalGeometryExtension']/[@Ref]"
            )
            self.assertEqual(len(extRefs), 2)
            self.assertEqual(len(extRefsAll), 3)
            self.assertEqual(root.tag, "all")

    def testConstructionToggleTNP(self):
        """Bug 15484"""
        if "BUILD_PART_DESIGN" in FreeCAD.__cmake__:
            # Arrange
            import xml.etree.ElementTree as ET

            body = self.Doc.addObject("PartDesign::Body", "Body")
            sketch = self.Doc.addObject("Sketcher::SketchObject", "Sketch")
            CreateRectangleSketch(sketch, (0, 0), (30, 30))
            # Add zigsag geo as construction lines
            i = sketch.GeometryCount
            sketch.addGeometry(
                Part.LineSegment(FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(-10, 10, 0)), True
            )
            sketch.addGeometry(
                Part.LineSegment(FreeCAD.Vector(-10, 10, 0), FreeCAD.Vector(-5, 20, 0)), True
            )
            sketch.addGeometry(
                Part.LineSegment(FreeCAD.Vector(-5, 20, 0), FreeCAD.Vector(-10, 25, 0)), True
            )
            sketch.addGeometry(
                Part.LineSegment(FreeCAD.Vector(-10, 25, 0), FreeCAD.Vector(0, 30, 0)), True
            )
            sketch.addConstraint(Sketcher.Constraint("Coincident", i + 0, 2, i + 1, 1))
            sketch.addConstraint(Sketcher.Constraint("Coincident", i + 1, 2, i + 2, 1))
            sketch.addConstraint(Sketcher.Constraint("Coincident", i + 2, 2, i + 3, 1))
            sketch.addConstraint(Sketcher.Constraint("Coincident", i + 3, 2, 0, 1))
            sketch.addConstraint(Sketcher.Constraint("Coincident", i + 0, 1, 2, 2))

            pad = self.Doc.addObject("PartDesign::Pad", "Pad")
            pad.Profile = sketch
            body.addObject(sketch)
            body.addObject(pad)
            self.Doc.recompute()
            sketch1 = self.Doc.addObject("Sketcher::SketchObject", "Sketch1")
            sketch1.AttachmentSupport = (pad, ("Face6"))
            sketch1.MapMode = "FlatFace"
            self.Doc.recompute()

            CreateCircleSketch(sketch1, (2, 2, 0), 1)
            CreateCircleSketch(sketch1, (6, 2, 0), 1)
            body.addObject(sketch1)
            self.Doc.recompute()
            # Act toggle construction lines on in sketch; pad now has 9 instead of 6 faces.
            sketch.setConstruction(4, False)
            sketch.setConstruction(5, False)
            sketch.setConstruction(6, False)
            sketch.setConstruction(7, False)
            sketch.setConstruction(3, True)
            self.Doc.recompute()
            # Assert
            # AttachmentSupport is a list of (object,(subobject list)) with 1 entry.  Get the
            # first and only subobject name in second part of that first tuple and see that it moved
            # from the Face6 we set above.
            self.assertEqual(sketch1.AttachmentSupport[0][1][0], "Face9")
            self.assertIn("Face6", pad.Shape.ElementReverseMap)  # different Face6 exists

    # TODO other tests:
    #  getHigherElement

    def assertSuccessfulSolve(self, sketch, msg=None):
        status = sketch.solve()
        # TODO: can we get the solver's messages somehow to improve the message?
        self.assertTrue(status == 0, msg=msg or "solver didn't converge")

    def assertVectorAlmostEqual(self, actual, expected, msg=None):
        for axis in ("x", "y", "z"):
            self.assertAlmostEqual(
                getattr(actual, axis),
                getattr(expected, axis),
                delta=Precision.confusion(),
                msg=msg or "expected %s but got %s" % (expected, actual),
            )

    def assertShapeDistance(self, shape1, shape2, expected_distance, msg=None):
        distance, _, _ = shape1.distToShape(shape2)
        self.assertAlmostEqual(
            distance,
            expected_distance,
            delta=Precision.confusion(),
            msg=msg or "The given shapes are not spaced by the expected distance.",
        )

    def tearDown(self):
        # closing doc
        FreeCAD.closeDocument("SketchSolverTest")
        # print ("omit closing document for debugging")
