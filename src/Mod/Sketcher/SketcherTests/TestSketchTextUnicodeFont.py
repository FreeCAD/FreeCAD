# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import os
import shutil
import tempfile
import unittest

import FreeCAD
import Part
import Sketcher


class TestSketchTextUnicodeFont(unittest.TestCase):
    def setUp(self):
        font_source = os.path.join(
            FreeCAD.getResourceDir(),
            "Mod",
            "TechDraw",
            "Resources",
            "fonts",
            "osifont-lgpl3fe.ttf",
        )
        if not os.path.isfile(font_source):
            self.skipTest("Bundled osifont not found")

        self.temp_dir = tempfile.TemporaryDirectory()
        unicode_dir = os.path.join(self.temp_dir.name, "폰트")
        os.makedirs(unicode_dir)
        self.font_path = os.path.join(unicode_dir, "osifont-한글.ttf")
        shutil.copyfile(font_source, self.font_path)

        self.doc = FreeCAD.newDocument("TestSketchTextUnicodeFont")
        self.sketch = self.doc.addObject("Sketcher::SketchObject", "Sketch")
        self.sketch.addGeometry(
            Part.LineSegment(FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(10, 0, 0)), True
        )
        self.sketch.addConstraint(
            Sketcher.Constraint("Text", [0, 0], "A", self.font_path, True)
        )

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)
        self.temp_dir.cleanup()

    def test_text_geometry_with_unicode_font_path(self):
        self.sketch.setTextAndFont(0, "A", self.font_path, True, False)
        self.assertGreater(len(self.sketch.Geometry), 1)
