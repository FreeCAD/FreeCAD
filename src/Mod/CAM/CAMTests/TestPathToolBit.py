# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2019 sliptonic <shopinthewoods@gmail.com>               *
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

from typing import cast
import json
import math
import os
import shutil
import tempfile
import uuid
import pathlib
import FreeCAD
from CAMTests.PathTestUtils import PathTestWithAssets
from Path.Tool.library import Library
from Path.Tool.shape import ToolBitShapeBullnose, ToolBitShapeDovetail
from Path.Tool.toolbit import (
    ToolBit,
    ToolBitEndmill,
    ToolBitBullnose,
    ToolBitDovetail,
    ToolBitFaceMill,
    ToolBitKeyway,
    ToolBitLollipop,
    ToolBitReamer,
)
from Path.Tool.toolbit.migration import ParameterAccessor, migrate_parameters

TOOL_DIR = pathlib.Path(os.path.realpath(__file__)).parent.parent / "Tools"
SHAPE_DIR = TOOL_DIR / "Shape"
BIT_DIR = TOOL_DIR / "Bit"


class TestPathToolBit(PathTestWithAssets):
    def testGetToolBit(self):
        """Find a tool bit from file name"""
        toolbit = self.assets.get("toolbit://5mm_Endmill")
        self.assertIsInstance(toolbit, ToolBitEndmill)
        self.assertEqual(toolbit.id, "5mm_Endmill")

    def testGetLibrary(self):
        """Find a tool library from file name"""
        library = self.assets.get("toolbitlibrary://Default")
        self.assertIsInstance(library, Library)
        self.assertEqual(library.id, "Default")

    def testBullnose(self):
        """Test ToolBitBullnose basic parameters"""
        shape = self.assets.get("toolbitshape://bullnose")
        shape = cast(ToolBitShapeBullnose, shape)

        bullnose_bit = ToolBitBullnose(shape, id="mybullnose")
        self.assertEqual(bullnose_bit.get_id(), "mybullnose")

        bullnose_bit = ToolBitBullnose(shape)
        uuid.UUID(bullnose_bit.get_id())  # will raise if not valid UUID

        # Parameters should be loaded from the shape file and set on the tool bit's object
        self.assertEqual(bullnose_bit.obj.Diameter, FreeCAD.Units.Quantity("5.0 mm"))
        self.assertEqual(bullnose_bit.obj.CornerRadius, FreeCAD.Units.Quantity("1.5 mm"))

    def testShapeFileParameterKeptOnRestore(self):
        """A parameter the shape file adds keeps its saved value when the bit is restored"""
        from unittest.mock import patch
        from Path.Tool.shape import ToolBitShape

        def endmill():
            """The endmill shape, with a parameter its file adds beyond the schema."""
            shape = ToolBitShape.from_file(SHAPE_DIR / "endmill.fcstd")
            shape._params["PointLength"] = FreeCAD.Units.Quantity("1 mm")
            shape._param_types["PointLength"] = "App::PropertyLength"
            return shape

        doc = FreeCAD.newDocument("TestToolBitRestore")
        self.addCleanup(FreeCAD.closeDocument, doc.Name)
        obj = ToolBitEndmill(endmill(), id="own").attach_to_doc(doc)
        obj.PointLength = FreeCAD.Units.Quantity("3 mm")
        with patch.object(ToolBitShape, "resolve_asset", side_effect=lambda _: endmill()):
            obj.Proxy.onDocumentRestored(obj)
        self.assertAlmostEqual(obj.PointLength.Value, 3.0)
        shape = obj.Proxy._tool_bit_shape
        self.assertAlmostEqual(shape.get_parameters()["PointLength"].Value, 3.0)

    def testToolBitPickle(self):
        """Test if ToolBit is picklable"""
        import pickle

        shape = self.assets.get("toolbitshape://bullnose")
        shape = cast(ToolBitShapeBullnose, shape)
        bullnose_bit = ToolBitBullnose(shape, id="mybullnose")
        try:
            pickled_bit = pickle.dumps(bullnose_bit)
            unpickled_bit = pickle.loads(pickled_bit)
            self.assertIsInstance(unpickled_bit, ToolBitBullnose)
            self.assertEqual(unpickled_bit.get_id(), "mybullnose")
            # Add more assertions here to check if other attributes are preserved
        except Exception as e:
            self.fail(f"ToolBit is not picklable: {e}")


