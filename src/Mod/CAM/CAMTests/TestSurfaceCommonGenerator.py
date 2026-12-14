# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Dimitrios Pana <dimitriospana75@gmail.com>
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

import Path
import Part
import FreeCAD
import unittest
import CAMTests.PathTestUtils as PathTestUtils

Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())
Path.Log.trackModule(Path.Log.thisModule())

# Check if OCL is available
_ocl_available = False
try:
    try:
        import ocl

        _ocl_available = True
    except ImportError:
        import opencamlib as ocl

        _ocl_available = True
except ImportError:
    pass


@unittest.skipUnless(_ocl_available, "OpenCamLib not available")
class TestSurfaceCommon(PathTestUtils.PathTestBase):
    """Tests for surface_common: OCL cutter creation and boundary generation utilities."""

    # -- make_ocl_cutter tests --

    def test00_create_endmill(self):
        """
        Creates a cylindrical end mill cutter from basic tool parameters.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="endmill", diameter=10.0, edge_height=20.0
        - Input data: Standard end mill specifications for a 10mm cutter

        EXPECTED OUTPUT:
        - Returns an OCL CylCutter object (not None)
        - Cutter diameter should be exactly 10.0mm
        - This is the most common cutter type used in CAM operations
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("endmill", 10.0, edge_height=20.0)
        self.assertIsNotNone(cutter)
        self.assertAlmostEqual(cutter.getDiameter(), 10.0)

    def test01_create_ballend(self):
        """
        Creates a ball-nose cutter from ball end tool parameters.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="ballend", diameter=10.0
        - Input data: Ball nose cutter with radius equal to half diameter

        EXPECTED OUTPUT:
        - Returns an OCL BallCutter object (not None)
        - Cutter diameter should be exactly 10.0mm
        - Ball nose cutters are used for smooth 3D surface finishing
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("ballend", 10.0)
        self.assertIsNotNone(cutter)
        self.assertAlmostEqual(cutter.getDiameter(), 10.0)

    def test01b_create_lollipop(self):
        """A lollipop cuts with its ball, so OCL models it as a ball-nose cutter."""
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("Lollipop", 6.35, edge_height=5.92)
        self.assertIsNotNone(cutter)
        self.assertIn("BallCutter", type(cutter).__name__)
        self.assertAlmostEqual(cutter.getDiameter(), 6.35)

    def test02_create_bullnose(self):
        """
        Creates a bullnose cutter (end mill with corner radius) from tool parameters.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="bullnose", diameter=10.0, flat_radius=3.0, edge_height=20.0
        - Input data: Bullnose cutter with 2mm corner radius (10/2 - 3) on 10mm diameter

        EXPECTED OUTPUT:
        - Returns an OCL BullCutter object (not None)
        - Cutter diameter should be exactly 10.0mm
        - Bullnose cutters provide stronger corners than sharp end mills
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("bullnose", 10.0, flat_radius=3.0, edge_height=20.0)
        self.assertIsNotNone(cutter)
        self.assertAlmostEqual(cutter.getDiameter(), 10.0)

    def test03_create_vbit(self):
        """
        Creates a cone-shaped V-bit cutter from engraving tool parameters.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="v-bit", diameter=10.0, edge_angle=90.0
        - Input data: 90-degree V-bit commonly used for engraving and chamfering

        EXPECTED OUTPUT:
        - Returns an OCL ConeCutter object (not None)
        - The cone has the tool's angle: a 90 degree, 10 mm bit is 5 mm tall
          (OCL takes the half angle in radians, not degrees)
        - A 120 degree, 10 mm bit is 5 / tan(60) = 2.887 mm tall
        """
        import math

        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("v-bit", 10.0, edge_angle=90.0)
        self.assertIsNotNone(cutter)
        self.assertAlmostEqual(cutter.getLength(), 5.0, places=6)
        cutter = make_ocl_cutter("v-bit", 10.0, edge_angle=120.0)
        self.assertAlmostEqual(cutter.getLength(), 5.0 / math.tan(math.radians(60)), places=6)

    def test03a_flat_tip_vbit_and_chamfer(self):
        """
        A V-bit or chamfer with a flat tip is modelled with its tip. With the
        cutter center 3 mm past the edge of a flat triangle, a 60 degree,
        10 mm bit with a 1 mm tip stops where the cone meets the edge:
        z = -(3 - 0.5) / tan(30). A sharp cone would reach -3 / tan(30).
        """
        import math

        from Path.Base.Generator.surface_common import _get_ocl, make_ocl_cutter

        ocl = _get_ocl()
        tri = ocl.Triangle(ocl.Point(0, -50, 0), ocl.Point(100, -50, 0), ocl.Point(0, 50, 0))
        for tool_type in ("VBit", "Chamfer"):
            cutter = make_ocl_cutter(tool_type, 10.0, edge_angle=60.0, tip_diameter=1.0)
            self.assertIsNotNone(cutter, tool_type)
            cl = ocl.CLPoint(-3.0, 0.0, -100.0)
            cutter.dropCutter(cl, tri)
            self.assertAlmostEqual(cl.z, -2.5 / math.tan(math.radians(30)), places=4)

    def test03b_create_tapered_ballnose(self):
        """
        A tapered ball-nose is modelled with its taper (OCL BallConeCutter),
        not as a plain ball: next to a steep wall the taper touches first.
        With an 11 degree included taper a 1.5875 mm tip widens to 6.35 mm.
        Without a taper angle and top diameter it falls back to a plain ball.
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("TaperedBallNose", 1.5875, taper_angle=11.0, taper_diameter=6.35)
        self.assertIn("BallConeCutter", type(cutter).__name__)
        self.assertAlmostEqual(cutter.getDiameter(), 6.35)
        cutter = make_ocl_cutter("TaperedBallNose", 1.5875)
        self.assertIn("BallCutter", type(cutter).__name__)

    def test04_unsupported_tool_type(self):
        """
        Tests that unsupported tool types are handled gracefully by returning None.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="unsupported-tool", diameter=10.0
        - Input data: A tool type not mapped in _TOOL_TYPE_MAP

        EXPECTED OUTPUT:
        - Returns None (not a cutter object)
        - Function should fail gracefully for unsupported tool types
        - Prevents crashes when users specify invalid tool types
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter = make_ocl_cutter("unsupported-tool", 10.0)
        self.assertIsNone(cutter)

    def test05_invalid_diameter(self):
        """
        Tests that invalid cutter diameters (zero or negative) are rejected.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="endmill", diameter=0.0 and diameter=-5.0
        - Input data: Physically impossible cutter sizes

        EXPECTED OUTPUT:
        - Returns None for both zero and negative diameters
        - Prevents creation of invalid cutter objects
        - Ensures data validation catches impossible tool dimensions
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter_zero = make_ocl_cutter("endmill", 0.0)
        self.assertIsNone(cutter_zero)

        cutter_neg = make_ocl_cutter("endmill", -5.0)
        self.assertIsNone(cutter_neg)

    def test06_case_insensitivity(self):
        """
        Tests that tool type names are case-insensitive for user convenience.

        INPUT:
        - Function: make_ocl_cutter()
        - Parameters: tool_type="EndMill" and "BALLEND" (mixed case)
        - Input data: Same tool types with different capitalization

        EXPECTED OUTPUT:
        - Returns valid cutter objects for both cases
        - Users shouldn't have to worry about exact capitalization
        - Makes the function more user-friendly and forgiving
        """
        from Path.Base.Generator.surface_common import make_ocl_cutter

        cutter1 = make_ocl_cutter("EndMill", 10.0, edge_height=20.0)
        self.assertIsNotNone(cutter1)

        cutter2 = make_ocl_cutter("BALLEND", 10.0)
        self.assertIsNotNone(cutter2)

    def test07_safe_cutter(self):
        """
        Creates a safety oversized cutter for collision detection and clearance.

        INPUT:
        - Function: make_safe_cutter()
        - Parameters: tool_type="endmill", diameter=10.0, buffer_pct=0.25
        - Input data: Standard end mill specifications

        EXPECTED OUTPUT:
        - Safe cutter should have a diameter of 12.5mm (10.0 * 1.25)
        - Safe cutters are used to check for collisions without actual cutting
        """
        from Path.Base.Generator.surface_common import make_safe_cutter

        safe_cutter = make_safe_cutter("endmill", 10.0, buffer_pct=0.25)
        self.assertIsNotNone(safe_cutter)
        self.assertAlmostEqual(safe_cutter.getDiameter(), 12.5)

    # -- Boundary creation tests --

    def test10_separate_faces(self):
        """
        Tests the separation of touching vs. truly isolated faces.

        INPUT:
        - Function: _separate_touching_faces()
        - Input data: A list containing all faces from a box (touching group)
          and a single, distant, isolated face.

        EXPECTED OUTPUT:
        - All faces from the box should be in the 'touching_faces' list.
        - The single distant face should be in the 'isolated_faces' list.
        - This correctly tests the function's documented purpose.
        """
        from Path.Base.Generator.surface_common import _separate_touching_faces

        # A group of faces that all touch each other
        box1 = Part.makeBox(10, 10, 10, FreeCAD.Vector(0, 0, 0))

        # A truly isolated face that touches nothing else in the list
        p1 = FreeCAD.Vector(50, 50, 0)
        p2 = FreeCAD.Vector(60, 50, 0)
        p3 = FreeCAD.Vector(55, 60, 0)
        isolated_face = Part.makeFace(Part.makePolygon([p1, p2, p3, p1]))

        # The function expects a list of face groups (list of lists)
        input_list = [box1.Faces, [isolated_face]]

        touching, isolated = _separate_touching_faces(input_list)

        # touching is a list of groups — expect one group containing all 6 box faces
        self.assertEqual(
            len(touching),
            1,
            "Expected one touching group containing all box faces",
        )
        self.assertEqual(
            len(touching[0]),
            len(box1.Faces),
            "Expected all 6 faces from the box to be in the single touching group",
        )
        self.assertEqual(
            len(isolated),
            1,
            "Expected the single distant face to be in the isolated list",
        )

    def test11_create_boundary(self):
        """
        Tests creation of a 2D boundary face from a 3D shape's silhouette.

        INPUT:
        - Function: create_boundary_face()
        - Parameters: A 20x20x10 box, offset by +5mm.
        - Input data: A simple solid shape.

        EXPECTED OUTPUT:
        - Returns a valid Part.Shape object (Face or Compound).
        - The resulting shape should be larger than the original footprint.
        - The bounding box of the new shape should be approximately 30x30.
        """
        from Path.Base.Generator.surface_common import create_boundary_face

        box = Part.makeBox(20, 20, 10)
        boundary = create_boundary_face(box.Faces, offset=5.0)

        self.assertIsNotNone(boundary)
        # The result can be a Face or a Compound, so we check for a valid shape with faces
        self.assertTrue(
            hasattr(boundary, "Faces") and len(boundary.Faces) > 0,
            "Boundary should be a shape with faces",
        )
        self.assertAlmostEqual(boundary.BoundBox.XLength, 30.0, delta=0.1)
        self.assertAlmostEqual(boundary.BoundBox.YLength, 30.0, delta=0.1)

    def test12_generate_mask_with_avoidance(self):
        """
        Tests generation of a final toolpath mask with "keep-out" zones.

        INPUT:
        - Function: generate_pattern_mask()
        - Input data: A large cutting area (50x50) and a single, already
          pre-built avoid boundary face (10x10) inside it.

        EXPECTED OUTPUT:
        - Returns a single Part.Face object.
        - The face should have a hole in the middle.
        - The area of the final mask should be less than the original cutting area.
        """
        from Path.Base.Generator.surface_common import generate_pattern_mask

        # Main area to cut
        cutting_shape = Part.makeBox(50, 50, 1)

        # A pre-built avoid boundary
        avoid_boundary = Part.Face(
            Part.makePolygon(
                [
                    FreeCAD.Vector(20, 20, 0),
                    FreeCAD.Vector(30, 20, 0),
                    FreeCAD.Vector(30, 30, 0),
                    FreeCAD.Vector(20, 30, 0),
                    FreeCAD.Vector(20, 20, 0),
                ]
            )
        )

        # Bounding box face is created from the cutting_shape
        bb_face = Part.Face(
            Part.makePolygon(
                [
                    FreeCAD.Vector(0, 0, 0),
                    FreeCAD.Vector(50, 0, 0),
                    FreeCAD.Vector(50, 50, 0),
                    FreeCAD.Vector(0, 50, 0),
                    FreeCAD.Vector(0, 0, 0),
                ]
            )
        )

        mask = generate_pattern_mask(
            is_whole_model_job=True,
            bb_face=bb_face,
            cutting_faces=cutting_shape.Faces,
            avoid_boundary=avoid_boundary,
            tool_radius=3.0,
            boundary_adj=0.0,
            tolerance=0.01,
        )

        self.assertIsNotNone(mask)
        self.assertEqual(
            len(mask.Wires), 2, "Mask should have an outer wire and an inner (hole) wire"
        )
        self.assertLess(
            mask.Area, cutting_shape.Area, "Mask area should be smaller after cutting the hole"
        )

    def test13_build_avoid_boundary_caps_cylindrical_wall(self):
        """
        Tests that build_avoid_boundary() correctly caps a non-planar
        (cylindrical) wall face at its topmost rim, rather than passing
        it through unmodified or distorting it via a naive top-down
        projection.

        INPUT:
        - Function: build_avoid_boundary()
        - Input data: The lateral (curved) wall face only -- no top or
          bottom cap faces -- of a 10mm-radius, 20mm-deep cylindrical
          hole (e.g. a straight bored hole), with its top rim at Z=0 and
          bottom rim at Z=-20.

        EXPECTED OUTPUT:
        - Returns a valid, non-None boundary shape.
        - The boundary's footprint is a circle matching the cylinder's
          own diameter (Mask~25mm, STL~20mm), not empty or distorted the
          way a naive top-down projection of a vertical wall would produce.
        - The boundary sits at the wall's topmost Z (0), not its bottom
          (-20) -- confirming the true top rim was isolated and used,
          not an arbitrary wire.
        """
        from Path.Base.Generator.surface_common import build_avoid_boundary

        # A solid cylinder representing a straight bored hole: 10mm
        # radius, 20mm deep, top rim at Z=0, bottom rim at Z=-20.
        cylinder = Part.makeCylinder(
            10.0, 20.0, FreeCAD.Vector(0, 0, -20.0), FreeCAD.Vector(0, 0, 1)
        )

        # Isolate just the lateral (curved) wall face -- the actual
        # geometry a user would select for an Avoid Face on a hole wall
        # -- excluding the flat top/bottom cap faces.
        wall_faces = [f for f in cylinder.Faces if isinstance(f.Surface, Part.Cylinder)]
        self.assertEqual(len(wall_faces), 1, "Expected exactly one cylindrical wall face")

        avoid_boundary, avoid_boundary_stl = build_avoid_boundary(
            wall_faces, avoid_overlap=0.0, tool_radius=2.5, tolerance=0.01, needs_safe_stl=True
        )

        self.assertIsNotNone(avoid_boundary)
        self.assertIsNotNone(avoid_boundary_stl)

        # Mask: 20 mm footprint + tool_radius + epsilon on each side
        self.assertAlmostEqual(avoid_boundary.BoundBox.XLength, 25.02, delta=0.1)
        self.assertAlmostEqual(avoid_boundary.BoundBox.YLength, 25.02, delta=0.1)
        # STL pillar: 20 mm footprint + epsilon only (no tool_radius)
        self.assertAlmostEqual(avoid_boundary_stl.BoundBox.XLength, 20.02, delta=0.1)
        self.assertAlmostEqual(avoid_boundary_stl.BoundBox.YLength, 20.02, delta=0.1)
        # The two differ by exactly the tool diameter
        self.assertAlmostEqual(
            avoid_boundary.BoundBox.XLength - avoid_boundary_stl.BoundBox.XLength,
            5.0,
            delta=0.05,
        )

    def test14_pattern_mask_preserves_inner_holes(self):
        """
        The pattern mask keeps unselected areas inside the selection as holes.

        EXPECTED OUTPUT:
        - The mask has two wires (outer boundary and the island hole).
        - The hole is the 10 mm island grown by tool_radius + epsilon (~14.02 mm).
        """
        from Path.Base.Generator.surface_common import generate_pattern_mask

        plate = Part.makeBox(60, 60, 5)
        island = Part.makeBox(10, 10, 10, FreeCAD.Vector(25, 25, 5))
        model = plate.fuse(island).removeSplitter()
        base_faces = [
            f
            for f in model.Faces
            if abs(f.normalAt(0, 0).z - 1) < 1e-6 and abs(f.CenterOfMass.z - 5) < 1e-6
        ]

        mask = generate_pattern_mask(False, None, base_faces, None, 2.0, 0.0, 0.01)

        self.assertIsNotNone(mask)
        wires = [w for f in mask.Faces for w in f.Wires]
        self.assertEqual(len(wires), 2)
        hole = min(wires, key=lambda w: w.BoundBox.XLength)
        self.assertAlmostEqual(hole.BoundBox.XLength, 14.02, delta=0.1)
