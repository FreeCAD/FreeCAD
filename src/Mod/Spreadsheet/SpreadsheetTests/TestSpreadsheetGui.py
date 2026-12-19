# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2021 Chris Hennes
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

import unittest
import FreeCAD

from PySide import QtCore, QtGui, QtWidgets
import FreeCADGui

# ----------------------------------------------------------------------------------
# define the functions to test the FreeCAD Spreadsheet GUI
# ----------------------------------------------------------------------------------


class SpreadsheetGuiCases(unittest.TestCase):
    def setUp(self):
        self.doc = FreeCAD.newDocument()
        self.sheet = self.doc.addObject("Spreadsheet::Sheet", "Spreadsheet")
        self.view_provider = self.sheet.ViewObject

    def getTableView(self):
        return self.view_provider.getView()

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def injectSimpleData(self):
        """A utility function to initialize a blank sheet with some known data"""
        self.sheet.clearAll()
        self.sheet.set("A1", "1")
        self.sheet.set("A2", "2")
        self.sheet.set("A3", "3")
        self.sheet.set("A4", "4")
        self.sheet.set("B1", "5")
        self.sheet.set("B2", "6")
        self.sheet.set("B3", "7")
        self.sheet.set("B4", "8")
        self.sheet.set("C1", "9")
        self.sheet.set("C2", "10")
        self.sheet.set("C3", "11")
        self.sheet.set("C4", "12")
        self.sheet.set("D1", "13")
        self.sheet.set("D2", "14")
        self.sheet.set("D3", "15")
        self.sheet.set("D4", "16")
        self.doc.recompute()

    def testCopySingleCell(self):
        self.injectSimpleData()

        # Make sure we target the spreadsheet widget
        self.view_provider.doubleClicked()
        main_window = FreeCADGui.getMainWindow()
        QtWidgets.QApplication.setActiveWindow(main_window)
        subwindow = main_window.findChild(QtWidgets.QMdiArea).activeSubWindow()
        subwindow.findChild(QtWidgets.QGraphicsView).setFocus()
        FreeCADGui.updateGui()

        view = self.getTableView()
        view.select("A1", QtCore.QItemSelectionModel.ClearAndSelect.value)
        view.setCurrentIndex("A1")
        FreeCAD.Gui.runCommand("Std_Copy", 0)
        view.select("E5", QtCore.QItemSelectionModel.ClearAndSelect.value)
        view.setCurrentIndex("E5")
        FreeCAD.Gui.runCommand("Std_Paste", 0)
        self.doc.recompute()
        self.assertEqual(self.sheet.get("A1"), self.sheet.get("E5"))

    def openSheetView(self):
        self.view_provider.doubleClicked()
        main_window = FreeCADGui.getMainWindow()
        QtWidgets.QApplication.setActiveWindow(main_window)
        FreeCADGui.updateGui()
        subwindow = main_window.findChild(QtWidgets.QMdiArea).activeSubWindow()
        self.assertIsNotNone(subwindow)
        return self.getTableView(), subwindow

    def findConfAction(self, subwindow):
        for widget in QtWidgets.QApplication.allWidgets():
            if not widget.inherits("SpreadsheetGui::SheetTableView") or not widget.isVisible():
                continue
            parent = widget.parentWidget()
            while parent is not None and parent is not subwindow:
                parent = parent.parentWidget()
            if parent is not subwindow:
                continue
            for action in widget.findChildren(QtGui.QAction):
                if "Configuration Table" in action.text():
                    return widget, action
        # Fallback if SheetTableView is hosted inside a QGraphicsProxyWidget
        gv = subwindow.findChild(QtWidgets.QGraphicsView)
        scene = gv.scene() if gv is not None else None
        for widget in QtWidgets.QApplication.allWidgets():
            if not widget.inherits("SpreadsheetGui::SheetTableView") or not widget.isVisible():
                continue
            top = widget.window()
            proxy = top.graphicsProxyWidget() if top is not None else None
            if scene is not None and proxy is not None and proxy.scene() is not scene:
                continue
            for action in widget.findChildren(QtGui.QAction):
                if "Configuration Table" in action.text():
                    return widget, action
        self.fail("Could not find Configuration Table action")

    def openConfDialog(self, view, subwindow, start_cell, end_cell, callback):
        view.setCurrentIndex(start_cell)
        view.select(start_cell, end_cell, QtCore.QItemSelectionModel.ClearAndSelect.value)
        FreeCADGui.updateGui()

        _table_view, action = self.findConfAction(subwindow)
        result = {}

        def on_timer():
            dlg = QtWidgets.QApplication.activeModalWidget()
            if dlg is None:
                result["error"] = "No active modal dialog"
                return
            try:
                callback(dlg, result)
            except Exception as exc:  # pylint: disable=broad-exception-caught
                result["exception"] = exc
                dlg.reject()

        QtCore.QTimer.singleShot(50, on_timer)
        action.trigger()
        FreeCADGui.updateGui()
        if "exception" in result:
            raise result["exception"]
        self.assertNotIn("error", result)
        return result

    def setupHorizontalConfData(self):
        self.sheet.clearAll()
        self.sheet.set("A1", "Name")
        self.sheet.set("B1", "Width")
        self.sheet.set("C1", "Height")
        self.sheet.set("D1", "Slots")
        self.sheet.set("A3", "Mini-ITX")
        self.sheet.set("B3", "170")
        self.sheet.set("C3", "170")
        self.sheet.set("D3", "1")
        self.sheet.set("A4", "microATX")
        self.sheet.set("B4", "244")
        self.sheet.set("C4", "244")
        self.sheet.set("D4", "4")
        self.doc.recompute()

    def setupVerticalConfData(self):
        self.sheet.clearAll()
        self.sheet.set("B2", "Small")
        self.sheet.set("C2", "Large")
        self.sheet.set("B3", "10")
        self.sheet.set("B4", "20")
        self.sheet.set("B5", "30")
        self.sheet.set("C3", "40")
        self.sheet.set("C4", "50")
        self.sheet.set("C5", "60")
        self.doc.recompute()

    def testConfigurationTableRespectsEditedRange(self):
        self.setupHorizontalConfData()
        view, subwindow = self.openSheetView()

        def edit_and_accept(dlg, res):
            le_start = dlg.findChild(QtWidgets.QLineEdit, "lineEditStart")
            le_end = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd")
            le_prop = dlg.findChild(QtWidgets.QLineEdit, "lineEditProp")
            le_group = dlg.findChild(QtWidgets.QLineEdit, "lineEditGroup")
            rb_h = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationHorizontal")

            res["initial_start"] = le_start.text()
            res["initial_end"] = le_end.text()
            res["initial_horiz"] = rb_h.isChecked()

            le_end.setText("d2")
            le_prop.setText("MotherboardSize")
            le_group.setText("Specs")
            dlg.accept()

        res = self.openConfDialog(view, subwindow, "A2", "B4", edit_and_accept)
        self.assertEqual(res["initial_start"], "A2")
        self.assertEqual(res["initial_end"], "B2")
        self.assertTrue(res["initial_horiz"])

        expr_paths = [path for path, _ in self.sheet.ExpressionEngine]
        self.assertIn(".cells.Bind.B2.D2", expr_paths)
        self.assertNotIn(".cells.Bind.B2.B2", expr_paths)
        self.assertEqual(self.sheet.get("A2"), "Mini-ITX")
        self.assertEqual(self.sheet.get("B2"), 170)
        self.assertEqual(self.sheet.get("C2"), 170)
        self.assertEqual(self.sheet.get("D2"), 1)

        self.sheet.MotherboardSize = "microATX"
        self.doc.recompute()
        self.assertEqual(self.sheet.get("A2"), "microATX")
        self.assertEqual(self.sheet.get("B2"), 244)
        self.assertEqual(self.sheet.get("C2"), 244)
        self.assertEqual(self.sheet.get("D2"), 4)

    def testConfigurationTableRestoresSavedHorizontalRange(self):
        self.setupHorizontalConfData()
        view, subwindow = self.openSheetView()

        def setup_cb(dlg, _res):
            dlg.findChild(QtWidgets.QLineEdit, "lineEditProp").setText("Config")
            dlg.findChild(QtWidgets.QLineEdit, "lineEditGroup").setText("MyGroup")
            dlg.accept()

        self.openConfDialog(view, subwindow, "A2", "D4", setup_cb)

        def inspect_cb(dlg, res):
            res["start"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditStart").text()
            res["end"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd").text()
            res["prop"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditProp").text()
            res["group"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditGroup").text()
            res["horiz"] = dlg.findChild(
                QtWidgets.QRadioButton, "radioButtonOrientationHorizontal"
            ).isChecked()
            res["vert"] = dlg.findChild(
                QtWidgets.QRadioButton, "radioButtonOrientationVertical"
            ).isChecked()
            dlg.reject()

        # Reopening with a partial horizontal selection restores the saved range
        res_partial = self.openConfDialog(view, subwindow, "A2", "B2", inspect_cb)
        self.assertEqual(res_partial["start"], "A2")
        self.assertEqual(res_partial["end"], "D2")
        self.assertEqual(res_partial["prop"], "Config")
        self.assertEqual(res_partial["group"], "MyGroup")
        self.assertTrue(res_partial["horiz"])
        self.assertFalse(res_partial["vert"])

        # Reopening with a single-column selection restores both range and Horizontal orientation
        res_col = self.openConfDialog(view, subwindow, "A2", "A4", inspect_cb)
        self.assertEqual(res_col["start"], "A2")
        self.assertEqual(res_col["end"], "D2")
        self.assertEqual(res_col["prop"], "Config")
        self.assertEqual(res_col["group"], "MyGroup")
        self.assertTrue(res_col["horiz"])
        self.assertFalse(res_col["vert"])

        # Editing the restored range shrinks the binding cleanly
        def shrink_cb(dlg, _res):
            dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd").setText("C2")
            dlg.accept()

        self.openConfDialog(view, subwindow, "A2", "A4", shrink_cb)
        expr_paths = [path for path, _ in self.sheet.ExpressionEngine]
        self.assertIn(".cells.Bind.B2.C2", expr_paths)
        self.assertNotIn(".cells.Bind.B2.D2", expr_paths)

        # Unsetup cleans up binding, anchor cell, and dynamic property
        def unsetup_cb(dlg, _res):
            dlg.findChild(QtWidgets.QPushButton, "btnDiscard").click()

        self.openConfDialog(view, subwindow, "A2", "A4", unsetup_cb)
        bind_paths = [
            path for path, _ in self.sheet.ExpressionEngine if path.startswith(".cells.Bind")
        ]
        self.assertEqual(bind_paths, [])
        self.assertEqual(self.sheet.getContents("A2"), "")
        self.assertFalse(hasattr(self.sheet, "Config"))

    def testConfigurationTableRestoresSavedVerticalRange(self):
        self.setupVerticalConfData()
        view, subwindow = self.openSheetView()

        def setup_cb(dlg, res):
            le_end = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd")
            rb_v = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationVertical")
            res["initial_end"] = le_end.text()
            res["initial_vert"] = rb_v.isChecked()
            le_end.setText("A5")
            dlg.findChild(QtWidgets.QLineEdit, "lineEditProp").setText("Size")
            dlg.accept()

        res = self.openConfDialog(view, subwindow, "A2", "A4", setup_cb)
        self.assertEqual(res["initial_end"], "A4")
        self.assertTrue(res["initial_vert"])

        expr_paths = [path for path, _ in self.sheet.ExpressionEngine]
        self.assertIn(".cells.Bind.A3.A5", expr_paths)
        self.assertEqual(self.sheet.get("A3"), 10)
        self.assertEqual(self.sheet.get("A4"), 20)
        self.assertEqual(self.sheet.get("A5"), 30)

        self.sheet.Size = "Large"
        self.doc.recompute()
        self.assertEqual(self.sheet.get("A3"), 40)
        self.assertEqual(self.sheet.get("A4"), 50)
        self.assertEqual(self.sheet.get("A5"), 60)

        # Reopening with a single-row selection restores saved Vertical range and orientation
        def inspect_cb(dlg, res_reopen):
            res_reopen["start"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditStart").text()
            res_reopen["end"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd").text()
            res_reopen["prop"] = dlg.findChild(QtWidgets.QLineEdit, "lineEditProp").text()
            res_reopen["vert"] = dlg.findChild(
                QtWidgets.QRadioButton, "radioButtonOrientationVertical"
            ).isChecked()
            dlg.reject()

        reopened = self.openConfDialog(view, subwindow, "A2", "C2", inspect_cb)
        self.assertEqual(reopened["start"], "A2")
        self.assertEqual(reopened["end"], "A5")
        self.assertEqual(reopened["prop"], "Size")
        self.assertTrue(reopened["vert"])

    def testConfigurationTableOrientationToggleAndSwitch(self):
        self.setupHorizontalConfData()
        view, subwindow = self.openSheetView()

        # Toggling orientation on a 2D selection projects between axes without error
        def toggle_2d_cb(dlg, res):
            le_end = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd")
            rb_h = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationHorizontal")
            rb_v = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationVertical")
            res["start_end"] = le_end.text()
            rb_v.click()
            res["after_vert"] = le_end.text()
            rb_h.click()
            res["after_horiz"] = le_end.text()
            dlg.reject()

        res_2d = self.openConfDialog(view, subwindow, "A2", "D4", toggle_2d_cb)
        self.assertEqual(res_2d["start_end"], "D2")
        self.assertEqual(res_2d["after_vert"], "A4")
        self.assertEqual(res_2d["after_horiz"], "D2")

        # Toggling a 1-column selection to Horizontal does not throw, and editing end cell works
        def toggle_1d_and_accept(dlg, res):
            le_end = dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd")
            rb_h = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationHorizontal")
            rb_h.click()
            res["after_click_end"] = le_end.text()
            le_end.setText("D2")
            dlg.findChild(QtWidgets.QLineEdit, "lineEditProp").setText("Mode")
            dlg.accept()

        self.openConfDialog(view, subwindow, "A2", "A4", toggle_1d_and_accept)
        expr_paths = [path for path, _ in self.sheet.ExpressionEngine]
        self.assertIn(".cells.Bind.B2.D2", expr_paths)

        # Switching an existing Horizontal table to Vertical removes the old horizontal binding
        self.sheet.set("B3", "Opt1")
        self.sheet.set("C3", "Opt2")
        self.sheet.set("D3", "Opt3")
        self.doc.recompute()

        def switch_to_vertical(dlg, _res):
            rb_v = dlg.findChild(QtWidgets.QRadioButton, "radioButtonOrientationVertical")
            rb_v.click()
            dlg.findChild(QtWidgets.QLineEdit, "lineEditEnd").setText("A4")
            dlg.accept()

        self.openConfDialog(view, subwindow, "A2", "A4", switch_to_vertical)
        expr_paths = [path for path, _ in self.sheet.ExpressionEngine]
        self.assertIn(".cells.Bind.A3.A4", expr_paths)
        self.assertNotIn(".cells.Bind.B2.D2", expr_paths)