class _InDocument(PathTestWithAssets):
    """Base for tests that need a document of their own; it has no tests itself."""

    def setUp(self):
        super().setUp()
        self.doc = FreeCAD.newDocument("TestToolBit")

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)
        super().tearDown()

    def _bit(self, kind, shape, id):
        return kind(self.assets.get(f"toolbitshape://{shape}"), id=id).attach_to_doc(self.doc)

    def _recompute(self, obj):
        self.doc.recompute()
        obj.Proxy._process_queued_visual_update()

    def _reopened(self, obj):
        """obj as it is once its document is saved, closed and opened again."""
        folder = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, folder, ignore_errors=True)
        name = obj.Name
        path = os.path.join(folder, name + ".FCStd")
        self.doc.saveAs(path)
        FreeCAD.closeDocument(self.doc.Name)
        self.doc = FreeCAD.openDocument(path)
        return self.doc.getObject(name)


class TestPathToolBitMigration(_InDocument):
    """Legacy parameter migration, for .fctb dicts and for document objects."""

    def _old_dovetail_dict(self, unit):
        parameter = {"CuttingEdgeHeight": f"9.0000 {unit}", "Diameter": f"20.0000 {unit}"}
        return {"name": "Old dovetail", "shape-type": "Dovetail", "parameter": parameter}

    def testDovetailDictGetsNeckCuttingHeight(self):
        """An old dovetail .fctb gains a zero NeckCuttingHeight in its own unit"""
        for unit in ("mm", "in"):
            with self.subTest(unit=unit):
                attrs = self._old_dovetail_dict(unit)
                self.assertTrue(migrate_parameters(ParameterAccessor(attrs)))
                self.assertEqual(attrs["parameter"]["NeckCuttingHeight"], f"0.0000 {unit}")
                # Nothing else changes, and a second run finds nothing to do.
                old = self._old_dovetail_dict(unit)["parameter"]
                self.assertLessEqual(old.items(), attrs["parameter"].items())
                self.assertFalse(migrate_parameters(ParameterAccessor(attrs)))

    def testDovetailObjectGetsNeckCuttingHeight(self):
        """A dovetail document object saved without NeckCuttingHeight gains it"""
        obj = self._bit(ToolBitDovetail, "dovetail", "olddovetail")
        obj.removeProperty("NeckCuttingHeight")
        self.assertTrue(migrate_parameters(ParameterAccessor(obj)))
        self.assertIn("NeckCuttingHeight", obj.PropertiesList)
        self.assertEqual(obj.getGroupOfProperty("NeckCuttingHeight"), "Shape")
        self.assertEqual(obj.NeckCuttingHeight, FreeCAD.Units.Quantity("0 mm"))
        self.assertFalse(migrate_parameters(ParameterAccessor(obj)))

    def testNewDovetailKeepsShapeNeckCuttingHeight(self):
        """A new dovetail takes NeckCuttingHeight from its shape, not from the migration"""
        shape = ToolBitShapeDovetail("dovetail", NeckCuttingHeight=FreeCAD.Units.Quantity("4 mm"))
        toolbit = ToolBit.from_shape(shape, {"name": "New dovetail"})
        self.assertEqual(toolbit.obj.NeckCuttingHeight, FreeCAD.Units.Quantity("4 mm"))

    def _old_reamer_dict(self, height="20.0000 mm"):
        return {
            "version": 2,
            "name": "Old reamer",
            "shape": "reamer.fcstd",
            "shape-type": "Reamer",
            "parameter": {
                "CuttingEdgeHeight": height,
                "Diameter": "5.0000 mm",
                "Length": "50.0000 mm",
                "ShankDiameter": "3.0000 mm",
            },
            "attribute": {},
        }

    def testReamerDictGetsFluteLength(self):
        """An old reamer .fctb keeps its fluted length, unit and all, as FluteLength"""
        for height in ("20.0000 mm", "0.7500 in"):
            with self.subTest(height=height):
                attrs = self._old_reamer_dict(height)
                self.assertTrue(migrate_parameters(ParameterAccessor(attrs)))
                self.assertEqual(attrs["parameter"]["FluteLength"], height)
                self.assertEqual(attrs["parameter"]["CuttingEdgeHeight"], height)
                self.assertFalse(migrate_parameters(ParameterAccessor(attrs)))

    def _old_reamer_object(self):
        """A reamer as restored from before FluteLength: 20 mm CuttingEdgeHeight, not re-derived."""
        obj = self._bit(ToolBitReamer, "reamer", "oldreamer")
        obj.removeProperty("FluteLength")
        obj.Proxy._suppress_visual_update = True
        obj.CuttingEdgeHeight = FreeCAD.Units.Quantity("20 mm")
        obj.Proxy._suppress_visual_update = False
        return obj

    def testReamerObjectGetsFluteLength(self):
        """A reamer document object saved without FluteLength gains it from CuttingEdgeHeight"""
        obj = self._old_reamer_object()
        self.assertTrue(migrate_parameters(ParameterAccessor(obj)))
        self.assertEqual(obj.getGroupOfProperty("FluteLength"), "Shape")
        self.assertEqual(obj.FluteLength, FreeCAD.Units.Quantity("20 mm"))
        self.assertFalse(migrate_parameters(ParameterAccessor(obj)))

    def testOldReamerDocumentRestores(self):
        """A saved document with an old reamer reopens with FluteLength carried over"""
        obj = self._reopened(self._old_reamer_object())
        self.assertEqual(obj.FluteLength, FreeCAD.Units.Quantity("20 mm"))
        self.assertEqual(obj.CuttingEdgeHeight, FreeCAD.Units.Quantity("0 mm"))

    def testOldReamerFileLoadsAsBefore(self):
        """An old reamer .fctb is drawn as before, and now has no cutting edge height"""
        old = self._old_reamer_dict()
        new = self._old_reamer_dict()
        new["parameter"]["FluteLength"] = new["parameter"].pop("CuttingEdgeHeight")
        bodies = []
        for asset_id, attrs in (("old_reamer", old), ("new_reamer", new)):
            data = json.dumps(attrs).encode()
            self.assets.add_raw("toolbit", asset_id, data, store=self.asset_store.name)
            toolbit = self.assets.get(f"toolbit://{asset_id}")
            self.assertIsInstance(toolbit, ToolBitReamer)
            obj = toolbit.attach_to_doc(self.doc)
            self.doc.recompute()
            self.assertEqual(obj.FluteLength, FreeCAD.Units.Quantity("20 mm"))
            self.assertEqual(obj.CuttingEdgeHeight, FreeCAD.Units.Quantity("0 mm"))
            self.assertIn("ReadOnly", obj.getEditorMode("CuttingEdgeHeight"))
            bodies.append(obj.BitBody.Shape)
        self.assertAlmostEqual(bodies[0].Volume, bodies[1].Volume, places=6)
        # 20 mm of 5 mm flutes, then a 3 mm shank to 50 mm
        expected = math.pi * (2.5**2 * 20 + 1.5**2 * 30)
        self.assertAlmostEqual(bodies[0].Volume, expected, delta=0.5)

    def testDovetailNeckCuttingHeightIsNotGeometry(self):
        """Changing NeckCuttingHeight leaves the dovetail's solid alone"""
        obj = self._bit(ToolBitDovetail, "dovetail", "dovetail")
        self.doc.recompute()
        volume = obj.BitBody.Shape.Volume
        obj.NeckCuttingHeight = FreeCAD.Units.Quantity("3 mm")
        self._recompute(obj)
        self.assertAlmostEqual(obj.BitBody.Shape.Volume, volume, places=6)


