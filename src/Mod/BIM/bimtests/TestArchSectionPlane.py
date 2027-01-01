# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Furgo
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

import Arch
import ArchSectionPlane
import ArchVRM
import Draft
import Part
import WorkingPlane
import os
import FreeCAD as App
from bimtests import TestArchBase


class TestArchSectionPlane(TestArchBase.TestArchBase):

    def _makeBox(self, length=1000, width=2000, height=3000):
        box = self.document.addObject("Part::Box", "SectionPlaneFitBox")
        box.Length = length
        box.Width = width
        box.Height = height
        self.document.recompute()
        return box

    def _create_TD_page(self):
        tpath = os.path.join(
            App.getResourceDir(),
            "Mod",
            "TechDraw",
            "Templates",
            "Blank",
            "A3",
            "landscape",
            "A3_blank_landscape.svg",
        )
        page = App.ActiveDocument.addObject("TechDraw::DrawPage", "Page")
        template = App.ActiveDocument.addObject("TechDraw::DrawSVGTemplate", "Template")
        template.Template = tpath
        page.Template = template
        return page

    def test_makeSectionPlane(self):
        """Test the makeSectionPlane function."""
        operation = "Testing makeSectionPlane function"
        self.printTestMessage(operation)

        section_plane = Arch.makeSectionPlane(name="TestSectionPlane")
        self.assertIsNotNone(
            section_plane, "makeSectionPlane failed to create a section plane object."
        )
        self.assertEqual(
            section_plane.Label, "TestSectionPlane", "Section plane label is incorrect."
        )

    def testSectionPlaneFitUsesLocalAxesAfterRotateY(self):
        """Resize-to-fit dimensions follow the rotated section plane axes."""

        box = self._makeBox()
        placement = App.Placement(App.Vector(0, 0, 0), App.Rotation(App.Vector(0, 1, 0), 90))

        length, height = ArchSectionPlane.getSectionPlaneFit([box], placement)

        self.assertAlmostEqual(length, 3300)
        self.assertAlmostEqual(height, 2300)

    def testSectionPlaneFitCombinesMultipleObjects(self):
        """Resize-to-fit covers the combined bounds of all objects."""

        box = self._makeBox()
        second_box = self._makeBox()
        second_box.Placement.Base = App.Vector(2000, 500, -100)
        self.document.recompute()

        length, height = ArchSectionPlane.getSectionPlaneFit([box, second_box], App.Placement())

        self.assertAlmostEqual(length, 3300)
        self.assertAlmostEqual(height, 2800)

    def testSectionPlaneFitUsesLocalAxesAfterRotateZ(self):
        """Resize-to-fit handles in-plane rotations without swapping axes."""

        box = self._makeBox()
        placement = App.Placement(App.Vector(0, 0, 0), App.Rotation(App.Vector(0, 0, 1), 90))

        length, height = ArchSectionPlane.getSectionPlaneFit([box], placement)

        self.assertAlmostEqual(length, 2200)
        self.assertAlmostEqual(height, 1200)

    def testSectionPlaneCenterRecentersLocalBounds(self):
        """Recenter moves the placement base to the local bound-box center."""

        box = self._makeBox()
        placement = App.Placement(App.Vector(500, -250, 125), App.Rotation(App.Vector(0, 1, 0), 90))
        center = ArchSectionPlane.getSectionPlaneCenter([box], placement)
        recentered = App.Placement(center, placement.Rotation)

        local_boundbox = ArchSectionPlane.getSectionPlaneLocalBoundBox([box], recentered)

        self.assertAlmostEqual(local_boundbox.Center.x, 0)
        self.assertAlmostEqual(local_boundbox.Center.y, 0)
        self.assertAlmostEqual(local_boundbox.Center.z, 0)

    def testTechDrawViewGeneration(self):
        """Tests the whole TD view generation workflow"""

        # Create a few objects
        points = [App.Vector(0.0, 0.0, 0.0), App.Vector(2000.0, 0.0, 0.0)]
        line = Draft.make_wire(points)
        wall = Arch.makeWall(line, height=2000)
        wpl = App.Placement(App.Vector(500, 0, 1500), App.Vector(1, 0, 0), -90)
        win = Arch.makeWindowPreset(
            "Fixed",
            width=1000.0,
            height=1000.0,
            h1=50.0,
            h2=50.0,
            h3=50.0,
            w1=100.0,
            w2=50.0,
            o1=0.0,
            o2=50.0,
            placement=wpl,
        )
        win.Hosts = [wall]
        profile = Arch.makeProfile([169, "HEA", "HEA100", "H", 100.0, 96.0, 5.0, 8.0])
        column = Arch.makeStructure(profile, height=2000.0)
        column.Profile = "HEA100"
        column.Placement.Base = App.Vector(500.0, 600.0, 0.0)
        level = Arch.makeFloor()
        level.addObjects([wall, column])
        App.ActiveDocument.recompute()

        # Create a drawing view
        section = Arch.makeSectionPlane(level)
        drawing = Arch.make2DDrawing()
        view = Draft.make_shape_2d_view(section)
        cut = Draft.make_shape_2d_view(section)
        cut.InPlace = False
        cut.ProjectionMode = "Cutfaces"
        drawing.addObjects([view, cut])
        App.ActiveDocument.recompute()

        # Create a TD page
        page = self._create_TD_page()
        view = App.ActiveDocument.addObject("TechDraw::DrawViewDraft", "DraftView")
        view.Source = drawing
        page.addView(view)
        view.Scale = 1.0
        view.X = "20cm"
        view.Y = "15cm"
        App.ActiveDocument.recompute()
        assert True

    def testShape2DViewGeneration(self):
        """Tests Draft_Shape2DView face with hole creation"""

        # Create a wall based on a clock-wise wire starting at the lower left corner.
        # Such a wire would previously result in an invalid face in the Shape2DView.
        wire = Draft.make_wire(
            [
                App.Vector(0, 0, 0),
                App.Vector(0, 1000, 0),
                App.Vector(2000, 1000, 0),
                App.Vector(2000, 0, 0),
            ],
            closed=True,
        )
        wire.MakeFace = False
        wall = Arch.makeWall(wire, height=3000, width=200)
        App.ActiveDocument.recompute()

        section = Arch.makeSectionPlane(wall)
        shp_view = Draft.make_shape_2d_view(section)
        shp_view.InPlace = False
        shp_view.ProjectionMode = "Cutfaces"
        App.ActiveDocument.recompute()

        face = shp_view.Shape.Faces[0]
        self.assertTrue(face.isValid())

        area_expected = 1200 * 2200 - 800 * 1800
        self.assertAlmostEqual(face.Area, area_expected)

    def testTechDrawViewWindowSymbols(self):
        """Tests the display of plan symbols in a TD view from
        a section with 'Only Solids' set to true.
        Regression test for:
        https://github.com/FreeCAD/FreeCAD/pull/32672
        """

        door = Arch.makeWindowPreset(
            "Simple door",
            width=1000.0,
            height=2400.0,
            h1=50.0,
            h2=50.0,
            h3=50.0,
            w1=100.0,
            w2=50.0,
            o1=0.0,
            o2=50.0,
            placement=App.Placement(App.Vector(), App.Vector(1, 0, 0), 90),
        )
        door.SymbolPlan = True
        App.ActiveDocument.recompute()

        # Create a section
        section = Arch.makeSectionPlane(door)
        section.OnlySolids = True
        App.ActiveDocument.recompute()

        # Create a TD page
        page = self._create_TD_page()
        view = App.ActiveDocument.addObject("TechDraw::DrawViewArch", "BIMView")
        view.Source = section
        page.addView(view)
        App.ActiveDocument.recompute()
        self.assertTrue("A" in view.Symbol)

    def testCutVolumeClipWhenPlaneCutsNothing(self):
        """Clip and Depth still apply when the section plane cuts nothing."""

        box = Part.makeBox(10, 10, 10)
        above = Part.makePlane(4, 4, App.Vector(3, 3, 20))
        below = Part.makePlane(4, 4, App.Vector(3, 3, -20))

        self.assertEqual(Arch.getCutVolume(above, [box]), (None, None, None))

        cutvolume = Arch.getCutVolume(above, [box], clip=True)[1]
        self.assertAlmostEqual(box.cut(cutvolume).Volume, 160)

        cutvolume = Arch.getCutVolume(below, [box], clip=True)[1]
        self.assertAlmostEqual(box.cut(cutvolume).Volume, 0)

        cutvolume = Arch.getCutVolume(above, [box], depth=15)[1]
        self.assertAlmostEqual(box.cut(cutvolume).Volume, 500)

    def testSolidRendererKeepsSeparateFaces(self):
        """Faces that do not overlap any other face are drawn too."""

        def draw(*positions):
            renderer = ArchVRM.Renderer(WorkingPlane.PlaneBase())
            renderer.addShapes([Part.makeBox(8, 8, 1, App.Vector(pos)) for pos in positions])
            renderer.sort()
            return [face[0].CenterOfMass.z for face in renderer.faces]

        self.assertEqual(draw((0, 0, 0), (20, 0, 0), (40, 0, 0)), [1, 1, 1])

        order = draw((4, 4, 5), (0, 0, 0), (40, 0, 8))
        self.assertEqual(sorted(order), [1, 6, 9])
        self.assertLess(order.index(1), order.index(6))

        stacks = [(20 * i, 0, z) for i in range(40) for z in (5, 0)]
        self.assertEqual(len(draw(*stacks)), 80)
