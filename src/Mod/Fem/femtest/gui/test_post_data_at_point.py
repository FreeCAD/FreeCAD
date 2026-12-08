# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2026 FreeCAD contributors                               *
# *                                                                         *
# *   This file is part of FreeCAD.                                         *
# *                                                                         *
# *   FreeCAD is free software: you can redistribute it and/or modify it    *
# *   under the terms of the GNU Lesser General Public License as           *
# *   published by the Free Software Foundation, either version 2.1 of the  *
# *   License, or (at your option) any later version.                       *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful, but        *
# *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
# *   Lesser General Public License for more details.                       *
# *                                                                         *
# *   You should have received a copy of the GNU Lesser General Public      *
# *   License along with FreeCAD. If not, see                               *
# *   <https://www.gnu.org/licenses/>.                                      *
# *                                                                         *
# ***************************************************************************

import importlib.util
import unittest

import FreeCAD
import FreeCADGui
import ObjectsFem
from PySide import QtCore, QtWidgets

from femtest.app.support_utils import fcc_print


def _make_sample_grid():
    from vtkmodules.vtkCommonCore import vtkDoubleArray, vtkPoints
    from vtkmodules.vtkCommonDataModel import vtkTetra, vtkUnstructuredGrid

    points = vtkPoints()
    points.InsertNextPoint(0.0, 0.0, 0.0)
    points.InsertNextPoint(10.0, 0.0, 0.0)
    points.InsertNextPoint(0.0, 10.0, 0.0)
    points.InsertNextPoint(0.0, 0.0, 10.0)

    tetra = vtkTetra()
    for idx in range(4):
        tetra.GetPointIds().SetId(idx, idx)

    grid = vtkUnstructuredGrid()
    grid.SetPoints(points)
    grid.InsertNextCell(tetra.GetCellType(), tetra.GetPointIds())

    fields = [
        ("Displacement", 3, (0.1, 0.0, 0.0)),
        ("Contact Displacement", 3, (0.05, 0.0, 0.0)),
        ("Stress", 6, (10.0, 0.0, 0.0, 0.0, 0.0, 0.0)),
        ("von Mises Stress", 1, (10.0,)),
        ("Tresca Stress", 1, (5.0,)),
        ("Major Principal Stress", 1, (10.0,)),
        ("Intermediate Principal Stress", 1, (0.0,)),
        ("Minor Principal Stress", 1, (0.0,)),
        ("Maximum Absolute Principal Stress", 1, (10.0,)),
        ("Temperature", 1, (300.0,)),
        ("Heat Flux", 3, (1.0, 0.0, 0.0)),
        ("Potential", 1, (12.0,)),
        ("Electric Flux Density", 3, (2.0, 0.0, 0.0)),
    ]

    for name, n_comp, values in fields:
        arr = vtkDoubleArray()
        arr.SetName(name)
        arr.SetNumberOfComponents(n_comp)
        arr.SetNumberOfTuples(4)
        for pt in range(4):
            for comp in range(n_comp):
                arr.SetComponent(pt, comp, values[comp])
        grid.GetPointData().AddArray(arr)

    return grid


