# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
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

__title__ = "FEM post pipeline unit tests"

import unittest

import FreeCAD


class TestPostPipelineSource(unittest.TestCase):
    """Regression tests for vtkFemFrameSourceAlgorithm output type handling."""

    def setUp(self):
        if "BUILD_FEM_VTK_PYTHON" not in FreeCAD.__cmake__:
            self.skipTest("FEM was built without VTK Python bindings")

        import vtkmodules.vtkCommonCore as vtk_core
        import vtkmodules.vtkCommonDataModel as vtk_dm
        import vtkmodules.vtkCommonExecutionModel  # noqa: F401

        self.vtk_core = vtk_core
        self.vtk_dm = vtk_dm
        self.doc = FreeCAD.newDocument("fem_post_pipeline_test")
        self.pipeline = self.doc.addObject("Fem::FemPostPipeline", "Pipeline")

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    def _make_triangle_polydata(self):
        points = self.vtk_core.vtkPoints()
        points.InsertNextPoint(0.0, 0.0, 0.0)
        points.InsertNextPoint(1.0, 0.0, 0.0)
        points.InsertNextPoint(0.0, 1.0, 0.0)
        tri = self.vtk_dm.vtkTriangle()
        tri.GetPointIds().SetId(0, 0)
        tri.GetPointIds().SetId(1, 1)
        tri.GetPointIds().SetId(2, 2)
        polys = self.vtk_dm.vtkCellArray()
        polys.InsertNextCell(tri)
        poly = self.vtk_dm.vtkPolyData()
        poly.SetPoints(points)
        poly.SetPolys(polys)
        return poly

    def _make_tetra_grid(self):
        points = self.vtk_core.vtkPoints()
        points.InsertNextPoint(0.0, 0.0, 0.0)
        points.InsertNextPoint(2.0, 0.0, 0.0)
        points.InsertNextPoint(0.0, 2.0, 0.0)
        points.InsertNextPoint(0.0, 0.0, 2.0)
        grid = self.vtk_dm.vtkUnstructuredGrid()
        grid.SetPoints(points)
        grid.InsertNextCell(self.vtk_dm.VTK_TETRA, 4, [0, 1, 2, 3])
        return grid

    def _get_source_output(self):
        info = self.pipeline.getOutputAlgorithm().GetOutputInformation(0)
        return info.Get(self.vtk_dm.vtkDataObject.DATA_OBJECT())

    def test_multiblock_polydata_preserves_cells(self):
        mb = self.vtk_dm.vtkMultiBlockDataSet()
        mb.SetNumberOfBlocks(1)
        mb.SetBlock(0, self._make_triangle_polydata())

        self.pipeline.Data = mb
        self.doc.recompute()

        out = self._get_source_output()
        self.assertEqual(out.GetClassName(), "vtkPolyData")
        self.assertEqual(out.GetNumberOfPoints(), 3)
        self.assertEqual(out.GetNumberOfCells(), 1)

    def test_switching_dataset_types_updates_output_type(self):
        poly = self._make_triangle_polydata()
        grid = self._make_tetra_grid()

        self.pipeline.Data = poly
        self.doc.recompute()
        out = self._get_source_output()
        self.assertEqual(out.GetClassName(), "vtkPolyData")
        self.assertEqual(out.GetNumberOfPoints(), 3)
        self.assertEqual(out.GetNumberOfCells(), 1)

        mb_grid = self.vtk_dm.vtkMultiBlockDataSet()
        mb_grid.SetNumberOfBlocks(1)
        mb_grid.SetBlock(0, grid)
        self.pipeline.Data = mb_grid
        self.doc.recompute()
        out = self._get_source_output()
        self.assertEqual(out.GetClassName(), "vtkUnstructuredGrid")
        self.assertEqual(out.GetNumberOfPoints(), 4)
        self.assertEqual(out.GetNumberOfCells(), 1)

        mb_poly = self.vtk_dm.vtkMultiBlockDataSet()
        mb_poly.SetNumberOfBlocks(1)
        mb_poly.SetBlock(0, poly)
        self.pipeline.Data = mb_poly
        self.doc.recompute()
        out = self._get_source_output()
        self.assertEqual(out.GetClassName(), "vtkPolyData")
        self.assertEqual(out.GetNumberOfPoints(), 3)
        self.assertEqual(out.GetNumberOfCells(), 1)

    def test_empty_and_null_block_multiblock_return_empty_grid(self):
        for nblocks in (0, 1):
            mb = self.vtk_dm.vtkMultiBlockDataSet()
            mb.SetNumberOfBlocks(nblocks)
            self.pipeline.Data = mb
            self.doc.recompute()

            out = self._get_source_output()
            self.assertEqual(out.GetClassName(), "vtkUnstructuredGrid")
            self.assertEqual(out.GetNumberOfPoints(), 0)
            self.assertEqual(out.GetNumberOfCells(), 0)
