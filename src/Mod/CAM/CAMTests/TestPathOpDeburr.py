# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2018 sliptonic
# SPDX-FileNotice: Part of the FreeCAD project.

################################################################################
#                                                                              #
#   FreeCAD is free software: you can redistribute it and/or modify            #
#   it under the terms of the GNU Lesser General Public License as             #
#   published by the Free Software Foundation, either version 2.1              #
#   of the License, or (at your option) any later version.                     #
#                                                                              #
#   FreeCAD is distributed in the hope that it will be useful,                 #
#   but WITHOUT ANY WARRANTY; without even the implied warranty                #
#   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                    #
#   See the GNU Lesser General Public License for more details.                #
#                                                                              #
#   You should have received a copy of the GNU Lesser General Public           #
#   License along with FreeCAD. If not, see https://www.gnu.org/licenses       #
#                                                                              #
################################################################################

import math

import FreeCAD
import Part
import Path
import Path.Base.Language as PathLanguage
import Path.Main.Job as PathJob
import Path.Op.Deburr as PathDeburr
from Path.Tool.toolbit import ToolBit
import CAMTests.PathTestUtils as PathTestUtils

if FreeCAD.GuiUp:
    import Path.Main.Gui.Job as PathJobGui

Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())
# Path.Log.trackModule(Path.Log.thisModule())


class MockToolBit(object):
    def __init__(self, name="t1", diameter=5.0):
        self.Diameter = diameter
        self.FlatRadius = 0
        self.CuttingEdgeAngle = 60