class TestPostDataAtPointUnits(unittest.TestCase):
    fcc_print("import TestPostDataAtPointUnits")

    def setUp(self):
        if (
            "BUILD_FEM_VTK" not in FreeCAD.__cmake__
            or "BUILD_FEM_VTK_PYTHON" not in FreeCAD.__cmake__
        ):
            self.skipTest("FEM was built without VTK Python bindings")
        if (
            importlib.util.find_spec("vtkmodules.vtkCommonCore") is None
            or importlib.util.find_spec("vtkmodules.vtkCommonDataModel") is None
        ):
            self.skipTest("VTK Python modules are not importable")

        self.document = FreeCAD.newDocument(self.__class__.__name__)

    def tearDown(self):
        if FreeCADGui.Control.activeDialog():
            FreeCADGui.Control.closeDialog()
        if FreeCADGui.ActiveDocument is not None:
            FreeCADGui.ActiveDocument.resetEdit()
        QtWidgets.QApplication.processEvents()
        QtWidgets.QApplication.sendPostedEvents(None, QtCore.QEvent.DeferredDelete)
        FreeCAD.closeDocument(self.document.Name)

    def _select_fields(self, data_at_point, field_names):
        existing = {
            w
            for w in QtWidgets.QApplication.allWidgets()
            if w.objectName() == "TaskPostDataAtPoint"
        }
        FreeCADGui.ActiveDocument.setEdit(data_at_point.Name, 0)
        QtWidgets.QApplication.processEvents()
        try:
            new_widgets = [
                w
                for w in QtWidgets.QApplication.allWidgets()
                if w.objectName() == "TaskPostDataAtPoint" and w not in existing
            ]
            self.assertEqual(len(new_widgets), 1, "Expected one new TaskPostDataAtPoint widget")
            panel = new_widgets[0]
            combo = panel.findChild(QtWidgets.QComboBox, "Field")
            self.assertIsNotNone(combo, "Field combo box not found")

            units = {}
            for field_name in field_names:
                idx = combo.findText(field_name)
                self.assertGreaterEqual(idx, 0, f"Field '{field_name}' not found in combo box")
                combo.setCurrentIndex(idx)
                combo.activated.emit(idx)
                QtWidgets.QApplication.processEvents()
                units[field_name] = data_at_point.Unit
            return units
        finally:
            if FreeCADGui.Control.activeDialog():
                FreeCADGui.Control.closeDialog()
            FreeCADGui.ActiveDocument.resetEdit()
            QtWidgets.QApplication.processEvents()
            QtWidgets.QApplication.sendPostedEvents(None, QtCore.QEvent.DeferredDelete)

    def test_refactored_calculix_pipeline_units(self):
        solver = ObjectsFem.makeSolverCalculiX(self.document, "SolverCalculiX")
        pipeline = self.document.addObject("Fem::FemPostPipeline", "SolverCalculiXResult")
        pipeline.Data = _make_sample_grid()
        solver.Results = [pipeline]

        data_at_point = self.document.addObject("Fem::FemPostDataAtPointFilter", "DataAtPoint")
        pipeline.addObject(data_at_point)
        data_at_point.ViewObject.DisplayMode = "Surface"
        data_at_point.Center = FreeCAD.Vector(1.0, 1.0, 1.0)
        self.document.recompute()

        expected = {
            "von Mises Stress": "MPa",
            "Tresca Stress": "MPa",
            "Stress": "MPa",
            "Major Principal Stress": "MPa",
            "Intermediate Principal Stress": "MPa",
            "Minor Principal Stress": "MPa",
            "Maximum Absolute Principal Stress": "MPa",
            "Displacement": "mm",
            "Contact Displacement": "mm",
            "Temperature": "K",
            "Heat Flux": "mW/mm^2",
            "Potential": "mV",
            "Electric Flux Density": "C/mm^2",
        }
        actual = self._select_fields(data_at_point, list(expected.keys()))
        self.assertEqual(actual, expected)

    def test_refactored_calculix_branch_filter_units(self):
        solver = ObjectsFem.makeSolverCalculiX(self.document, "SolverCalculiX")
        pipeline = self.document.addObject("Fem::FemPostPipeline", "SolverCalculiXResult")
        pipeline.Data = _make_sample_grid()
        solver.Results = [pipeline]

        branch = self.document.addObject("Fem::FemPostBranchFilter", "Branch")
        pipeline.addObject(branch)
        data_at_point = self.document.addObject("Fem::FemPostDataAtPointFilter", "DataAtPoint")
        branch.addObject(data_at_point)
        data_at_point.ViewObject.DisplayMode = "Surface"
        data_at_point.Center = FreeCAD.Vector(1.0, 1.0, 1.0)
        self.document.recompute()

        expected = {
            "von Mises Stress": "MPa",
            "Displacement": "mm",
        }
        actual = self._select_fields(data_at_point, list(expected.keys()))
        self.assertEqual(actual, expected)

    def test_legacy_pipeline_units_unchanged(self):
        pipeline = self.document.addObject("Fem::FemPostPipeline", "LegacyResult")
        pipeline.Data = _make_sample_grid()

        data_at_point = self.document.addObject("Fem::FemPostDataAtPointFilter", "DataAtPoint")
        pipeline.addObject(data_at_point)
        data_at_point.ViewObject.DisplayMode = "Surface"
        data_at_point.Center = FreeCAD.Vector(1.0, 1.0, 1.0)
        self.document.recompute()

        expected = {
            "von Mises Stress": "Pa",
            "Displacement": "m",
            "Temperature": "K",
        }
        actual = self._select_fields(data_at_point, list(expected.keys()))
        self.assertEqual(actual, expected)