class TestPathToolBitDerivedShapes(_InDocument):
    """Shapes whose CuttingEdgeHeight follows from their other parameters."""

    def _solid(self, obj, xmax, zmax=50.0, places=6):
        """obj's solid, checked valid, from Z=0 up to zmax, and xmax in radius."""
        solid = obj.BitBody.Shape
        self.assertTrue(solid.isValid())
        self.assertAlmostEqual(solid.BoundBox.ZMin, 0.0, places=places)
        self.assertAlmostEqual(solid.BoundBox.XMax, xmax, places=places)
        self.assertAlmostEqual(solid.BoundBox.ZMax, zmax, places=places)
        return solid

    def testKeyway(self):
        """Keyway: CuttingEdgeHeight = LowerCuttingHeight + NeckCuttingHeight, read-only"""
        obj = self._bit(ToolBitKeyway, "keyway", "keyway")
        self._recompute(obj)
        self.assertIn("CuttingEdgeHeight", obj.PropertiesList)
        self.assertIn("ReadOnly", obj.getEditorMode("CuttingEdgeHeight"))
        self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, 3.0)
        volume = self._solid(obj, 10.0).Volume

        obj.NeckCuttingHeight = FreeCAD.Units.Quantity("4 mm")
        self._recompute(obj)
        self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, 7.0)
        # The fluted part of the neck is not drawn: same solid.
        self.assertAlmostEqual(obj.BitBody.Shape.Volume, volume, places=6)

        obj.LowerCuttingHeight = FreeCAD.Units.Quantity("5 mm")
        self._recompute(obj)
        self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, 9.0)
        self.assertGreater(obj.BitBody.Shape.Volume, volume)

    def testFaceMill(self):
        """Face mill: the cutting edge leans out by TaperAngle; any corner radius builds"""
        obj = self._bit(ToolBitFaceMill, "facemill", "facemill")
        self._recompute(obj)
        self.assertNotIn("MaxDiameter", obj.PropertiesList)
        # the cutting edge from 50 to 62 mm over 6 mm, then the 60 mm body up to 40 mm
        cone = math.pi * 6 / 3 * (25**2 + 25 * 31 + 31**2)
        expected = cone + math.pi * 30**2 * 34
        self.assertAlmostEqual(obj.BitBody.Shape.Volume, expected, delta=50)
        cases = (
            # TaperAngle, CornerRadius, Diameter, radius of the widest point
            ("45 deg", "0.8 mm", "50 mm", 31.0),
            ("0 deg", "0.8 mm", "50 mm", 25.0),
            ("45 deg", "0 mm", "50 mm", 31.0),
            ("15 deg", "3 mm", "160 mm", 80 + 6 * math.tan(math.radians(15))),
        )
        for taper, corner, diameter, xmax in cases:
            with self.subTest(taper=taper, corner=corner, diameter=diameter):
                obj.TaperAngle = FreeCAD.Units.Quantity(taper)
                obj.CornerRadius = FreeCAD.Units.Quantity(corner)
                obj.Diameter = FreeCAD.Units.Quantity(diameter)
                obj.ShankDiameter = FreeCAD.Units.Quantity("40 mm")  # under the cutting edge
                self._recompute(obj)
                solid = obj.BitBody.Shape
                self.assertTrue(solid.isValid())
                box = solid.optimalBoundingBox()
                self.assertAlmostEqual(box.ZMin, 0.0, places=6)
                self.assertAlmostEqual(box.XMax, xmax, places=6)
                self.assertAlmostEqual(box.ZMax, 40.0, places=6)
        # the summary names the corner radius, unless the corner is sharp
        obj.CornerRadius = FreeCAD.Units.Quantity("0.8 mm")
        self.assertIn("0.8", obj.Proxy.summary)
        self.assertIn("corner radius", obj.Proxy.summary)
        obj.CornerRadius = FreeCAD.Units.Quantity("0 mm")
        self.assertNotIn("corner radius", obj.Proxy.summary)

    def testLollipop(self):
        """Lollipop: CuttingEdgeHeight is where the neck meets the ball, read-only"""
        obj = self._bit(ToolBitLollipop, "lollipop", "lollipop")
        self._recompute(obj)
        self.assertIn("ReadOnly", obj.getEditorMode("CuttingEdgeHeight"))
        self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, 3 + math.sqrt(9 - 2.25), places=6)
        self._solid(obj, 3.0)

        obj.NeckDiameter = FreeCAD.Units.Quantity("2 mm")
        self._recompute(obj)
        self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, 3 + math.sqrt(9 - 1), places=6)

    def testLollipopBallOnAShaft(self):
        """A ball on a plain shaft (neck as wide as the shank) still builds"""
        obj = self._bit(ToolBitLollipop, "lollipop", "ballonshaft")
        obj.Diameter = FreeCAD.Units.Quantity("6 mm")
        obj.NeckDiameter = FreeCAD.Units.Quantity("4 mm")
        obj.ShankDiameter = FreeCAD.Units.Quantity("4 mm")
        self._recompute(obj)
        solid = self._solid(obj, 3.0)
        # ball, plus a 2 mm radius shaft from where it leaves the ball to the top
        junction = 3 + math.sqrt(9 - 4)
        cap = math.pi * junction**2 * (9 - junction) / 3
        shaft = math.pi * 4 * (50 - junction)
        self.assertAlmostEqual(solid.Volume, cap + shaft, delta=0.05)

    def testSampleKeywayAndLollipop(self):
        """The shipped 3/8in keyway and 1/4in lollipop load, build and derive their height"""
        cases = (
            ("375_Keyway", ToolBitKeyway, 0.125, 0.375 / 2),
            ("250_Lollipop", ToolBitLollipop, 0.125 + math.sqrt(0.125**2 - 0.0625**2), 0.125),
        )
        for asset_id, kind, expected, radius in cases:
            with self.subTest(asset_id=asset_id):
                toolbit = self.assets.get(f"toolbit://{asset_id}")
                self.assertIsInstance(toolbit, kind)
                obj = toolbit.attach_to_doc(self.doc)
                self._recompute(obj)
                self.assertEqual(obj.Units, "Imperial")
                height = obj.CuttingEdgeHeight.getValueAs("in").Value
                self.assertAlmostEqual(height, expected, places=6)
                self._solid(obj, radius * 25.4, zmax=2.0 * 25.4, places=4)

    def testDefaultLibraryHasTheSamples(self):
        """The default library lists the keyway and lollipop samples"""
        library = self.assets.get("toolbitlibrary://Default")
        labels = [bit.label for bit in library]
        self.assertIn("3/8in Keyway", labels)
        self.assertIn("1/4in Lollipop", labels)

    def testSampleDrillsAndTaps(self):
        """Shipped drills and taps load with their derived CuttingEdgeHeight"""
        for asset_id, expected in (("5mm_Drill", None), ("M8x1.25_Tap", 0.0), ("375-16_Tap", 0.0)):
            with self.subTest(asset_id=asset_id):
                toolbit = self.assets.get(f"toolbit://{asset_id}")
                obj = toolbit.attach_to_doc(self.doc)
                self._recompute(obj)
                self.assertIn("CuttingEdgeHeight", obj.PropertiesList)
                self.assertIn("ReadOnly", obj.getEditorMode("CuttingEdgeHeight"))
                if expected is None:
                    radius = obj.Diameter.Value / 2
                    expected = radius / math.tan(math.radians(obj.TipAngle.Value / 2))
                self.assertAlmostEqual(obj.CuttingEdgeHeight.Value, expected, places=6)
                self.assertTrue(obj.BitBody.Shape.isValid())
                self.assertAlmostEqual(obj.BitBody.Shape.BoundBox.ZMax, obj.Length.Value, places=4)

    def testOldTapDocumentGetsCuttingEdgeHeight(self):
        """A tap saved before it had a CuttingEdgeHeight gains the derived one on reopening"""
        toolbit = self.assets.get("toolbit://M8x1.25_Tap")
        obj = toolbit.attach_to_doc(self.doc)
        obj.removeProperty("CuttingEdgeHeight")
        obj = self._reopened(obj)
        self.assertIn("CuttingEdgeHeight", obj.PropertiesList)
        self.assertEqual(obj.CuttingEdgeHeight, FreeCAD.Units.Quantity("0 mm"))
        self.assertIn("ReadOnly", obj.getEditorMode("CuttingEdgeHeight"))
