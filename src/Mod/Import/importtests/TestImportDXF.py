# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 Furgo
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

"""DXF import tests."""

import math

import FreeCAD
import Import
import Part
from importtests.TestImportBase import TestImportBase
from importtests.fixtures import fixture_path

OPTIONS_PARENT = "User parameter:BaseApp/Preferences/Mod/Import"
OPTIONS_GROUP = "TestImportDXF"

# Value of ImportMode::IndividualShapes in App/dxf/ImpExpDxf.h: one shape per DXF entity.
INDIVIDUAL_SHAPES = 2


class TestImportDXF(TestImportBase):
    """Tests for the DXF importer."""

    def setUp(self):
        """Set the DXF import options, independent of the user's preferences."""
        super().setUp()
        # Reading the group creates it, so it is removed after each test.
        parent = FreeCAD.ParamGet(OPTIONS_PARENT)
        self.addCleanup(parent.RemGroup, OPTIONS_GROUP)
        options = parent.GetGroup(OPTIONS_GROUP)
        options.SetInt("DxfImportMode", INDIVIDUAL_SHAPES)
        # Layers are imported as Draft objects; disabled to keep these tests independent of Draft.
        options.SetBool("dxfUseDraftVisGroups", False)
        self.option_source = f"{OPTIONS_PARENT}/{OPTIONS_GROUP}"

    def test_read_lines(self):
        """Import four DXF lines forming a 10 x 5 rectangle as four edge shapes."""
        stats = Import.readDXF(
            fixture_path("rectangle_lines.dxf"), self.document.Name, True, self.option_source
        )

        self.assertEqual(stats["entityCounts"], {"LINE": 4})
        self.assertEqual(stats["totalEntitiesCreated"], 4)
        # The file declares millimeters, the unit of FreeCAD documents, so no scaling is applied.
        self.assertEqual(stats["finalScalingFactor"], 1.0)

        objects = self.document.Objects
        self.assertEqual(len(objects), 4)
        self.assertTrue(all(obj.isDerivedFrom("Part::Feature") for obj in objects))

        lengths = sorted(round(obj.Shape.Length, 6) for obj in objects)
        self.assertEqual(lengths, [5.0, 5.0, 10.0, 10.0])

        bound_box = objects[0].Shape.BoundBox
        for obj in objects[1:]:
            bound_box.add(obj.Shape.BoundBox)
        self.assertAlmostEqual(bound_box.XMin, 0.0)
        self.assertAlmostEqual(bound_box.YMin, 0.0)
        self.assertAlmostEqual(bound_box.XMax, 10.0)
        self.assertAlmostEqual(bound_box.YMax, 5.0)
        self.assertAlmostEqual(bound_box.ZLength, 0.0)

    def _read_polyline_meshes(self):
        """Import polyline_meshes.dxf and return its three shapes in file order."""
        stats = Import.readDXF(
            fixture_path("polyline_meshes.dxf"), self.document.Name, True, self.option_source
        )
        self.assertEqual(stats["entityCounts"], {"POLYLINE": 3})
        self.assertEqual(stats["totalEntitiesCreated"], 3)

        objects = self.document.Objects
        self.assertEqual(len(objects), 3)
        self.assertTrue(all(obj.isDerivedFrom("Part::Feature") for obj in objects))
        return [obj.Shape for obj in objects]

    def assertBoundBox(self, shape, minimum, maximum):
        """Check the shape's bounding box corners against (x, y, z) tuples."""
        box = shape.BoundBox
        corners = (box.XMin, box.YMin, box.ZMin, box.XMax, box.YMax, box.ZMax)
        for actual, expected in zip(corners, (*minimum, *maximum)):
            self.assertAlmostEqual(actual, expected)

    def test_read_polyface_mesh(self):
        """Import a polyface mesh cube as a shell of faces, without edges to its face records."""
        cube = self._read_polyline_meshes()[0]

        self.assertEqual(cube.ShapeType, "Shell")
        self.assertEqual(len(cube.Faces), 6)
        self.assertAlmostEqual(cube.Area, 600.0)
        # Face records carry a dummy location (0, 0, 0); it must not become part of the shape.
        self.assertBoundBox(cube, (40.0, 0.0, 0.0), (50.0, 10.0, 10.0))

    def test_read_polygon_mesh(self):
        """Import a 3 x 2 polygon mesh as two faces of a flat 10 x 10 grid."""
        grid = self._read_polyline_meshes()[1]

        self.assertEqual(len(grid.Faces), 2)
        self.assertAlmostEqual(grid.Area, 100.0)
        self.assertBoundBox(grid, (20.0, 0.0, 0.0), (30.0, 10.0, 0.0))

    def test_read_closed_3d_polyline(self):
        """Keep the POLYLINE closed flag when its VERTEX records have flags of their own."""
        triangle = self._read_polyline_meshes()[2]

        self.assertEqual(len(triangle.Edges), 3)
        self.assertAlmostEqual(triangle.Length, 20.0 + 10.0 * 2**0.5)
        self.assertBoundBox(triangle, (0.0, 0.0, 20.0), (10.0, 10.0, 20.0))

    def _read(self, fixture):
        return Import.readDXF(fixture_path(fixture), self.document.Name, True, self.option_source)

    def _links(self):
        return [obj for obj in self.document.Objects if obj.isDerivedFrom("App::Link")]

    def test_read_construction_lines(self):
        """Import XLINE and RAY as lines reaching 10 times the drawing size beyond their base."""
        stats = self._read("construction_lines_minsert.dxf")

        self.assertEqual(stats["entityCounts"]["XLINE"], 1)
        self.assertEqual(stats["entityCounts"]["RAY"], 1)
        # The drawing extents ($EXTMIN, $EXTMAX) span 100 x 50.
        reach = 10.0 * (100.0**2 + 50.0**2) ** 0.5
        objects = sorted(
            (
                obj
                for obj in self.document.Objects
                if obj.isDerivedFrom("Part::Feature") and obj.Shape.Length > 100.0
            ),
            key=lambda obj: obj.Shape.Length,
        )
        self.assertEqual(len(objects), 2)
        # Marked for the Draft post-processor, which moves them to the construction group.
        self.assertTrue(all(getattr(obj, "DxfConstruction", False) for obj in objects))
        ray, xline = (obj.Shape for obj in objects)
        self.assertAlmostEqual(xline.Length, 2.0 * reach)
        self.assertBoundBox(xline, (10.0 - reach, 10.0, 0.0), (10.0 + reach, 10.0, 0.0))
        # The RAY's direction (0, 2, 0) is not normalized in the file.
        self.assertAlmostEqual(ray.Length, reach)
        self.assertBoundBox(ray, (0.0, 0.0, 0.0), (0.0, reach, 0.0))

    def test_read_minsert_grid(self):
        """Import a MINSERT of 3 columns and 2 rows as six links to its block."""
        self._read("construction_lines_minsert.dxf")

        links = self._links()
        positions = sorted(
            (round(link.Placement.Base.x, 6), round(link.Placement.Base.y, 6)) for link in links
        )
        expected = sorted(
            (200.0 + 10.0 * column, 20.0 * row) for column in range(3) for row in range(2)
        )
        self.assertEqual(positions, expected)
        self.assertEqual(len({link.LinkedObject.Name for link in links}), 1)

    def test_read_angular_dimension_as_block(self):
        """Import an angular dimension, which has no Draft equivalent, as a link to its block."""
        FreeCAD.ParamGet(self.option_source).SetBool("dxftext", True)
        stats = self._read("lines_w_dimension.dxf")

        # Two lines meeting at a corner, a linear dimension along one of them and an angular
        # dimension (35 degrees) between them. Only the angular one is imported as a link.
        self.assertEqual(stats["entityCounts"]["DIMENSION"], 2)
        links = self._links()
        self.assertEqual(len(links), 1)
        # Block definitions are named "BLOCK_" + block name, made a valid object name.
        self.assertEqual(links[0].LinkedObject.Name, "BLOCK_DIMBLOCK2_Ebene_0")

        # The block draws the dimension's arc around the corner, across the 35 degrees.
        corner = FreeCAD.Vector(12707.63433944608, 26108.14702507286, 0.0)
        radius = 2435.693313358477
        arcs = [
            edge
            for edge in Part.getShape(links[0]).Edges
            if hasattr(edge.Curve, "Radius")
            and abs(edge.Curve.Radius - radius) < 1e-6
            and edge.Curve.Center.isEqual(corner, 1e-6)
        ]
        self.assertTrue(arcs)
        self.assertAlmostEqual(arcs[0].Length, radius * math.radians(35.0), places=3)
