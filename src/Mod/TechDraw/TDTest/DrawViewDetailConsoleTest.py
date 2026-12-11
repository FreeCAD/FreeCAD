# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD

from .TechDrawTestUtilities import createPageWithSVGTemplate


class DrawViewDetailConsoleTest(unittest.TestCase):
    """Detail views made without the GUI.

    Without the GUI the detail cut runs in the main thread. It must not also be
    started on a worker thread: that thread was never reported finished, so the
    detail ignored later changes, and it could still be running when the
    program exited, which aborted FreeCADCmd."""

    def setUp(self):
        self.document = FreeCAD.newDocument("TDDetailConsole")
        box = self.document.addObject("Part::Box", "Box")
        self.page = createPageWithSVGTemplate(self.document)
        self.view = self.document.addObject("TechDraw::DrawViewPart", "View")
        self.page.addView(self.view)
        self.view.Source = [box]
        self.document.recompute()

    def tearDown(self):
        FreeCAD.closeDocument(self.document.Name)

    def _addDetail(self, name, radius):
        detail = self.document.addObject("TechDraw::DrawViewDetail", name)
        detail.BaseView = self.view
        detail.Direction = self.view.Direction
        detail.XDirection = self.view.XDirection
        detail.AnchorPoint = FreeCAD.Vector(5.0, 5.0, 0.0)  # a corner of the 10 mm box
        detail.Radius = radius
        self.page.addView(detail)
        self.document.recompute()
        return detail

    def testDetailFollowsChanges(self):
        """A detail recomputed without the GUI must pick up a changed Radius."""
        detail = self._addDetail("Detail", 20.0)  # takes in the whole box
        self.assertEqual(len(detail.getVisibleEdges()), 4)

        detail.Radius = 3.0
        self.document.recompute()

        fresh = self._addDetail("FreshDetail", 3.0)
        self.assertEqual(
            len(detail.getVisibleEdges()),
            len(fresh.getVisibleEdges()),
            "Detail did not update after its Radius changed",
        )
        self.assertTrue("Up-to-date" in detail.State)


if __name__ == "__main__":
    unittest.main()
