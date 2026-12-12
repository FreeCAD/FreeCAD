# SPDX-License-Identifier: LGPL-2.1-or-later

"""Undo while the TechDraw Section View task is open.

Undoing the creation of a section view while editing it left a task whose OK and
Cancel crashed: the task kept raw pointers to the removed objects. The task must
close on undo.
"""

from pathlib import Path
import time
import unittest

import FreeCAD as App

if App.GuiUp:
    import FreeCADGui as Gui
    from PySide import QtCore


TEMPLATE = Path(__file__).with_name("TestTemplate.svg")


@unittest.skipUnless(App.GuiUp, "Requires the FreeCAD GUI")
class DrawTaskUndoGuiTest(unittest.TestCase):
    def setUp(self):
        import Part  # noqa: F401
        import TechDraw  # noqa: F401
        import TechDrawGui  # noqa: F401

        workbench = Gui.activeWorkbench()
        self.previous_workbench = workbench.name() if workbench else None
        Gui.activateWorkbench("TechDrawWorkbench")
        self.doc = App.newDocument("TDViewCreateUndo")
        self.doc.UndoMode = 1
        self.box = self.doc.addObject("Part::Box", "Box")
        self.page = self.doc.addObject("TechDraw::DrawPage", "Page")
        template = self.doc.addObject("TechDraw::DrawSVGTemplate", "Template")
        template.Template = str(TEMPLATE)
        self.page.Template = template
        self.doc.recompute()
        App.setActiveDocument(self.doc.Name)
        self.page.ViewObject.show()
        self._pump(200)
        self.doc.clearUndos()

    def tearDown(self):
        Gui.Selection.clearSelection()
        if Gui.Control.activeDialog():
            Gui.Control.closeDialog()
            self._pump(100)
        if self.doc.Name in App.listDocuments():
            App.closeDocument(self.doc.Name)
        self._pump(100)
        if self.previous_workbench:
            Gui.activateWorkbench(self.previous_workbench)

    @staticmethod
    def _pump(milliseconds=50):
        loop = QtCore.QEventLoop()
        QtCore.QTimer.singleShot(milliseconds, loop.quit)
        loop.exec_()

    def _wait(self, predicate, seconds=20):
        deadline = time.monotonic() + seconds
        while not predicate():
            if time.monotonic() > deadline:
                return False
            self._pump()
        return True

    def _base_view(self):
        view = self.doc.addObject("TechDraw::DrawViewPart", "BaseView")
        self.page.addView(view)
        view.Source = [self.box]
        view.Direction = App.Vector(0, 0, 1)
        view.X, view.Y = 80, 100
        self.doc.recompute()
        self.assertTrue(self._wait(lambda: len(view.getVisibleEdges()) >= 4),
                        "The base view was not projected")
        self.doc.clearUndos()
        return view

    def _edit_then_undo(self, make):
        self.doc.openTransaction("Create edited object")
        obj = make()
        self.doc.commitTransaction()
        self.doc.recompute()
        self._pump(1000)
        name = obj.Name
        Gui.ActiveDocument.setEdit(name, 0)
        self.assertTrue(self._wait(Gui.Control.activeDialog), "The edit task did not open")
        self._pump(300)

        Gui.runCommand("Std_Undo")
        self._pump(300)

        self.assertIsNone(self.doc.getObject(name), "Undo must remove the edited object")
        self.assertFalse(Gui.Control.activeDialog(),
                         "The task must close when undo removes the object it edits")

    def test_undo_closes_section_edit_task(self):
        base = self._base_view()

        def make():
            section = self.doc.addObject("TechDraw::DrawViewSection", "Section")
            self.page.addView(section)
            section.BaseView = base
            section.Source = [self.box]
            section.SectionNormal = App.Vector(0, -1, 0)
            section.SectionOrigin = App.Vector(5, 5, 5)
            section.Direction = App.Vector(0, -1, 0)
            section.X, section.Y = 200, 100
            return section

        self._edit_then_undo(make)

    def test_undo_closes_section_create_task(self):
        self._base_view()
        self.doc.openTransaction("Change box")
        self.box.Length = 20
        self.doc.commitTransaction()
        self.doc.recompute()
        self.page.ViewObject.show()
        self._pump(300)

        Gui.Selection.clearSelection()
        Gui.runCommand("TechDraw_SectionView")
        self.assertTrue(self._wait(Gui.Control.activeDialog), "The section task did not open")
        self._pump(300)

        # Undo ends the task's open transaction; Cancel could no longer revert what the
        # task creates afterwards, so the task must close.
        Gui.runCommand("Std_Undo")
        self._pump(300)

        self.assertEqual(self.box.Length.Value, 10, "Undo must revert the last change")
        self.assertFalse(Gui.Control.activeDialog(),
                         "The section creation task must close on undo")


if __name__ == "__main__":
    unittest.main()