class TestPathOpDeburr(PathTestUtils.PathTestBase):
    def test00(self):
        """Verify chamfer depth and offset for an end mill."""
        tool = MockToolBit()
        tool.Diameter = 20
        tool.FlatRadius = 0
        tool.CuttingEdgeAngle = 180

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.01, tool, True)
        self.assertRoughly(0.01, depth)
        self.assertRoughly(9, offset)
        self.assertFalse(info)

        # legacy tools - no problem, same result
        tool.CuttingEdgeAngle = 0

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.01, tool, True)
        self.assertRoughly(0.01, depth)
        self.assertRoughly(9, offset)
        self.assertFalse(info)

    def test01(self):
        """Verify chamfer depth and offset for a 90 deg v-bit."""
        tool = MockToolBit()
        tool.FlatRadius = 0
        tool.CuttingEdgeAngle = 90

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0, tool, True)
        self.assertRoughly(1, depth)
        self.assertRoughly(0, offset)
        self.assertFalse(info)

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.2, tool, True)
        self.assertRoughly(1.2, depth)
        self.assertRoughly(0.2, offset)
        self.assertFalse(info)

    def test02(self):
        """Verify chamfer depth and offset for a 90 deg v-bit with non 0 flat radius."""
        tool = MockToolBit()
        tool.FlatRadius = 0.3
        tool.CuttingEdgeAngle = 90

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0, tool, True)
        self.assertRoughly(1, depth)
        self.assertRoughly(0.3, offset)
        self.assertFalse(info)

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(2, 0.2, tool, True)
        self.assertRoughly(2.2, depth)
        self.assertRoughly(0.5, offset)
        self.assertFalse(info)

    def test03(self):
        """Verify chamfer depth and offset for a 60 deg v-bit with non 0 flat radius."""
        tool = MockToolBit()
        tool.FlatRadius = 0.1
        tool.CuttingEdgeAngle = 60

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.5, tool, True)
        self.assertRoughly(2.232051, depth)
        self.assertRoughly(0.388675, offset)
        self.assertFalse(info)

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(3, 1, tool, True)
        self.assertRoughly(6.196153, depth)
        self.assertRoughly(0.677350, offset)
        self.assertFalse(info)

    def test04(self):
        """Verify chamfer depth and offset for a 30 deg v-bit with non 0 flat radius."""
        tool = MockToolBit()
        tool.FlatRadius = 0.1
        tool.CuttingEdgeAngle = 30

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.5, tool, True)
        self.assertRoughly(4.232051, depth)
        self.assertRoughly(0.233975, offset)
        self.assertFalse(info)

        depth, offset, __, info = PathDeburr.toolDepthAndOffset(3, 1, tool, True)
        self.assertRoughly(12.196155, depth)
        self.assertRoughly(0.367949, offset)
        self.assertFalse(info)

    def test10(self):
        """Verify missing cutting edge angle info prints only once."""

        class FakeEndmill(object):
            def __init__(self, dia):
                self.Diameter = dia

        tool = FakeEndmill(10)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, True)
        self.assertRoughly(0.1, depth)
        self.assertRoughly(4, offset)
        self.assertTrue(info)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, not info)
        self.assertRoughly(0.1, depth)
        self.assertRoughly(4, offset)
        self.assertTrue(info)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, not info)
        self.assertRoughly(0.1, depth)
        self.assertRoughly(4, offset)
        self.assertTrue(info)

    def test11(self):
        """Verify missing tip diameter info prints only once."""

        class FakePointyBit(object):
            def __init__(self, dia, angle):
                self.Diameter = dia
                self.CuttingEdgeAngle = angle

        tool = FakePointyBit(10, 90)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, True)
        self.assertRoughly(1.1, depth)
        self.assertRoughly(0.1, offset)
        self.assertTrue(info)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, not info)
        self.assertRoughly(1.1, depth)
        self.assertRoughly(0.1, offset)
        self.assertTrue(info)
        depth, offset, __, info = PathDeburr.toolDepthAndOffset(1, 0.1, tool, not info)
        self.assertRoughly(1.1, depth)
        self.assertRoughly(0.1, offset)
        self.assertTrue(info)

    def setUp(self):
        self.doc = FreeCAD.newDocument()
        FreeCAD.setActiveDocument(self.doc.Name)

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def _deburr_top(self, shape, tool_diameter):
        """Add shape to self.doc and return a Deburr op on its upward-facing top face."""
        part = self.doc.addObject("Part::Feature", "Part")
        part.Shape = shape

        sub_name = None
        for i, face in enumerate(shape.Faces):
            u0, u1, v0, v1 = face.ParameterRange
            normal = face.normalAt((u0 + u1) / 2, (v0 + v1) / 2)
            if Path.Geom.compareVecs(normal, FreeCAD.Vector(0, 0, 1), exact=True):
                sub_name = f"Face{i + 1}"
                break

        assert sub_name, "Could not find an upward-facing top face on shape"

        job = PathJob.Create(f"Job_{self._testMethodName}", [part], None)
        if FreeCAD.GuiUp:
            job.ViewObject.Proxy = PathJobGui.ViewProvider(job.ViewObject)

        chamfer_bit = ToolBit.from_file(
            FreeCAD.getHomePath() + "Mod/CAM/Tools/Bit/90degree_Vbit.fctb"
        )
        chamfer_tool = chamfer_bit.attach_to_doc(doc=self.doc)
        chamfer_tool.Diameter = tool_diameter
        job.Tools.Group[0].Tool = chamfer_tool

        deburr = PathDeburr.Create("Deburr", parentJob=job)
        deburr.Base = [(part, [sub_name])]
        deburr.recompute()

        return deburr

    def _get_cutting_length(self, deburr, top_z, tool_diameter):
        """Return total length of horizontal non-rapid moves, asserting all cuts are within tool_radius of top_z."""
        total = 0.0
        last = FreeCAD.Vector(0.0, 0.0, 0.0)
        for cmd in deburr.Path.Commands:
            instr = PathLanguage.Maneuver.InstructionFromCommand(cmd, last)
            end = instr.positionEnd()
            if instr.isMove() and not instr.isRapid() and Path.Geom.isRoughly(last.z, end.z):
                z = end.z
                self.assertGreaterEqual(z, top_z - tool_diameter / 2)
                self.assertLessEqual(z, top_z)
                total += instr.pathLength()
            last = end
        return total

    def test_deburr_cylinder(self):
        radius = 10
        height = 20
        tool_diameter = 5

        deburr = self._deburr_top(Part.makeCylinder(radius, height), tool_diameter)
        length = self._get_cutting_length(deburr, height, tool_diameter)

        self.assertGreater(length, 2 * math.pi * radius)
        self.assertLess(length, 2 * math.pi * (radius + tool_diameter / 2))

    def test_deburr_cube(self):
        side = 20
        tool_diameter = 5

        deburr = self._deburr_top(Part.makeBox(side, side, side), tool_diameter)
        length = self._get_cutting_length(deburr, side, tool_diameter)

        self.assertGreater(length, 4 * side)
        self.assertLess(length, 4 * side + math.pi * tool_diameter)

    def _plate(self):
        """A 100 x 60 x 10 plate with rounded corners and a notch with rounded inner corners in
        its front, its top outline chamfered 1 mm; and the outline before the chamfer."""
        outline = Part.Face(
            Part.Wire(
                Part.makePolygon(
                    [
                        FreeCAD.Vector(0, 0, 0),
                        FreeCAD.Vector(35, 0, 0),
                        FreeCAD.Vector(35, 15, 0),
                        FreeCAD.Vector(65, 15, 0),
                        FreeCAD.Vector(65, 0, 0),
                        FreeCAD.Vector(100, 0, 0),
                        FreeCAD.Vector(100, 60, 0),
                        FreeCAD.Vector(0, 60, 0),
                        FreeCAD.Vector(0, 0, 0),
                    ]
                ).Edges
            )
        )
        plate = outline.extrude(FreeCAD.Vector(0, 0, 10))
        # round the vertical corner edges: the outer ones convex, the notch's inner ones concave
        corners = [e for e in plate.Edges if Path.Geom.isRoughly(e.BoundBox.ZLength, 10)]
        plate = plate.makeFillet(3, corners)
        top = [e for e in plate.Edges if Path.Geom.isRoughly(e.BoundBox.ZMin, 10)]
        return plate.makeChamfer(1, top)

    def _deburr_faces(self, shape, subs):
        part = self.doc.addObject("Part::Feature", "Part")
        part.Shape = shape
        job = PathJob.Create(f"Job_{self._testMethodName}", [part], None)
        if FreeCAD.GuiUp:
            job.ViewObject.Proxy = PathJobGui.ViewProvider(job.ViewObject)
        bit = ToolBit.from_file(FreeCAD.getHomePath() + "Mod/CAM/Tools/Bit/90degree_Vbit.fctb")
        job.Tools.Group[0].Tool = bit.attach_to_doc(doc=self.doc)
        deburr = PathDeburr.Create("Deburr", parentJob=job)
        model = job.Model.Group[0]
        deburr.Base = [(model, subs)]
        deburr.recompute()
        return deburr, model

    def _cuts(self, deburr):
        """The ends of the deburr's level cutting moves, and their length."""
        points, length = [], 0.0
        last = FreeCAD.Vector()
        for cmd in deburr.Path.Commands:
            instr = PathLanguage.Maneuver.InstructionFromCommand(cmd, last)
            end = instr.positionEnd()
            if instr.isMove() and not instr.isRapid() and Path.Geom.isRoughly(last.z, end.z):
                points.append(end)
                length += instr.pathLength()
            last = end
        return points, length

    def _chamfer_faces(self, shape):
        names = []
        for i, face in enumerate(shape.Faces):
            u0, u1, v0, v1 = face.ParameterRange
            z = face.normalAt((u0 + u1) / 2, (v0 + v1) / 2).z
            if 0.1 < z < 0.99:
                names.append(f"Face{i + 1}")
        return names

    def test_deburr_chamfer_faces_with_arcs(self):
        """Chamfer faces along an outline with convex and concave corner arcs: the tool goes
        round all of it on the outside, the concave arcs do not turn it to the inside."""
        plate = self._plate()
        faces = self._chamfer_faces(plate)
        self.assertEqual(len(faces), 16)  # 8 straight, 6 convex and 2 concave corners
        deburr, model = self._deburr_faces(plate, faces)
        points, length = self._cuts(deburr)
        self.assertTrue(points)
        outline = Part.Face(
            Part.Wire(
                Part.makePolygon(
                    [
                        FreeCAD.Vector(0, 0, 0),
                        FreeCAD.Vector(35, 0, 0),
                        FreeCAD.Vector(35, 15, 0),
                        FreeCAD.Vector(65, 15, 0),
                        FreeCAD.Vector(65, 0, 0),
                        FreeCAD.Vector(100, 0, 0),
                        FreeCAD.Vector(100, 60, 0),
                        FreeCAD.Vector(0, 60, 0),
                        FreeCAD.Vector(0, 0, 0),
                    ]
                ).Edges
            )
        )
        for p in points:
            flat = FreeCAD.Vector(p.x, p.y, 0)
            self.assertFalse(outline.isInside(flat, 0.01, True), f"{p} is inside the part")
        self.assertEqual(deburr.Side, "Outside")
        # all the way round: about the outline's length
        self.assertGreater(length, 0.9 * outline.OuterWire.Length)

    def test_deburr_chamfer_faces_moved(self):
        """The same plate moved up an odd amount gives the same path, moved."""
        plate = self._plate()
        faces = self._chamfer_faces(plate)
        flat, _ = self._deburr_faces(plate, faces)
        moved = plate.copy()
        moved.translate(FreeCAD.Vector(0, 0, 18.4567))
        high, _ = self._deburr_faces(moved, faces)
        self.assertRoughly(self._cuts(high)[1], self._cuts(flat)[1], 0.01)

    def test_deburr_countersunk_hole(self):
        """A countersunk hole's chamfer face still cuts inside the hole."""
        box = Part.makeBox(40, 40, 10).cut(Part.makeCylinder(6, 10, FreeCAD.Vector(20, 20, 0)))
        rim = [
            e
            for e in box.Edges
            if isinstance(e.Curve, Part.Circle) and Path.Geom.isRoughly(e.BoundBox.ZMin, 10)
        ]
        shape = box.makeChamfer(1, rim)
        faces = self._chamfer_faces(shape)
        self.assertEqual(len(faces), 1)
        deburr, _ = self._deburr_faces(shape, faces)
        points, _ = self._cuts(deburr)
        self.assertTrue(points)
        for p in points:
            self.assertLess((FreeCAD.Vector(p.x, p.y, 0) - FreeCAD.Vector(20, 20, 0)).Length, 6)
        self.assertEqual(deburr.Side, "Inside")
