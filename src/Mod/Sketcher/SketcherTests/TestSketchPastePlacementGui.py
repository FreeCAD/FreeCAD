# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 FreeCAD Project Association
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

"""Tests placing pasted Sketcher geometry with the mouse."""

import FreeCAD
import Part
import Sketcher
from PySide import QtCore, QtGui

from SketcherTests.GuiTestCase import FreeCADGui, SketcherGuiTestCase


class TestSketchPastePlacementGui(SketcherGuiTestCase):
    def setUp(self):
        super().setUp()

        FreeCADGui.activateWorkbench("SketcherWorkbench")
        self.doc = FreeCAD.newDocument("SketchPastePlacementGui")
        self.doc.UndoMode = 1
        self.sketch = self.doc.addObject("Sketcher::SketchObject", "Sketch")
        self.sketch.addGeometry(
            Part.LineSegment(FreeCAD.Vector(0, -20, 0), FreeCAD.Vector(0, 20, 0))
        )
        self.sketch.addGeometry(Part.Circle(FreeCAD.Vector(30, 0, 0), FreeCAD.Vector(0, 0, 1), 10))
        self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 40.0))
        self.sketch.addConstraint(Sketcher.Constraint("Radius", 1, 10.0))
        self.doc.recompute()

    @staticmethod
    def geometry_signature(sketch, geometry_ids):
        signature = []
        for geometry_id in geometry_ids:
            geometry = sketch.Geometry[geometry_id]
            box = geometry.toShape().BoundBox
            signature.append(
                (
                    geometry.TypeId,
                    box.XMin,
                    box.YMin,
                    box.ZMin,
                    box.XMax,
                    box.YMax,
                    box.ZMax,
                )
            )
        return signature

    @staticmethod
    def bounding_box_center(sketch, geometry_ids):
        boxes = [sketch.Geometry[geometry_id].toShape().BoundBox for geometry_id in geometry_ids]
        x_min = min(box.XMin for box in boxes)
        y_min = min(box.YMin for box in boxes)
        x_max = max(box.XMax for box in boxes)
        y_max = max(box.YMax for box in boxes)
        return FreeCAD.Vector((x_min + x_max) / 2.0, (y_min + y_max) / 2.0, 0.0)

    @staticmethod
    def constraint_signature(sketch):
        return [
            (
                constraint.Type,
                constraint.First,
                constraint.FirstPos,
                constraint.Second,
                constraint.SecondPos,
                constraint.Third,
                constraint.ThirdPos,
                constraint.Value,
            )
            for constraint in sketch.Constraints
        ]

    def copy_original_to_clipboard(self):
        FreeCADGui.ActiveDocument.setEdit(self.sketch.Name)
        self.flush_gui()
        FreeCADGui.Selection.clearSelection()
        for geometry_id in range(self.sketch.GeometryCount):
            FreeCADGui.Selection.addSelection(
                self.doc.Name, self.sketch.Name, f"Edge{geometry_id + 1}"
            )
        FreeCADGui.runCommand("Sketcher_CopyClipboard", 0)
        self.flush_gui()

        clipboard_text = QtGui.QApplication.clipboard().text()
        self.assertIn("# Copied from sketcher.", clipboard_text)
        return clipboard_text

    def start_paste(self):
        FreeCADGui.runCommand("Sketcher_Paste", 0)
        self.flush_gui()

    def view_and_viewport(self):
        view = FreeCADGui.ActiveDocument.ActiveView
        return view, view.graphicsView().viewport()

    def frame_sketch(self):
        view, _ = self.view_and_viewport()
        view.viewTop()
        view.fitAll()
        self.flush_gui(100)

    def sketch_point_to_widget(self, point):
        view, viewport = self.view_and_viewport()
        screen_point = view.getPointOnScreen(point)
        return self.viewport_to_qpoint(view, viewport, screen_point)

    def paste_and_move_to(self, target):
        self.copy_original_to_clipboard()
        self.frame_sketch()
        self.start_paste()

        _, viewport = self.view_and_viewport()
        widget_point = self.sketch_point_to_widget(target)
        self.assertTrue(
            viewport.rect().contains(widget_point),
            f"Target {target} maps outside the viewport at {widget_point}",
        )
        self.move(viewport, widget_point)
        return viewport, widget_point

    def test_paste_follows_pointer_and_places_copy(self):
        geometry_count_before = self.sketch.GeometryCount
        constraint_count_before = len(self.sketch.Constraints)
        undo_count_before = self.doc.UndoCount
        original_signature = self.geometry_signature(self.sketch, range(geometry_count_before))
        original_constraints = self.constraint_signature(self.sketch)

        target = FreeCAD.Vector(5, 8, 0)
        viewport, widget_point = self.paste_and_move_to(target)

        geometry_count_after = self.sketch.GeometryCount
        self.assertEqual(geometry_count_after, geometry_count_before + 2)
        self.assertNotEqual(
            self.doc.getBookedTransactionID(),
            0,
            "Pasting should leave its transaction open until the copy is placed",
        )
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before + 2)

        self.click(viewport, widget_point)
        self.flush_gui()

        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, geometry_count_after)
        self.assertEqual(self.doc.UndoCount, undo_count_before + 1)

        pasted_ids = range(geometry_count_before, geometry_count_after)
        center = self.bounding_box_center(self.sketch, pasted_ids)
        self.assertAlmostEqual(center.x, target.x, delta=0.2)
        self.assertAlmostEqual(center.y, target.y, delta=0.2)

        self.assertEqual(
            self.geometry_signature(self.sketch, range(geometry_count_before)),
            original_signature,
            "Placing the pasted copy must not move the original geometry",
        )
        self.assertEqual(
            self.constraint_signature(self.sketch)[:constraint_count_before],
            original_constraints,
        )
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before + 2)
        self.assertTrue(
            any(
                constraint.First >= geometry_count_before
                or constraint.Second >= geometry_count_before
                for constraint in self.sketch.Constraints[constraint_count_before:]
            ),
            "The constraints of the pasted copy should reference the pasted geometry",
        )

        self.doc.undo()
        self.flush_gui()
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
        self.assertEqual(self.doc.UndoCount, undo_count_before)

        self.doc.redo()
        self.flush_gui()
        self.assertEqual(self.sketch.GeometryCount, geometry_count_after)
        center_after_redo = self.bounding_box_center(self.sketch, pasted_ids)
        self.assertAlmostEqual(center_after_redo.x, target.x, delta=0.2)
        self.assertAlmostEqual(center_after_redo.y, target.y, delta=0.2)
        self.assertEqual(
            self.geometry_signature(self.sketch, range(geometry_count_before)),
            original_signature,
        )

    def assert_pasted_copy_at(self, count_before, target):
        self.assertEqual(self.sketch.GeometryCount, count_before + 2)
        center = self.bounding_box_center(self.sketch, range(count_before, count_before + 2))
        self.assertAlmostEqual(center.x, target.x, delta=0.2)
        self.assertAlmostEqual(center.y, target.y, delta=0.2)

    def test_std_paste_follows_pointer_and_click_places_copy(self):
        # Edit > Paste, the Clipboard toolbar and Ctrl+V all run Std_Paste
        target = FreeCAD.Vector(-25, 15, 0)
        self.copy_original_to_clipboard()
        self.frame_sketch()
        count = self.sketch.GeometryCount

        FreeCADGui.runCommand("Std_Paste", 0)
        self.flush_gui()
        _, viewport = self.view_and_viewport()
        widget_point = self.sketch_point_to_widget(target)
        self.move(viewport, widget_point)
        self.click(viewport, widget_point)
        self.flush_gui()

        self.assert_pasted_copy_at(count, target)

    def test_undo_while_copy_follows_pointer_quits_tool(self):
        count = self.sketch.GeometryCount
        undo_count = self.doc.UndoCount
        redo_count = self.doc.RedoCount
        signature = self.geometry_signature(self.sketch, range(count))
        original_center = self.bounding_box_center(self.sketch, range(count))
        viewport, point = self.paste_and_move_to(FreeCAD.Vector(5, 8, 0))
        FreeCADGui.runCommand("Std_Undo", 0)
        self.flush_gui()
        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual((self.doc.UndoCount, self.doc.RedoCount), (undo_count, redo_count + 1))
        self.move(viewport, point)
        self.click(viewport, point)
        self.flush_gui()
        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, count)
        self.assertEqual(self.geometry_signature(self.sketch, range(count)), signature)
        self.doc.redo()
        self.flush_gui()
        self.assertEqual((self.doc.UndoCount, self.doc.RedoCount), (undo_count + 1, redo_count))
        self.assert_pasted_copy_at(count, original_center)

    def test_paste_again_while_copy_follows_pointer_places_single_copy(self):
        count = self.sketch.GeometryCount
        undo_count = self.doc.UndoCount
        viewport, _ = self.paste_and_move_to(FreeCAD.Vector(5, 8, 0))
        self.start_paste()
        target = FreeCAD.Vector(8, 3, 0)
        point = self.sketch_point_to_widget(target)
        self.move(viewport, point)
        self.click(viewport, point)
        self.flush_gui()
        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assert_pasted_copy_at(count, target)
        self.assertEqual(self.doc.UndoCount, undo_count + 1)
        self.doc.undo()
        self.flush_gui()
        self.assertEqual(self.sketch.GeometryCount, count)

    def test_paste_while_tool_with_open_transaction_places_copy(self):
        count = self.sketch.GeometryCount
        self.copy_original_to_clipboard()
        self.frame_sketch()
        FreeCADGui.runCommand("Sketcher_CreateBSpline", 0)
        self.flush_gui()
        self.assertNotEqual(self.doc.getBookedTransactionID(), 0)
        self.start_paste()
        _, viewport = self.view_and_viewport()
        target = FreeCAD.Vector(12, -8, 0)
        point = self.sketch_point_to_widget(target)
        self.move(viewport, point)
        self.click(viewport, point)
        self.flush_gui()
        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assert_pasted_copy_at(count, target)

    def test_escape_cancels_paste_without_undo_step(self):
        geometry_count_before = self.sketch.GeometryCount
        constraint_count_before = len(self.sketch.Constraints)
        undo_count_before = self.doc.UndoCount
        original_signature = self.geometry_signature(self.sketch, range(geometry_count_before))

        viewport, _ = self.paste_and_move_to(FreeCAD.Vector(5, 8, 0))
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before + 2)
        self.assertNotEqual(self.doc.getBookedTransactionID(), 0)

        viewport.setFocus()
        self.key_click(viewport, QtCore.Qt.Key_Escape)
        self.flush_gui()

        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before)
        self.assertEqual(self.doc.UndoCount, undo_count_before)
        self.assertEqual(
            self.geometry_signature(self.sketch, range(geometry_count_before)),
            original_signature,
        )

    def test_right_click_cancels_paste_without_undo_step(self):
        geometry_count_before = self.sketch.GeometryCount
        constraint_count_before = len(self.sketch.Constraints)
        undo_count_before = self.doc.UndoCount
        original_signature = self.geometry_signature(self.sketch, range(geometry_count_before))

        viewport, widget_point = self.paste_and_move_to(FreeCAD.Vector(5, 8, 0))
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before + 2)
        self.assertNotEqual(self.doc.getBookedTransactionID(), 0)

        self.right_click(viewport, widget_point)
        self.flush_gui()

        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before)
        self.assertEqual(self.doc.UndoCount, undo_count_before)
        self.assertEqual(
            self.geometry_signature(self.sketch, range(geometry_count_before)),
            original_signature,
        )

    def test_empty_or_non_sketch_clipboard_does_not_start_tool(self):
        self.copy_original_to_clipboard()
        geometry_count_before = self.sketch.GeometryCount
        constraint_count_before = len(self.sketch.Constraints)
        undo_count_before = self.doc.UndoCount

        clipboard = QtGui.QApplication.clipboard()
        for clipboard_text in ("", "plain text"):
            with self.subTest(clipboard_text=clipboard_text):
                clipboard.setText(clipboard_text)
                self.start_paste()

                self.assertEqual(self.doc.getBookedTransactionID(), 0)
                self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
                self.assertEqual(len(self.sketch.Constraints), constraint_count_before)
                self.assertEqual(self.doc.UndoCount, undo_count_before)

        # A sketch clipboard without geometry is committed like a regular paste,
        # but it must not start the placement tool.
        clipboard.setText("# Copied from sketcher.\n")
        self.start_paste()
        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before)

    def test_leaving_edit_mode_aborts_paste(self):
        geometry_count_before = self.sketch.GeometryCount
        constraint_count_before = len(self.sketch.Constraints)
        original_signature = self.geometry_signature(self.sketch, range(geometry_count_before))

        self.paste_and_move_to(FreeCAD.Vector(5, 8, 0))
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before + 2)
        self.assertNotEqual(self.doc.getBookedTransactionID(), 0)

        FreeCADGui.ActiveDocument.resetEdit()
        self.flush_gui(200)

        self.assertEqual(self.doc.getBookedTransactionID(), 0)
        self.assertEqual(self.sketch.GeometryCount, geometry_count_before)
        self.assertEqual(len(self.sketch.Constraints), constraint_count_before)
        self.assertEqual(
            self.geometry_signature(self.sketch, range(geometry_count_before)),
            original_signature,
        )

    # --- Start position: the copy appears at the pointer without a mouse move -----------------

    def set_pointer(self, global_point):
        QtGui.QCursor.setPos(global_point)
        self.flush_gui(50)
        pointer = QtGui.QCursor.pos()
        if (pointer.x(), pointer.y()) != (global_point.x(), global_point.y()):
            self.skipTest("The test cannot move the real pointer on this display")

    def grab_screen(self):
        screen = QtGui.QGuiApplication.primaryScreen()
        return screen.grabWindow(0).toImage()

    @staticmethod
    def pixel_differs(before, after, x, y, radius=2, threshold=60):
        """True if a pixel within radius of (x, y) changed noticeably between two grabs."""
        for dx in range(-radius, radius + 1):
            for dy in range(-radius, radius + 1):
                px, py = x + dx, y + dy
                if not (0 <= px < before.width() and 0 <= py < before.height()):
                    continue
                a = QtGui.QColor(before.pixel(px, py))
                b = QtGui.QColor(after.pixel(px, py))
                if (
                    abs(a.red() - b.red()) + abs(a.green() - b.green()) + abs(a.blue() - b.blue())
                    > threshold
                ):
                    return True
        return False

    def drawn_line_hits(self, before, after, viewport, start, end, samples=16):
        """Number of sample points on a line (sketch coordinates) that changed on screen."""
        hits = 0
        for i in range(samples):
            fraction = (i + 0.5) / samples
            point = FreeCAD.Vector(
                start.x + (end.x - start.x) * fraction,
                start.y + (end.y - start.y) * fraction,
                0,
            )
            global_point = viewport.mapToGlobal(self.sketch_point_to_widget(point))
            if self.pixel_differs(before, after, global_point.x(), global_point.y()):
                hits += 1
        return hits

    def copy_line_hits(self, before, viewport, target):
        """Changed samples along where the copied 40 mm line lies if the copy is at target.

        The bounding box center of the original geometry is (20, 0) and its line is at x = 0, so
        the line of a copy centered at the target runs from (tx - 20, ty - 20) to (tx - 20, ty + 20).
        """
        self.flush_gui(200)
        after = self.grab_screen()
        start = FreeCAD.Vector(target.x - 20, target.y - 20, 0)
        end = FreeCAD.Vector(target.x - 20, target.y + 20, 0)
        return self.drawn_line_hits(before, after, viewport, start, end)

    def prepare_zoomed_out_view(self):
        self.copy_original_to_clipboard()
        self.frame_sketch()
        view, viewport = self.view_and_viewport()
        view.zoomOut()
        view.zoomOut()
        self.flush_gui(100)
        return viewport

    def paste_with_real_pointer_at(self, pointer_global):
        """Put the real pointer there, grab a baseline of the screen, then start the paste."""
        self.set_pointer(pointer_global)
        FreeCADGui.Selection.clearSelection()
        self.flush_gui(200)
        before = self.grab_screen()
        self.start_paste()
        self.flush_gui(200)
        return before

    def test_paste_starts_at_pointer_without_mouse_move(self):
        target = FreeCAD.Vector(-25, 15, 0)
        viewport = self.prepare_zoomed_out_view()
        widget_point = self.sketch_point_to_widget(target)
        self.assertTrue(viewport.rect().contains(widget_point))
        count = self.sketch.GeometryCount

        before = self.paste_with_real_pointer_at(viewport.mapToGlobal(widget_point))

        self.assertGreaterEqual(
            self.copy_line_hits(before, viewport, target),
            12,
            "The pasted copy should be drawn at the pointer right after pasting",
        )

        # The click places the copy where it was shown.
        self.click(viewport, widget_point)
        self.flush_gui()
        self.assert_pasted_copy_at(count, target)

    def test_paste_stays_in_place_if_pointer_is_outside_view_and_follows_on_entry(self):
        target = FreeCAD.Vector(-25, 15, 0)
        viewport = self.prepare_zoomed_out_view()
        widget_point = self.sketch_point_to_widget(target)
        outside = viewport.mapToGlobal(QtCore.QPoint(viewport.width() // 2, -6))
        self.assertFalse(viewport.rect().contains(viewport.mapFromGlobal(outside)))
        count = self.sketch.GeometryCount

        before = self.paste_with_real_pointer_at(outside)

        self.assertLessEqual(
            self.copy_line_hits(before, viewport, target),
            2,
            "The copy must stay in place while the pointer is outside the 3D view",
        )

        self.move(viewport, widget_point)
        self.assertGreaterEqual(
            self.copy_line_hits(before, viewport, target),
            12,
            "The copy should follow once the pointer enters the 3D view",
        )
        self.click(viewport, widget_point)
        self.flush_gui()
        self.assert_pasted_copy_at(count, target)

    # --- Dragging: the copy must not snap to itself ----------------------------------------

    def set_snap_parameters(self, snap_to_objects, snap_to_grid):
        group = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/Sketcher/Snap")
        for name, value in (
            ("Snap", True),
            ("SnapToObjects", snap_to_objects),
            ("SnapToGrid", snap_to_grid),
        ):
            old = group.GetBool(name, name != "SnapToGrid")
            self.addCleanup(group.SetBool, name, old)
            group.SetBool(name, value)

    def use_free_geometry(self, geometry):
        """Replace the fixture by a single unconstrained element."""
        self.sketch.deleteAllGeometry()
        self.sketch.addGeometry(geometry)
        self.doc.recompute()

    def drag_copy_and_place(self, steps, target):
        """Paste, bring the pointer to the copy's start, approach the target in small steps."""
        self.copy_original_to_clipboard()
        self.frame_sketch()
        self.start_paste()
        view, viewport = self.view_and_viewport()
        view.zoomOut()
        self.flush_gui(100)
        end = self.sketch_point_to_widget(target)
        start = QtCore.QPoint(end.x() + 4 * steps // 2, end.y() + 2 * steps // 2)
        for i in range(steps + 1):
            fraction = i / steps
            self.move(
                viewport,
                QtCore.QPoint(
                    round(start.x() + (end.x() - start.x()) * fraction),
                    round(start.y() + (end.y() - start.y()) * fraction),
                ),
            )
        self.click(viewport, end)
        self.flush_gui()

    def check_free_copy_is_placed_at_pointer(self, geometry):
        self.set_snap_parameters(snap_to_objects=True, snap_to_grid=False)
        self.use_free_geometry(geometry)
        count = self.sketch.GeometryCount
        for steps in (14, 21, 28, 35):
            with self.subTest(steps=steps):
                target = FreeCAD.Vector(-6, 7, 0)
                try:
                    self.drag_copy_and_place(steps, target)
                    self.assertEqual(self.doc.getBookedTransactionID(), 0)
                    self.assert_pasted_copy_at_one(count, target)
                finally:
                    while self.sketch.GeometryCount > count:
                        self.doc.undo()
                        self.flush_gui()

    def assert_pasted_copy_at_one(self, count_before, target):
        self.assertEqual(self.sketch.GeometryCount, count_before + 1)
        center = self.bounding_box_center(self.sketch, [count_before])
        self.assertAlmostEqual(center.x, target.x, delta=0.3)
        self.assertAlmostEqual(center.y, target.y, delta=0.3)

    def test_free_circle_does_not_snap_to_itself_while_following_pointer(self):
        self.check_free_copy_is_placed_at_pointer(
            Part.Circle(FreeCAD.Vector(20, -5, 0), FreeCAD.Vector(0, 0, 1), 8)
        )

    def test_free_line_does_not_snap_to_itself_while_following_pointer(self):
        self.check_free_copy_is_placed_at_pointer(
            Part.LineSegment(FreeCAD.Vector(10, -10, 0), FreeCAD.Vector(30, 10, 0))
        )

    # --- Every part of the copy moves by the same distance ------------------------------------

    @staticmethod
    def sample_points(sketch, geometry_ids):
        points = []
        for geometry_id in geometry_ids:
            curve = sketch.Geometry[geometry_id]
            if isinstance(curve, Part.Point):
                points.append(FreeCAD.Vector(curve.X, curve.Y, 0))
                continue
            first, last = curve.FirstParameter, curve.LastParameter
            points += [curve.value(first + (last - first) * i / 8) for i in range(9)]
        return points

    def check_copy_keeps_its_shape(self, geometry, radius=None, axes=False):
        """Place a copy of a line and one more element at several distances from the original."""
        self.set_snap_parameters(snap_to_objects=False, snap_to_grid=False)
        self.sketch.deleteAllGeometry()
        self.sketch.addGeometry(
            Part.LineSegment(FreeCAD.Vector(0, -20, 0), FreeCAD.Vector(0, 20, 0))
        )
        self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 40.0))
        self.sketch.addGeometry(geometry)
        if radius:
            self.sketch.addConstraint(Sketcher.Constraint("Radius", 1, radius))
        if axes:
            self.sketch.exposeInternalGeometry(1)
        self.doc.recompute()

        count = self.sketch.GeometryCount
        original = self.sample_points(self.sketch, range(count))
        self.copy_original_to_clipboard()
        self.frame_sketch()
        view, viewport = self.view_and_viewport()
        view.zoomOut()
        self.flush_gui(100)
        for x, y in ((12, -8), (5, 8), (-25, 15), (-14, -17), (31, 4), (22, 19), (3, -21)):
            with self.subTest(x=x, y=y):
                try:
                    self.start_paste()
                    point = self.sketch_point_to_widget(FreeCAD.Vector(x, y, 0))
                    self.assertTrue(viewport.rect().contains(point))
                    self.move(viewport, point)
                    self.click(viewport, point)
                    self.flush_gui()
                    self.assertEqual(self.doc.getBookedTransactionID(), 0)
                    self.assertEqual(self.sketch.GeometryCount, 2 * count)
                    copy = self.sample_points(self.sketch, range(count, 2 * count))
                    moved = copy[0] - original[0]
                    self.assertGreater(moved.Length, 1.0)
                    for before, after in zip(original, copy):
                        self.assertLess((after - before - moved).Length, 0.01)
                finally:
                    while self.sketch.GeometryCount > count:
                        self.doc.undo()
                        self.flush_gui()

    def test_copy_with_point_keeps_its_shape(self):
        self.check_copy_keeps_its_shape(Part.Point(FreeCAD.Vector(30, 0, 0)))

    def test_copy_with_circle_keeps_its_shape(self):
        self.check_copy_keeps_its_shape(
            Part.Circle(FreeCAD.Vector(30, 0, 0), FreeCAD.Vector(0, 0, 1), 10), radius=10.0
        )

    def test_copy_with_arc_keeps_its_shape(self):
        circle = Part.Circle(FreeCAD.Vector(30, 0, 0), FreeCAD.Vector(0, 0, 1), 10)
        self.check_copy_keeps_its_shape(Part.ArcOfCircle(circle, 3.5, 6.0), radius=10.0)

    def test_copy_with_elliptical_arc_keeps_its_shape(self):
        ellipse = Part.Ellipse(
            FreeCAD.Vector(40, 0, 0), FreeCAD.Vector(30, 5, 0), FreeCAD.Vector(30, 0, 0)
        )
        self.check_copy_keeps_its_shape(Part.ArcOfEllipse(ellipse, 0.3, 2.0), axes=True)

    def test_copy_with_hyperbolic_arc_keeps_its_shape(self):
        hyperbola = Part.Hyperbola(
            FreeCAD.Vector(40, 0, 0), FreeCAD.Vector(30, 5, 0), FreeCAD.Vector(30, 0, 0)
        )
        self.check_copy_keeps_its_shape(Part.ArcOfHyperbola(hyperbola, -0.8, 1.0), axes=True)

    def test_copy_with_parabolic_arc_keeps_its_shape(self):
        parabola = Part.Parabola(
            FreeCAD.Vector(32, 0, 0), FreeCAD.Vector(30, 0, 0), FreeCAD.Vector(0, 0, 1)
        )
        self.check_copy_keeps_its_shape(Part.ArcOfParabola(parabola, -8, 10), axes=True)
