# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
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

import os
import tempfile
import time
import unittest

import FreeCAD


class TestOffsetFaces(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartDesignTestOffsetFaces")

    def tearDown(self):
        FreeCAD.closeDocument(self.Doc.Name)

    def makeBox(self, body, length=10.0, width=20.0, height=30.0, x=0.0, name="Box"):
        box = self.Doc.addObject("PartDesign::AdditiveBox", name)
        box.Length = length
        box.Width = width
        box.Height = height
        box.Placement = FreeCAD.Placement(FreeCAD.Vector(x, 0, 0), FreeCAD.Rotation())
        body.addObject(box)
        return box

    def makeFeature(self, body, base, faces, offset):
        feature = self.Doc.addObject("PartDesign::OffsetFaces", "OffsetFaces")
        feature.Base = (base, faces)
        feature.Offset = offset
        body.addObject(feature)
        return feature

    def faceName(self, feature, centre):
        """Name of the face of feature's shape whose centre of mass is centre."""
        for index, face in enumerate(feature.Shape.Faces):
            if face.CenterOfMass.distanceToPoint(FreeCAD.Vector(*centre)) < 1e-6:
                return "Face" + str(index + 1)
        self.fail("no face with centre " + str(centre))

    def makeRoundedBox(self, body):
        """Box 40 x 30 x 10 with r = 3 fillets on its 4 vertical edges."""
        box = self.makeBox(body, 40.0, 30.0, 10.0)
        self.Doc.recompute()
        vertical = [
            "Edge" + str(index + 1)
            for index, edge in enumerate(box.Shape.Edges)
            if abs(edge.Vertexes[0].Z - edge.Vertexes[1].Z) > 1e-6
        ]
        self.assertEqual(len(vertical), 4)
        fillet = self.Doc.addObject("PartDesign::Fillet", "Fillet")
        fillet.Base = (box, vertical)
        fillet.Radius = 3.0
        body.addObject(fillet)
        self.Doc.recompute()
        return fillet

    def assertValid(self, feature):
        self.assertNotIn("Invalid", feature.State, feature.getStatusString())
        self.assertTrue(feature.Shape.isValid())

    def testTypeAndDefault(self):
        feature = self.Doc.addObject("PartDesign::OffsetFaces", "OffsetFaces")
        self.assertEqual(feature.TypeId, "PartDesign::OffsetFaces")
        self.assertTrue(feature.isDerivedFrom("PartDesign::DressUp"))
        self.assertEqual(feature.Offset, FreeCAD.Units.Quantity("1 mm"))
        self.assertEqual(feature.Offset.Value, 1.0)

    def testBodyTipAndBaseFeature(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.0)
        self.Doc.recompute()
        self.assertEqual(body.Tip, feature)
        self.assertEqual(feature.BaseFeature, box)

    def testBoxTopOutward(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.0)
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)
        self.assertAlmostEqual(feature.Shape.BoundBox.ZMin, 0.0, delta=1e-6)
        self.assertAlmostEqual(feature.Shape.BoundBox.ZMax, 32.0, delta=1e-6)

    def testBoxTopInward(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], -3.0)
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 5400.0, delta=1e-6)

    def testZeroOffset(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 0.0)
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 6000.0, delta=1e-6)

    def testEmptySelection(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, [], 2.0)
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 6000.0, delta=1e-6)

    def testSmoothGroupOutward(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        fillet = self.makeRoundedBox(body)
        face = self.faceName(fillet, (0, 15, 5))
        started = time.perf_counter()
        feature = self.makeFeature(body, fillet, [face], 1.0)
        self.Doc.recompute()
        elapsed = time.perf_counter() - started
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 13302.655, delta=1e-3)
        self.assertLessEqual(elapsed, 1.0)

    def testSmoothGroupInward(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        fillet = self.makeRoundedBox(body)
        face = self.faceName(fillet, (0, 15, 5))
        feature = self.makeFeature(body, fillet, [face], -1.0)
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 10605.664, delta=1e-3)

    def testRefine(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        first = self.makeBox(body, 5.0, 20.0, 30.0, 0.0, "First")
        second = self.makeBox(body, 5.0, 20.0, 30.0, 5.0, "Second")
        first.Refine = False
        second.Refine = False
        self.Doc.recompute()
        self.assertEqual(len(second.Shape.Faces), 10)
        face = self.faceName(second, (7.5, 10, 30))
        feature = self.makeFeature(body, second, [face], 2.0)
        feature.Refine = True
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertEqual(len(feature.Shape.Faces), 6)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)
        feature.Refine = False
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertEqual(len(feature.Shape.Faces), 10)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)

    def testOffsetChangeRecomputes(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.0)
        self.Doc.recompute()
        self.assertNotIn("Touched", feature.State)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)
        feature.Offset = 3.0
        self.assertIn("Touched", feature.State)
        self.Doc.recompute()
        self.assertAlmostEqual(feature.Shape.Volume, 6600.0, delta=1e-6)

    def testInwardRejected(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], -30.0)
        self.Doc.recompute()
        self.assertIn("Invalid", feature.State)
        self.assertIn("Offset faces: ", feature.getStatusString())
        self.assertIn("edge inverts or collapses", feature.getStatusString())

    def testCylinderCurvatureLimit(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        cylinder = self.Doc.addObject("PartDesign::AdditiveCylinder", "Cylinder")
        cylinder.Radius = 10.0
        cylinder.Height = 10.0
        body.addObject(cylinder)
        self.Doc.recompute()
        lateral = [
            "Face" + str(index + 1)
            for index, face in enumerate(cylinder.Shape.Faces)
            if face.Surface.TypeId == "Part::GeomCylinder"
        ]
        self.assertEqual(len(lateral), 1)
        feature = self.makeFeature(body, cylinder, lateral, -10.0)
        self.Doc.recompute()
        self.assertIn("Invalid", feature.State)
        self.assertIn("reaches the curvature radius", feature.getStatusString())
        feature.Offset = -9.0
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 31.416, delta=1e-3)

    def testRecoveryAfterRejection(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], -30.0)
        self.Doc.recompute()
        self.assertIn("Invalid", feature.State)
        feature.Offset = 2.0
        self.Doc.recompute()
        self.assertValid(feature)
        self.assertAlmostEqual(feature.Shape.Volume, 6400.0, delta=1e-6)

    def testNonFiniteOffset(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.0)
        for value in (float("nan"), float("inf")):
            feature.Offset = value
            self.Doc.recompute()
            self.assertIn("Invalid", feature.State)
            self.assertIn("Offset faces: distance is not finite", feature.getStatusString())

    def testSaveRestore(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.5)
        self.Doc.recompute()
        with tempfile.TemporaryDirectory(prefix="freecad_offset_faces_") as directory:
            path = os.path.join(directory, "OffsetFaces.FCStd")
            self.Doc.saveAs(path)
            FreeCAD.closeDocument(self.Doc.Name)
            self.Doc = FreeCAD.openDocument(path)
        feature = self.Doc.getObject("OffsetFaces")
        self.assertEqual(feature.Offset, FreeCAD.Units.Quantity("2.5 mm"))
        self.assertEqual(feature.Base[0].Name, "Box")
        self.assertEqual(list(feature.Base[1]), ["Face6"])
        self.assertAlmostEqual(feature.Shape.Volume, 6500.0, delta=1e-6)

    def testElementMapStable(self):
        body = self.Doc.addObject("PartDesign::Body", "Body")
        box = self.makeBox(body)
        feature = self.makeFeature(body, box, ["Face6"], 2.0)
        self.Doc.recompute()
        keys = sorted(feature.Shape.ElementMap.keys())
        self.assertTrue(keys)
        feature.touch()
        self.Doc.recompute()
        self.assertEqual(sorted(feature.Shape.ElementMap.keys()), keys)
        feature.Offset = 3.0
        self.Doc.recompute()
        self.assertEqual(sorted(feature.Shape.ElementMap.keys()), keys)
