# SPDX-License-Identifier: LGPL-2.1-or-later

import FreeCAD
import unittest
from .TechDrawTestUtilities import createPageWithSVGTemplate


class DrawPageDeleteTest(unittest.TestCase):
    def setUp(self):
        """Creates a page with a view and two dimensions"""
        self.document = FreeCAD.newDocument("TDPageDelete")
        box = self.document.addObject("Part::Box", "Box")
        self.page = createPageWithSVGTemplate(self.document)
        view = self.document.addObject("TechDraw::DrawViewPart", "View")
        self.page.addView(view)
        view.Source = [box]
        self.document.recompute()
        for name, edge, dimType in (("DimX", "Edge0", "DistanceX"), ("DimY", "Edge1", "DistanceY")):
            dimension = self.document.addObject("TechDraw::DrawViewDimension", name)
            self.page.addView(dimension)
            dimension.Type = dimType
            dimension.References2D = [(view, edge)]
        self.document.recompute()

    def tearDown(self):
        FreeCAD.closeDocument(self.document.Name)

    def testRemovePage(self):
        """Tests if the page's template, view and dimensions are removed with it"""
        self.document.removeObject(self.page.Name)
        self.assertEqual([obj.Name for obj in self.document.Objects], ["Box"])


if __name__ == "__main__":
    unittest.main()
