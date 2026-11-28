# SPDX-License-Identifier: LGPL-2.1-or-later
"""An offset complex section with a single arc profile cuts along the arc.

closeSingleEdgeProfile built the near side of the cutting tool from the chord
between the profile's end points. For a single curved edge the tool was then
bounded by that chord, so an arc whose chord lies outside the part removed the
whole part on one side and nothing on the other.
"""

import unittest

import FreeCAD
import Part
import TechDraw  # noqa: F401

from .TechDrawTestUtilities import createPageWithSVGTemplate


class DrawComplexSectionSingleArcTest(unittest.TestCase):
    def setUp(self):
        if FreeCAD.GuiUp:
            # with the gui the section is cut in threads
            self.skipTest("console mode only")
        self.doc = FreeCAD.newDocument("TDComplexSectionSingleArc")
        self.box = self.doc.addObject("Part::Box", "Box")
        self.page = createPageWithSVGTemplate(self.doc)
        self.view = self.doc.addObject("TechDraw::DrawViewPart", "View")
        self.page.addView(self.view)
        self.view.Source = [self.box]
        self.view.Direction = FreeCAD.Vector(0, 0, 1)
        self.doc.recompute()
        # Semicircle centred at (5, -5) with radius 10: it crosses the 10 mm box,
        # its chord y = -5 lies outside the box.
        self.profile = self.doc.addObject("Part::Feature", "ArcProfile")
        self.profile.Shape = Part.Wire(
            [
                Part.Arc(
                    FreeCAD.Vector(-5, -5, 5),
                    FreeCAD.Vector(5, 5, 5),
                    FreeCAD.Vector(15, -5, 5),
                ).toShape()
            ]
        )

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def _sectionEdges(self, normal):
        section = self.doc.addObject("TechDraw::DrawComplexSection", "ArcSection")
        self.page.addView(section)
        section.Source = [self.box]
        section.BaseView = self.view
        section.CuttingToolWireObject = self.profile
        section.ProjectionStrategy = "Offset"
        section.SectionNormal = normal
        section.Direction = normal
        section.ScaleType = "Custom"
        section.Scale = 1.0
        self.doc.recompute()
        return section.getVisibleEdges()

    def testArcProfileKeepsMaterialInsideTheArc(self):
        self.assertTrue(self._sectionEdges(FreeCAD.Vector(0, 1, 0)))

    def testArcProfileKeepsMaterialOutsideTheArc(self):
        self.assertTrue(self._sectionEdges(FreeCAD.Vector(0, -1, 0)))


if __name__ == "__main__":
    unittest.main()
