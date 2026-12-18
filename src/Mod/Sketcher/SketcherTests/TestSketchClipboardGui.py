# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

"""Exercise Sketcher clipboard expressions through the real edit-mode commands."""

from unittest.mock import patch
from uuid import uuid4

import FreeCAD as App
import FreeCADGui as Gui
import Part
import Sketcher
from PySide import QtGui

from SketcherTests.GuiTestCase import SketcherGuiTestCase


class TestSketchClipboardGui(SketcherGuiTestCase):
    def setUp(self):
        super().setUp()
        Gui.activateWorkbench("SketcherWorkbench")
        self.doc = App.newDocument("SketchClipboard")
        self.doc.UndoMode = 1
        clipboard = QtGui.QApplication.clipboard()
        previous = clipboard.text()
        self.addCleanup(clipboard.setText, previous)
        self.sketch = self.make_sketch()

    def make_sketch(self, name="Sketch", document=None):
        sketch = (document or self.doc).addObject("Sketcher::SketchObject", name)
        sketch.addGeometry(
            [
                Part.LineSegment(App.Vector(), App.Vector(20, 0, 0)),
                Part.LineSegment(App.Vector(0, 10, 0), App.Vector(12, 10, 0)),
            ],
            False,
        )
        sketch.addConstraint(Sketcher.Constraint("Horizontal", 0))
        sketch.addConstraint(Sketcher.Constraint("Distance", 1, 12.0))
        return sketch

    def copy(self, edges=("Edge2",), command="Sketcher_CopyClipboard"):
        self.doc.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(self.sketch.Name))
        self.flush_gui()
        Gui.Selection.clearSelection()
        for edge in edges:
            Gui.Selection.addSelection(self.sketch, edge)
        clipboard = QtGui.QApplication.clipboard()
        sentinel = str(uuid4())
        clipboard.setText(sentinel)
        geometry_types = [type(self.sketch.Geometry[int(edge[4:]) - 1]).__name__ for edge in edges]
        Gui.runCommand(command)
        text = clipboard.text()
        self.assertNotEqual(text, sentinel)
        self.assertTrue(text.startswith("# Copied from sketcher."))
        self.assertIn(
            f"#objectStr = App.getDocument('{self.doc.Name}').getObject('{self.sketch.Name}')\n",
            text,
        )
        self.assertIn("objectStr.addGeometry(", text)
        self.assertIn("objectStr.addConstraint(", text)
        for geometry_type in set(geometry_types):
            self.assertEqual(
                text.count(f"Part.{geometry_type}("), geometry_types.count(geometry_type)
            )
        return text

    def paste(self, target=None):
        target = target or self.sketch
        count, geometries = target.ConstraintCount, target.GeometryCount
        undo_count = target.Document.UndoCount
        Gui.runCommand("Sketcher_Paste")
        self.flush_gui()
        self.assertEqual(target.GeometryCount, geometries + 1)
        self.assertEqual(target.ConstraintCount, count + 1)
        self.assertEqual(target.Document.UndoCount, undo_count + 1)
        self.assertAlmostEqual(target.getDatum(count).Value, 12.0)
        return count

    def assert_expression(self, target, index, expression):
        expressions = {path.lstrip("."): value for path, value in target.ExpressionEngine}
        name = target.Constraints[index].Name
        path = f"Constraints.{name}" if name else f"Constraints[{index}]"
        self.assertEqual(expressions.get(path), expression)

    def edit_target(self, target):
        Gui.activeDocument().resetEdit()
        target.Document.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(target.Name))
        self.flush_gui()

    def test_spreadsheet_alias_and_undo(self):
        sheet = self.doc.addObject("Spreadsheet::Sheet", "Spreadsheet")
        sheet.set("A1", "12 mm")
        sheet.setAlias("A1", "width")
        self.doc.recompute()
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints.Width", "Spreadsheet.width")
        self.copy()
        before = self.sketch.ExpressionEngine
        count = self.paste()
        self.assert_expression(self.sketch, count, "Spreadsheet.width")
        self.doc.undo()
        self.assertEqual(self.sketch.GeometryCount, 2)
        self.assertEqual(self.sketch.ConstraintCount, 2)
        self.assertEqual(self.sketch.ExpressionEngine, before)

    def test_varset_and_repeated_paste_offset(self):
        variables = self.doc.addObject("App::VarSet", "Variables")
        variables.addProperty("App::PropertyLength", "width")
        variables.width = 12
        self.sketch.setExpression("Constraints[1]", "Variables.width")
        self.copy()
        for _ in range(2):
            count = self.paste()
            self.assert_expression(self.sketch, count, "Variables.width")

    def test_percent_name_and_expression_use_safe_clipboard_text(self):
        name = "Width % ' \u00b5"
        self.sketch.renameConstraint(1, name)
        self.sketch.setExpression("Constraints[1]", "(14 % 5 + 8) * 1 mm")
        expression = self.sketch.ExpressionEngine[0][1]
        self.assertIn("%", expression)
        text = self.copy()
        self.assertNotIn("%", text)
        self.assertIn(r"\x25", text)
        for suffix in ("001", "002"):
            bindings = len(self.sketch.ExpressionEngine)
            with patch.object(App.Console, "PrintWarning") as warning:
                count = self.paste()
            warning.assert_not_called()
            self.assertEqual(self.sketch.Constraints[count].Name, name + suffix)
            self.assertEqual(
                [value for path, value in self.sketch.ExpressionEngine],
                [expression] * (bindings + 1),
            )

    def test_cross_document_drops_external_expression_and_keeps_internal(self):
        sheet = self.doc.addObject("Spreadsheet::Sheet", "Spreadsheet")
        sheet.set("A1", "12 mm")
        sheet.setAlias("A1", "width")
        self.doc.recompute()
        self.sketch.renameConstraint(1, "Width %")
        self.sketch.setExpression("Constraints[1]", "Spreadsheet.width")
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.setExpression(f"Constraints[{driver}]", "12 mm")
        follower_geo = self.sketch.addGeometry(
            Part.LineSegment(App.Vector(0, 20, 0), App.Vector(12, 20, 0)), False
        )
        follower = self.sketch.addConstraint(Sketcher.Constraint("Distance", follower_geo, 12.0))
        self.sketch.setExpression(f"Constraints[{follower}]", f"Constraints[{driver}]")
        self.copy(("Edge1", "Edge2", "Edge3"))
        Gui.activeDocument().resetEdit()
        other = App.newDocument("ClipboardTarget")
        self.addCleanup(self.cleanup_gui_document, other)
        sheet = other.addObject("Spreadsheet::Sheet", "Spreadsheet")
        sheet.set("A1", "99 mm")
        sheet.setAlias("A1", "width")
        target = self.make_sketch(document=other)
        other.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(target.Name))
        self.flush_gui()
        count, geometries = target.ConstraintCount, target.GeometryCount
        with patch.object(App.Console, "PrintWarning") as warning:
            Gui.runCommand("Sketcher_Paste")
            self.flush_gui()
        warning.assert_called_once()
        self.assertIn("Width %", warning.call_args.args[0])
        self.assertIn("Spreadsheet.width", warning.call_args.args[0])
        self.assertEqual(target.GeometryCount, geometries + 3)
        self.assertEqual(target.ConstraintCount, count + 4)
        self.assertEqual(len(target.ExpressionEngine), 2)
        self.assert_expression(target, count + 1, None)
        self.assertAlmostEqual(target.getDatum(count + 1).Value, 12.0)
        self.assert_expression(target, count + 2, "12 mm")
        target.setExpression(f"Constraints[{count + 2}]", None)
        target.setDatum(count + 2, App.Units.Quantity("24 mm"))
        other.recompute()
        self.assertAlmostEqual(target.getDatum(count + 3).Value, 24.0)

    def test_same_name_document_external_expression_warns_once(self):
        self.cleanup_gui_document(self.doc)
        self.doc = None
        source = App.newDocument("PasteUidSrc")
        self.doc = source
        source.UndoMode = 1
        sheet = source.addObject("Spreadsheet::Sheet", "Spreadsheet")
        sheet.set("A1", "12 mm")
        sheet.setAlias("A1", "Radius")
        self.sketch = source.addObject("Sketcher::SketchObject", "Sketch")
        circle = self.sketch.addGeometry(Part.Circle(App.Vector(), App.Vector(0, 0, 1), 12), False)
        radius = self.sketch.addConstraint(Sketcher.Constraint("Radius", circle, 12.0))
        self.sketch.setExpression(f"Constraints[{radius}]", "Spreadsheet.Radius")
        source.recompute()
        self.copy(("Edge1",))
        Gui.activeDocument().resetEdit()
        self.cleanup_gui_document(source)
        self.doc = None
        target_document = App.newDocument("PasteUidSrc")
        self.doc = target_document
        target_document.UndoMode = 1
        sheet = target_document.addObject("Spreadsheet::Sheet", "Spreadsheet")
        sheet.set("A1", "99 mm")
        sheet.setAlias("A1", "Radius")
        target = target_document.addObject("Sketcher::SketchObject", "Sketch")
        target_document.recompute()
        self.sketch = target
        self.edit_target(target)
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste(target)
        warning.assert_called_once()
        self.assertIn("Spreadsheet.Radius", warning.call_args.args[0])
        self.assertEqual(target.ExpressionEngine, [])
        self.assert_expression(target, count, None)
        self.assertAlmostEqual(target.getDatum(count).Value, 12.0)

    def test_same_name_document_unpasted_expression_warns_once(self):
        self.cleanup_gui_document(self.doc)
        self.doc = None
        source = App.newDocument("PasteUidSrc")
        self.doc = source
        source.UndoMode = 1
        self.sketch = self.make_sketch(document=source)
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver")
        self.sketch.setExpression("Constraints[1]", f"Constraints[{driver}]")
        source.recompute()
        self.copy(("Edge2",))
        Gui.activeDocument().resetEdit()
        self.cleanup_gui_document(source)
        self.doc = None
        target_document = App.newDocument("PasteUidSrc")
        self.doc = target_document
        target_document.UndoMode = 1
        target = self.make_sketch(document=target_document)
        target.renameConstraint(1, "Driver")
        target.setDatum(1, App.Units.Quantity("99 mm"))
        target_document.recompute()
        self.sketch = target
        self.edit_target(target)
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste(target)
        warning.assert_called_once()
        self.assertIn("Reference to unpasted constraint", warning.call_args.args[0])
        self.assertEqual(target.ExpressionEngine, [])
        self.assert_expression(target, count, None)
        self.assertAlmostEqual(target.getDatum(count).Value, 12.0)

    def test_cut_keeps_expression_on_paste(self):
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints[1]", "12 mm")
        self.copy(command="Sketcher_Cut")
        self.flush_gui()
        self.assertEqual(self.sketch.GeometryCount, 1)
        self.assertEqual(self.sketch.ConstraintCount, 1)
        count = self.paste()
        self.assertEqual(self.sketch.Constraints[count].Name, "Width")
        self.assert_expression(self.sketch, count, "12 mm")

    def test_same_sketch_named_constraint(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver")
        self.sketch.setExpression("Constraints[1]", ".Constraints.Driver")
        self.copy()
        count = self.paste()
        self.assert_expression(self.sketch, count, ".Constraints.Driver")

    def test_same_sketch_quoted_constraint_name(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver ' \u00b5")
        self.sketch.setExpression("Constraints[1]", f".Constraints[{driver}]")
        self.copy()
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste()
        warning.assert_not_called()
        self.sketch.setDatum(driver, App.Units.Quantity("24 mm"))
        self.doc.recompute()
        self.assertAlmostEqual(self.sketch.getDatum(count).Value, 24.0)

    def test_cut_keeps_unpasted_index_reference_after_reindex(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.setExpression("Constraints[1]", f"Constraints[{driver}]")
        self.copy(command="Sketcher_Cut")
        self.flush_gui()
        # Removing Width moves the unpasted driver from index 2 to index 1.
        self.assertEqual(self.sketch.ConstraintCount, 2)
        count = self.paste()
        self.sketch.setDatum(1, App.Units.Quantity("24 mm"))
        self.doc.recompute()
        self.assertAlmostEqual(self.sketch.getDatum(count).Value, 24.0)

    def test_replaced_unpasted_driver_warns_once(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.setExpression("Constraints[1]", f"Constraints[{driver}]")
        self.copy()
        self.sketch.delConstraint(driver)
        # A new constraint at the same index, with the same value, is not the driver.
        self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste()
        warning.assert_called_once()
        self.assertIn(f"Constraints[{count}]", warning.call_args.args[0])
        self.assert_expression(self.sketch, count, None)

    def check_dangling_reference(self, command):
        for reference in ("deleted_name", "deleted_index", "cleared_name"):
            with self.subTest(reference=reference):
                Gui.activeDocument().resetEdit()
                self.sketch = self.make_sketch("Source")
                driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
                self.sketch.renameConstraint(1, "Width")
                if reference == "deleted_index":
                    path = f"Constraints[{driver}]"
                else:
                    self.sketch.renameConstraint(driver, "Driver")
                    path = ".Constraints.Driver"
                self.sketch.setExpression("Constraints.Width", path)
                if reference == "cleared_name":
                    self.sketch.renameConstraint(driver, "")
                else:
                    self.sketch.delConstraint(driver)
                self.assert_expression(self.sketch, 1, path)
                self.copy(command=command)
                self.flush_gui()
                before = (
                    self.sketch.GeometryCount,
                    self.sketch.ConstraintCount,
                    self.sketch.ExpressionEngine,
                )
                with patch.object(App.Console, "PrintWarning") as warning:
                    count = self.paste()
                warning.assert_called_once()
                self.assertIn("Width", warning.call_args.args[0])
                self.assertIn(path, warning.call_args.args[0])
                self.assert_expression(self.sketch, count, None)
                self.doc.undo()
                self.assertEqual(
                    (
                        self.sketch.GeometryCount,
                        self.sketch.ConstraintCount,
                        self.sketch.ExpressionEngine,
                    ),
                    before,
                )

    def test_copy_dangling_reference_warns_once_and_keeps_value(self):
        self.check_dangling_reference("Sketcher_CopyClipboard")

    def test_cut_dangling_reference_warns_once_and_keeps_value(self):
        self.check_dangling_reference("Sketcher_Cut")

    def test_same_sketch_names_and_internal_expression_repeated_paste(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver")
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints[1]", ".Constraints.Driver")
        self.copy(("Edge1", "Edge2"))
        for suffix in ("001", "002"):
            count = self.sketch.ConstraintCount
            undo_count = self.doc.UndoCount
            Gui.runCommand("Sketcher_Paste")
            self.flush_gui()
            self.assertEqual(self.doc.UndoCount, undo_count + 1)
            self.assertEqual(self.sketch.Constraints[count + 1].Name, "Width" + suffix)
            self.assertEqual(self.sketch.Constraints[count + 2].Name, "Driver" + suffix)
            self.sketch.setDatum(count + 2, App.Units.Quantity("24 mm"))
            self.doc.recompute()
            self.assertAlmostEqual(self.sketch.getDatum(count + 1).Value, 24.0)
            self.assertAlmostEqual(self.sketch.getDatum(1).Value, 12.0)
        self.assertEqual(self.sketch.Constraints[2].Name, "Driver")

    def test_cross_sketch_keeps_name(self):
        self.sketch.renameConstraint(1, "Width")
        self.copy()
        target = self.make_sketch("Target")
        self.edit_target(target)
        count = self.paste(target)
        self.assertEqual(target.Constraints[count].Name, "Width")

    def test_cross_sketch_unpasted_named_constraint_warns_once(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver")
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints.Width", ".Constraints.Driver")
        self.copy()
        target = self.make_sketch("Target")
        target.renameConstraint(1, "Driver")
        target.setDatum(1, App.Units.Quantity("99 mm"))
        self.edit_target(target)
        with patch.object(App.Console, "PrintWarning") as warning:
            self.paste(target)
        warning.assert_called_once()
        self.assertIn("Width", warning.call_args.args[0])
        self.assertIn("Driver", warning.call_args.args[0])
        self.assertEqual(target.ExpressionEngine, [])
        self.assertEqual(target.Constraints[1].Name, "Driver")
        self.assertAlmostEqual(target.getDatum(1).Value, 99.0)

    def test_internal_index_expression_cross_sketch(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.setExpression("Constraints[1]", f"Constraints[{driver}]")
        self.copy(("Edge1", "Edge2"))
        target = self.make_sketch("Target")
        self.edit_target(target)
        Gui.runCommand("Sketcher_Paste")
        self.flush_gui()
        self.assertEqual(target.ConstraintCount, 5)
        target.setDatum(4, App.Units.Quantity("24 mm"))
        self.doc.recompute()
        self.assertAlmostEqual(target.getDatum(3).Value, 24.0)

    def check_internal_reference_spellings(self, cross_sketch):
        for named in (False, True):
            for qualified in (False, True):
                paths = ("Constraints[2]", "Constraints.Driver") if named else ("Constraints[2]",)
                for path in paths:
                    for local in (False, True):
                        # Object-qualified references cannot also have a leading local dot.
                        if qualified and local:
                            continue
                        Gui.activeDocument().resetEdit()
                        self.sketch = self.make_sketch("Source")
                        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
                        if named:
                            self.sketch.renameConstraint(driver, "Driver")
                        prefix = self.sketch.Name + "." if qualified else ("." if local else "")
                        expression = prefix + path
                        with self.subTest(cross_sketch=cross_sketch, expression=expression):
                            self.sketch.setExpression("Constraints[1]", expression)
                            self.copy(("Edge1", "Edge2"))
                            target = self.make_sketch("Target") if cross_sketch else self.sketch
                            if cross_sketch:
                                self.edit_target(target)
                            count = target.ConstraintCount
                            undo_count = self.doc.UndoCount
                            with patch.object(App.Console, "PrintWarning") as warning:
                                Gui.runCommand("Sketcher_Paste")
                                self.flush_gui()
                            warning.assert_not_called()
                            self.assertEqual(target.ConstraintCount, count + 3)
                            self.assertEqual(self.doc.UndoCount, undo_count + 1)
                            target.setDatum(count + 2, App.Units.Quantity("24 mm"))
                            self.doc.recompute()
                            self.assertAlmostEqual(target.getDatum(count + 1).Value, 24.0)
                            self.assertAlmostEqual(self.sketch.getDatum(1).Value, 12.0)

    def test_internal_reference_spellings_same_sketch(self):
        self.check_internal_reference_spellings(False)

    def test_internal_reference_spellings_cross_sketch(self):
        self.check_internal_reference_spellings(True)

    def test_cut_unpasted_driver_after_undo_redo(self):
        for history in ("undo", "undo_redo", "undo_redo_undo"):
            with self.subTest(history=history):
                Gui.activeDocument().resetEdit()
                self.sketch = self.doc.addObject("Sketcher::SketchObject", "Source")
                for index, length in enumerate((5.0, 12.0, 12.0)):
                    self.sketch.addGeometry(
                        Part.LineSegment(
                            App.Vector(0, index * 10, 0), App.Vector(length, index * 10, 0)
                        ),
                        False,
                    )
                    self.sketch.addConstraint(Sketcher.Constraint("Distance", index, length))
                self.sketch.setExpression("Constraints[1]", "Constraints[2]")
                self.copy(("Edge1", "Edge2"), command="Sketcher_Cut")
                self.flush_gui()
                self.assertEqual(self.sketch.ConstraintCount, 1)
                self.doc.undo()
                if history != "undo":
                    self.doc.redo()
                if history == "undo_redo_undo":
                    self.doc.undo()
                count = self.sketch.ConstraintCount
                geometries = self.sketch.GeometryCount
                undo_count = self.doc.UndoCount
                with patch.object(App.Console, "PrintWarning") as warning:
                    Gui.runCommand("Sketcher_Paste")
                    self.flush_gui()
                warning.assert_not_called()
                self.assertEqual(self.sketch.ConstraintCount, count + 2)
                self.assertEqual(self.sketch.GeometryCount, geometries + 2)
                self.assertEqual(self.doc.UndoCount, undo_count + 1)
                self.assertAlmostEqual(self.sketch.getDatum(count).Value, 5.0)
                self.assertAlmostEqual(self.sketch.getDatum(count + 1).Value, 12.0)
                driver = 0 if history == "undo_redo" else 2
                self.sketch.setDatum(driver, App.Units.Quantity("24 mm"))
                self.doc.recompute()
                self.assertAlmostEqual(self.sketch.getDatum(count + 1).Value, 24.0)

    def test_cut_internal_named_expression_cross_sketch(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.renameConstraint(driver, "Driver")
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints.Width", ".Constraints.Driver")
        self.copy(("Edge1", "Edge2"), command="Sketcher_Cut")
        self.flush_gui()
        self.assertEqual(self.sketch.GeometryCount, 0)
        self.assertEqual(self.sketch.ConstraintCount, 0)
        target = self.make_sketch("Target")
        self.edit_target(target)
        Gui.runCommand("Sketcher_Paste")
        self.flush_gui()
        self.assertEqual(target.Constraints[3].Name, "Width")
        self.assertEqual(target.Constraints[4].Name, "Driver")
        target.setDatum(4, App.Units.Quantity("24 mm"))
        self.doc.recompute()
        self.assertAlmostEqual(target.getDatum(3).Value, 24.0)

    def test_expression_with_quoted_unicode_label(self):
        variables = self.doc.addObject("App::VarSet", "Variables")
        variables.Label = "Dimensions % ' \u00b5"
        variables.addProperty("App::PropertyLength", "width")
        variables.width = 12
        expression = "<<Dimensions % ' \u00b5>>.width"
        self.sketch.setExpression("Constraints[1]", expression)
        expression = dict(self.sketch.ExpressionEngine)["Constraints[1]"]
        text = self.copy()
        self.assertNotIn("%", text)
        count = self.paste()
        self.assert_expression(self.sketch, count, expression)

    def test_constraint_without_expression(self):
        self.copy()
        self.paste()
        self.assertEqual(self.sketch.ExpressionEngine, [])

    def test_legacy_clipboard(self):
        self.sketch.setExpression("Constraints[1]", "12 mm")
        text = self.copy()
        # Everything through addConstraint is the pre-expression clipboard format.
        text = (
            text[: text.index("# Restore constraint expressions")]
            if ("# Restore constraint expressions" in text)
            else text
        )
        text = text.replace("lastConstraintId = objectStr.ConstraintCount\n", "")
        QtGui.QApplication.clipboard().setText(text)
        before = self.sketch.ExpressionEngine
        self.paste()
        self.assertEqual(self.sketch.ExpressionEngine, before)

    def test_unknown_object_warns_once_and_keeps_value(self):
        variables = self.doc.addObject("App::VarSet", "Variables")
        variables.addProperty("App::PropertyLength", "width")
        variables.width = 12
        self.sketch.renameConstraint(1, "Width")
        self.sketch.setExpression("Constraints.Width", "Variables.width")
        self.copy()
        Gui.activeDocument().resetEdit()
        other = App.newDocument("ClipboardTarget")
        self.addCleanup(self.cleanup_gui_document, other)
        target = self.make_sketch(document=other)
        other.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(target.Name))
        self.flush_gui()
        with patch.object(App.Console, "PrintWarning") as warning:
            self.paste(target)
        warning.assert_called_once()
        self.assertIn("Width", warning.call_args.args[0])
        self.assertEqual(target.ExpressionEngine, [])
        other.undo()
        self.assertEqual(target.ConstraintCount, 2)
        self.assertEqual(target.GeometryCount, 2)

    def test_cycle_warns_once_and_keeps_value(self):
        driver = self.sketch.addConstraint(Sketcher.Constraint("Distance", 0, 12.0))
        self.sketch.setExpression("Constraints[1]", f"Constraints[{driver}]")
        self.copy()
        Gui.activeDocument().resetEdit()
        target = self.make_sketch("Target")
        self.doc.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(target.Name))
        self.flush_gui()
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste(target)
        warning.assert_called_once()
        self.assertIn(f"Constraints[{count}]", warning.call_args.args[0])
        self.assertEqual(target.ExpressionEngine, [])

    def test_string_result_warns_once_and_keeps_radius(self):
        variables = self.doc.addObject("App::VarSet", "Variables")
        variables.addProperty("App::PropertyLength", "width")
        variables.width = 12
        circle = self.sketch.addGeometry(
            Part.Circle(App.Vector(30, 0, 0), App.Vector(0, 0, 1), 12), False
        )
        radius = self.sketch.addConstraint(Sketcher.Constraint("Radius", circle, 12.0))
        self.sketch.setExpression(f"Constraints[{radius}]", "Variables.width")
        self.copy(("Edge3",))
        Gui.activeDocument().resetEdit()
        other = App.newDocument("ClipboardStringTarget")
        self.addCleanup(self.cleanup_gui_document, other)
        other.UndoMode = 1
        variables = other.addObject("App::VarSet", "Variables")
        variables.addProperty("App::PropertyString", "width")
        variables.width = "not a length"
        target = self.make_sketch(document=other)
        other.recompute()
        self.assertTrue(Gui.activeDocument().setEdit(target.Name))
        self.flush_gui()
        with patch.object(App.Console, "PrintWarning") as warning:
            count = self.paste(target)
        # Check all fallback guarantees even when the binding poisons recompute.
        with self.subTest("warning"):
            warning.assert_called_once()
            self.assertIn(f"Constraints[{count}]", warning.call_args.args[0])
        with self.subTest("binding"):
            self.assertEqual(target.ExpressionEngine, [])
        Gui.activeDocument().resetEdit()
        target.touch()
        other.recompute()
        with self.subTest("recompute"):
            self.assertTrue(target.isValid(), target.getStatusString())
            self.assertNotIn("Invalid", target.State)
            self.assertFalse(other.mustExecute())
            self.assertTrue(all(obj.isValid() for obj in other.Objects))
            self.assertAlmostEqual(target.getDatum(count).Value, 12.0)
