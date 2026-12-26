# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 FreeCAD contributors

from pathlib import Path
import shutil
import tempfile
import unittest

import FreeCADGui
from PySide import QtWidgets


class PySideUicTest(unittest.TestCase):
    def test_large_combo_box_binding(self):
        box = FreeCADGui.LargeComboBox()
        for name, initial, value in (
            ("searchable", True, False),
            ("grid", False, True),
            ("popupMaximumHeight", 400, 250),
            ("gridFixedColumns", -1, 3),
            ("gridRowCount", 10, 20),
            ("popupScrollBar", False, True),
        ):
            with self.subTest(property=name):
                self.assertEqual(getattr(box, name), initial)
                setattr(box, name, value)
                self.assertEqual(getattr(box, name), value)

    def test_large_combo_box_widget_factory(self):
        parent = QtWidgets.QWidget()
        self.addCleanup(parent.deleteLater)
        layout = QtWidgets.QVBoxLayout(parent)
        box = FreeCADGui.UiLoader().createWidget("Gui::LargeComboBox", parent)
        self.assertIsInstance(box, QtWidgets.QComboBox)
        layout.addWidget(box)
        box.addItems(["First", "Second"])
        self.assertTrue(box.setProperty("grid", True))
        self.assertTrue(box.setProperty("gridFixedColumns", 3))
        self.assertTrue(box.property("grid"))
        self.assertEqual(box.property("gridFixedColumns"), 3)
        box.setCurrentIndex(1)
        self.assertEqual(box.currentText(), "Second")
        self.assertIs(box.parentWidget(), parent)

    @unittest.skipUnless(shutil.which("pyside6-uic"), "pyside6-uic is not available")
    def test_ui_file_loading(self):
        ui = """<?xml version="1.0" encoding="UTF-8"?>
<ui version="4.0">
 <class>TestWidget</class>
 <widget class="QWidget" name="TestWidget">
  <widget class="QLabel" name="label">
   <property name="text">
    <string>My String property</string>
   </property>
  </widget>
 </widget>
 <resources/>
 <connections/>
</ui>
"""

        with tempfile.TemporaryDirectory() as directory:
            ui_file = Path(directory, "TestWidget💥'\"​💥​.ui")
            ui_file.write_text(ui, encoding="utf-8")

            form_class, base_class = FreeCADGui.PySideUic.loadUiType(str(ui_file))

        self.assertEqual(form_class.__name__, "Ui_TestWidget")
        self.assertIs(base_class, QtWidgets.QWidget)

        widget = base_class()
        form = form_class()
        form.setupUi(widget)
        self.assertEqual(form.label.text(), "My String property")
