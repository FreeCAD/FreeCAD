# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 FreeCAD contributors
# SPDX-FileNotice: Part of the FreeCAD project.

"""GUI regression tests for MDI view type IDs.

To run tests:
    FreeCAD -t TestMDIView.TestMDIView
"""

import os
import tempfile
import unittest

import FreeCAD
import FreeCADGui
from PySide6 import QtWidgets


class PythonView:
    def __init__(self):
        self._widget = QtWidgets.QWidget()

    def widget(self):
        return self._widget


class TestMDIView(unittest.TestCase):
    def setUp(self):
        self.doc = FreeCAD.newDocument("TestMDIView")
        FreeCADGui.ActiveDocument = FreeCADGui.getDocument(self.doc.Name)

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def test_3d_view_type_id(self):
        view = FreeCADGui.ActiveDocument.ActiveView

        self.assertEqual(view.getTypeId(), "Gui::View3DInventor")

    def test_python_view_type_id(self):
        main_window = FreeCADGui.getMainWindow()
        view = main_window.addWindow(PythonView())

        try:
            self.assertEqual(view.getTypeId(), "Gui::MDIViewPyWrap")
        finally:
            main_window.removeWindow(view)

    def test_open_python_and_macro_tab_uses_filename_only(self):
        main_window = FreeCADGui.getMainWindow()
        mdi_area = main_window.findChild(QtWidgets.QMdiArea)
        self.assertIsNotNone(mdi_area)

        with tempfile.TemporaryDirectory() as tmp_dir:
            cases = (
                ("sample_macro.FCMacro", lambda path: FreeCADGui.open(path)),
                ("sample_script.py", lambda path: FreeCADGui.open(path)),
                ("dropped_macro.FCMacro", lambda path: FreeCADGui.insert(path, self.doc.Name)),
            )
            for filename, opener in cases:
                file_path = os.path.join(tmp_dir, filename)
                with open(file_path, "w", encoding="utf-8") as handle:
                    handle.write("print('hello')\n")

                before = set(mdi_area.subWindowList())
                opener(file_path)
                QtWidgets.QApplication.processEvents()
                new_windows = [w for w in mdi_area.subWindowList() if w not in before]
                self.assertEqual(len(new_windows), 1)

                subwindow = new_windows[0]
                try:
                    title = subwindow.windowTitle()
                    self.assertTrue(
                        title.startswith(f"{filename}[*]"),
                        f"Expected tab title to start with '{filename}[*]', got {title!r}",
                    )
                    self.assertNotIn(tmp_dir, title)
                finally:
                    subwindow.close()
                    QtWidgets.QApplication.processEvents()
