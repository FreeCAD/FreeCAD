# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2021 Russell Johnson (russ4262) <russ4262@gmail.com>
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

import Constants
import FreeCAD
import Part
import Path.Base.SetupSheetOpPrototype as PathSetupSheetOpPrototype
import Path.Op.Adaptive as PathAdaptive
import Path.Main.Job as PathJob
import Path.Tool.Controller as PathToolController
from CAMTests.PathTestUtils import PathTestBase
import area
import math
import os
import shutil
import tempfile
import time

if FreeCAD.GuiUp:
    import Path.Main.Gui.Job as PathJobGui
    import Path.Op.Gui.Adaptive as PathAdaptiveGui

DEBUG_SVGS = False

_MT_CUTTING = 0
_MT_LINK_CLEAR = 1
_MT_LINK_NOT_CLEAR = 2


def _make_svg_callback(test_name):
    count = 0

    def callback(results):
        nonlocal count
        count += 1
        svg_dir = os.path.join(os.getcwd(), "debugSvgs")
        os.makedirs(svg_dir, exist_ok=True)
        _write_adaptive_svg(results, os.path.join(svg_dir, f"{test_name}_{count}.svg"))

    return callback


def _write_adaptive_svg(results, path):
    all_pts = []
    segments = []
    for r in results:
        for motion_type, dpath in r.AdaptivePaths:
            pts = [(x, y) for x, y in dpath]
            if pts:
                all_pts.extend(pts)
                segments.append((motion_type, pts))

    if not all_pts:
        return

    xs = [p[0] for p in all_pts]
    ys = [p[1] for p in all_pts]
    minx, maxx = min(xs), max(xs)
    miny, maxy = min(ys), max(ys)
    pad = 5
    W, H = 800, 800
    sx = (W - 2 * pad) / (maxx - minx) if maxx != minx else 1
    sy = (H - 2 * pad) / (maxy - miny) if maxy != miny else 1
    scale = min(sx, sy)

    def tx(x):
        return pad + (x - minx) * scale

    def ty(y):
        return H - pad - (y - miny) * scale

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}">',
        f'<rect width="{W}" height="{H}" fill="white"/>',
    ]
    for motion_type, pts in segments:
        if len(pts) < 2:
            continue
        coords = " ".join(f"{tx(x):.1f},{ty(y):.1f}" for x, y in pts)
        if motion_type == _MT_CUTTING:
            style = 'stroke="green" stroke-width="1" fill="none"'
        elif motion_type == _MT_LINK_CLEAR:
            style = 'stroke="red" stroke-width="1" fill="none" stroke-dasharray="4,3"'
        elif motion_type == _MT_LINK_NOT_CLEAR:
            style = 'stroke="red" stroke-width="1" fill="none"'
        else:
            style = 'stroke="orange" stroke-width="1" fill="none"'
        lines.append(f'  <polyline points="{coords}" {style}/>')
    lines.append("</svg>")

    with open(path, "w") as f:
        f.write("\n".join(lines))


