# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2013 Yorik van Havre <yorik@uncreated.net>              *
# *   Copyright (c) 2019 Eliud Cabrera Castillo <e.cabrera-castillo@tum.de> *
# *   Copyright (c) 2025 FreeCAD Project Association                        *
# *                                                                         *
# *   This file is part of the FreeCAD CAx development system.              *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful,            *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with FreeCAD; if not, write to the Free Software        *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

"""Unit tests for the Draft Workbench, DXF import and export tests."""

## @package test_dxf
# \ingroup drafttests
# \brief Unit tests for the Draft Workbench, DXF import and export tests.

## \addtogroup drafttests
# @{

import os
from unittest import mock

import FreeCAD as App
import Draft
import Part
from drafttests import auxiliary as aux
from drafttests import test_base
from draftutils.messages import _msg
import importDXF


class DraftDXF(test_base.DraftTestCaseDoc):
    """Test reading and writing of DXF files with Draft."""

    def _set_sketch_import_preferences(self, **settings):
        """Set import preferences and restore their previous values after the test."""
        group = App.ParamGet("User parameter:BaseApp/Preferences/Mod/Draft")
        settings = {
            "dxfShowDialog": False,
            "dxfUseLegacyImporter": False,
            "DxfImportMode": 2,
            "dxfImportAsDraft": False,
            "dxfImportAsPrimitives": False,
            "dxfImportAsShapes": True,
            "dxfImportAsFused": False,
            "dxfImportAsSketch": True,
            **settings,
        }
        defaults = {
            "dxfShowDialog": True,
            "dxfUseLegacyImporter": False,
            "dxfImportAsSketch": False,
            "dxfImportAsDraft": False,
            "dxfImportAsPrimitives": False,
            "dxfImportAsShapes": True,
            "dxfImportAsFused": False,
            "dxfUseDraftVisGroups": True,
            "DxfImportMode": 2,
        }
        for key, value in settings.items():
            getter = group.GetBool if isinstance(value, bool) else group.GetInt
            setter = group.SetBool if isinstance(value, bool) else group.SetInt
            previous = getter(key, defaults[key])
            self.addCleanup(setter, key, previous)
            setter(key, value)
        return group

    def _fixture(self, name):
        return os.path.join(App.getHomePath(), "Mod/Draft/drafttests", name)

    def test_read_dxf_Issue24314(self):
        """Verify that reading a DXF file does not leave pending Python error states"""

        file = "Mod/Draft/drafttests/Issue24314.dxf"
        in_file = os.path.join(App.getHomePath(), file)
        _msg("  file={}".format(in_file))
        _msg("  exists={}".format(os.path.exists(in_file)))

        hGrp = App.ParamGet("User parameter:BaseApp/Preferences/Mod/Draft")

        # Set options, doing our best to restore them:
        wasShowDialog = hGrp.GetBool("dxfShowDialog", True)
        wasUseLegacyImporter = hGrp.GetBool("dxfUseLegacyImporter", False)
        wasUseLayers = hGrp.GetBool("dxfUseDraftVisGroups", True)
        wasImportMode = hGrp.GetInt("DxfImportMode", 2)
        wasCreateSketch = hGrp.GetBool("dxfCreateSketch", False)
        wasImportAsSketch = hGrp.GetBool("dxfImportAsSketch", False)
        wasImportAnonymousBlocks = hGrp.GetBool("dxfstarblocks", False)

        doc = None
        try:
            # disable Preferences dialog in gui mode (avoids popup prompt to user)
            hGrp.SetBool("dxfShowDialog", False)
            # Use the new C++ importer -- that's where the bug was
            hGrp.SetBool("dxfUseLegacyImporter", False)
            # Preserve the DXF layers (makes the checking of document contents easier)
            hGrp.SetBool("dxfUseDraftVisGroups", True)
            # create simple part shapes (2 params)
            # This is required to display the bug because creation of Draft objects clears out the
            # pending exception this test is looking for, whereas creation of the simple shape object
            # actually throws on the pending exception so the entity is absent from the document.
            hGrp.SetInt("DxfImportMode", 2)
            hGrp.SetBool("dxfCreateSketch", False)
            hGrp.SetBool("dxfImportAsSketch", False)
            hGrp.SetBool("dxfstarblocks", False)
            doc = importDXF.open(in_file)
            # This doc should have 3 objects: The Layers container, the DXF layer called 0, and one Line
            self.assertEqual(len(doc.Objects), 3)
        finally:
            hGrp.SetBool("dxfShowDialog", wasShowDialog)
            hGrp.SetBool("dxfUseLegacyImporter", wasUseLegacyImporter)
            hGrp.SetBool("dxfUseDraftVisGroups", wasUseLayers)
            hGrp.SetInt("DxfImportMode", wasImportMode)
            hGrp.SetBool("dxfCreateSketch", wasCreateSketch)
            hGrp.SetBool("dxfImportAsSketch", wasImportAsSketch)
            hGrp.SetBool("dxfstarblocks", wasImportAnonymousBlocks)
            if doc:
                App.closeDocument(doc.Name)

    def test_read_dxf_as_sketch(self):
        """Verify that the sketch import mode leaves one sketch and nothing else."""
        group = self._set_sketch_import_preferences(DxfImportMode=2)
        doc = importDXF.open(self._fixture("Issue24314.dxf"))
        self.addCleanup(App.closeDocument, doc.Name)

        # The layers and their container are emptied by the conversion.
        self.assertEqual(len(doc.Objects), 1)
        sketch = doc.Objects[0]
        self.assertEqual(sketch.TypeId, "Sketcher::SketchObject")
        self.assertEqual(sketch.GeometryCount, 1)
        self.assertEqual(sketch.Label, "Issue24314")
        # The C++ importer has no sketch mode, so it must never be handed one.
        self.assertEqual(group.GetInt("DxfImportMode", 2), 2)

    def test_sketch_into_an_offset_container(self):
        """Verify a sketch put in a container keeps the position the DXF gave it."""
        self._set_sketch_import_preferences()
        part = self.doc.addObject("App::Part", "Part")
        part.Placement.Base = App.Vector(100, 50, 25)

        importDXF.insert(self._fixture("Issue24314.dxf"), self.doc.Name)
        sketch = [o for o in self.doc.Objects if o.TypeId == "Sketcher::SketchObject"][0]
        before = sketch.getGlobalPlacement().multVec(sketch.Geometry[0].StartPoint)

        importDXF._put_in_container(sketch, part)
        self.doc.recompute()

        self.assertIn(sketch, part.Group)
        after = sketch.getGlobalPlacement().multVec(sketch.Geometry[0].StartPoint)
        self.assertLess((after - before).Length, 1e-7)

    def test_sketch_import_keeps_the_users_own_layer(self):
        """Verify the sketch cleanup only removes layers the import created."""
        self._set_sketch_import_preferences()
        mine = Draft.make_layer("Mine")
        self.doc.recompute()

        importDXF.insert(self._fixture("Issue24314.dxf"), self.doc.Name)

        self.assertEqual(mine.Group, [])
        self.assertIn(mine, self.doc.Objects)

    def test_sketch_import_constrains_a_drawing_that_is_off_axis(self):
        """Verify a drawing under the limit is constrained with coincidences only.

        The fixture is a closed square whose corners sit a hundredth of a
        millimetre off the axes, as a real drawing does. Pinning its corners
        together is safe, but also forcing each side exactly horizontal or
        vertical can leave a drawing with no solution at all, and the solver
        then abandons the whole sketch, so only the coincidences are added.
        """

        self._set_sketch_import_preferences()
        importDXF.insert(self._fixture("offaxis_polyline.dxf"), self.doc.Name)

        sketch = [o for o in self.doc.Objects if o.TypeId == "Sketcher::SketchObject"][0]
        self.assertEqual(sketch.GeometryCount, 4)
        self.assertGreater(len(sketch.Constraints), 0)
        self.assertEqual(sketch.solve(), 0)
        self.assertEqual({c.Type for c in sketch.Constraints}, {"Coincident"})

    def test_sketch_import_leaves_a_large_file_unconstrained(self):
        """Verify the geometry still arrives once the drawing is too big to constrain.

        Solving is the whole cost of this import, so past the limit the sketch
        is left bare. The limit drops to zero here to stand in for that size.
        """

        self._set_sketch_import_preferences()
        wasLimit = importDXF.SKETCH_AUTOCONSTRAIN_LIMIT
        self.addCleanup(setattr, importDXF, "SKETCH_AUTOCONSTRAIN_LIMIT", wasLimit)
        importDXF.SKETCH_AUTOCONSTRAIN_LIMIT = 0
        importDXF.insert(self._fixture("Issue24314.dxf"), self.doc.Name)

        sketch = [o for o in self.doc.Objects if o.TypeId == "Sketcher::SketchObject"][0]
        self.assertEqual(sketch.GeometryCount, 1)
        self.assertEqual(len(sketch.Constraints), 0)

    def test_sketch_conversion_leaves_other_objects_in_their_layer(self):
        """Verify emptying the layers only takes out what the sketch replaces."""
        self._set_sketch_import_preferences(
            dxfUseDraftVisGroups=True, dxfImportAsSketch=False, DxfImportMode=2
        )
        before = set(self.doc.Objects)
        importDXF.insert(self._fixture("Issue24314.dxf"), self.doc.Name)
        imported = [o for o in self.doc.Objects if o not in before]

        layer = [o for o in imported if importDXF._is_draft_type(o, "Layer")][0]
        shapes = [o for o in imported if o in layer.Group]
        mine = self.doc.addObject("Part::Feature", "Mine")
        layer.Group = layer.Group + [mine]
        self.doc.recompute()

        importDXF._convert_to_sketch(self.doc, set(shapes))

        self.assertIn(mine, self.doc.Objects)
        self.assertEqual(layer.Group, [mine])

    def test_sketch_conversion_keeps_elevated_geometry_in_place(self):
        """Sketch placement must not add the DXF elevation twice."""
        source = self.doc.addObject("Part::Feature", "ElevatedLine")
        source.Shape = Part.makeLine(App.Vector(2, 3, 7), App.Vector(12, 3, 7))
        before = source.Shape.Vertexes[0].Point

        sketch = importDXF._convert_to_sketch(self.doc, [source])
        self.doc.recompute()

        self.assertIsNotNone(sketch)
        self.assertAlmostEqual(sketch.Placement.Base.z, 7)
        after = sketch.Shape.Vertexes[0].Point
        self.assertLess((after - before).Length, 1e-7)

    def test_sketch_conversion_keeps_an_object_with_an_unconvertible_edge(self):
        """An edge conversion failure must not delete its source object."""
        good = self.doc.addObject("Part::Feature", "GoodLine")
        good.Shape = Part.makeLine(App.Vector(0, 0, 0), App.Vector(1, 0, 0))
        failed = self.doc.addObject("Part::Feature", "FailedLine")
        failed.Shape = Part.makeLine(App.Vector(3, 0, 0), App.Vector(4, 0, 0))
        convert = importDXF._sketch_geometry

        def reject_one(edge):
            if edge.Vertexes[0].Point.x > 2:
                raise ValueError("test conversion failure")
            return convert(edge)

        with mock.patch.object(importDXF, "_sketch_geometry", side_effect=reject_one):
            sketch = importDXF._convert_to_sketch(self.doc, [good, failed])

        self.assertIsNotNone(sketch)
        self.assertEqual(sketch.GeometryCount, 1)
        self.assertNotIn(good, self.doc.Objects)
        self.assertIn(failed, self.doc.Objects)

    def test_export_dxf(self):
        """Create some figures and export them to a DXF file."""
        operation = "importDXF.export"
        _msg("  Test '{}'".format(operation))

        file = "Mod/Draft/drafttest/out_test.dxf"
        out_file = os.path.join(App.getResourceDir(), file)
        _msg("  file={}".format(out_file))
        _msg("  exists={}".format(os.path.exists(out_file)))

        obj = aux.fake_function(out_file)
        self.assertTrue(obj, "'{}' failed".format(operation))


## @}
