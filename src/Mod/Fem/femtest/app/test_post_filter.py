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

__title__ = "FEM post-processing filter unit tests"
__url__ = "https://www.freecad.org"

import os
import shutil
import tempfile
import unittest
import zipfile

import FreeCAD
import ObjectsFem

from .support_utils import fcc_print

SAMPLE_VTU = """<VTKFile type="UnstructuredGrid" version="0.1" byte_order="LittleEndian">
  <UnstructuredGrid>
    <Piece NumberOfPoints="4" NumberOfCells="1">
      <Points>
        <DataArray type="Float64" NumberOfComponents="3" format="ascii">
          0 0 0 1 0 0 0 1 0 0 0 1
        </DataArray>
      </Points>
      <Cells>
        <DataArray type="Int32" Name="connectivity" format="ascii">0 1 2 3</DataArray>
        <DataArray type="Int32" Name="offsets" format="ascii">4</DataArray>
        <DataArray type="UInt8" Name="types" format="ascii">10</DataArray>
      </Cells>
      <PointData>
        <DataArray type="Float64" Name="von Mises Stress" format="ascii">
          100000000 120000000 150000000 200000000
        </DataArray>
        <DataArray type="Float64" Name="Temperature" format="ascii">
          293.15 310.0 340.0 373.15
        </DataArray>
        <DataArray type="Float64" Name="CustomScalar" format="ascii">
          -5.0 0.0 5.0 10.0
        </DataArray>
      </PointData>
    </Piece>
  </UnstructuredGrid>
</VTKFile>
"""

LEGACY_SCALAR_CLIP_XML = b"""<?xml version='1.0' encoding='utf-8'?>
<Document SchemaVersion="4" ProgramVersion="1.0.0" FileVersion="1">
    <Properties Count="0" TransientCount="0" />
    <Objects Count="1">
        <Object type="Fem::FemPostScalarClipFilter" name="ScalarClip" id="1" />
    </Objects>
    <ObjectData Count="1">
        <Object name="ScalarClip">
            <Properties Count="2" TransientCount="0">
                <Property name="InsideOut" type="App::PropertyBool">
                    <Bool value="false"/>
                </Property>
                <Property name="Value" type="App::PropertyFloatConstraint">
                    <Float value="150000000.0"/>
                </Property>
            </Properties>
        </Object>
    </ObjectData>
</Document>
"""


class TestPostFilter(unittest.TestCase):
    fcc_print("import TestPostFilter")

    def setUp(self):
        if "BUILD_FEM_VTK" not in FreeCAD.__cmake__:
            self.skipTest("FEM was built without VTK support")
        self.working_dir = tempfile.mkdtemp(prefix="fc_fem_post_test_")
        self.document = FreeCAD.newDocument(self.__class__.__name__)

    def tearDown(self):
        if getattr(self, "document", None) is not None:
            doc_name = self.document.Name
            self.document = None
            FreeCAD.closeDocument(doc_name)
        if getattr(self, "working_dir", None):
            shutil.rmtree(self.working_dir, ignore_errors=True)

    def test_00print(self):
        fcc_print(
            "\n{0}\n{1} run FEM TestPostFilter tests {2}\n{0}".format(100 * "*", 10 * "*", 60 * "*")
        )

    def test_scalar_clip_allows_values_outside_field_range(self):
        vtu_path = os.path.join(self.working_dir, "sample.vtu")
        with open(vtu_path, "w", encoding="utf-8") as handle:
            handle.write(SAMPLE_VTU)

        pipeline = self.document.addObject("Fem::FemPostPipeline", "Pipeline")
        pipeline.read(vtu_path)
        clip = ObjectsFem.makePostVtkFilterClipScalar(self.document, pipeline, "ScalarClip")
        self.document.recompute()

        self.assertEqual(clip.getTypeIdOfProperty("Value"), "App::PropertyFloat")

        clip.Scalars = "von Mises Stress"
        self.document.recompute()

        vtk_data_model_available = False
        if "BUILD_FEM_VTK_PYTHON" in FreeCAD.__cmake__:
            try:
                # Importing vtkUnstructuredGrid registers the VTK Python wrapper for
                # PropertyPostDataObject.
                from vtkmodules.vtkCommonDataModel import vtkUnstructuredGrid  # noqa: F401

                vtk_data_model_available = True
            except ImportError:
                vtk_data_model_available = False

        # 10 GPa = 1e10 Pa is far above the sample field maximum (200 MPa) and must not be clamped.
        high_threshold_pa = 1e10
        clip.Value = high_threshold_pa
        clip.InsideOut = False
        self.document.recompute()
        self.assertAlmostEqual(clip.Value, high_threshold_pa)
        if vtk_data_model_available:
            self.assertEqual(clip.Data.GetNumberOfPoints(), 0)

        # Negative threshold below field minimum must also remain unclamped.
        low_threshold_pa = -50.0
        clip.Value = low_threshold_pa
        self.document.recompute()
        self.assertAlmostEqual(clip.Value, low_threshold_pa)
        if vtk_data_model_available:
            self.assertEqual(clip.Data.GetNumberOfPoints(), 4)

    def test_scalar_clip_restores_legacy_property_float_constraint(self):
        doc_name = self.document.Name
        self.document = None
        FreeCAD.closeDocument(doc_name)

        fcstd_path = os.path.join(self.working_dir, "legacy_scalar_clip.FCStd")
        with zipfile.ZipFile(fcstd_path, "w") as archive:
            archive.writestr("Document.xml", LEGACY_SCALAR_CLIP_XML)

        self.document = FreeCAD.openDocument(fcstd_path)
        clip = self.document.getObject("ScalarClip")
        self.assertIsNotNone(clip)
        self.assertEqual(clip.getTypeIdOfProperty("Value"), "App::PropertyFloat")
        self.assertAlmostEqual(clip.Value, 150000000.0)