class TestPathAdaptive(PathTestBase):
    """Unit tests for the Adaptive operation."""

    @classmethod
    def setUpClass(cls):
        """setUpClass()...
        This method is called upon instantiation of this test class.  Add code and objects here
        that are needed for the duration of the test() methods in this class.  In other words,
        set up the 'global' test environment here; use the `setUp()` method to set up a 'local'
        test environment.
        This method does not have access to the class `self` reference, but it
        is able to call static methods within this same class.
        """
        cls.needsInit = True
        cls.test_times = {}  # For tracking per-test execution time

        if DEBUG_SVGS:
            svg_dir = os.path.join(os.getcwd(), "debugSvgs")
            if os.path.exists(svg_dir):
                shutil.rmtree(svg_dir)

    @classmethod
    def initClass(cls):
        # Open existing FreeCAD document with test geometry
        cls.needsInit = False
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "True")
        cls.doc = FreeCAD.open(FreeCAD.getHomePath() + "Mod/CAM/CAMTests/test_adaptive.fcstd")
        FreeCAD.ConfigSet("SuppressRecomputeRequiredDialog", "")

        # Create Job object, adding geometry objects from file opened above
        cls.job = PathJob.Create("Job", [cls.doc.Fusion], None)
        cls.job.GeometryTolerance.Value = 0.001
        if FreeCAD.GuiUp:
            cls.job.ViewObject.Proxy = PathJobGui.ViewProvider(cls.job.ViewObject)

        # Instantiate an Adaptive operation for querying available properties
        cls.prototype = PathAdaptive.Create("Adaptive")
        cls.prototype.Base = [(cls.doc.Fusion, ["Face3"])]
        cls.prototype.Label = "Prototype"
        _addViewProvider(cls.prototype)

        cls.doc.recompute()

    @classmethod
    def tearDownClass(cls):
        """tearDownClass()...
        This method is called prior to destruction of this test class.  Add code and objects here
        that cleanup the test environment after the test() methods in this class have been executed.
        This method does not have access to the class `self` reference.  This method
        is able to call static methods within this same class.
        """
        # FreeCAD.Console.PrintMessage("TestPathAdaptive.tearDownClass()\n")

        # Print test timing report
        if cls.test_times:
            print("\n" + "=" * 70)
            print("Test Execution Times:")
            print("=" * 70)

            sorted_times = sorted(cls.test_times.items(), key=lambda x: x[1], reverse=True)
            total_time = sum(cls.test_times.values())

            for test_name, elapsed in sorted_times:
                percentage = (elapsed / total_time * 100) if total_time > 0 else 0
                print(f"{elapsed:7.3f}s ({percentage:5.1f}%)  {test_name}")

            print("-" * 70)
            print(f"Total: {total_time:.3f}s")
            print("=" * 70)

        # Close geometry document without saving
        if not cls.needsInit:
            FreeCAD.closeDocument(cls.doc.Name)

    # Setup and tear down methods called before and after each unit test
    def setUp(self):
        """setUp()...
        This method is called prior to each `test()` method.  Add code and objects here
        that are needed for multiple `test()` methods.
        """
        if self.needsInit:
            self.initClass()

        # Start timing this test
        self._test_start_time = time.time()

        if DEBUG_SVGS:
            PathAdaptive._debug_results_callback = _make_svg_callback(self.id().split(".")[-1])

    def tearDown(self):
        """tearDown()...
        This method is called after each test() method. Add cleanup instructions here.
        Such cleanup instructions will likely undo those in the setUp() method.
        """
        # Clean up scene graph visualization
        PathAdaptive.sceneClean()
        PathAdaptive._debug_results_callback = None

        # Record elapsed time for this test
        elapsed = time.time() - self._test_start_time
        test_name = self.id().split(".")[-1]  # Get just the test method name
        self.__class__.test_times[test_name] = elapsed

    def checkAdaptiveErrors(self, adaptiveOutput):
        """Check error flags in C++ AdaptiveOutput object."""
        self.assertFalse(
            adaptiveOutput.StartPointNotFound, "Adaptive failed to find entry/start point"
        )
        self.assertFalse(
            adaptiveOutput.LeadPathFailed,
            "Adaptive failed to generate lead path - overtravel without reaching cleared area",
        )
        self.assertFalse(
            adaptiveOutput.UnexpectedRotateIterations,
            "Adaptive encountered unexpected number of rotation iterations",
        )
        self.assertFalse(
            adaptiveOutput.TooManyFailedEngagements,
            "Adaptive exceeded 10000 failed engagement attempts",
        )
        self.assertFalse(
            adaptiveOutput.UnclearedAreaRemains, "Adaptive terminated with uncleared area remaining"
        )
        self.assertFalse(
            adaptiveOutput.FailedToSetUpFinishingPass,
            "Adaptive failed to set up finishing pass - uncut area would make finishing pass too heavy",
        )
        self.assertFalse(
            adaptiveOutput.FinishingLeadInFailed,
            "Adaptive failed to generate lead-in for finishing pass",
        )

    def _createRectangleGeometry(self, stock_width, stock_height, path_width, path_height):
        """Create centered rectangular geometry for stock and path."""
        # Stock boundary at origin
        stock_x0 = 0.0
        stock_y0 = 0.0
        stock_x1 = stock_x0 + stock_width
        stock_y1 = stock_y0 + stock_height
        stockPath2d = [
            [[stock_x0, stock_y0], [stock_x1, stock_y0], [stock_x1, stock_y1], [stock_x0, stock_y1]]
        ]

        # Path centered within stock
        margin_x = (stock_width - path_width) / 2.0
        margin_y = (stock_height - path_height) / 2.0
        path_x0 = stock_x0 + margin_x
        path_y0 = stock_y0 + margin_y
        path_x1 = path_x0 + path_width
        path_y1 = path_y0 + path_height
        path2d = [[[path_x0, path_y0], [path_x1, path_y0], [path_x1, path_y1], [path_x0, path_y1]]]

        dimensions = {
            "stock_width": stock_width,
            "stock_height": stock_height,
            "path_width": path_width,
            "path_height": path_height,
            "stock_x0": stock_x0,
            "stock_y0": stock_y0,
            "stock_x1": stock_x1,
            "stock_y1": stock_y1,
            "path_x0": path_x0,
            "path_y0": path_y0,
            "path_x1": path_x1,
            "path_y1": path_y1,
        }

        return stockPath2d, path2d, dimensions

    def _executeAdaptive(self, opType, stockPath2d, path2d, clearedArea=None, **kwargs):
        """Create, configure, execute Adaptive2d and return total cleared area."""
        if clearedArea is None:
            clearedArea = []

        # Initialize scene graph for visualization if GUI is up
        PathAdaptive.initSceneGraph(z=10)

        # Create and configure Adaptive2d with defaults
        a2d = area.Adaptive2d()
        a2d.stepOverFactor = kwargs.get("stepOverFactor", 0.20)
        a2d.toolDiameter = kwargs.get("toolDiameter", 5.0)
        a2d.tolerance = kwargs.get("tolerance", 0.1)
        a2d.forceInsideOut = kwargs.get("forceInsideOut", False)
        a2d.finishingProfile = kwargs.get("finishingProfile", True)
        a2d.keepToolDownDistRatio = kwargs.get("keepToolDownDistRatio", 3.0)
        a2d.opType = opType

        # Create progress callback for visualization
        def progressFn(tpaths):
            PathAdaptive.renderProgressCallback(tpaths)
            return False  # Don't stop processing

        # Execute
        results = a2d.Execute(stockPath2d, path2d, clearedArea, progressFn)

        if PathAdaptive._debug_results_callback is not None:
            PathAdaptive._debug_results_callback(results)

        # Validate
        self.assertTrue(len(results) > 0, "Adaptive2d should return at least one result")
        for result in results:
            self.checkAdaptiveErrors(result)

        # Return total cleared area, the configured instance, and raw results
        total_cleared = sum(r.ClearedArea for r in results)
        return total_cleared, a2d, results

    def _calculateCornerUnclearableArea(self, tool_diameter):
        """Calculate unclearable area in a single corner due to circular tool."""
        tool_radius = tool_diameter / 2.0
        return tool_radius**2 * (1 - math.pi / 4)

    def testClearInside(self):
        """testClearInside() Test C++ Adaptive2d clearing inside a simple rectangle."""
        # Create geometry
        stockPath2d, path2d, dims = self._createRectangleGeometry(50.0, 50.0, 40.0, 40.0)

        # Execute adaptive clearing
        total_cleared, a2d, results = self._executeAdaptive(
            area.AdaptiveOperationType.ClearingInside, stockPath2d, path2d
        )

        # Verify cleared area
        corner_unclearable_area = self._calculateCornerUnclearableArea(a2d.toolDiameter)
        total_unclearable_area = 4 * corner_unclearable_area
        expected_area = dims["path_width"] * dims["path_height"] - total_unclearable_area
        # allowed perimeter_error = the area error from the perimeter being offset by 1 on each side
        perimeter_error = (
            (dims["path_width"] * 2 + dims["path_height"] * 2) * 2 / results[0].clipperScale
        )
        delta = corner_unclearable_area / 2.0 + perimeter_error
        self.assertAlmostEqual(
            total_cleared,
            expected_area,
            delta=delta,
            msg=f"Total cleared area {total_cleared} should be within {delta} of {expected_area}",
        )

    def testClearInsideWithRestMachining(self):
        """testClearInsideWithRestMachining() Test C++ Adaptive2d rest machining with pre-cleared area."""
        # Create geometry
        stockPath2d, path2d, dims = self._createRectangleGeometry(50.0, 50.0, 40.0, 40.0)

        # Pre-cleared area: bottom-left and top-right quadrants of stock
        quad_width = dims["stock_width"] / 2.0
        quad_height = dims["stock_height"] / 2.0

        # Bottom-left quadrant
        bl_x0 = dims["stock_x0"]
        bl_y0 = dims["stock_y0"]
        bl_x1 = bl_x0 + quad_width
        bl_y1 = bl_y0 + quad_height

        # Top-right quadrant
        tr_x0 = dims["stock_x0"] + quad_width
        tr_y0 = dims["stock_y0"] + quad_height
        tr_x1 = tr_x0 + quad_width
        tr_y1 = tr_y0 + quad_height

        clearedArea = [
            [
                [bl_x0, bl_y0],
                [bl_x1, bl_y0],
                [bl_x1, bl_y1],
                [bl_x0, bl_y1],
            ],
            [
                [tr_x0, tr_y0],
                [tr_x1, tr_y0],
                [tr_x1, tr_y1],
                [tr_x0, tr_y1],
            ],
        ]

        # Execute adaptive clearing with pre-cleared area
        total_cleared, a2d, _ = self._executeAdaptive(
            area.AdaptiveOperationType.ClearingInside, stockPath2d, path2d, clearedArea
        )

        # Account for unclearable area in corners due to circular tool
        corner_unclearable_area = self._calculateCornerUnclearableArea(a2d.toolDiameter)
        # only 2 corners are in the pre-cleared area
        total_unclearable_area = 2 * corner_unclearable_area

        # Calculate overlap between path and pre-cleared areas (both quadrants)
        # Bottom-left quadrant overlap
        bl_overlap_x0 = max(dims["path_x0"], bl_x0)
        bl_overlap_y0 = max(dims["path_y0"], bl_y0)
        bl_overlap_x1 = min(dims["path_x1"], bl_x1)
        bl_overlap_y1 = min(dims["path_y1"], bl_y1)
        bl_overlap_width = max(0, bl_overlap_x1 - bl_overlap_x0)
        bl_overlap_height = max(0, bl_overlap_y1 - bl_overlap_y0)
        bl_overlap_area = bl_overlap_width * bl_overlap_height

        # Top-right quadrant overlap
        tr_overlap_x0 = max(dims["path_x0"], tr_x0)
        tr_overlap_y0 = max(dims["path_y0"], tr_y0)
        tr_overlap_x1 = min(dims["path_x1"], tr_x1)
        tr_overlap_y1 = min(dims["path_y1"], tr_y1)
        tr_overlap_width = max(0, tr_overlap_x1 - tr_overlap_x0)
        tr_overlap_height = max(0, tr_overlap_y1 - tr_overlap_y0)
        tr_overlap_area = tr_overlap_width * tr_overlap_height

        overlap_area = bl_overlap_area + tr_overlap_area

        # Expected area: path area - corners - pre-cleared overlap
        expected_area = (
            dims["path_width"] * dims["path_height"] - total_unclearable_area - overlap_area
        )
        # Use half the corner area as tolerance
        delta = corner_unclearable_area / 2.0
        self.assertAlmostEqual(
            total_cleared,
            expected_area,
            delta=delta,
            msg=f"Total cleared area {total_cleared} should be within {delta} of {expected_area}",
        )

    def testClearOutside(self):
        """testClearOutside() Test C++ Adaptive2d clearing outside a simple rectangle."""
        # Create geometry
        stockPath2d, path2d, dims = self._createRectangleGeometry(50.0, 50.0, 40.0, 40.0)

        # Execute adaptive clearing outside
        total_cleared, a2d, _ = self._executeAdaptive(
            area.AdaptiveOperationType.ClearingOutside, stockPath2d, path2d
        )

        # Verify cleared area (stock minus path, no corner adjustment needed)
        expected_area = (dims["stock_width"] * dims["stock_height"]) - (
            dims["path_width"] * dims["path_height"]
        )
        corner_unclearable_area = self._calculateCornerUnclearableArea(a2d.toolDiameter)
        delta = corner_unclearable_area / 2.0
        self.assertAlmostEqual(
            total_cleared,
            expected_area,
            delta=delta,
            msg=f"Total cleared area {total_cleared} should be within {delta} of {expected_area}",
        )

    def test_regression_33705_path_crosses_stock(self):
        """Regression test from PR #33705: the boundary path crosses in and out of the stock.

        The square's corners stick out past the round stock, so the open-path intersection
        splits the boundary into pieces that share an end point. That shared point must only be
        collected once, or reassembly fails with map::at."""
        stockPath2d = [
            [
                [25.0 + 25.0 * math.cos(math.radians(a)), 25.0 + 25.0 * math.sin(math.radians(a))]
                for a in range(0, 360, 10)
            ]
        ]
        path2d = [[[5.0, 5.0], [45.0, 5.0], [45.0, 45.0], [5.0, 45.0]]]

        total_cleared, _, _ = self._executeAdaptive(
            area.AdaptiveOperationType.ClearingInside, stockPath2d, path2d
        )

        self.assertGreater(total_cleared, 0.0)

    def testProfilingInside(self):
        """testProfilingInside() Test C++ Adaptive2d profiling inside a rectangle."""
        # Create geometry
        stockPath2d, path2d, dims = self._createRectangleGeometry(50.0, 50.0, 40.0, 40.0)

        # Execute adaptive profiling
        total_cleared, a2d, _ = self._executeAdaptive(
            area.AdaptiveOperationType.ProfilingInside, stockPath2d, path2d, stepOverFactor=0.5
        )

        # Verify cleared area is appropriate for profiling between 2-3 tool diameters
        # Outer boundary is the path2d
        outer_area = dims["path_width"] * dims["path_height"]

        # Inner boundary at 2-3 tool diameters offset
        offset_2_diameters = 2 * a2d.toolDiameter
        inner_width_min = dims["path_width"] - 2 * offset_2_diameters
        inner_height_min = dims["path_height"] - 2 * offset_2_diameters
        inner_area_max = (
            inner_width_min * inner_height_min
            if inner_width_min > 0 and inner_height_min > 0
            else 0
        )

        offset_3_diameters = 3 * a2d.toolDiameter
        inner_width_max = dims["path_width"] - 2 * offset_3_diameters
        inner_height_max = dims["path_height"] - 2 * offset_3_diameters
        inner_area_min = (
            inner_width_max * inner_height_max
            if inner_width_max > 0 and inner_height_max > 0
            else 0
        )

        # Expected area range
        min_area = outer_area - inner_area_max  # 2 diameters deep
        max_area = outer_area - inner_area_min  # 3 diameters deep

        self.assertGreaterEqual(
            total_cleared,
            min_area,
            msg=f"Profiling cleared area {total_cleared} should be at least {min_area} (2 tool diameters deep)",
        )
        self.assertLessEqual(
            total_cleared,
            max_area,
            msg=f"Profiling cleared area {total_cleared} should be at most {max_area} (3 tool diameters deep)",
        )

    def testProfilingOutside(self):
        """testProfilingOutside() Test C++ Adaptive2d profiling outside a rectangle."""
        # Create geometry - use small inner path to allow full 2-3 diameter range
        stockPath2d, path2d, dims = self._createRectangleGeometry(50.0, 50.0, 15.0, 15.0)

        # Execute adaptive profiling
        total_cleared, a2d, _ = self._executeAdaptive(
            area.AdaptiveOperationType.ProfilingOutside, stockPath2d, path2d, stepOverFactor=0.5
        )

        # Calculate expected area range for a profile 2-3 tool diameters wide
        # Inner boundary is the path2d
        inner_area = dims["path_width"] * dims["path_height"]

        # Outer boundary at 2 tool diameters offset (clamped to stock)
        offset_2_diameters = 2 * a2d.toolDiameter
        outer_width_min = min(dims["path_width"] + 2 * offset_2_diameters, dims["stock_width"])
        outer_height_min = min(dims["path_height"] + 2 * offset_2_diameters, dims["stock_height"])
        outer_area_min = outer_width_min * outer_height_min

        # Account for rounded outer corners (tool follows circular arc, not sharp corner)
        # Each outer corner: sharp corner = d², rounded = π*d²/4, difference = d²(4-π)/4
        outer_corner_rounding_2d = offset_2_diameters**2 * (1 - math.pi / 4)
        total_outer_rounding_2d = 4 * outer_corner_rounding_2d

        # Outer boundary at 3 tool diameters offset (clamped to stock)
        offset_3_diameters = 3 * a2d.toolDiameter
        outer_width_max = min(dims["path_width"] + 2 * offset_3_diameters, dims["stock_width"])
        outer_height_max = min(dims["path_height"] + 2 * offset_3_diameters, dims["stock_height"])
        outer_area_max = outer_width_max * outer_height_max

        outer_corner_rounding_3d = offset_3_diameters**2 * (1 - math.pi / 4)
        total_outer_rounding_3d = 4 * outer_corner_rounding_3d

        # Account for inner corners that can't be cleared from outside
        tool_radius = a2d.toolDiameter / 2.0
        inner_corner_unclearable = tool_radius**2 * (1 - math.pi / 4)
        total_inner_unclearable = 4 * inner_corner_unclearable

        # Expected area range
        min_area = outer_area_min - inner_area - total_outer_rounding_2d - total_inner_unclearable
        max_area = outer_area_max - inner_area - total_outer_rounding_3d

        self.assertGreaterEqual(
            total_cleared,
            min_area,
            msg=f"Profiling cleared area {total_cleared} should be at least {min_area} (2 tool diameters wide)",
        )
        self.assertLessEqual(
            total_cleared,
            max_area,
            msg=f"Profiling cleared area {total_cleared} should be at most {max_area} (3 tool diameters wide)",
        )

    def testFaceSingleSimple(self):
        """testFaceSingleSimple() Verify path generated on Face3."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face3"])]  # (base, subs_list)
        adaptive.Label = "testFaceSingleSimple+"
        adaptive.Comment = "testFaceSingleSimple() Verify path generated on Face3."

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        # moves = getGcodeMoves(adaptive.Path.Commands, includeRapids=False)
        # operationMoves = ";  ".join(moves)
        # FreeCAD.Console.PrintMessage("test00_moves: " + operationMoves + "\n")

        # self.assertTrue(expected_moves_test01 == operationMoves,
        #                "expected_moves_test01: {}\noperationMoves: {}".format(expected_moves_test01, operationMoves))
        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

    def testRestMachining(self):
        """testRestMachining() Verify a rest machining Adaptive op recomputes
        cleanly using the cleared area of a previous Adaptive op in the same job."""

        # Block with a rectangular pocket whose floor is below Z=0. Non-model-aware Adaptive
        # flattens its input to Z=0 and only sees cleared area from cuts at or below Z=0, so
        # the pocket must be there for the roughing op's cleared area to be used.
        floorZ = -1.0
        block = Part.makeBox(60.0, 40.0, 20.0, FreeCAD.Vector(0, 0, floorZ - 19.0))
        pocket = Part.makeBox(50.0, 30.0, 1.0, FreeCAD.Vector(5.0, 5.0, floorZ))
        # Separate document: a second Job in self.doc would make later tests' PathAdaptive.Create()
        # calls ambiguous about which job to join
        doc = FreeCAD.newDocument("TestRestMachining")
        self.addCleanup(FreeCAD.setActiveDocument, self.doc.Name)
        self.addCleanup(FreeCAD.closeDocument, doc.Name)
        part = doc.addObject("Part::Feature", "RestMachiningPart")
        part.Shape = block.cut(pocket)

        # Dedicated job, so only the two ops below contribute cleared area
        job = PathJob.Create("JobRestMachining", [part])
        if FreeCAD.GuiUp:
            job.ViewObject.Proxy = PathJobGui.ViewProvider(job.ViewObject)

        model = job.Model.Group[0]
        floorFaces = [
            f"Face{i + 1}"
            for i, face in enumerate(model.Shape.Faces)
            if abs(face.BoundBox.ZMax - floorZ) < 1e-6
            and abs(face.BoundBox.ZMin - floorZ) < 1e-6
            and face.BoundBox.XLength < 55.0
        ]
        self.assertEqual(len(floorFaces), 1, f"expected one pocket floor face, got {floorFaces}")

        def createOp(label, toolDiameter, useRestMachining):
            # Create the op before adding its tool controller. On creation an op picks the
            # previous op's TC, or the job's only TC; if the job has several TCs and no previous
            # op, the GUI prompts the user to choose one.
            adaptive = PathAdaptive.Create(label, parentJob=job)

            tc = PathToolController.Create(name=f"TC: {toolDiameter}mm Endmill")
            job.Proxy.addToolController(tc)
            tc.Tool.Diameter = toolDiameter

            adaptive.Base = [(model, floorFaces)]
            adaptive.Label = label
            adaptive.ToolController = tc
            adaptive.FinishingProfile = False
            adaptive.StepOverPercent = 50
            adaptive.UseOutline = False
            adaptive.UseRestMachining = useRestMachining
            # Have to clear expression before numerical value assignment
            adaptive.clearExpression("StepDown")
            adaptive.StepDown.Value = 20.0
            _addViewProvider(adaptive)
            return adaptive

        # Rough with a large tool, then rest machine with a small tool
        roughing = createOp("RestMachiningRoughing", 5.0, False)
        rest = createOp("RestMachiningRest", 4.0, True)
        doc.recompute()

        self.assertTrue(len(roughing.Path.Commands) > 0, "Roughing op produced no commands")
        self.assertTrue(len(rest.Path.Commands) > 0, "Rest machining op produced no commands")
        for op in (roughing, rest):
            self.assertTrue(op.isValid(), f"{op.Label} is not valid: {op.State}")
            self.assertNotIn("Invalid", op.State, f"{op.Label} state: {op.State}")
            self.assertNotIn("Touched", op.State, f"{op.Label} still needs recompute: {op.State}")

    def testRestMachiningSkipsClearedLevels(self):
        """
        A rest machining Adaptive op does not cut the levels a previous op already cleared.
        """
        # A wide pocket down to -4, with a narrow pocket down to -8 in its floor
        block = Part.makeBox(60.0, 40.0, 20.0, FreeCAD.Vector(0, 0, -20.0))
        wide = Part.makeBox(50.0, 30.0, 4.0, FreeCAD.Vector(5.0, 5.0, -4.0))
        narrow = Part.makeBox(20.0, 14.0, 4.0, FreeCAD.Vector(20.0, 13.0, -8.0))
        doc = FreeCAD.newDocument("TestRestMachiningLevels")
        self.addCleanup(FreeCAD.setActiveDocument, self.doc.Name)
        self.addCleanup(FreeCAD.closeDocument, doc.Name)
        part = doc.addObject("Part::Feature", "RestMachiningLevelsPart")
        part.Shape = block.cut(wide).cut(narrow).removeSplitter()

        job = PathJob.Create("JobRestMachiningLevels", [part])
        if FreeCAD.GuiUp:
            job.ViewObject.Proxy = PathJobGui.ViewProvider(job.ViewObject)
        model = job.Model.Group[0]

        def floorFace(z):
            for i, face in enumerate(model.Shape.Faces):
                if abs(face.BoundBox.ZMax - z) < 1e-6 and abs(face.BoundBox.ZMin - z) < 1e-6:
                    return f"Face{i + 1}"

        def createOp(label, toolDiameter, face, useRestMachining):
            adaptive = PathAdaptive.Create(label, parentJob=job)
            tc = PathToolController.Create(name=f"TC: {toolDiameter}mm Endmill")
            job.Proxy.addToolController(tc)
            tc.Tool.Diameter = toolDiameter
            adaptive.Base = [(model, [face])]
            adaptive.ToolController = tc
            adaptive.FinishingProfile = False
            adaptive.StepOverPercent = 50
            adaptive.UseOutline = True
            adaptive.UseRestMachining = useRestMachining
            adaptive.clearExpression("StepDown")
            adaptive.StepDown.Value = 2.0
            _addViewProvider(adaptive)
            return adaptive

        def cuttingLevels(op):
            levels = set()
            z = None
            for cmd in op.Path.Commands:
                z = cmd.Parameters.get("Z", z)
                if cmd.Name == "G1" and "Z" not in cmd.Parameters:
                    levels.add(round(z, 6))
            return sorted(levels, reverse=True)

        roughing = createOp("RoughingLevels", 5.0, floorFace(-4.0), False)
        rest = createOp("RestLevels", 4.0, floorFace(-8.0), True)
        for modelAware, byRegion in ((False, False), (True, False), (True, True)):
            with self.subTest(ModelAwareExperiment=modelAware, OrderCutsByRegion=byRegion):
                for op in (roughing, rest):
                    op.ModelAwareExperiment = modelAware
                    op.OrderCutsByRegion = byRegion
                doc.recompute()
                roughed = cuttingLevels(roughing)
                restLevels = cuttingLevels(rest)
                self.assertEqual(roughed[-1], -4.0)
                self.assertEqual(restLevels[-1], -8.0)
                self.assertLess(restLevels[0], roughed[-1], f"{restLevels} recuts {roughed}")

        # Changing the levels only regenerates the G-code from the cached toolpaths
        for op in (roughing, rest):
            op.ModelAwareExperiment = False
        doc.recompute()
        rest.Active = False
        calls = []
        PathAdaptive._debug_results_callback = calls.append
        roughing.StepDown.Value = 1.0
        doc.recompute()
        self.assertIn(-2.0, cuttingLevels(roughing), "The new StepDown must give new levels")
        self.assertEqual(calls, [], "A new StepDown must not recompute the toolpaths")

    def testFacesMergedDifferentZ(self):
        """testFacesMergedDifferentZ() Verify path generated on adjacent, combined
        Face3 and Face10.  The Z heights are different."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face3", "Face10"])]  # (base, subs_list)
        adaptive.Label = "testFacesMergedDifferentZ+"
        adaptive.Comment = "testFacesMergedDifferentZ() Verify path generated on adjacent, combined Face3 and Face10. The Z heights are different. UseOutline = False"

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

    def testFacesMergedDifferentZUseOutline(self):
        """testFacesMergedDifferentZUseOutline() Verify path generated on adjacent, combined Face3 and Face10.
        The Z heights are different."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face3", "Face10"])]  # (base, subs_list)
        adaptive.Label = "testFacesMergedDifferentZUseOutline+"
        adaptive.Comment = "testFacesMergedDifferentZUseOutline() Verify path generated on adjacent, combined Face3 and Face10.  The Z heights are different. UseOutline = True."

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = True
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

    def testOutlineDifferentZDiscontinuousEdges(self):
        """testOutlineDifferentZDiscontinuous() Verify path generated non-closed edges with differing Z-heights that are closed with Z=1 projection: "Edge9", "Edge2", "Edge8", "Edge15", "Edge30", "Edge31", "Edge29", "Edge19"."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [
            (
                self.doc.Fusion,
                [
                    "Edge9",
                    "Edge2",
                    "Edge8",
                    "Edge15",
                    "Edge30",
                    "Edge31",
                    "Edge29",
                    "Edge19",
                ],
            )
        ]  # (base, subs_list)
        adaptive.Label = "testOutlineDifferentZDiscontinuous+"
        adaptive.Comment = 'testOutlineDifferentZDiscontinuous() Verify path generated non-closed edges with differing Z-heights that are closed with Z=1 projection: "Edge9", "Edge2", "Edge8", "Edge15", "Edge30", "Edge31", "Edge29", "Edge19".'

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

    def testOutlineDifferentZContinuousEdges(self):
        """test05() Verify path generated closed wire with differing Z-heights: "Edge13", "Edge7", "Edge9", "Edge2", "Edge8", "Edge15", "Edge30", "Edge31", "Edge29", "Edge19"."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [
            (
                self.doc.Fusion,
                [
                    "Edge13",
                    "Edge7",
                    "Edge9",
                    "Edge2",
                    "Edge8",
                    "Edge15",
                    "Edge30",
                    "Edge31",
                    "Edge29",
                    "Edge19",
                ],
            )
        ]  # (base, subs_list)
        adaptive.Label = "testOutlineDifferentZContinuous+"
        adaptive.Comment = 'testOutlineDifferentZContinuous() Verify path generated closed wire with differing Z-heights: "Edge13", "Edge7", "Edge9", "Edge2", "Edge8", "Edge15", "Edge30", "Edge31", "Edge29", "Edge19".'

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

    def testOutlineWithCutout(self):
        """testOutlineWithCutout() Verify path generated with outer and inner edge loops at same Z height: "Edge15", "Edge30", "Edge31", "Edge29", "Edge19", "Edge18", "Edge35", "Edge32", "Edge34", "Edge33"."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [
            (
                self.doc.Fusion,
                [
                    "Edge15",
                    "Edge30",
                    "Edge31",
                    "Edge29",
                    "Edge19",
                    "Edge18",
                    "Edge35",
                    "Edge32",
                    "Edge34",
                    "Edge33",
                ],
            )
        ]  # (base, subs_list)
        adaptive.Label = "testOutlineWithCutout+"
        adaptive.Comment = 'testOutlineWithCutout() Verify path generated with outer and inner edge loops at same Z height: "Edge15", "Edge30", "Edge31", "Edge29", "Edge19", "Edge18", "Edge35", "Edge32", "Edge34", "Edge33".'

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        # Check command count
        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

        # Check if any paths originate inside inner hole of donut.  They should not.
        isInBox = False
        edges = [
            self.doc.Fusion.Shape.getElement(e) for e in ["Edge35", "Edge32", "Edge33", "Edge34"]
        ]
        square = Part.Wire(edges)
        sqrBB = square.BoundBox
        minPoint = FreeCAD.Vector(sqrBB.XMin, sqrBB.YMin, 0.0)
        maxPoint = FreeCAD.Vector(sqrBB.XMax, sqrBB.YMax, 0.0)
        for c in adaptive.Path.Commands:
            if pathOriginatesInBox(c, minPoint, maxPoint):
                isInBox = True
                break
        self.assertFalse(isInBox, "Paths originating within the inner hole.")

    def testFaceWithCutout(self):
        """testFaceWithCutout() Verify path generated on donut-shaped Face10."""

        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face10"])]  # (base, subs_list)
        adaptive.Label = "testFaceWithCutout+"
        adaptive.Comment = "testFaceWithCutout() Verify path generated on donut-shaped Face10."

        # Set additional operation properties
        # setDepthsAndHeights(adaptive)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        self.assertTrue(len(adaptive.Path.Commands) > 100, "Command count not greater than 100.")

        # Check if any paths originate inside inner hole of donut.  They should not.
        isInBox = False
        edges = [
            self.doc.Fusion.Shape.getElement(e) for e in ["Edge35", "Edge32", "Edge33", "Edge34"]
        ]
        square = Part.Wire(edges)
        sqrBB = square.BoundBox
        minPoint = FreeCAD.Vector(sqrBB.XMin, sqrBB.YMin, 0.0)
        maxPoint = FreeCAD.Vector(sqrBB.XMax, sqrBB.YMax, 0.0)
        for c in adaptive.Path.Commands:
            if pathOriginatesInBox(c, minPoint, maxPoint):
                isInBox = True
                break
        self.assertFalse(isInBox, "Paths originating within the inner hole.")

        # Set Adaptive op to only use the outline of the face.
        adaptive.UseOutline = True
        self.doc.recompute()

        # Check if any paths originate inside inner hole of donut.  They should not.
        isInBox = False
        edges = [
            self.doc.Fusion.Shape.getElement(e) for e in ["Edge35", "Edge32", "Edge33", "Edge34"]
        ]
        square = Part.Wire(edges)
        sqrBB = square.BoundBox
        minPoint = FreeCAD.Vector(sqrBB.XMin, sqrBB.YMin, 0.0)
        maxPoint = FreeCAD.Vector(sqrBB.XMax, sqrBB.YMax, 0.0)
        for c in adaptive.Path.Commands:
            if pathOriginatesInBox(c, minPoint, maxPoint):
                isInBox = True
                break
        self.assertTrue(isInBox, "No paths originating within the inner hole.")

    def testModelStockAwareness(self):
        """testModelStockAwareness() Tests stock awareness- avoids cutting into the model regardless
        of bounding box selected."""
        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face3", "Face10"])]  # (base, subs_list)
        adaptive.Label = "testModelStockAwareness+"
        adaptive.Comment = "testModelStockAwareness() Verify path generated on adjacent, combined Face3 and Face10.  The Z heights are different. Result should be the combination at Z=10 (faces from (0,0) to (40,25), minus tool radius), and only the lower face at Z=5: (15,0) to (40,25)."

        # Set additional operation properties
        setDepthsAndHeights(adaptive, 15, 0)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.ModelAwareExperiment = True
        adaptive.StepDown.Value = 5.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        # Check:
        # - Bounding box at Z=10 stays within Face3 and Face10- so -X for Face3,
        # +X and +/-Y for Face10
        # - bounding box at Z=5 stays within Face10
        # - No toolpaths at Z=0

        paths = [c for c in adaptive.Path.Commands if c.Name in Constants.GCODE_MOVE_LINE]
        toolr = adaptive.OpToolDiameter.Value / 2
        tol = adaptive.Tolerance

        # Make clean up math below- combine tool radius and tolerance into a
        # single field that can be added/subtracted to/from bounding boxes
        moffset = toolr - tol

        zDict = getPathBoundaries(paths, [10, 5, 0])

        # NOTE: Face3 is at Z=10, Face10 is at Z=5
        bbf3 = self.doc.Fusion.Shape.getElement("Face3").BoundBox
        bbf10 = self.doc.Fusion.Shape.getElement("Face10").BoundBox

        okAt10 = (
            zDict[10] is not None
            and zDict[10]["min"][0] >= bbf3.XMin + moffset
            and zDict[10]["min"][1] >= bbf10.YMin + moffset
            and zDict[10]["max"][0] <= bbf10.XMax - moffset
            and zDict[10]["max"][1] <= bbf10.YMax - moffset
        )

        okAt5 = (
            zDict[5] is not None
            and zDict[5]["min"][0] >= bbf10.XMin + moffset
            and zDict[5]["min"][1] >= bbf10.YMin + moffset
            and zDict[5]["max"][0] < bbf10.XMax - moffset
            and zDict[5]["max"][1] < bbf10.YMax - moffset
        )

        okAt0 = not zDict[0]

        self.assertTrue(okAt10 and okAt5 and okAt0, "Path boundaries outside of expected regions")

    def testZStockToLeave(self):
        """testZStockToLeave() Tests Z stock to leave- with 1mm Z stock to leave, machining
        at the top of the model should not touch the top model face"""
        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, ["Face3", "Face10"])]  # (base, subs_list)
        adaptive.Label = "testZStockToLeave+"
        adaptive.Comment = "testZStockToLeave() Verify Z stock is left as requested"

        # Set additional operation properties
        setDepthsAndHeights(adaptive, 15, 10)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 5.0
        # Add some Z stock to leave so we avoid Face3 in this stepdown at Z=10
        adaptive.clearExpression("ZStockToLeave")
        adaptive.ZStockToLeave.Value = 1

        _addViewProvider(adaptive)
        self.doc.recompute()

        # Check:
        # - No feed path at depth Z=10 touchs Face3
        toolr = adaptive.OpToolDiameter.Value / 2
        tol = adaptive.Tolerance

        # Make clean up math below- combine tool radius and tolerance into a
        # single field that can be added/subtracted to/from bounding boxes
        moffset = toolr - tol

        # Offset the face we don't expect to touch, verify no move is within
        # that boundary
        # NOTE: This isn't a perfect test (won't catch moves that start and end
        # outside of our face, but cut through/across it), but combined with
        # other tests should be sufficient.
        noPathTouchesFace3 = True
        foffset = self.doc.Fusion.Shape.getElement("Face3").makeOffset2D(moffset)
        # NOTE: Face3 is at Z=10, and the only feed moves will be at Z=10
        lastpt = FreeCAD.Vector(0, 0, 10)
        parameters = [
            c.Parameters for c in adaptive.Path.Commands if c.Name in Constants.GCODE_MOVE_STRAIGHT
        ]
        for p in parameters:
            pt = FreeCAD.Vector(lastpt)
            if "X" in p:
                pt.x = p.get("X")
            if "Y" in p:
                pt.x = p.get("Y")

            if foffset.isInside(pt, 0.001, True):
                noPathTouchesFace3 = False
                break

            lastpt = pt

        self.assertTrue(noPathTouchesFace3, "No feed moves within the top face.")

    def testFullModelAdaptiveRoughing(self):
        """testFullModelAdaptiveRoughing() Tests full roughing- should machine entire model with no inputs"""
        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, [])]  # (base, subs_list)
        adaptive.Label = "testFullModelAdaptiveRoughing+"
        adaptive.Comment = (
            "testFullModelAdaptiveRoughing() Verify path generated with no subs roughs entire model"
        )

        # Set additional operation properties
        setDepthsAndHeights(adaptive, 15, 0)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.ModelAwareExperiment = True
        adaptive.StepDown.Value = 5.0

        _addViewProvider(adaptive)
        self.doc.recompute()

        # Check:
        # - Bounding box at Z=0 goes outside the model box + tool diameter
        # (has to profile the model)
        # - Bounding box at Z=5 should go past the model in -X, but only up to the
        # stock edges in +X and Y
        # - Bounding box at Z=10 goes to at least stock bounding box edges,
        # minus tool diameter (has to machine the entire top of the stock off)
        # - [Should maybe check] At least one move Z = [10,5] is within the model
        # - [Should maybe check] No moves at Z = 0 are within the model

        paths = [c for c in adaptive.Path.Commands if c.Name in Constants.GCODE_MOVE_LINE]
        toolr = adaptive.OpToolDiameter.Value / 2
        tol = adaptive.Tolerance

        # Make clean up math below- combine tool radius and tolerance into a
        # single field that can be added/subtracted to/from bounding boxes
        moffset = toolr - tol

        zDict = getPathBoundaries(paths, [10, 5, 0])
        mbb = self.doc.Fusion.Shape.BoundBox
        sbb = adaptive.Document.Stock.Shape.BoundBox

        okAt10 = (
            zDict[10] is not None
            and zDict[10]["min"][0] <= sbb.XMin + moffset
            and zDict[10]["min"][1] <= sbb.YMin + moffset
            and zDict[10]["max"][0] >= sbb.XMax - moffset
            and zDict[10]["max"][1] >= sbb.YMax - moffset
        )

        okAt5 = (
            zDict[5] is not None
            and zDict[5]["min"][0] <= mbb.XMin - moffset
            and zDict[5]["min"][1] <= sbb.YMin + moffset
            and zDict[5]["max"][0] >= sbb.XMax - moffset
            and zDict[5]["max"][1] >= sbb.YMax - moffset
        )

        okAt0 = (
            zDict[0] is not None
            and zDict[0]["min"][0] <= mbb.XMin - moffset
            and zDict[0]["min"][1] <= mbb.YMin - moffset
            and zDict[0]["max"][0] >= mbb.XMax + moffset
            and zDict[0]["max"][1] >= mbb.YMax + moffset
        )

        self.assertTrue(
            okAt10 and okAt5 and okAt0, "Path boundaries don't include expected regions"
        )

    def testStockLimitsAwareness(self):
        """testStockLimitsAwareness() Tests stock handling- should rough full model, but not cut
        air excessively where there's not stock"""
        # Instantiate a Adaptive operation and set Base Geometry
        adaptive = PathAdaptive.Create("Adaptive")
        adaptive.Base = [(self.doc.Fusion, [])]  # (base, subs_list)
        adaptive.Label = "testStockLimitsAwareness+"
        adaptive.Comment = (
            "testStockLimitsAwareness() Verify machining region is limited to the stock"
        )

        # Set additional operation properties
        setDepthsAndHeights(adaptive, 15, 5)
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.LiftDistance.Value = 1.0
        adaptive.StepOverPercent = 75
        adaptive.UseOutline = False
        # Have to clear expression before numerical value assignment
        adaptive.clearExpression("StepDown")
        adaptive.ModelAwareExperiment = True
        adaptive.StepDown.Value = 5.0

        # Create and assign new stock that will create different bounds at
        # different stepdowns
        btall = Part.makeBox(17, 27, 11, FreeCAD.Vector(-1, -1, 0))
        bshort = Part.makeBox(42, 27, 6, FreeCAD.Vector(-1, -1, 0))
        adaptive.Document.Job.Stock.Shape = btall.fuse(bshort)

        _addViewProvider(adaptive)
        # NOTE: Do NOT recompute entire doc, which will undo our stock change!
        adaptive.recompute()

        # Check:
        # - Bounding box at Z=10 does not cut the region to the right
        # - Bounding box at Z=5 and Z=0 are outside of stock

        paths = [c for c in adaptive.Path.Commands if c.Name in Constants.GCODE_MOVE_STRAIGHT]
        toolr = adaptive.OpToolDiameter.Value / 2
        tol = adaptive.Tolerance

        # Make clean up math below- combine tool radius and tolerance into a
        # single field that can be added/subtracted to/from bounding boxes
        # NOTE: ADD tol here, since we're effectively flipping our normal
        # comparison and want tolerance to make our check looser
        moffset = toolr + tol

        # Update: I'm reducing the strictness of this check because adaptive
        #  is allowed to move the tool where there is no stock if it's convenient,
        #  and the original strictness caused problems. Still, it should not wander
        #  exceptionally far from the stock.
        moffset += toolr * 2

        zDict = getPathBoundaries(paths, [10, 5])
        sbb = adaptive.Document.Stock.Shape.BoundBox
        sbb10 = btall.BoundBox

        # These should be no more than a tool radius outside of the "btall"
        # XY section of the stock
        okAt10 = (
            zDict[10] is not None
            and zDict[10]["min"][0] >= sbb10.XMin - moffset
            and zDict[10]["min"][1] >= sbb10.YMin - moffset
            and zDict[10]["max"][0] <= sbb10.XMax + moffset
            and zDict[10]["max"][1] <= sbb10.YMax + moffset
        )

        # These should be no more than a tool radius outside of the overall
        # stock bounding box
        okAt5 = (
            zDict[5] is not None
            and zDict[5]["min"][0] >= sbb.XMin - moffset
            and zDict[5]["min"][1] >= sbb.YMin - moffset
            and zDict[5]["max"][0] <= sbb.XMax + moffset
            and zDict[5]["max"][1] <= sbb.YMax + moffset
        )

        self.assertTrue(okAt10 and okAt5, "Path feeds extend excessively in +X")

    def testHelixEntryUsesRampFeed(self):
        """Verify the helical entry uses the tool controller's RampFeed."""

        mainToolController = self.job.Tools.Group[0]
        toolController = PathToolController.copyTC(mainToolController, self.job)
        toolController.Label = "Adaptive ramp feed test controller"
        # RampFeed defaults to an expression referencing HorizFeed. Clear it so
        # the test can assign an independent value.
        toolController.setExpression("RampFeed", None)
        toolController.HorizFeed = 30.0
        toolController.VertFeed = 10.0
        toolController.RampFeed = 3.0

        adaptive = PathAdaptive.Create("AdaptiveHelixRampFeedTest")
        adaptive.Base = [(self.doc.Fusion, ["Face3"])]
        adaptive.FinishingProfile = False
        adaptive.HelixMaxRampAngle = 75.0
        adaptive.StepOverPercent = 75.0
        adaptive.UseOutline = False
        adaptive.clearExpression("StepDown")
        adaptive.StepDown.Value = 20.0
        adaptive.ToolController = toolController

        _addViewProvider(adaptive)
        adaptive.recompute()

        def getEntryAndClearingFeeds(commands):
            helixCommentIndex = next(
                (
                    index
                    for index, command in enumerate(commands)
                    if command.Name.startswith("(Helix to depth:")
                ),
                None,
            )
            self.assertIsNotNone(helixCommentIndex, "No helical entry was generated")
            adaptiveCommentIndex = next(
                (
                    index
                    for index, command in enumerate(commands)
                    if index > helixCommentIndex and command.Name.startswith("(Adaptive - depth:")
                ),
                None,
            )
            self.assertIsNotNone(adaptiveCommentIndex, "No adaptive path was generated")
            nextHelixCommentIndex = next(
                (
                    index
                    for index, command in enumerate(commands)
                    if index > adaptiveCommentIndex and command.Name.startswith("(Helix to depth:")
                ),
                len(commands),
            )
            cuttingMoves = Constants.GCODE_MOVE_STRAIGHT + Constants.GCODE_MOVE_ARC
            helixFeeds = set()
            start = FreeCAD.Vector()
            plungeCount = 0
            for index, command in enumerate(commands[:adaptiveCommentIndex]):
                if command.Name not in Constants.GCODE_MOVE_ALL:
                    continue
                params = command.Parameters
                end = FreeCAD.Vector(
                    params.get("X", start.x), params.get("Y", start.y), params.get("Z", start.z)
                )
                if index > helixCommentIndex and command.Name in cuttingMoves and "F" in params:
                    if (
                        command.Name in Constants.GCODE_MOVE_STRAIGHT
                        and end.x == start.x
                        and end.y == start.y
                    ):
                        self.assertEqual(
                            params["F"],
                            toolController.VertFeed.Value,
                            "Straight plunges before the helix should retain VertFeed",
                        )
                        plungeCount += 1
                    else:
                        helixFeeds.add(params["F"])
                start = end
            self.assertGreater(plungeCount, 0, "Expected a straight plunge before the helix")
            adaptiveFeeds = {
                command.Parameters["F"]
                for command in commands[adaptiveCommentIndex + 1 : nextHelixCommentIndex]
                if command.Name in cuttingMoves and "F" in command.Parameters
            }
            return helixFeeds, adaptiveFeeds

        helixFeeds, adaptiveFeeds = getEntryAndClearingFeeds(adaptive.Path.Commands)

        self.assertTrue(helixFeeds, "Expected feed moves in the helical entry")
        self.assertEqual(
            helixFeeds,
            {toolController.RampFeed.Value},
            "Helical entry moves should use the tool controller's RampFeed",
        )
        self.assertTrue(adaptiveFeeds, "Expected feed moves in the adaptive path")
        self.assertTrue(
            adaptiveFeeds <= {toolController.HorizFeed.Value, toolController.VertFeed.Value},
            "Adaptive moves should use the tool controller's horizontal and vertical feeds",
        )
        self.assertNotIn(
            toolController.RampFeed.Value,
            adaptiveFeeds,
            "The adaptive clearing path should not use RampFeed",
        )

        # Changing RampFeed only affects the helical entry, not the clearing path.
        toolController.RampFeed = 1.5
        adaptive.recompute()
        helixFeeds, adaptiveFeeds = getEntryAndClearingFeeds(adaptive.Path.Commands)
        self.assertEqual(
            helixFeeds,
            {toolController.RampFeed.Value},
            "Helical entry feed should follow changes to RampFeed",
        )
        self.assertTrue(
            adaptiveFeeds <= {toolController.HorizFeed.Value, toolController.VertFeed.Value},
            "Changing RampFeed should not affect the adaptive clearing feeds",
        )

        # Conical entries include a connecting spiral, which also uses RampFeed.
        adaptive.HelixConeAngle = 5.0
        adaptive.recompute()
        self.assertTrue(
            any(cmd.Name.startswith("(Spiral to radius:") for cmd in adaptive.Path.Commands)
        )
        helixFeeds, _ = getEntryAndClearingFeeds(adaptive.Path.Commands)
        self.assertEqual(helixFeeds, {toolController.RampFeed.Value})
        self.assertEqual(adaptive.HelixFeedVersion, 1)

        # Legacy operations use VertFeed regardless of the controller's RampFeed.
        adaptive.removeProperty("HelixFeedVersion")
        adaptive.Proxy.opOnDocumentRestored(adaptive)
        self.assertEqual(adaptive.HelixFeedVersion, 0)
        adaptive.recompute()
        self.assertEqual(adaptive.HelixFeedVersion, 0)
        helixFeeds, adaptiveFeeds = getEntryAndClearingFeeds(adaptive.Path.Commands)
        self.assertEqual(helixFeeds, {toolController.VertFeed.Value})
        self.assertEqual(toolController.RampFeed.Value, 1.5)
        adaptive.HelixConeAngle = 0.0
        toolController.setExpression("RampFeed", "HorizFeed")
        adaptive.recompute()
        helixFeeds, _ = getEntryAndClearingFeeds(adaptive.Path.Commands)
        self.assertEqual(helixFeeds, {toolController.VertFeed.Value})
        self.assertEqual(dict(toolController.ExpressionEngine)["RampFeed"], "HorizFeed")
        # The property editor lets legacy operations opt into RampFeed.
        adaptive.HelixFeedVersion = 1
        adaptive.recompute()
        helixFeeds, adaptiveFeeds = getEntryAndClearingFeeds(adaptive.Path.Commands)
        self.assertEqual(helixFeeds, {toolController.RampFeed.Value})
        self.assertTrue(adaptiveFeeds, "Expected adaptive clearing moves after migration")
        self.assertTrue(
            adaptiveFeeds <= {toolController.HorizFeed.Value, toolController.VertFeed.Value},
            "Migrated ramp feeds should not affect the adaptive clearing feeds",
        )

    # POSSIBLY MISSING TESTS:
    # - Something for region ordering
    # - Known-edge cases: cones/spheres/cylinders (especially partials on edges
    # of model + strange angles- especially for cylinders)
    # - Multiple models/stock
    # - XY stock to leave


