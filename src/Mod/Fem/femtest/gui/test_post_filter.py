# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2026 FreeCAD contributors                               *
# *                                                                         *
# *   This file is part of the FreeCAD CAx development system.              *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   This program is distributed in the hope that it will be useful,       *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with this program; if not, write to the Free Software   *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

__title__ = "FEM post-processing filter GUI unit tests"
__url__ = "https://www.freecad.org"

import os
import shutil
import tempfile
import unittest

from PySide import QtCore, QtGui, QtWidgets

import FreeCAD
import FreeCADGui
import ObjectsFem

from femtest.app.support_utils import fcc_print
from femtest.app.test_post_filter import SAMPLE_VTU


class TestPostFilterGui(unittest.TestCase):
    fcc_print("import TestPostFilterGui")

    def setUp(self):
        if "BUILD_FEM_VTK" not in FreeCAD.__cmake__:
            self.skipTest("FEM was built without VTK support")
        self.working_dir = tempfile.mkdtemp(prefix="fc_fem_post_gui_test_")
        self.document = FreeCAD.newDocument(self.__class__.__name__)

    def tearDown(self):
        try:
            if FreeCADGui.Control.activeDialog():
                FreeCADGui.Control.closeDialog()
            QtWidgets.QApplication.processEvents()
        finally:
            if getattr(self, "document", None) is not None:
                doc_name = self.document.Name
                self.document = None
                FreeCAD.closeDocument(doc_name)
            if getattr(self, "working_dir", None):
                shutil.rmtree(self.working_dir, ignore_errors=True)

    def test_00print(self):
        fcc_print(
            "\n{0}\n{1} run FEM TestPostFilterGui tests {2}\n{0}".format(
                100 * "*", 10 * "*", 57 * "*"
            )
        )

    def test_scalar_clip_task_panel_units_and_bounds(self):
        vtu_path = os.path.join(self.working_dir, "sample.vtu")
        with open(vtu_path, "w", encoding="utf-8") as handle:
            handle.write(SAMPLE_VTU)

        pipeline = self.document.addObject("Fem::FemPostPipeline", "Pipeline")
        pipeline.read(vtu_path)
        clip = ObjectsFem.makePostVtkFilterClipScalar(self.document, pipeline, "ScalarClip")
        self.document.recompute()
        clip.Scalars = "von Mises Stress"
        clip.Value = 150e6
        self.document.recompute()

        FreeCADGui.ActiveDocument.setEdit(clip, 0)
        panel = FreeCADGui.getMainWindow().findChild(QtWidgets.QWidget, "TaskPostScalarClip")
        self.assertIsNotNone(panel)

        value_box = panel.findChild(QtWidgets.QAbstractSpinBox, "Value")
        line_edit = value_box.findChild(QtWidgets.QLineEdit)
        min_label = panel.findChild(QtWidgets.QLabel, "Minimum")
        max_label = panel.findChild(QtWidgets.QLabel, "Maximum")
        slider = panel.findChild(QtWidgets.QSlider, "Slider")
        scalar_combo = panel.findChild(QtWidgets.QComboBox, "Scalar")

        # Min and Max labels must not be swapped and must display units.
        self.assertEqual(min_label.text(), FreeCAD.Units.Quantity(100e6, "Pa").UserString)
        self.assertEqual(max_label.text(), FreeCAD.Units.Quantity(200e6, "Pa").UserString)
        self.assertEqual(line_edit.text(), FreeCAD.Units.Quantity(150e6, "Pa").UserString)
        self.assertEqual(slider.value(), 50)

        # Entering "10 GPa" must parse units and allow thresholds above field max.
        line_edit.setText("10 GPa")
        press = QtGui.QKeyEvent(
            QtCore.QEvent.KeyPress, QtCore.Qt.Key_Return, QtCore.Qt.NoModifier
        )
        release = QtGui.QKeyEvent(
            QtCore.QEvent.KeyRelease, QtCore.Qt.Key_Return, QtCore.Qt.NoModifier
        )
        QtWidgets.QApplication.sendEvent(line_edit, press)
        QtWidgets.QApplication.sendEvent(line_edit, release)
        QtWidgets.QApplication.processEvents()

        self.assertAlmostEqual(clip.Value, 1e10)
        self.assertEqual(slider.value(), 100)

        # Switching to Temperature must display Kelvin min/max labels.
        temp_idx = scalar_combo.findText("Temperature")
        self.assertGreaterEqual(temp_idx, 0)
        scalar_combo.setCurrentIndex(temp_idx)
        QtWidgets.QApplication.processEvents()

        self.assertEqual(min_label.text(), FreeCAD.Units.Quantity(293.15, "K").UserString)
        self.assertEqual(max_label.text(), FreeCAD.Units.Quantity(373.15, "K").UserString)
