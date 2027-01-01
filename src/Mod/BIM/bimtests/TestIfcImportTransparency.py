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

import unittest

import FreeCAD

from importers import importIFCHelper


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
