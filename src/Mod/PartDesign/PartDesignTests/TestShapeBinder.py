# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2011 Juergen Riegel <FreeCAD@juergen-riegel.net>        *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   This program is distributed in the hope that it will be useful,       *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with this program; if not, write to the Free Software   *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

import unittest
import math

import FreeCAD
from FreeCAD import Base
import Part
import Sketcher


class TestShapeBinder(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestShapeBinder")

    def testTwoBodyShapeBinderCase(self):
        self.Body = self.Doc.addObject("PartDesign::Body", "Body")
        self.Box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        self.Box.Length = 1
        self.Box.Width = 1
        self.Box.Height = 1
        self.Body.addObject(self.Box)
        self.Doc.recompute()
        self.Body001 = self.Doc.addObject("PartDesign::Body", "Body001")
        self.ShapeBinder = self.Doc.addObject("PartDesign::ShapeBinder", "ShapeBinder")
        self.ShapeBinder.Support = [(self.Box, "Face1")]
        self.Body001.addObject(self.ShapeBinder)
        self.Doc.recompute()
        self.assertIn("Box", self.ShapeBinder.OutList[0].Label)
        self.assertIn("Body001", self.ShapeBinder.InList[0].Label)

    def tearDown(self):
        # closing doc
        FreeCAD.closeDocument("PartDesignTestShapeBinder")
        # print ("omit closing document for debugging")


class TestSubShapeBinder(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestSubShapeBinder")

    def tearDown(self):
        FreeCAD.closeDocument("PartDesignTestSubShapeBinder")

    def testOffsetBinder(self):
        # See PR 7445
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.Doc.addObject("PartDesign::AdditiveBox", "Box")
        body.addObject(box)

        box.Length = 10.00000
        box.Width = 10.00000
        box.Height = 10.00000

        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = [(box, ("Edge2", "Edge12", "Edge6", "Edge10"))]
        self.Doc.recompute()

        self.assertAlmostEqual(binder.Shape.Length, 40)

        binder.OffsetJoinType = "Tangent"
        binder.Offset = 5.00000
        self.Doc.recompute()

        self.assertAlmostEqual(binder.Shape.Length, 80)

    def testBinderBeforeOrAfterPad(self):
        """Test case for PR #8763"""
        body = self.Doc.addObject("PartDesign::Body", "Body")
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.AttachmentSupport = (self.Doc.XZ_Plane, [""])
        sketch.MapMode = "FlatFace"
        self.Doc.recompute()

        geoList = []
        geoList.append(
            Part.LineSegment(
                Base.Vector(-21.762587, 19.904083, 0), Base.Vector(32.074337, 19.904083, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                Base.Vector(32.074337, 19.904083, 0), Base.Vector(32.074337, -27.458027, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                Base.Vector(32.074337, -27.458027, 0), Base.Vector(-21.762587, -27.458027, 0)
            )
        )
        geoList.append(
            Part.LineSegment(
                Base.Vector(-21.762587, -27.458027, 0), Base.Vector(-21.762587, 19.904083, 0)
            )
        )
        sketch.addGeometry(geoList, False)

        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 0))
        conList.append(Sketcher.Constraint("Horizontal", 2))
        conList.append(Sketcher.Constraint("Vertical", 1))
        conList.append(Sketcher.Constraint("Vertical", 3))
        sketch.addConstraint(conList)
        del geoList, conList

        self.Doc.recompute()

        binder1 = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder1.Support = sketch
        self.Doc.recompute()
        pad = body.newObject("PartDesign::Pad", "Pad")
        pad.Profile = sketch
        pad.Length = 10
        self.Doc.recompute()
        pad.ReferenceAxis = (sketch, ["N_Axis"])
        sketch.Visibility = False
        self.Doc.recompute()

        binder2 = body.newObject("PartDesign::SubShapeBinder", "Binder001")
        binder2.Support = [pad, "Sketch."]
        self.Doc.recompute()

        self.assertAlmostEqual(binder1.Shape.BoundBox.XLength, binder2.Shape.BoundBox.XLength, 2)
        self.assertAlmostEqual(binder1.Shape.BoundBox.YLength, binder2.Shape.BoundBox.YLength, 2)
        self.assertAlmostEqual(binder1.Shape.BoundBox.ZLength, binder2.Shape.BoundBox.ZLength, 2)

        nor1 = binder1.Shape.Face1.normalAt(0, 0)
        nor2 = binder2.Shape.Face1.normalAt(0, 0)
        self.assertAlmostEqual(nor1.getAngle(nor2), 0.0, 2)

    def testBinderWithRevolution(self):
        doc = self.Doc
        body = doc.addObject("PartDesign::Body", "Body")
        doc.recompute()
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        geoList = []
        geoList.append(Part.LineSegment(Base.Vector(10, 10, 0), Base.Vector(30, 10, 0)))
        geoList.append(Part.LineSegment(Base.Vector(30, 10, 0), Base.Vector(30, 15, 0)))
        geoList.append(Part.LineSegment(Base.Vector(30, 15, 0), Base.Vector(10, 15, 0)))
        geoList.append(Part.LineSegment(Base.Vector(10, 15, 0), Base.Vector(10, 10, 0)))
        sketch.addGeometry(geoList, False)
        del geoList
        constraintList = []
        constraintList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        constraintList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        constraintList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        constraintList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        constraintList.append(Sketcher.Constraint("Horizontal", 0))
        constraintList.append(Sketcher.Constraint("Horizontal", 2))
        constraintList.append(Sketcher.Constraint("Vertical", 1))
        constraintList.append(Sketcher.Constraint("Vertical", 3))
        sketch.addConstraint(constraintList)
        del constraintList
        doc.recompute()
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = sketch
        revolution = body.newObject("PartDesign::Revolution", "Revolution")
        revolution.Profile = (
            binder,
            [
                "",
            ],
        )
        revolution.ReferenceAxis = (doc.getObject("Y_Axis"), [""])
        revolution.Angle = 360.0
        revolution.Reversed = 1
        doc.recompute()
        revolution.Angle2 = 60.0
        doc.recompute()
        self.assertAlmostEqual(binder.Shape.Area, 100)
        volume = 100 * math.pi * 2 * 20
        self.assertAlmostEqual(revolution.Shape.Volume, volume)

    def _sketchBinder(self, geometry):
        """Binds every edge of a new sketch holding `geometry`."""
        body = self.Doc.addObject("PartDesign::Body", "Body")
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(geometry, False)
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = [(sketch, tuple(f"Edge{i + 1}" for i in range(len(geometry))))]
        self.Doc.recompute()
        return binder

    def _circleAndSeparateLine(self):
        return self._sketchBinder(
            [
                Part.Circle(Base.Vector(0, 0, 0), Base.Vector(0, 0, 1), 10),
                Part.LineSegment(Base.Vector(20, -5, 0), Base.Vector(20, 5, 0)),
            ]
        )

    def testMakeFaceKeepsOpenEdges(self):
        """Issue 34630: the line no face uses stays in the binder beside the disc."""
        shape = self._circleAndSeparateLine().Shape

        self.assertEqual(len(shape.Faces), 1)
        self.assertAlmostEqual(shape.Faces[0].Area, 100 * math.pi)
        # The disc's edge comes first, so it keeps the index it has without the line.
        self.assertEqual(len(shape.Edges), 2)
        self.assertTrue(shape.Edges[0].isSame(shape.Faces[0].Edges[0]))
        self.assertAlmostEqual(shape.Length, 20 * math.pi + 10)

    def testMakeFaceVersion3KeepsDroppingOpenEdges(self):
        """A binder saved as version 3 keeps its shape: only the disc, the line dropped."""
        binder = self._circleAndSeparateLine()
        self.assertEqual(binder._Version, 4)
        binder._Version = 3
        self.Doc.recompute()
        shape = binder.Shape

        self.assertEqual(len(shape.Faces), 1)
        self.assertAlmostEqual(shape.Faces[0].Area, 100 * math.pi)
        self.assertEqual(len(shape.Edges), 1)

    def testMakeFaceWithoutFacesKeepsWires(self):
        """Without any face, the bound edges come back as they were, not split."""
        shape = self._sketchBinder(
            [
                Part.LineSegment(Base.Vector(-5, 0, 0), Base.Vector(5, 0, 0)),
                Part.LineSegment(Base.Vector(0, -5, 0), Base.Vector(0, 5, 0)),
            ]
        ).Shape

        self.assertEqual(len(shape.Faces), 0)
        self.assertEqual(len(shape.Edges), 2)

    def testMakeFaceOffsetWithOpenEdges(self):
        """The faces are offset and the open edges kept as bound, in both offset modes."""
        binder = self._circleAndSeparateLine()
        binder.Offset = 1
        for intersection in (False, True):
            binder.OffsetIntersection = intersection
            self.Doc.recompute()
            # The disc grows from radius 10 to 11; the line stays 10 long.
            self.assertEqual(len(binder.Shape.Faces), 1)
            self.assertAlmostEqual(binder.Shape.Faces[0].Area, 121 * math.pi, places=6)
            self.assertAlmostEqual(binder.Shape.Length, 22 * math.pi + 10, places=6)

    def testPadFromBinderLeavesOpenEdgesOut(self):
        """A Pad from a binder with two faces and open edges extrudes only the faces."""
        corners = [(0, 0), (10, 0), (10, 10), (0, 10)]
        square = [
            Part.LineSegment(Base.Vector(*corners[i], 0), Base.Vector(*corners[(i + 1) % 4], 0))
            for i in range(4)
        ]
        # The line splits the square in two and leaves a 5 long stub outside each side.
        chord = Part.LineSegment(Base.Vector(-5, 5, 0), Base.Vector(15, 5, 0))
        binder = self._sketchBinder(square + [chord])
        self.assertEqual(len(binder.Shape.Faces), 2)

        body = binder.getParentGeoFeatureGroup()
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = 10
        box.Width = 10
        box.Height = 10
        box.Placement = FreeCAD.Placement(FreeCAD.Vector(0, 0, -5), FreeCAD.Rotation())
        pad = body.newObject("PartDesign::Pad", "Pad")
        pad.Profile = binder
        pad.Length = 10
        self.Doc.recompute()

        self.assertTrue(pad.isValid())
        # The extruded profile is the two half boxes alone: no sheet from the stubs.
        prism = pad.AddSubShape
        solidFaces = [face for solid in prism.Solids for face in solid.Faces]
        sheets = [face for face in prism.Faces if not any(face.isSame(f) for f in solidFaces)]
        self.assertEqual(len(sheets), 0)
        self.assertAlmostEqual(prism.Volume, 1000)
        # The box spans z -5..5, so the pad adds 5 of its 10 either way: 1000 + 10 * 10 * 5.
        self.assertEqual(len(pad.Shape.Solids), 1)
        self.assertAlmostEqual(pad.Shape.Volume, 1500)

    def _bindWhole(self, *sources):
        """Binds the whole of each source, all in the body of the first."""
        body = sources[0].getParentGeoFeatureGroup()
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = list(sources)
        self.Doc.recompute()
        return binder

    def _assertFacesAndLine(self, shape, areas):
        """Faces of `areas`, and one 10 long line outside them."""
        self.assertEqual(len(shape.Faces), len(areas))
        for face, area in zip(shape.Faces, areas):
            self.assertAlmostEqual(face.Area, area, places=6)
        faceEdges = [edge for face in shape.Faces for edge in face.Edges]
        loose = shape.Edges[len(faceEdges) :]
        self.assertEqual([round(edge.Length, 6) for edge in loose], [10])

    def testBinderOfBinderKeepsOpenEdges(self):
        """A binder of a whole binder has its faces and its open edges, and offsets the faces."""
        line = Part.LineSegment(Base.Vector(0, 20, 0), Base.Vector(10, 20, 0))
        for centers in ((0,), (0, 30)):
            circles = [Part.Circle(Base.Vector(x, 0, 0), Base.Vector(0, 0, 1), 5) for x in centers]
            outer = self._bindWhole(self._bindWhole(self._sketchBinder(circles + [line])))
            for intersection in (False, True):
                outer.OffsetIntersection = intersection
                for offset in (0, 1, 2):
                    with self.subTest(faces=len(centers), intersection=intersection, offset=offset):
                        outer.Offset = offset
                        self.Doc.recompute()
                        self._assertFacesAndLine(
                            outer.Shape, [math.pi * (5 + offset) ** 2] * len(centers)
                        )

    def testBinderOfBinderVersion3KeepsDroppingOpenEdges(self):
        """A version 3 binder of a one-face binder keeps its shape: the face alone."""
        outer = self._bindWhole(self._circleAndSeparateLine())
        outer._Version = 3
        self.Doc.recompute()

        self.assertEqual(len(outer.Shape.Faces), 1)
        self.assertEqual(len(outer.Shape.Edges), 1)

    def testOffsetOfFacesFromTwoBindersWithOpenEdges(self):
        """The open edges of a source do not change how its face is offset with the others."""
        line = Part.LineSegment(Base.Vector(0, 20, 0), Base.Vector(10, 20, 0))

        def square(x):
            corners = [(x, 0), (x + 10, 0), (x + 10, 10), (x, 10)]
            return [
                Part.LineSegment(Base.Vector(*corners[i], 0), Base.Vector(*corners[(i + 1) % 4], 0))
                for i in range(4)
            ]

        # The squares are 1 apart, so offset together by 1 they merge. Each grows to a rounded
        # square of 100 + 4 * 10 + pi, and the two overlap in a strip 1 wide, 10 high between its
        # caps, which add 2 pi / 3 - sqrt(3) / 2.
        area = 2 * (140 + math.pi) - (10 + 2 * math.pi / 3 - math.sqrt(3) / 2)
        for geometry in (square(0), square(0) + [line]):
            with self.subTest(edges=len(geometry)):
                outer = self._bindWhole(
                    self._sketchBinder(geometry), self._sketchBinder(square(11))
                )
                outer.OffsetIntersection = True
                outer.Offset = 1
                self.Doc.recompute()
                self.assertEqual(len(outer.Shape.Faces), 1)
                self.assertAlmostEqual(outer.Shape.Faces[0].Area, area, places=6)

    def testOffsetOfFaceBoundWithOpenEdge(self):
        """An open edge bound beside a face of a solid is kept while the face is offset."""
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = box.Width = box.Height = 10
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.addGeometry(Part.LineSegment(Base.Vector(20, 0, 0), Base.Vector(20, 10, 0)), False)
        self.Doc.recompute()
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = [(box, ("Face5",)), (sketch, ("Edge1",))]
        binder.OffsetJoinType = "Intersection"
        binder.Offset = 1
        self.Doc.recompute()
        self._assertFacesAndLine(binder.Shape, [144])

    def testFailedOffsetMarksBinderAsFailed(self):
        """An offset that leaves nothing of the face fails the binder, but not one of version 3."""
        for version, valid in ((3, True), (4, False)):
            with self.subTest(version=version):
                binder = self._circleAndSeparateLine()
                binder._Version = version
                binder.Offset = -11
                self.Doc.recompute()
                self.assertEqual(binder.isValid(), valid)
                binder.Offset = -1
                self.Doc.recompute()
                self.assertTrue(binder.isValid(), binder.getStatusString())
                self.assertAlmostEqual(binder.Shape.Area, 81 * math.pi, places=6)

    def testMakeFaceWithDatumAxis(self):
        """An axis bound with a profile is kept whole, and the faces are made and offset beside it."""
        corners = [(-5, -5), (5, -5), (5, 5), (-5, 5)]
        square = [
            Part.LineSegment(Base.Vector(*corners[i], 0), Base.Vector(*corners[(i + 1) % 4], 0))
            for i in range(4)
        ]
        circle = [Part.Circle(Base.Vector(0, 0, 0), Base.Vector(0, 0, 1), 5)]
        # The x axis cuts the square into two halves of 10 x 5. Each grows by 1 to a rounded
        # rectangle of 50 + 2 * 15 + pi. The circle stays one face.
        cases = {
            "circle": (circle, [25 * math.pi], [36 * math.pi]),
            "square": (square, [50, 50], [80 + math.pi] * 2),
        }
        for name, (geometry, areas, offsetAreas) in cases.items():
            binder = self._sketchBinder(geometry)
            body = binder.getParentGeoFeatureGroup()
            axis = next(o for o in body.Origin.OriginFeatures if o.Role == "X_Axis")
            binder.Support = list(binder.Support) + [(axis, ("",))]
            for offset, expected in ((0, areas), (1, offsetAreas)):
                with self.subTest(name, offset=offset):
                    binder.Offset = offset
                    self.Doc.recompute()
                    faces = binder.Shape.Faces
                    self.assertEqual(len(faces), len(expected))
                    for face, area in zip(faces, expected):
                        self.assertAlmostEqual(face.Area, area, places=6)
                    loose = [
                        edge
                        for edge in binder.Shape.Edges
                        if not any(edge.isSame(e) for face in faces for e in face.Edges)
                    ]
                    self.assertEqual([edge.isInfinite() for edge in loose], [True])
                    self.assertEqual(len(loose[0].Vertexes), 0)

    def testPadUpToBinderWithOpenEdges(self):
        """A pad up to a whole binder ends at its face, whatever edges lie beside it."""
        line = Part.LineSegment(Base.Vector(20, -5, 0), Base.Vector(20, 5, 0))
        circle = Part.Circle(Base.Vector(0, 0, 0), Base.Vector(0, 0, 1), 5)
        for geometry in ([circle], [circle, line]):
            with self.subTest(edges=len(geometry)):
                binder = self._sketchBinder(geometry)
                binder.Support[0][0].Placement.Base.z = 20
                body = binder.getParentGeoFeatureGroup()
                sketch = body.newObject("Sketcher::SketchObject", "Profile")
                sketch.addGeometry(
                    Part.Circle(Base.Vector(0, 0, 0), Base.Vector(0, 0, 1), 2), False
                )
                pad = body.newObject("PartDesign::Pad", "Pad")
                pad.Profile = sketch
                pad.Type = "UpToShape"
                pad.UpToShape = [(binder, "")]
                self.Doc.recompute()
                self.assertTrue(pad.isValid(), pad.getStatusString())
                self.assertAlmostEqual(pad.Shape.Volume, 4 * math.pi * 20, places=6)

    def testBooleanWithBinderOfSolidAndLine(self):
        """A lone solid is bound without the line beside it, which a boolean would reject."""
        source = self.Doc.addObject("Part::Feature", "Source")
        source.Shape = Part.makeCompound(
            [
                Part.makeBox(10, 10, 10),
                Part.makeLine(Base.Vector(20, 0, 0), Base.Vector(30, 0, 0)),
            ]
        )
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = box.Width = box.Height = 5
        box.Placement.Base = Base.Vector(8, 0, 0)
        binder = body.newObject("PartDesign::SubShapeBinder", "Binder")
        binder.Support = [(source, ("",))]
        self.Doc.recompute()
        self.assertEqual(len(binder.Shape.Solids), 1)
        self.assertEqual(len(binder.Shape.Edges), 12)
        boolean = body.newObject("PartDesign::Boolean", "Boolean")
        boolean.setObjects([binder])
        # The boxes share 2 x 5 x 5 = 50.
        for operation, volume in (("Fuse", 1000 + 125 - 50), ("Cut", 125 - 50), ("Common", 50)):
            with self.subTest(operation):
                boolean.Type = operation
                self.Doc.recompute()
                self.assertTrue(boolean.isValid(), boolean.getStatusString())
                self.assertAlmostEqual(boolean.Shape.Volume, volume, places=6)
                faceEdges = [edge for face in boolean.Shape.Faces for edge in face.Edges]
                for edge in boolean.Shape.Edges:
                    self.assertTrue(any(edge.isSame(e) for e in faceEdges))
