# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest

import FreeCAD


class PartGuiViewProviderTestCases(unittest.TestCase):
    def setUp(self):
        self.Doc = FreeCAD.newDocument("PartGuiTest")

    def testCanDropObject(self):
        # https://github.com/FreeCAD/FreeCAD/pull/6850
        box = self.Doc.addObject("Part::Box", "Box")
        with self.assertRaises(TypeError):
            box.ViewObject.canDragObject(0)
        with self.assertRaises(TypeError):
            box.ViewObject.canDropObject(0)
        box.ViewObject.canDropObject()
        with self.assertRaises(TypeError):
            box.ViewObject.dropObject(box, 0)

    def testBooleanOperandsRetainTheirTreeLocations(self):
        import FreeCADGui
        from PySide import QtCore, QtWidgets

        FreeCADGui.activateView("Gui::View3DInventor", True)
        base = self.Doc.addObject("Part::Box", "BooleanBase")
        tool = self.Doc.addObject("Part::Box", "BooleanTool")
        tool.Placement.Base = FreeCAD.Vector(5, 0, 0)
        group = self.Doc.addObject("App::DocumentObjectGroup", "ToolGroup")
        group.addObject(tool)
        flags = QtCore.Qt.MatchExactly | QtCore.Qt.MatchRecursive
        tree_widgets = [
            tree
            for tree in FreeCADGui.getMainWindow().findChildren(QtWidgets.QTreeWidget)
            if tree.metaObject().indexOfSlot("onUpdateStatus()") != -1
        ]

        for operation in ("Cut", "Fuse", "Common", "MultiFuse", "MultiCommon", "Section"):
            with self.subTest(operation=operation):
                result_name = f"Boolean{operation}"
                result = self.Doc.addObject(f"Part::{operation}", result_name)
                if operation.startswith("Multi"):
                    result.Shapes = [base, tool]
                else:
                    result.Base, result.Tool = base, tool
                self.Doc.recompute()
                self.assertTrue(result.isValid())
                self.assertFalse(result.Shape.isNull())

                for tree in tree_widgets:
                    QtCore.QMetaObject.invokeMethod(tree, "onUpdateStatus")
                    for obj in (group, result):
                        for item in tree.findItems(obj.Label, flags):
                            item.setExpanded(True)
                FreeCADGui.updateGui()
                result_items = [
                    item for tree in tree_widgets for item in tree.findItems(result.Label, flags)
                ]
                self.assertTrue(result_items)
                self.assertTrue(all(item.childCount() == 0 for item in result_items))
                tool_parents = {
                    item.parent().text(0)
                    for tree in tree_widgets
                    for item in tree.findItems(tool.Label, flags)
                }
                self.assertEqual(tool_parents, {group.Label})
                self.assertEqual(group.Group, [tool])

                FreeCADGui.Selection.clearSelection()
                FreeCADGui.Selection.addSelection(result)
                FreeCADGui.runCommand("Std_Delete")
                self.assertIsNone(self.Doc.getObject(result_name))
                self.assertEqual(self.Doc.getObject(base.Name), base)
                self.assertEqual(group.Group, [tool])
                self.assertTrue(base.ViewObject.Visibility)
                self.assertTrue(tool.ViewObject.Visibility)

    def tearDown(self):
        # closing doc
        FreeCAD.closeDocument("PartGuiTest")
