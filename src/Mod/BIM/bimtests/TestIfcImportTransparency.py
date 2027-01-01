# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *                                                                         *
# *   Copyright (c) 2026 FreeCAD Developers                                 *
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

"""Unit tests for the transparency of the colors read by the classic IFC importer."""

from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

import FreeCAD

from importers import importIFCHelper

try:
    import ifcopenshell
except ImportError:
    ifcopenshell = None


class TestIfcImportTransparency(unittest.TestCase):
    def test_no_transparency(self):
        self.assertIsNone(importIFCHelper.getTransparency(None))
        self.assertIsNone(importIFCHelper.getTransparency((1.0, 0.5, 0.0)))
        self.assertIsNone(importIFCHelper.getTransparency((1.0, 0.5, 0.0, None)))

    def test_percentage_is_kept_as_integer(self):
        for value, expected in ((0, 0), (40, 40), (40.0, 40), (99.6, 100), (100, 100)):
            result = importIFCHelper.getTransparency((1.0, 0.5, 0.0, value))
            self.assertEqual(result, expected)
            self.assertIsInstance(result, int)

    def test_value_is_clamped(self):
        self.assertEqual(importIFCHelper.getTransparency((0, 0, 0, -5)), 0)
        self.assertEqual(importIFCHelper.getTransparency((0, 0, 0, 150)), 100)

    def test_accepted_by_the_property(self):
        """ViewObject.Transparency is a percentage that rejects floats"""

        if not FreeCAD.GuiUp:
            self.skipTest("needs the GUI")
        doc = FreeCAD.newDocument("TestTransparency")
        try:
            obj = doc.addObject("Part::Feature", "Box")
            obj.ViewObject.Transparency = importIFCHelper.getTransparency((1.0, 0.5, 0.0, 40))
            self.assertEqual(obj.ViewObject.Transparency, 40)
        finally:
            FreeCAD.closeDocument(doc.Name)

    @unittest.skipIf(ifcopenshell is None, "needs ifcopenshell")
    def test_round_trip_transparent_material(self):
        if not FreeCAD.GuiUp:
            self.skipTest("needs the GUI")

        import Arch
        from importers import exportIFC, importIFC

        source = FreeCAD.newDocument("IfcTransparentMaterialSource")
        self.addCleanup(FreeCAD.closeDocument, source.Name)
        wall = Arch.makeWall(length=1000, width=200, height=2500)
        wall.Label = "TransparentWall"
        wall.Material = Arch.makeMaterial(name="TransparentMaterial", transparency=40)
        wall.ViewObject.Transparency = 40
        source.recompute()

        with TemporaryDirectory() as directory:
            path = str(Path(directory) / "transparent-wall.ifc")
            exportIFC.export([wall], path)
            model = ifcopenshell.open(path)
            self.assertIn(
                0.4, [style.Transparency for style in model.by_type("IfcSurfaceStyleRendering")]
            )

            target = FreeCAD.newDocument("IfcTransparentMaterialImported")
            self.addCleanup(FreeCAD.closeDocument, target.Name)
            preferences = importIFCHelper.getPreferences()
            preferences.update(MULTICORE=False, MERGE_MODE_ARCH=0, CREATE_CLONES=False)
            importIFC.insert(path, target.Name, preferences=preferences)
            target.recompute()

        imported = target.getObjectsByLabel("TransparentWall")
        self.assertEqual(len(imported), 1)
        self.assertTrue(imported[0].Material)
        transparency = imported[0].ViewObject.Transparency
        self.assertIsInstance(transparency, int)
        self.assertEqual(transparency, 40)
