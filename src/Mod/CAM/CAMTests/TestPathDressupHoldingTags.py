# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2016 sliptonic <shopinthewoods@gmail.com>               *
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

import CAMTests.PathTestUtils as PathTestUtils
import FreeCAD
import Part
import Path
import math

from types import SimpleNamespace
from FreeCAD import Vector
from Path.Dressup.Tags import Create, MapWireToTag, PathData, Tag


class TestHoldingTags(PathTestUtils.PathTestBase):
    """Unit tests for the HoldingTags dressup."""

    def test00(self):
        """Check Tag origin."""
        tag = Tag(0, 77, 13, 4, 5, 90, True)
        self.assertCoincide(tag.originAt(3), Vector(77, 13, 3))

    def test01(self):
        """Verify solid for a 90 degree tag is a cylinder."""
        tag = Tag(0, 100, 200, 4, 5, 90, 0, True)
        tag.createSolidsAt(17, 0)

        self.assertIsNotNone(tag.solid)
        self.assertCylinderAt(tag.solid, Vector(100, 200, 17 - 5 * 0.01), 2, 5 * 1.01)

    def test02(self):
        """Verify trapezoidal tag has a cone shape with a lid."""
        tag = Tag(0, 0, 0, 18, 5, 45, 0, True)
        tag.createSolidsAt(0, 0)

        self.assertIsNotNone(tag.solid)
        self.assertConeAt(tag.solid, Vector(0, 0, -0.05), 9, 3.95, 5.05)

    def test03(self):
        """Verify pointy cone shape of tag with pointy end if width, angle and height match up."""
        tag = Tag(0, 0, 0, 10, 5, 45, 0, True)
        tag.createSolidsAt(0, 0)
        self.assertIsNotNone(tag.solid)
        h = 5 * 1.01
        self.assertConeAt(tag.solid, Vector(0, 0, -h * 0.01), 5, 0, h)

    def test04(self):
        """Verify height adjustment if tag isn't wide eough for angle."""
        tag = Tag(0, 0, 0, 5, 17, 60, 0, True)
        tag.createSolidsAt(0, 0)
        self.assertIsNotNone(tag.solid)
        h = 2.5 * math.tan((60 / 180.0) * math.pi) * 1.01
        print(h)
        self.assertConeAt(tag.solid, Vector(0, 0, -h * 0.01), 2.5, 0, h)


class TestHoldingTagsFeed(PathTestUtils.PathTestBase):
    """Tags keep the feed rate of the moves they leave alone."""

    def setUp(self):
        import Path.Main.Job as PathJob

        self.doc = FreeCAD.newDocument("TestHoldingTagsFeed")
        box = self.doc.addObject("Part::Box", "Box")
        box.Length, box.Width, box.Height = 100, 60, 10
        self.doc.recompute()
        self.job = PathJob.Create("Job", [box], None)

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def test00(self):
        """Ramps under the tags keep the tool controller's ramp feed."""
        import Path.Dressup.Gui.RampEntry as PathRampEntry
        import Path.Op.Custom as PathCustom

        tc = self.job.Tools.Group[0]
        tc.HorizFeed = 2900 / 60
        tc.VertFeed = 500 / 60
        tc.setExpression("RampFeed", None)
        tc.RampFeed = 1400 / 60

        op = PathCustom.Create("Custom", parentJob=self.job)
        op.Gcode = [
            "G0 X0 Y0 Z5",
            "G1 Z-3",
            "G1 X100",
            "G1 Y60",
            "G1 X0",
            "G1 Y0",
            "G1 Z-6",
            "G1 X100",
            "G1 Y60",
            "G1 X0",
            "G1 Y0",
            "G0 Z5",
        ]
        ramp = self.doc.addObject("Path::FeaturePython", "DressupRampEntry")
        proxy = PathRampEntry.ObjectDressup(ramp, op)
        self.job.Proxy.addOperation(ramp, op)
        proxy.setup(ramp)
        ramp.Angle = 3
        self.doc.recompute()

        tags = Create(ramp)
        self.doc.recompute()
        self.assertTrue(tags.Positions)

        def feedMoves(path):
            """{(start, end): F} of every feed move."""
            moves = {}
            pos = (0, 0, 0)
            for cmd in path.Commands:
                end = tuple(round(cmd.Parameters.get(k, p), 3) for k, p in zip("XYZ", pos))
                if cmd.Name in ("G1", "G2", "G3"):
                    moves[(pos, end)] = cmd.Parameters.get("F")
                pos = end
            return moves

        rampFeed = tc.RampFeed.Value
        before = feedMoves(ramp.Path)
        self.assertIn(rampFeed, before.values())
        kept = {move: f for move, f in feedMoves(tags.Path).items() if move in before}
        self.assertIn(rampFeed, kept.values())
        for move, f in kept.items():
            self.assertRoughly(f, before[move])

    def test01(self):
        """The part of a move before a tag keeps the move's feed rate."""
        tag = Tag(0, 50, 0, 10, 5, 90, 0, True)
        tag.createSolidsAt(0, 0)
        edge = Part.Edge(Part.LineSegment(Vector(0, 0, 1), Vector(100, 0, 1)))
        i = tag.intersects(edge, edge.FirstParameter)
        mapper = MapWireToTag(edge, tag, i, 5, hSpeed=40, vSpeed=8, tolerance=0.01, feed=12)
        self.assertTrue(mapper.commands)
        for cmd in mapper.commands:
            self.assertRoughly(cmd.Parameters["F"], 12)

    def test02(self):
        """A command that only sets F sets the feed rate of the moves after it."""
        path = Path.Path(
            [
                Path.Command("G0", {"Z": 5}),
                Path.Command("G1", {"Z": -3, "F": 1000}),
                Path.Command("G1", {"F": 300}),
                Path.Command("G1", {"X": 100}),
            ]
        )
        obj = SimpleNamespace(Base=SimpleNamespace(Name="Base", Path=path))
        self.assertEqual(PathData(obj).feeds, [None, 1000, 300])

    def test03(self):
        """App-level Tags.Create replaces its base operation in Job.Operations without GUI."""
        import Path.Op.Profile as PathProfile
        from Path.Post.Processor import PostProcessorFactory

        self.assertFalse(FreeCAD.GuiUp)
        op1 = PathProfile.Create("ProfileFirst", parentJob=self.job)
        op2 = PathProfile.Create("ProfileSecond", parentJob=self.job)
        self.doc.recompute()

        tags = Create(op1)
        self.doc.recompute()

        self.assertEqual(self.job.Operations.Group, [tags, op2])

        post = PostProcessorFactory.get_post_processor(self.job, "test")
        post.values["OUTPUT_COMMENTS"] = True
        post.values["SHOW_OPERATION_LABELS"] = True
        gcode = post.export()[0][1].splitlines()
        self.assertIn(f"(Begin operation: {tags.Label})", gcode)
        self.assertNotIn(f"(Begin operation: {op1.Label})", gcode)
