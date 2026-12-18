# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import FreeCAD
import Part

from SketcherTests.GuiTestCase import FreeCADGui, SketcherGuiTestCase


class TestSketchEditModifiedStateGui(SketcherGuiTestCase):
    def test_opening_and_closing_sketch_does_not_mark_document_modified(self):
        self.doc = FreeCAD.newDocument("SketchEditModifiedStateGuiTest")
        self.sketch = self.doc.addObject("Sketcher::SketchObject", "Sketch")
        self.sketch.addGeometry(
            Part.LineSegment(FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(10, 0, 0)),
            False,
        )
        self.doc.recompute()
        self.flush_gui()

        FreeCADGui.ActiveDocument.Modified = False
        self.flush_gui()

        FreeCADGui.ActiveDocument.setEdit(self.sketch.Name)
        self.flush_gui()

        self.assertFalse(FreeCADGui.ActiveDocument.Modified)

        FreeCADGui.ActiveDocument.resetEdit()
        self.flush_gui()

        self.assertFalse(FreeCADGui.ActiveDocument.Modified)
