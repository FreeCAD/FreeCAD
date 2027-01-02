# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2023 Werner Mayer <wmayer[at]users.sourceforge.net>     *
# *   Copyright (c) 2023 <bgbsww@gmail.com>                                 *
# *                                                                         *
# *   This file is part of FreeCAD.                                         *
# *                                                                         *
# *   FreeCAD is free software: you can redistribute it and/or modify it    *
# *   under the terms of the GNU Lesser General Public License as           *
# *   published by the Free Software Foundation, either version 2.1 of the  *
# *   License, or (at your option) any later version.                       *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful, but        *
# *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
# *   Lesser General Public License for more details.                       *
# *                                                                         *
# *   You should have received a copy of the GNU Lesser General Public      *
# *   License along with FreeCAD. If not, see                               *
# *   <https://www.gnu.org/licenses/>.                                      *
# *                                                                         *
# ***************************************************************************

from math import hypot, pi, radians, tan
from pathlib import Path
import tempfile
import unittest

import FreeCAD
from FreeCAD import Base
import Part
import Sketcher
import TestSketcherApp

""" Test various helixes """


class TestHelix(unittest.TestCase):
    """Test various helixes"""

    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestHelix")

    def createRectangleHelix(self, bodyName):
        body = self.Doc.addObject("PartDesign::Body", bodyName)
        sketch = self.Doc.addObject("Sketcher::SketchObject", bodyName + "Sketch")
        body.addObject(sketch)
        TestSketcherApp.CreateRectangleSketch(sketch, (0, 0), (5, 5))
        self.Doc.recompute()

        helix = self.Doc.addObject("PartDesign::AdditiveHelix", bodyName + "Helix")
        body.addObject(helix)
        helix.Profile = sketch
        helix.ReferenceAxis = (sketch, "V_Axis")
        helix.Placement = FreeCAD.Placement(
            FreeCAD.Vector(0, 0, 0),
            FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
            FreeCAD.Vector(0, 0, 0),
        )
        helix.Pitch = 50
        helix.Height = 150
        helix.Turns = 3
        helix.Angle = 0
        helix.Mode = 0
        return helix

    def assertBoundBoxesAlmostEqual(self, first, second):
        for attr in ("XMin", "XMax", "YMin", "YMax", "ZMin", "ZMax"):
            self.assertAlmostEqual(getattr(first, attr), getattr(second, attr), places=6)

    def testHelicalTubeCase(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        sketch.AttachmentSupport = (self.Doc.getObject("XY_Plane"), [""])
        sketch.MapMode = "FlatFace"

        geoList = []
        geoList.append(Part.Circle(Base.Vector(-40.0, 0.0, 0.0), Base.Vector(0.0, 0.0, 1.0), 7.5))
        geoList.append(Part.Circle(Base.Vector(-40.0, 0.0, 0.0), Base.Vector(0.0, 0.0, 1.0), 10.0))
        sketch.addGeometry(geoList, False)
        del geoList

        sketch.addConstraint(Sketcher.Constraint("PointOnObject", 0, 3, -1))
        sketch.addConstraint(Sketcher.Constraint("Coincident", 1, 3, 0, 3))
        self.Doc.recompute()

        helix = body.newObject("PartDesign::AdditiveHelix", "AdditiveHelix")
        helix.Profile = sketch
        helix.ReferenceAxis = (sketch, ["V_Axis"])
        helix.Mode = 0
        helix.Pitch = 35
        helix.Height = 100
        helix.Turns = 3
        helix.Angle = 0
        helix.Growth = 0
        helix.LeftHanded = 0
        helix.Reversed = 0

        self.Doc.recompute()
        self.assertEqual(len(helix.Shape.Solids), 1)

    def testNegativeHeightActsAsReverse(self):
        """Test negative height produces the same shape as reversed"""
        negative = self.createRectangleHelix("NegativeHeightBody")
        negative.Height = -150
        negative.Reversed = False

        reversedHelix = self.createRectangleHelix("ReversedHeightBody")
        reversedHelix.Height = 150
        reversedHelix.Reversed = True

        self.Doc.recompute()
        self.assertAlmostEqual(negative.Shape.Volume, reversedHelix.Shape.Volume, places=6)
        self.assertBoundBoxesAlmostEqual(negative.Shape.BoundBox, reversedHelix.Shape.BoundBox)

    def testTwoSidedPitchHeightAngle(self):
        """Test two-sided helix in pitch-height-angle mode"""
        helix = self.createRectangleHelix("TwoSidedPitchHeightBody")
        helix.SideType = "Two sides"
        helix.Mode = 0
        helix.Pitch = 50
        helix.Height = 150
        helix.Height2 = 100
        self.Doc.recompute()

        self.assertAlmostEqual(helix.Turns, 3)
        self.assertAlmostEqual(helix.Turns2, 2)
        self.assertLess(helix.Shape.BoundBox.YMin, 0)
        self.assertGreater(helix.Shape.BoundBox.YMax, 0)
        # Helical sweeps are approximated; allow 0.01 mm^3 across OCCT versions.
        self.assertAlmostEqual(helix.Shape.Volume, pi * 25 * 5 * 5, delta=0.01)

    def testTwoSidedPitchTurnsAngle(self):
        """Test two-sided helix in pitch-turns-angle mode"""
        helix = self.createRectangleHelix("TwoSidedPitchTurnsBody")
        helix.SideType = "Two sides"
        helix.Mode = 1
        helix.Pitch = 50
        helix.Turns = 3
        helix.Turns2 = 2
        self.Doc.recompute()

        self.assertAlmostEqual(helix.Height, 150)
        self.assertAlmostEqual(helix.Height2, 100)
        self.assertLess(helix.Shape.BoundBox.YMin, 0)
        self.assertGreater(helix.Shape.BoundBox.YMax, 0)
        self.assertAlmostEqual(helix.Shape.Volume, pi * 25 * 5 * 5, delta=0.01)

    def testTwoSidedHeightTurnsAngleUsesTotalTurns(self):
        """Test two-sided height-turns-angle uses turns across both sides"""
        helix = self.createRectangleHelix("TwoSidedHeightTurnsBody")
        helix.SideType = "Two sides"
        helix.Mode = 2
        helix.Height = 150
        helix.Height2 = 100
        helix.Turns = 5
        self.Doc.recompute()

        self.assertAlmostEqual(helix.Pitch, 50)
        self.assertAlmostEqual(helix.Turns2, 2)
        self.assertAlmostEqual(helix.Shape.Volume, pi * 25 * 5 * 5, delta=0.01)

    def createOffsetSquareHelix(self, bodyName):
        """Sweep a 1 mm square lying 10 mm to 11 mm from the Z axis.

        Keeping the profile away from the axis lets the tapered sides shrink without
        degenerating, and gives each side a closed-form volume.
        """
        body = self.Doc.addObject("PartDesign::Body", bodyName)
        sketch = body.newObject("Sketcher::SketchObject", bodyName + "Sketch")
        TestSketcherApp.CreateRectangleSketch(sketch, (10, 0), (1, 1))
        sketch.AttachmentSupport = body.Origin.OriginFeatures[4]
        sketch.MapMode = "FlatFace"
        self.Doc.recompute()
        helix = body.newObject("PartDesign::AdditiveHelix", bodyName + "Helix")
        helix.Profile = sketch
        helix.ReferenceAxis = (sketch, "V_Axis")
        helix.Pitch = 2
        helix.Angle = 0
        helix.Growth = 0
        helix.Mode = 0
        return helix

    @staticmethod
    def offsetSquareVolume(growth, firstTurn, lastTurn):
        """Volume swept by the offset square between two turns of a tapered helix.

        At turn t the square spans radii 10 + growth * t to 11 + growth * t, so each
        turn sweeps an annulus of area pi * (21 + 2 * growth * t) through the 1 mm height.
        """
        return pi * (21 * (lastTurn - firstTurn) + growth * (lastTurn**2 - firstTurn**2))

    def assertRadialExtent(self, shape, innerRadius, outerRadius):
        """Check the closest and farthest vertices from the Z axis."""
        radii = [hypot(vertex.X, vertex.Y) for vertex in shape.Vertexes]
        self.assertAlmostEqual(min(radii), innerRadius, places=3)
        self.assertAlmostEqual(max(radii), outerRadius, places=3)

    def testTwoSidedStartOffset(self):
        """Rotate both partial turns about the directed axis without changing their heights."""
        helix = self.createOffsetSquareHelix("OffsetBody")
        helix.SideType = "Two sides"
        helix.Mode = "pitch-turns-angle"
        helix.Turns = 0.25
        helix.Turns2 = 0.125
        self.assertEqual(helix.StartType, "Profile plane")
        for reverse, angle in ((False, 90), (True, -90)):
            with self.subTest(reverse=reverse):
                helix.Reversed = reverse
                self.Doc.recompute()
                original = helix.Shape
                expected = original.rotated(helix.Base, helix.Axis, angle)

                helix.StartType = "Offset"
                helix.StartOffset = 90
                self.Doc.recompute()
                self.assertSingleValidSolid(helix)
                self.assertBoundBoxesAlmostEqual(helix.Shape.BoundBox, expected.BoundBox)

                helix.StartType = "Profile plane"
                self.Doc.recompute()
                self.assertBoundBoxesAlmostEqual(helix.Shape.BoundBox, original.BoundBox)

    def testAngularStartReference(self):
        """The start follows a rotating plane plus a signed angular offset."""
        helix = self.createOffsetSquareHelix("ReferenceBody")
        helix.Height = 0.5
        self.Doc.recompute()
        original = helix.Shape
        body = helix.getParentGeoFeatureGroup()
        reference = body.newObject("PartDesign::Plane", "StartReference")
        helix.StartType = "Reference"
        helix.StartReference = (reference, [""])
        helix.StartOffset = -15
        # The YZ plane is 90 degrees ahead of the profile about the Z axis.
        yz = Base.Rotation(Base.Vector(0, 1, 0), 90)
        for rotation in (0, 30):
            with self.subTest(rotation=rotation):
                reference.Placement.Rotation = Base.Rotation(helix.Axis, rotation) * yz
                self.Doc.recompute()
                self.assertSingleValidSolid(helix)
                expected = original.rotated(helix.Base, helix.Axis, 90 + rotation - 15)
                self.assertBoundBoxesAlmostEqual(helix.Shape.BoundBox, expected.BoundBox)

    def testTwoSidedAngle(self):
        """Taper a two-sided helix as one continuous cone through the profile.

        The first side runs 3 turns up the cone and the second side 1 turn down it,
        so a positive angle grows the first side and shrinks the second side.
        """
        for mode in (0, 1, 2):
            for angle in (15, -15):
                with self.subTest(mode=mode, angle=angle):
                    helix = self.createOffsetSquareHelix("TwoSidedAngleBody")
                    helix.SideType = "Two sides"
                    helix.Mode = mode
                    helix.Angle = angle
                    if mode == 1:
                        helix.Turns = 3
                        helix.Turns2 = 1
                    else:
                        helix.Height = 6
                        helix.Height2 = 2
                        # Height-turns-angle counts the turns across both sides.
                        helix.Turns = 4
                    self.Doc.recompute()

                    self.assertNotIn("Invalid", helix.State)
                    self.assertTrue(helix.Shape.isValid())
                    self.assertEqual(len(helix.Shape.Solids), 1)
                    growth = 2 * tan(radians(angle))
                    self.assertAlmostEqual(helix.Pitch.Value, 2)
                    self.assertAlmostEqual(helix.Height.Value, 6)
                    self.assertAlmostEqual(helix.Height2.Value, 2)
                    self.assertAlmostEqual(helix.Turns2, 1)
                    self.assertAlmostEqual(helix.Growth.Value, growth)

                    expected = self.offsetSquareVolume(growth, 0, 3) + self.offsetSquareVolume(
                        -growth, 0, 1
                    )
                    self.assertAlmostEqual(helix.Shape.Volume, expected, delta=0.01)
                    # The path runs from z = -2 to z = 6 and the profile adds 1 mm on top.
                    self.assertAlmostEqual(helix.Shape.BoundBox.ZMin, -2, places=5)
                    self.assertAlmostEqual(helix.Shape.BoundBox.ZMax, 7, places=5)
                    # The top face is offset by 3 turns of growth, the bottom by -1.
                    self.assertRadialExtent(
                        helix.Shape,
                        10 + min(3 * growth, -growth),
                        11 + max(3 * growth, -growth),
                    )

    def testTwoSidedAngleShrinksSecondSide(self):
        """Two sides continue one cone while symmetric widens both halves outwards."""
        twoSided = self.createOffsetSquareHelix("TwoSidedAngleBody")
        twoSided.SideType = "Two sides"
        twoSided.Height = 4
        twoSided.Height2 = 4
        twoSided.Angle = 15

        symmetric = self.createOffsetSquareHelix("SymmetricAngleBody")
        symmetric.SideType = "Symmetric"
        symmetric.Height = 8
        symmetric.Angle = 15

        self.Doc.recompute()
        growth = 2 * tan(radians(15))
        for helix in (twoSided, symmetric):
            with self.subTest(helix=helix.Name):
                self.assertNotIn("Invalid", helix.State)
                self.assertTrue(helix.Shape.isValid())
                self.assertEqual(len(helix.Shape.Solids), 1)
                self.assertAlmostEqual(helix.Growth.Value, growth)
                self.assertAlmostEqual(helix.Shape.BoundBox.ZMin, -4, places=5)
                self.assertAlmostEqual(helix.Shape.BoundBox.ZMax, 5, places=5)

        # Growing 2 turns up and shrinking 2 turns down cancel out to the untapered volume.
        self.assertAlmostEqual(
            twoSided.Shape.Volume,
            self.offsetSquareVolume(growth, 0, 2) + self.offsetSquareVolume(-growth, 0, 2),
            delta=0.01,
        )
        self.assertAlmostEqual(twoSided.Shape.Volume, pi * 21 * 4, delta=0.01)
        self.assertRadialExtent(twoSided.Shape, 10 - 2 * growth, 11 + 2 * growth)

        # Both symmetric halves grow away from the profile.
        self.assertAlmostEqual(
            symmetric.Shape.Volume, 2 * self.offsetSquareVolume(growth, 0, 2), delta=0.01
        )
        self.assertRadialExtent(symmetric.Shape, 10, 11 + 2 * growth)

    def testSymmetricPitchHeightAngle(self):
        """Test symmetric helix in pitch-height-angle mode"""
        helix = self.createRectangleHelix("SymmetricPitchHeightBody")
        helix.SideType = "Symmetric"
        helix.Mode = 0
        helix.Pitch = 50
        helix.Height = 150
        self.Doc.recompute()

        self.assertLess(helix.Shape.BoundBox.YMin, 0)
        self.assertGreater(helix.Shape.BoundBox.YMax, 0)
        self.assertAlmostEqual(helix.Shape.Volume, pi * 25 * 5 * 3, places=2)

    def testFlatSpiralKeepsPerTurnFaces(self):
        """Preserve the per-turn sweep used by existing zero-angle spirals."""
        body = self.Doc.addObject("PartDesign::Body", "SpiralBody")
        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
        TestSketcherApp.CreateRectangleSketch(sketch, (10, 0), (1, 1))
        sketch.AttachmentSupport = body.Origin.OriginFeatures[4]
        sketch.MapMode = "FlatFace"
        self.Doc.recompute()
        helix = body.newObject("PartDesign::AdditiveHelix", "Helix")
        helix.Profile = sketch
        helix.ReferenceAxis = (sketch, "V_Axis")
        helix.Mode = 3
        helix.Height = 0
        helix.Turns = 2.5
        helix.Growth = 2
        helix.Angle = 0
        self.Doc.recompute()

        self.assertNotIn("Invalid", helix.State)
        self.assertTrue(helix.Shape.isValid())
        self.assertEqual(len(helix.Shape.Solids), 1)
        # Three path segments sweep four profile edges each, plus the two end faces.
        # Removing the breaks changes existing faces and their downstream references.
        self.assertEqual(len(helix.AddSubShape.Faces), 14)

    def checkTwoSidedHelixAtScale(self, operation):
        """Extend AIRCAP's scale regressions to both directions and signed-height trimming."""
        occVersion = tuple(int(v) for v in Part.OCC_VERSION.split(".")[:2])
        # Retain the smaller boolean-test scale used below for OCCT 7.3 and older.
        largestExponent = 6 if occVersion > (7, 3) else 5
        for sideType, height2 in (("Two sides", 3), ("Symmetric", 3), ("Two sides", -1)):
            for exponent in (-1, 0, 3, largestExponent):
                with self.subTest(
                    operation=operation, sideType=sideType, height2=height2, exponent=exponent
                ):
                    scale = 10**exponent
                    body = self.Doc.addObject("PartDesign::Body", "ScaledBody")
                    sketch = body.newObject("Sketcher::SketchObject", "Sketch")
                    TestSketcherApp.CreateRectangleSketch(sketch, (10 * scale, 0), (scale, scale))
                    sketch.AttachmentSupport = body.Origin.OriginFeatures[4]
                    sketch.MapMode = "FlatFace"
                    if operation != "standalone":
                        cylinder = body.newObject("PartDesign::AdditiveCylinder", "Cylinder")
                        cylinder.Radius = (10 if operation == "add" else 11) * scale
                        cylinder.Height = 20 * scale
                        cylinder.Placement.Base.z = -10 * scale
                    self.Doc.recompute()

                    featureType = (
                        "PartDesign::SubtractiveHelix"
                        if operation == "cut"
                        else "PartDesign::AdditiveHelix"
                    )
                    helix = body.newObject(featureType, "Helix")
                    helix.Profile = sketch
                    helix.ReferenceAxis = (sketch, "V_Axis")
                    helix.SideType = sideType
                    helix.Pitch = 2 * scale
                    helix.Height = 5 * scale
                    helix.Height2 = height2 * scale
                    helix.Angle = 0
                    helix.Mode = 0
                    helix.Tolerance = 0.12 if operation == "add" else 0.1
                    self.Doc.recompute()

                    self.assertNotIn("Invalid", helix.State)
                    self.assertTrue(helix.Shape.isValid())
                    self.assertEqual(len(helix.Shape.Solids), 1)
                    # Annular area times profile height times the total turn count.
                    totalTurns = (5 + height2) / 2 if sideType == "Two sides" else 2.5
                    expected = pi * (11**2 - 10**2) * totalTurns
                    if operation == "add":
                        expected = pi * 10**2 * 20 + expected
                    elif operation == "cut":
                        expected = pi * 11**2 * 20 - expected
                    # Normalize to unit scale and allow for the approximated sweep/boolean.
                    self.assertAlmostEqual(
                        helix.Shape.Volume / scale**3, expected, delta=expected * 1e-5
                    )
                    if operation == "standalone":
                        zMin = -height2 if sideType == "Two sides" else -2.5
                        zMax = 6 if sideType == "Two sides" else 3.5
                    else:
                        zMin, zMax = -10, 10
                    self.assertAlmostEqual(helix.Shape.BoundBox.ZMin / scale, zMin, places=5)
                    self.assertAlmostEqual(helix.Shape.BoundBox.ZMax / scale, zMax, places=5)

    def testTwoSidedHelixAtScale(self):
        self.checkTwoSidedHelixAtScale("standalone")

    def testTwoSidedHelixAdditiveAtScale(self):
        self.checkTwoSidedHelixAtScale("add")

    def testTwoSidedHelixSubtractiveAtScale(self):
        self.checkTwoSidedHelixAtScale("cut")

    def testTwoSidedOverlappingHeights(self):
        """Opposite-signed heights bound the remaining segment, e.g. 50 - 10 = 40."""
        for mode in (0, 2, 3):
            for height, height2 in (
                (50, -10),
                (10, -50),
                (-50, 10),
                (-10, 50),
                (150, -100),
                (-150, 100),
            ):
                for reversed in (False, True):
                    for leftHanded in (False, True):
                        with self.subTest(
                            mode=mode,
                            height=height,
                            height2=height2,
                            reversed=reversed,
                            leftHanded=leftHanded,
                        ):
                            helix = self.createRectangleHelix("OverlappingBody")
                            helix.SideType = "Two sides"
                            helix.Mode = mode
                            helix.Height = height
                            helix.Height2 = height2
                            remainingTurns = abs(height + height2) / 50
                            helix.Turns = remainingTurns
                            helix.Growth = 0
                            helix.Reversed = reversed
                            helix.LeftHanded = leftHanded
                            self.Doc.recompute()

                            self.assertNotIn("Invalid", helix.State)
                            self.assertEqual(len(helix.Shape.Solids), 1)
                            self.assertAlmostEqual(helix.Pitch.Value, 50)
                            self.assertAlmostEqual(
                                helix.Shape.Volume, pi * 25 * 5 * remainingTurns, delta=0.01
                            )
                            direction = -1 if reversed else 1
                            endpoints = (direction * height, -direction * height2)
                            self.assertAlmostEqual(
                                helix.Shape.BoundBox.YMin, min(endpoints), places=5
                            )
                            # The profile adds 5 mm to the upper bound of the path.
                            self.assertAlmostEqual(
                                helix.Shape.BoundBox.YMax, max(endpoints) + 5, places=5
                            )

    def testTwoSidedOverlappingHeightsWithTaper(self):
        """Trim along the same cone or spiral instead of leaving a different taper."""
        for mode in (0, 2, 3):
            for taperSign in (-1, 1):
                for direction in (-1, 1):
                    with self.subTest(mode=mode, taperSign=taperSign, direction=direction):
                        body = self.Doc.addObject("PartDesign::Body", "TaperedBody")
                        sketch = body.newObject("Sketcher::SketchObject", "Sketch")
                        TestSketcherApp.CreateRectangleSketch(sketch, (10, 0), (1, 1))
                        sketch.AttachmentSupport = body.Origin.OriginFeatures[4]
                        sketch.MapMode = "FlatFace"
                        self.Doc.recompute()
                        helix = body.newObject("PartDesign::AdditiveHelix", "Helix")
                        helix.Profile = sketch
                        helix.ReferenceAxis = (sketch, "V_Axis")
                        helix.SideType = "Two sides"
                        helix.Mode = mode
                        helix.Pitch = 2
                        helix.Height = direction * 5
                        helix.Height2 = -direction
                        helix.Turns = 2
                        helix.Angle = taperSign * 15
                        helix.Growth = taperSign * 0.2
                        self.Doc.recompute()

                        self.assertNotIn("Invalid", helix.State)
                        self.assertTrue(helix.Shape.isValid())
                        self.assertEqual(len(helix.Shape.Solids), 1)
                        self.assertAlmostEqual(helix.Pitch.Value, 2)
                        growth = taperSign * (0.2 if mode == 3 else 2 * tan(radians(15)))
                        # Integrate the annular area between turn 0.5 and turn 2.5.
                        expected = pi * ((11**2 - 10**2) * 2 + growth * (2.5**2 - 0.5**2))
                        self.assertAlmostEqual(helix.Shape.Volume, expected, delta=0.01)
                        self.assertAlmostEqual(
                            helix.Shape.BoundBox.ZMin, 1 if direction == 1 else -5, places=5
                        )
                        self.assertAlmostEqual(
                            helix.Shape.BoundBox.ZMax, 6 if direction == 1 else 0, places=5
                        )

    def testTwoSidedHeightsCancel(self):
        """Equal opposite-signed heights must not leave the original full helix."""
        for mode in (0, 2, 3):
            with self.subTest(mode=mode):
                helix = self.createRectangleHelix("CancelledBody")
                helix.SideType = "Two sides"
                helix.Mode = mode
                helix.Height = 50
                helix.Height2 = -50
                self.Doc.recompute()
                self.assertIn("Invalid", helix.State)

    def testTwoSidedSaveRestore(self):
        """Retain direction, signed heights and recomputation after reopening."""
        helix = self.createRectangleHelix("SavedBody")
        helix.SideType = "Two sides"
        helix.Height = -150
        helix.Height2 = -100
        helix.Reversed = True
        self.Doc.recompute()
        self.assertNotIn("Invalid", helix.State)
        expectedVolume = helix.Shape.Volume
        helixName = helix.Name
        with tempfile.TemporaryDirectory() as directory:
            filename = str(Path(directory) / "TwoSidedHelix.FCStd")
            self.Doc.saveAs(filename)
            FreeCAD.closeDocument(self.Doc.Name)
            self.Doc = FreeCAD.openDocument(filename)
            restored = self.Doc.getObject(helixName)
            self.assertEqual(restored.SideType, "Two sides")
            self.assertEqual(restored.Height.Value, -150)
            self.assertEqual(restored.Height2.Value, -100)
            self.assertTrue(restored.Reversed)
            restored.touch()
            self.Doc.recompute()
            self.assertNotIn("Invalid", restored.State)
            self.assertEqual(len(restored.Shape.Solids), 1)
            self.assertAlmostEqual(restored.Shape.Volume, expectedVolume, delta=0.01)

    def testCircleQ1(self):
        """Test helix based on circle in Quadrant 1"""
        body = self.Doc.addObject("PartDesign::Body", "Body")
        profileSketch = self.Doc.addObject("Sketcher::SketchObject", "ProfileSketch")
        body.addObject(profileSketch)
        TestSketcherApp.CreateCircleSketch(profileSketch, (2, 0), 1)
        self.Doc.recompute()
        helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
        body.addObject(helix)
        helix.Profile = profileSketch
        helix.ReferenceAxis = (profileSketch, "V_Axis")
        helix.Placement = FreeCAD.Placement(
            FreeCAD.Vector(0, 0, 0),
            FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
            FreeCAD.Vector(0, 0, 0),
        )
        helix.Pitch = 3
        helix.Height = 9
        helix.Turns = 2
        helix.Angle = 0
        helix.Mode = 1
        self.Doc.recompute()
        self.assertAlmostEqual(helix.Shape.Volume, 78.957, places=3)

        helix.Angle = 25
        self.Doc.recompute()
        self.assertAlmostEqual(helix.Shape.Volume, 134.17, places=2)

        profileSketch.addGeometry(
            Part.Circle(FreeCAD.Vector(2, 0, 0), FreeCAD.Vector(0, 0, 1), 0.5)
        )
        self.Doc.recompute()
        self.assertAlmostEqual(helix.Shape.Volume, 100.63, places=2)

    def testRectangle(self):
        """Test helix based on a rectangle"""
        body = self.Doc.addObject("PartDesign::Body", "GearBody")
        gearSketch = self.Doc.addObject("Sketcher::SketchObject", "GearSketch")
        body.addObject(gearSketch)
        TestSketcherApp.CreateRectangleSketch(gearSketch, (0, 0), (5, 5))
        self.Doc.recompute()

        # xz_plane = body.Origin.OriginFeatures[4]
        # coneSketch.AttachmentSupport = xz_plane
        # coneSketch.MapMode = 'FlatFace'
        helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
        body.addObject(helix)
        helix.Profile = gearSketch
        helix.ReferenceAxis = (gearSketch, "V_Axis")
        helix.Placement = FreeCAD.Placement(
            FreeCAD.Vector(0, 0, 0),
            FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
            FreeCAD.Vector(0, 0, 0),
        )

        helix.Pitch = 50
        helix.Height = 150
        helix.Turns = 3
        helix.Angle = 0
        helix.Mode = 0
        self.Doc.recompute()
        bbox = helix.Shape.BoundBox
        self.assertAlmostEqual(bbox.YMin, 0)
        # Computed exact value
        # with r = radius, l = length of square, t = turns
        # pi * r**2 * l * t
        expected = pi * 25 * 5 * 3
        self.assertAlmostEqual(helix.Shape.Volume, expected, places=2)

    def testGiantHelix(self):
        """Test giant helix"""
        _OCC_VERSION = [int(v) for v in Part.OCC_VERSION.split(".") if v.isnumeric()]
        if _OCC_VERSION[0] > 7 or (_OCC_VERSION[0] == 7 and _OCC_VERSION[1] > 3):
            mine = -1
            maxe = 10
        else:
            mine = -1
            maxe = 9
        for iexponent in range(mine, maxe):
            exponent = float(iexponent)
            body = self.Doc.addObject("PartDesign::Body", "GearBody")
            gearSketch = self.Doc.addObject("Sketcher::SketchObject", "GearSketch")
            body.addObject(gearSketch)
            TestSketcherApp.CreateRectangleSketch(
                gearSketch, (10 * (10**exponent), 0), (1 * (10**exponent), 1 * (10**exponent))
            )
            xz_plane = body.Origin.OriginFeatures[4]
            gearSketch.AttachmentSupport = xz_plane
            gearSketch.MapMode = "FlatFace"
            self.Doc.recompute()

            helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
            body.addObject(helix)
            helix.Profile = gearSketch
            helix.ReferenceAxis = (gearSketch, "V_Axis")
            helix.Placement = FreeCAD.Placement(
                FreeCAD.Vector(0, 0, 0),
                FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
                FreeCAD.Vector(0, 0, 0),
            )

            helix.Pitch = 2 * (10**exponent)
            helix.Turns = 2
            helix.Height = helix.Turns * helix.Pitch
            helix.Angle = 0
            helix.Mode = 0
            self.Doc.recompute()

            self.assertTrue(helix.Shape.isValid())
            bbox = helix.Shape.BoundBox
            self.assertAlmostEqual(bbox.ZMin / ((10**exponent) ** 3), 0, places=4)
            # Computed exact value
            # with r = radius, l = length of square, t = turns
            # pi * r**2 * l * t
            expected = (
                pi
                * (((11 * (10**exponent)) ** 2) - ((10 * (10**exponent)) ** 2))
                * 1
                * (10**exponent)
                * helix.Turns
            )
            self.assertAlmostEqual(
                helix.Shape.Volume / ((10**exponent) ** 3),
                expected / ((10**exponent) ** 3),
                places=2,
            )

    def testGiantHelixAdditive(self):
        """Test giant helix added to Cylinder"""
        _OCC_VERSION = [int(v) for v in Part.OCC_VERSION.split(".") if v.isnumeric()]
        if _OCC_VERSION[0] > 7 or (_OCC_VERSION[0] == 7 and _OCC_VERSION[1] > 3):
            mine = -1
            maxe = 8
        else:
            mine = -1
            maxe = 6
        for iexponent in range(mine, maxe):
            exponent = float(iexponent)
            body = self.Doc.addObject("PartDesign::Body", "GearBody")
            gearSketch = self.Doc.addObject("Sketcher::SketchObject", "GearSketch")
            body.addObject(gearSketch)
            TestSketcherApp.CreateRectangleSketch(
                gearSketch, (10 * (10**exponent), 0), (1 * (10**exponent), 1 * (10**exponent))
            )
            xz_plane = body.Origin.OriginFeatures[4]
            gearSketch.AttachmentSupport = xz_plane
            gearSketch.MapMode = "FlatFace"
            self.Doc.recompute()

            cylinder = self.Doc.addObject("PartDesign::AdditiveCylinder", "Cylinder")
            cylinder.Radius = 10 * (10**exponent)
            cylinder.Height = 8 * (10**exponent)
            cylinder.Angle = 360
            body.addObject(cylinder)
            self.Doc.recompute()

            helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
            body.addObject(helix)
            helix.Profile = gearSketch
            helix.ReferenceAxis = (gearSketch, "V_Axis")
            helix.Placement = FreeCAD.Placement(
                FreeCAD.Vector(0, 0, 0),
                FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
                FreeCAD.Vector(0, 0, 0),
            )

            helix.Pitch = 2 * (10**exponent)
            helix.Turns = 2.5  # workaround for OCCT bug with very large helices - full turns truncate the cylinder due to seam alignment
            helix.Height = helix.Turns * helix.Pitch
            helix.Angle = 0
            helix.Mode = 0
            helix.Tolerance = 0.12
            self.Doc.recompute()

            self.assertTrue(helix.Shape.isValid())
            bbox = helix.Shape.BoundBox
            self.assertAlmostEqual(bbox.ZMin / ((10**exponent) ** 3), 0, places=4)
            # Computed exact value
            # with r = radius, l = length of square, t = turns
            # pi * r**2 * l * t
            cyl = pi * ((10 * (10**exponent)) ** 2) * 8 * (10**exponent)
            expected = cyl + (
                pi
                * (((11 * (10**exponent)) ** 2) - ((10 * (10**exponent)) ** 2))
                * 1
                * (10**exponent)
                * helix.Turns
            )
            self.assertAlmostEqual(
                helix.Shape.Volume / ((10**exponent) ** 3),
                expected / ((10**exponent) ** 3),
                places=2,
            )

    def testGiantHelixSubtractive(self):
        """Test giant helix subtracted from Cylinder"""
        _OCC_VERSION = [int(v) for v in Part.OCC_VERSION.split(".") if v.isnumeric()]
        if _OCC_VERSION[0] > 7 or (_OCC_VERSION[0] == 7 and _OCC_VERSION[1] > 3):
            mine = -1
            maxe = 8
        else:
            mine = -1
            maxe = 6
        for iexponent in range(mine, maxe):
            exponent = float(iexponent)
            body = self.Doc.addObject("PartDesign::Body", "GearBody")
            gearSketch = self.Doc.addObject("Sketcher::SketchObject", "GearSketch")
            body.addObject(gearSketch)
            TestSketcherApp.CreateRectangleSketch(
                gearSketch, (10 * (10**exponent), 0), (1 * (10**exponent), 1 * (10**exponent))
            )
            xz_plane = body.Origin.OriginFeatures[4]
            gearSketch.AttachmentSupport = xz_plane
            gearSketch.MapMode = "FlatFace"
            self.Doc.recompute()

            cylinder = self.Doc.addObject("PartDesign::AdditiveCylinder", "Cylinder")
            cylinder.Radius = 11 * (10**exponent)
            cylinder.Height = 8 * (10**exponent)
            cylinder.Angle = 360
            body.addObject(cylinder)
            self.Doc.recompute()

            helix = self.Doc.addObject("PartDesign::SubtractiveHelix", "SubtractiveHelix")
            body.addObject(helix)
            helix.Profile = gearSketch
            helix.ReferenceAxis = (gearSketch, "V_Axis")
            helix.Placement = FreeCAD.Placement(
                FreeCAD.Vector(0, 0, 0),
                FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
                FreeCAD.Vector(0, 0, 0),
            )

            helix.Pitch = 2 * (10**exponent)
            helix.Turns = 2.5  # workaround for OCCT bug with very large helices - full turns truncate the cylinder due to seam alignment
            helix.Height = helix.Turns * helix.Pitch
            helix.Angle = 0
            helix.Mode = 0
            self.Doc.recompute()

            self.assertTrue(helix.Shape.isValid())
            bbox = helix.Shape.BoundBox
            self.assertAlmostEqual(bbox.ZMin / ((10**exponent) ** 3), 0, places=4)
            # Computed exact value
            # with r = radius, l = length of square, t = turns
            # pi * r**2 * l * t
            cyl = pi * ((11 * (10**exponent)) ** 2) * 8 * (10**exponent)
            expected = cyl - (
                pi
                * (((11 * (10**exponent)) ** 2) - ((10 * (10**exponent)) ** 2))
                * 1
                * (10**exponent)
                * helix.Turns
            )
            self.assertAlmostEqual(
                helix.Shape.Volume / ((10**exponent) ** 3),
                expected / ((10**exponent) ** 3),
                places=2,
            )

    @staticmethod
    def createPolygonSketch(body, plane, points):
        sketch = body.newObject("Sketcher::SketchObject", "PolygonSketch")
        sketch.AttachmentSupport = (plane, [""])
        sketch.MapMode = "FlatFace"
        for start, end in zip(points, points[1:] + points[:1]):
            sketch.addGeometry(Part.LineSegment(FreeCAD.Vector(*start, 0), FreeCAD.Vector(*end, 0)))
        for index in range(len(points)):
            sketch.addConstraint(
                Sketcher.Constraint("Coincident", index, 2, (index + 1) % len(points), 1)
            )
        return sketch

    def assertSingleValidSolid(self, feature):
        self.assertNotIn("Invalid", feature.State)
        self.assertTrue(feature.Shape.isValid())
        self.assertEqual(len(feature.Shape.Solids), 1)

    def testThreadProfileTouchingTubeWallFusesWithTube(self):
        """A thread whose flank lies on the tube wall merges into one solid with the tube.

        The coincident flank and wall are approximated differently by the sweep and the pad, so
        the fusion relies on the helix tolerance and the boolean fuzzy value.
        """
        threadArea = 0.5 * 1.2 * 1.4
        tubeVolume = pi * (25**2 - 23**2) * 20
        # The thread profile is a triangle with its 1.4 mm base on the tube wall at r = 25.
        # An overlapping profile only adds the part outside the wall, a similar triangle.
        for profileRadius, profileZ in ((25, 0), (25, 1), (24.9, 0), (24.9, 1)):
            with self.subTest(profileRadius=profileRadius, profileZ=profileZ):
                body = self.Doc.addObject("PartDesign::Body", "TubeBody")
                tubeSketch = body.newObject("Sketcher::SketchObject", "TubeSketch")
                tubeSketch.AttachmentSupport = (body.Origin.OriginFeatures[3], [""])
                tubeSketch.MapMode = "FlatFace"
                for radius in (25, 23):
                    tubeSketch.addGeometry(
                        Part.Circle(FreeCAD.Vector(), FreeCAD.Vector(0, 0, 1), radius)
                    )
                tube = body.newObject("PartDesign::Pad", "Tube")
                tube.Profile = tubeSketch
                tube.Length = 20
                threadSketch = self.createPolygonSketch(
                    body,
                    body.Origin.OriginFeatures[4],
                    [
                        (profileRadius, profileZ),
                        (profileRadius + 1.2, profileZ + 0.7),
                        (profileRadius, profileZ + 1.4),
                    ],
                )
                thread = body.newObject("PartDesign::AdditiveHelix", "Thread")
                thread.Profile = threadSketch
                thread.ReferenceAxis = (threadSketch, ["V_Axis"])
                thread.Mode = 0
                thread.Pitch = 2.0283
                thread.Height = 3 * 2.0283
                self.Doc.recompute()

                self.assertSingleValidSolid(thread)
                protrusion = (profileRadius + 1.2 - 25) / 1.2
                protrudingArea = threadArea * protrusion**2
                protrudingCentroid = 25 + (profileRadius + 1.2 - 25) / 3
                expected = tubeVolume + 3 * protrudingArea * 2 * pi * protrudingCentroid
                self.assertAlmostEqual(thread.Shape.Volume, expected, delta=expected * 1e-5)

    def testThreadOnRimOfLargeDisc(self):
        """A thread profile touching the rim of a disc up to 250 km across."""
        triangle = [(125, 0), (128.171392, 1.834757), (125, 3.3130995)]
        area = 0.5 * 3.3130995 * (128.171392 - 125)
        centroid = (125 + 125 + 128.171392) / 3
        expected = pi * 125**2 * 10 + 1.5 * area * 2 * pi * centroid
        # Without subTest the first failing scale ends the test: the largest one can hang.
        for exponent in (0, 3, 6):
            scale = 10**exponent
            body = self.Doc.addObject("PartDesign::Body", "DiscBody")
            discSketch = body.newObject("Sketcher::SketchObject", "DiscSketch")
            discSketch.AttachmentSupport = (body.Origin.OriginFeatures[3], [""])
            discSketch.MapMode = "FlatFace"
            discSketch.addGeometry(
                Part.Circle(FreeCAD.Vector(), FreeCAD.Vector(0, 0, 1), 125 * scale)
            )
            disc = body.newObject("PartDesign::Pad", "Disc")
            disc.Profile = discSketch
            disc.Length = 10 * scale
            threadSketch = self.createPolygonSketch(
                body,
                body.Origin.OriginFeatures[4],
                [(x * scale, z * scale) for x, z in triangle],
            )
            thread = body.newObject("PartDesign::AdditiveHelix", "Thread")
            thread.Profile = threadSketch
            thread.ReferenceAxis = (threadSketch, ["V_Axis"])
            thread.Mode = 0
            thread.Pitch = 4 * scale
            thread.Height = 6 * scale
            self.Doc.recompute()

            message = f"scale 1e{exponent}"
            self.assertNotIn("Invalid", thread.State, message)
            self.assertTrue(thread.Shape.isValid(), message)
            self.assertEqual(len(thread.Shape.Solids), 1, message)
            self.assertAlmostEqual(
                thread.Shape.Volume / scale**3, expected, delta=expected * 1e-5, msg=message
            )
            self.assertAlmostEqual(thread.Shape.BoundBox.ZMax / scale, 10, places=5, msg=message)

    def testPadOnHelixEndFaceFusesWithHelix(self):
        """A pad sketched on the end face of a twisted prism fuses with it into one solid."""
        # A square centered on the axis maps onto itself after every quarter turn.
        square = [(-10, -10), (10, -10), (10, 10), (-10, 10)]
        for pitch in (200, 100, 50):
            with self.subTest(pitch=pitch):
                body = self.Doc.addObject("PartDesign::Body", "TwistBody")
                xyPlane = body.Origin.OriginFeatures[3]
                helixSketch = self.createPolygonSketch(body, xyPlane, square)
                helix = body.newObject("PartDesign::AdditiveHelix", "Twist")
                helix.Profile = helixSketch
                helix.ReferenceAxis = (helixSketch, ["N_Axis"])
                helix.Mode = 0
                helix.Pitch = pitch
                helix.Height = 50
                padSketch = self.createPolygonSketch(body, xyPlane, square)
                padSketch.AttachmentOffset.Base = FreeCAD.Vector(0, 0, 50)
                pad = body.newObject("PartDesign::Pad", "Pad")
                pad.Profile = padSketch
                pad.Length = 50
                self.Doc.recompute()

                self.assertSingleValidSolid(helix)
                self.assertAlmostEqual(helix.Shape.Volume, 20 * 20 * 50, delta=0.1)
                self.assertSingleValidSolid(pad)
                self.assertAlmostEqual(pad.Shape.Volume, 20 * 20 * 100, delta=0.1)

    def testCone(self):
        """Test helix following a cone"""
        body = self.Doc.addObject("PartDesign::Body", "ConeBody")
        coneSketch = self.Doc.addObject("Sketcher::SketchObject", "ConeSketch")
        body.addObject(coneSketch)

        geoList = []
        geoList.append(Part.LineSegment(FreeCAD.Vector(-5, -5, 0), FreeCAD.Vector(-3, 0, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(-3, 0, 0), FreeCAD.Vector(-2, 0, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(-2, 0, 0), FreeCAD.Vector(-4, -5, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(-4, -5, 0), FreeCAD.Vector(-5, -5, 0)))
        l1, l2, l3, l4 = coneSketch.addGeometry(geoList)

        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 1))
        conList.append(
            Sketcher.Constraint("Angle", l3, 1, -2, 2, FreeCAD.Units.Quantity("30.000000 deg"))
        )
        conList.append(Sketcher.Constraint("DistanceX", 1, 2, -5))
        conList.append(Sketcher.Constraint("DistanceY", 1, 2, 0))
        conList.append(Sketcher.Constraint("Equal", 0, 2))
        conList.append(Sketcher.Constraint("Equal", 1, 3))
        conList.append(Sketcher.Constraint("DistanceY", 0, 50))
        conList.append(Sketcher.Constraint("DistanceX", 1, 10))
        coneSketch.addConstraint(conList)

        xz_plane = body.Origin.OriginFeatures[4]
        coneSketch.AttachmentSupport = xz_plane
        coneSketch.MapMode = "FlatFace"
        helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
        body.addObject(helix)
        helix.Profile = coneSketch
        helix.ReferenceAxis = (coneSketch, "V_Axis")
        helix.Placement = FreeCAD.Placement(
            FreeCAD.Vector(0, 0, 0),
            FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 0),
            FreeCAD.Vector(0, 0, 0),
        )

        helix.Pitch = 50
        helix.Height = 110
        helix.Turns = 2.2
        helix.Angle = 30
        helix.Mode = 0
        helix.Reversed = True
        self.Doc.recompute()
        self.assertAlmostEqual(helix.Shape.Volume / 1e5, 3.8828, places=4)

    def testNegativeCone(self):
        """Test helix following a cone with a negative angle"""
        body = self.Doc.addObject("PartDesign::Body", "ConeBody")
        coneSketch = self.Doc.addObject("Sketcher::SketchObject", "ConeSketch")
        body.addObject(coneSketch)

        geoList = []
        geoList.append(Part.LineSegment(FreeCAD.Vector(5, 5, 0), FreeCAD.Vector(3, 0, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(3, 0, 0), FreeCAD.Vector(2, 0, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(2, 0, 0), FreeCAD.Vector(4, 5, 0)))
        geoList.append(Part.LineSegment(FreeCAD.Vector(4, 5, 0), FreeCAD.Vector(5, 5, 0)))
        l1, l2, l3, l4 = coneSketch.addGeometry(geoList)

        conList = []
        conList.append(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        conList.append(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        conList.append(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        conList.append(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        conList.append(Sketcher.Constraint("Horizontal", 1))
        conList.append(Sketcher.Constraint("Angle", l3, 1, -2, 2, FreeCAD.Units.Quantity("30 deg")))
        conList.append(Sketcher.Constraint("DistanceX", 1, 2, -100))
        conList.append(Sketcher.Constraint("DistanceY", 1, 2, 0))
        conList.append(Sketcher.Constraint("Equal", 0, 2))
        conList.append(Sketcher.Constraint("Equal", 1, 3))
        conList.append(Sketcher.Constraint("DistanceY", 0, 50))
        conList.append(Sketcher.Constraint("DistanceX", 1, 10))
        coneSketch.addConstraint(conList)

        xz_plane = body.Origin.OriginFeatures[4]
        coneSketch.AttachmentSupport = xz_plane
        coneSketch.MapMode = "FlatFace"
        helix = self.Doc.addObject("PartDesign::AdditiveHelix", "AdditiveHelix")
        body.addObject(helix)
        helix.Profile = coneSketch
        helix.ReferenceAxis = (coneSketch, "V_Axis")

        helix.Pitch = 50
        helix.Height = 110
        helix.Angle = -30
        helix.Mode = 0
        helix.Reversed = False
        self.Doc.recompute()
        self.assertAlmostEqual(helix.Shape.Volume / 1e5, 6.0643, places=4)

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)