# Eclass


class TestAdaptiveHelixFeedMigration(PathTestBase):
    """Test Adaptive helix-feed migration and real-document restoration."""

    def setUp(self):
        self.doc = FreeCAD.newDocument("TestAdaptiveHelixFeedMigration")
        self.tc = self.doc.addObject("App::FeaturePython", "ToolController")
        for name, value in (("HorizFeed", 10), ("VertFeed", 2), ("RampFeed", 10)):
            self.tc.addProperty("App::PropertySpeed", name)
            setattr(self.tc, name, value)
        self.tc.setExpression("RampFeed", "HorizFeed")
        self.doc.recompute()

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def operation(self, legacy=True):
        obj = self.doc.addObject("App::FeaturePython", "Adaptive")
        obj.addProperty("App::PropertyLink", "ToolController")
        obj.ToolController = self.tc
        PathAdaptive._initHelixFeedProperties(obj, legacy=legacy)
        return obj

    def testLegacyDefault(self):
        obj = self.operation()
        before = list(self.tc.ExpressionEngine)
        beforeProperties = set(self.tc.PropertiesList)
        beforeFeed = self.tc.RampFeed.Value
        PathAdaptive._initHelixFeedProperties(obj, legacy=True)
        self.assertEqual(obj.HelixFeedVersion, 0)
        self.assertNotIn("HelixFeedAuto", obj.PropertiesList)
        self.assertEqual(obj.getEditorMode("HelixFeedVersion"), [])
        self.assertEqual(list(self.tc.ExpressionEngine), before)
        self.assertEqual(set(self.tc.PropertiesList), beforeProperties)
        self.assertEqual(self.tc.RampFeed.Value, beforeFeed)

    def testMissingRampFeed(self):
        self.tc.removeProperty("RampFeed")
        obj = self.operation()
        self.assertEqual(obj.HelixFeedVersion, 0)
        self.assertNotIn("RampFeed", self.tc.PropertiesList)

    def testExplicitFeeds(self):
        for expression, value in (
            (None, 7),
            (None, 10),
            (None, 0),
            ("VertFeed", 2),
            ("HorizFeed / 2", 5),
        ):
            with self.subTest(expression=expression, value=value):
                self.tc.setExpression("RampFeed", None)
                self.tc.RampFeed = value
                if expression:
                    self.tc.setExpression("RampFeed", expression)
                self.doc.recompute()
                before = list(self.tc.ExpressionEngine)
                obj = self.operation()
                PathAdaptive._initHelixFeedProperties(obj, legacy=True)
                self.assertEqual(obj.HelixFeedVersion, 0)
                self.assertEqual(self.tc.RampFeed.Value, value)
                self.assertEqual(list(self.tc.ExpressionEngine), before)

    def testCreateWithPrototype(self):
        """Verify Adaptive can be created on a SetupSheet's prototype, as the Job panel does."""
        ptt = PathSetupSheetOpPrototype.OpPrototype("Adaptive")
        PathAdaptive.Create("OpPrototype.Adaptive", ptt)
        prop = ptt.getProperty("HelixFeedVersion")
        self.assertEqual(prop.getValue(), 1)
        self.assertEqual(prop.editorMode, 2)

    def testNewOperationSharingController(self):
        legacy = self.operation()
        new = self.operation(legacy=False)
        PathAdaptive._initHelixFeedProperties(legacy, legacy=True)
        PathAdaptive._initHelixFeedProperties(new, legacy=True)
        self.assertEqual(legacy.HelixFeedVersion, 0)
        self.assertEqual(new.HelixFeedVersion, 1)
        self.assertEqual(legacy.getEditorMode("HelixFeedVersion"), [])
        self.assertEqual(new.getEditorMode("HelixFeedVersion"), ["Hidden"])
        self.assertEqual(dict(self.tc.ExpressionEngine)["RampFeed"], "HorizFeed")

    def testDeferredControllerRestore(self):
        obj = self.operation()
        obj.ToolController = None
        PathAdaptive._initHelixFeedProperties(obj, legacy=True)
        self.assertEqual(obj.HelixFeedVersion, 0)
        self.tc.setExpression("RampFeed", "VertFeed")
        obj.ToolController = self.tc
        PathAdaptive._initHelixFeedProperties(obj, legacy=True)
        self.assertEqual(obj.HelixFeedVersion, 0)

    def testSaveRestore(self):
        # Use real operation proxies so opening the file exercises the actual
        # restoration hooks, not just persistence of properties on plain objects.
        FreeCAD.closeDocument(self.doc.Name)
        self.doc = FreeCAD.openDocument(
            FreeCAD.getHomePath() + "Mod/CAM/CAMTests/test_adaptive.fcstd"
        )
        job = PathJob.Create("Job", [self.doc.Fusion], None)
        job.GeometryTolerance = 0.001
        self.tc = job.Tools.Group[0]
        self.tc.HorizFeed = 10
        self.tc.VertFeed = 2
        self.tc.setExpression("RampFeed", "HorizFeed")
        legacy = PathAdaptive.Create("LegacyAdaptive")
        new = PathAdaptive.Create("NewAdaptive")
        for obj in (legacy, new):
            obj.Base = [(self.doc.Fusion, ["Face3"])]
            obj.FinishingProfile = False
            obj.UseOutline = False
            obj.ToolController = self.tc
            _addViewProvider(obj)
        names = legacy.Name, new.Name
        # Save a genuinely unmigrated operation. Do not recompute between
        # removing the version property and writing the file.
        legacy.removeProperty("HelixFeedVersion")
        self.assertNotIn("HelixFeedVersion", legacy.PropertiesList)
        with tempfile.TemporaryDirectory() as directory:
            path = os.path.join(directory, "AdaptiveHelixFeed.FCStd")
            self.doc.saveAs(path)
            FreeCAD.closeDocument(self.doc.Name)
            self.doc = FreeCAD.openDocument(path)
            legacy, new = (self.doc.getObject(name) for name in names)
            legacy.touch()
            new.touch()
            self.doc.recompute()
            self.assertEqual(legacy.HelixFeedVersion, 0)
            self.assertEqual(new.HelixFeedVersion, 1)
            self.assertEqual(legacy.getEditorMode("HelixFeedVersion"), [])
            self.assertEqual(new.getEditorMode("HelixFeedVersion"), ["Hidden"])
            self.assertTrue(
                any(cmd.Name.startswith("(Helix to depth:") for cmd in legacy.Path.Commands),
                "The restored legacy operation should generate a helical entry",
            )
            self.assertEqual(new.ToolController, legacy.ToolController)
            self.assertEqual(dict(legacy.ToolController.ExpressionEngine)["RampFeed"], "HorizFeed")


