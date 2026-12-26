# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import FreeCAD
import Path
import Path.Dressup.Gui.Boundary2 as PathBoundary2
import Path.Main.Job as PathJob
import Path.Op.Profile as PathProfile
from CAMTests.PathTestUtils import PathTestBase


class TestPathDressupBoundary2(PathTestBase):
    """A profile stepping down at one corner, with the far side outside the boundary."""

    def setUp(self):
        self.doc = FreeCAD.newDocument("TestPathDressupBoundary2")
        box = self.doc.addObject("Part::Box", "Box")
        box.Length, box.Width, box.Height = 100, 100, 50
        self.doc.recompute()
        self.job = PathJob.Create("Job", [box], None)

        self.op = PathProfile.Create("Profile", parentJob=self.job)
        for prop, value in (("StartDepth", 50), ("FinalDepth", 20), ("StepDown", 10)):
            self.op.setExpression(prop, None)
            setattr(self.op, prop, value)
        self.op.UseStartPoint = True  # step down at the corner near the origin

        self.limit = self.doc.addObject("Part::Box", "Limit")
        self.limit.Length, self.limit.Width, self.limit.Height = 200, 130, 100
        self.limit.Placement.Base = FreeCAD.Vector(-50, -50, 0)  # up to Y = 80

        self.dressup = self.doc.addObject("Path::FeaturePython", "Boundary2")
        PathBoundary2.ObjectDressup(self.dressup, self.op)
        self.job.Proxy.addOperation(self.dressup, self.op)
        self.dressup.Boundary = self.limit

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def cuts(self):
        self.doc.recompute()
        pos, pts = FreeCAD.Vector(), []
        for cmd in self.dressup.Path.Commands:
            pos = Path.Geom.commandEndPoint(cmd, pos)
            if cmd.Name in ("G1", "G2", "G3") and pos.z < 50:
                pts.append(pos)
        return pts

    def assertStepsDown(self, pts):
        depths = [p.z for p in pts]
        self.assertEqual(depths, sorted(depths, reverse=True), "cut a deeper layer first")
        self.assertRoughly(depths[-1], 20)

    def test_insideKeepsTheLayerOrder(self):
        pts = self.cuts()
        self.assertTrue(all(p.y <= 80 + 1e-6 for p in pts))
        self.assertStepsDown(pts)

    def test_outsideKeepsTheLayerOrder(self):
        self.dressup.Side = "Outside"
        pts = self.cuts()
        self.assertTrue(all(p.y >= 80 - 1e-6 for p in pts))
        self.assertStepsDown(pts)
