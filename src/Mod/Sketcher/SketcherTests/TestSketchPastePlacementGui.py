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