def getPathBoundaries(paths, zLevels):
    """getPathBoundaries(paths, zLevels): Takes the list of paths and list of Z
    depths of interest, and finds the bounding box of the paths at each depth.
    A dictionary of depth: {"min": (x,y), "max": (x,y)} entries is returned.

    NOTE: You'd think that using Path.BoundBox would give us what we want,
    but... no, for whatever reason it appears to always extend to (0,0,0)
    """
    last = FreeCAD.Vector(0.0, 0.0, 0.0)
    # First make sure each element has X, Y, and Z coordinates
    for p in paths:
        params = p.Parameters
        last.x = p.X if "X" in params else last.x
        last.y = p.Y if "Y" in params else last.y
        last.z = p.Z if "Z" in params else last.z

        p.X = last.x
        p.Y = last.y
        p.Z = last.z

    zDict = {}
    for z in zLevels:
        zpaths = [k for k in paths if k.Z == z]
        if not zpaths:
            zDict[z] = None
            continue
        xmin = min([k.X for k in zpaths])
        xmax = max([k.X for k in zpaths])
        ymin = min([k.Y for k in zpaths])
        ymax = max([k.Y for k in zpaths])
        zDict[z] = {"min": (xmin, ymin), "max": (xmax, ymax)}

    return zDict


def setDepthsAndHeights(op, strDep=20.0, finDep=0.0, safHgt=None, clrHgt=None):
    """setDepthsAndHeights(op, strDep=20.0, finDep=0.0)... Sets default depths and heights for `op` passed to it"""

    # Set start and final depth in order to eliminate effects of stock (and its default values)
    op.clearExpression("StartDepth")
    op.StartDepth.Value = strDep
    op.clearExpression("FinalDepth")
    op.FinalDepth.Value = finDep

    # Set step down so as to only produce one layer path
    op.clearExpression("StepDown")
    op.StepDown.Value = 20.0

    op.clearExpression("SafeHeight")
    op.SafeHeight = safHgt if safHgt is not None else op.StartDepth.Value + 1
    op.clearExpression("ClearanceHeight")
    op.ClearanceHeight = clrHgt if clrHgt is not None else op.SafeHeight.Value + 1

    # Set Heights
    # default values used


def getGcodeMoves(cmdList, includeRapids=True, includeLines=True, includeArcs=True):
    """getGcodeMoves(cmdList, includeRapids=True, includeLines=True, includeArcs=True)...
    Accepts command dict and returns point string coordinate.
    """

    # NOTE: Can NOT just check "if p.get("X")" or similar- that chokes when X is
    # zero. That becomes especially obvious when Z=0, and moves end up on the
    # wrong depth
    def _round(value, decimals):
        rval = round(value, decimals)
        if rval == 0:
            rval = 0.0  # exclude value -0.0
        return rval

    gcode_list = []
    last = FreeCAD.Vector(0.0, 0.0, 0.0)
    for c in cmdList:
        p = c.Parameters
        name = c.Name
        if (includeRapids and name in Constants.GCODE_MOVE_RAPID) or (
            includeLines and name in Constants.GCODE_MOVE_STRAIGHT
        ):
            gcode = name
            x = last.x
            y = last.y
            z = last.z
            if "X" in p:
                x = _round(p["X"], 2)
            gcode += " X" + str(x)
            if "Y" in p:
                y = _round(p["Y"], 2)
            gcode += " Y" + str(y)
            if "Z" in p:
                z = _round(p["Z"], 2)
            gcode += " Z" + str(z)
            last.x = x
            last.y = y
            last.z = z
            gcode_list.append(gcode)
        elif includeArcs and name in Constants.GCODE_MOVE_ARC:
            gcode = name
            x = last.x
            y = last.y
            z = last.z
            i = 0.0
            j = 0.0
            k = 0.0
            if "I" in p:
                i = _round(p["I"], 2)
            gcode += " I" + str(i)
            if "J" in p:
                j = _round(p["J"], 2)
            gcode += " J" + str(j)
            if "K" in p:
                k = _round(p["K"], 2)
            gcode += " K" + str(k)

            if "X" in p:
                x = _round(p["X"], 2)
            gcode += " X" + str(x)
            if "Y" in p:
                y = _round(p["Y"], 2)
            gcode += " Y" + str(y)
            if "Z" in p:
                z = _round(p["Z"], 2)
            gcode += " Z" + str(z)

            gcode_list.append(gcode)
            last.x = x
            last.y = y
            last.z = z
    return gcode_list


def pathOriginatesInBox(cmd, minPoint, maxPoint):
    p = cmd.Parameters
    name = cmd.Name
    if name in Constants.GCODE_MOVE_LINE and "X" in p and "Y" in p:
        x = p.get("X")
        y = p.get("Y")
        if x > minPoint.x and y > minPoint.y and x < maxPoint.x and y < maxPoint.y:
            return True
    return False


def _addViewProvider(adaptiveOp):
    if FreeCAD.GuiUp:
        PathOpGui = PathAdaptiveGui.PathOpGui
        cmdRes = PathAdaptiveGui.Command.res
        adaptiveOp.ViewObject.Proxy = PathOpGui.ViewProvider(adaptiveOp.ViewObject, cmdRes)


# Example string literal of expected path moves from an operation
# Expected moves for unit test01
expected_moves_test01 = "G1 X32.5 Y32.5 Z5.0;  \
G1 X17.5 Y32.5 Z5.0;  \
G1 X17.5 Y30.0 Z5.0;  \
G1 X32.5 Y30.0 Z5.0;  \
G1 X32.5 Y27.5 Z5.0;  \
G1 X17.5 Y27.5 Z5.0;  \
G1 X17.5 Y25.0 Z5.0;  \
G1 X32.5 Y25.0 Z5.0;  \
G1 X32.5 Y22.5 Z5.0;  \
G1 X17.5 Y22.5 Z5.0;  \
G1 X17.5 Y20.0 Z5.0;  \
G1 X32.5 Y20.0 Z5.0;  \
G1 X32.5 Y17.5 Z5.0;  \
G1 X17.5 Y17.5 Z5.0"
