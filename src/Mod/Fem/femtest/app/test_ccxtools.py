# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2015 Przemo Firszt <przemo@firszt.eu>                   *
# *   Copyright (c) 2015 Bernd Hahnebach <bernd@bimstatik.org>              *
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

__title__ = "CcxTools FEM unit tests"
__author__ = "Bernd Hahnebach"
__url__ = "https://www.freecad.org"

import math
import os
import shutil
import tempfile
import unittest
import xml.etree.ElementTree as ET
from os.path import join

import FreeCAD

from . import support_utils as testtools
from .support_utils import fcc_print
from .support_utils import get_namefromdef
from femtools import ccxtools


class TestCcxTools(unittest.TestCase):
    fcc_print("import TestCcxTools")

    # ********************************************************************************************
    def setUp(self):
        # setUp is executed before every test

        # new document
        self.document = FreeCAD.newDocument(self.__class__.__name__)

        # directory pre face in name
        self.pre_dir_name = "ccxtools_"

        # more inits
        self.mesh_name = "Mesh"
        self.test_file_dir = join(
            testtools.get_fem_test_home_dir(),
            "calculix",  # TODO rename directory to "ccxtools" or rename the solver to calculix
        )

    # ********************************************************************************************
    def tearDown(self):
        # tearDown is executed after every test
        FreeCAD.closeDocument(self.document.Name)

    # ********************************************************************************************
    def test_00print(self):
        # since method name starts with 00 this will be run first
        # this test just prints a line with stars

        fcc_print(
            "\n{0}\n{1} run FEM TestCcxTools tests {2}\n{0}".format(100 * "*", 10 * "*", 62 * "*")
        )

    # ********************************************************************************************
    def test_box_frequency(self):
        # set up
        from femexamples.boxanalysis_frequency import setup

        setup(self.document, "ccxtools", test_mode=True)
        base_name = get_namefromdef("test_")
        res_obj_name = "CCX_EigenMode_1_Results"
        analysis_dir = testtools.get_fem_test_tmp_dir(self.pre_dir_name + base_name)

        # test input file writing
        fea = self.input_file_writing_test(
            base_name,
            analysis_dir=analysis_dir,
            test_end=True,
        )

        # test result reading
        self.result_reading_test(
            base_name,
            analysis_dir=analysis_dir,
            fea=fea,
            res_obj_name=res_obj_name,
        )

    def test_box_static(self):
        # set up
        from femexamples.boxanalysis_static import setup

        setup(self.document, "ccxtools", test_mode=True)
        base_name = get_namefromdef("test_")
        res_obj_name = "CCX_Results"
        analysis_dir = testtools.get_fem_test_tmp_dir(self.pre_dir_name + base_name)

        # test input file writing
        fea = self.input_file_writing_test(
            base_name,
            analysis_dir=analysis_dir,
            test_end=True,
        )

        # test result reading
        self.result_reading_test(
            base_name,
            analysis_dir=analysis_dir,
            fea=fea,
            res_obj_name=res_obj_name,
        )

    # ********************************************************************************************
    def test_ccx_buckling_flexuralbuckling(self):
        from femexamples.ccx_buckling_flexuralbuckling import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_beam_circle(self):
        from femexamples.ccx_cantilever_beam_circle import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_beam_pipe(self):
        from femexamples.ccx_cantilever_beam_pipe import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_beam_rect(self):
        from femexamples.ccx_cantilever_beam_rect import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_hexa20(self):
        from femexamples.ccx_cantilever_ele_hexa20 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_quad4(self):
        from femexamples.ccx_cantilever_ele_quad4 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_quad8(self):
        from femexamples.ccx_cantilever_ele_quad8 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_seg2(self):
        from femexamples.ccx_cantilever_ele_seg2 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_seg3(self):
        from femexamples.ccx_cantilever_ele_seg3 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_tria3(self):
        from femexamples.ccx_cantilever_ele_tria3 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_ele_tria6(self):
        from femexamples.ccx_cantilever_ele_tria6 import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_faceload(self):
        from femexamples.ccx_cantilever_faceload import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_nodeload(self):
        from femexamples.ccx_cantilever_nodeload import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccx_cantilever_prescribeddisplacement(self):
        from femexamples.ccx_cantilever_prescribeddisplacement import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_centrif(self):
        # TODO does pass on my local machine, but not on ci
        return

        from femexamples.constraint_centrif import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_contact_shell_shell(self):
        from femexamples.constraint_contact_shell_shell import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_contact_solid_solid(self):
        # TODO does pass on my local machine, but not on ci
        return

        from femexamples.constraint_contact_solid_solid import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_sectionprint(self):
        from femexamples.constraint_section_print import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_selfweight_cantilever(self):
        from femexamples.constraint_selfweight_cantilever import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_tie(self):
        from femexamples.constraint_tie import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_transform_beam_hinged(self):
        from femexamples.constraint_transform_beam_hinged import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_constraint_transform_torque(self):
        from femexamples.constraint_transform_torque import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_frequency_beamsimple(self):
        from femexamples.frequency_beamsimple import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_material_multiple_bendingbeam_fiveboxes(self):
        from femexamples.material_multiple_bendingbeam_fiveboxes import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_material_multiple_bendingbeam_fivefaces(self):
        from femexamples.material_multiple_bendingbeam_fivefaces import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_material_multiple_tensionrod_twoboxes(self):
        from femexamples.material_multiple_tensionrod_twoboxes import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_material_nonlinear(self):
        from femexamples.material_nl_platewithhole import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_square_pipe_end_twisted_edgeforces(self):
        from femexamples.square_pipe_end_twisted_edgeforces import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_square_pipe_end_twisted_nodeforces(self):
        from femexamples.square_pipe_end_twisted_nodeforces import setup

        setup(self.document, "ccxtools")
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_thermomech_bimetal(self):
        from femexamples.thermomech_bimetal import setup

        setup(self.document, "ccxtools", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def input_file_writing_test(
        self,
        base_name,
        analysis_dir=None,
        test_end=False,
    ):
        fcc_print(f"\n--------------- Start of FEM ccxtools {base_name} test---------------")

        if analysis_dir is None:
            analysis_dir = testtools.get_fem_test_tmp_dir(self.pre_dir_name + base_name)
        analysis = self.document.Analysis
        solver_object = self.document.CalculiXCcxTools
        fea = ccxtools.FemToolsCcx(analysis, solver_object, test_mode=True)
        fea.update_objects()

        fcc_print(f"Setting up working directory {analysis_dir}")
        fea.setup_working_dir(analysis_dir)
        self.assertTrue(
            True if fea.working_dir == analysis_dir else False,
            f"Setting working directory {analysis_dir} failed",
        )

        fcc_print(f"Checking FEM inp file prerequisites for {base_name} ...")
        error = fea.check_prerequisites()
        self.assertFalse(
            error,
            f"ccxtools check_prerequisites returned error message: {error}",
        )

        inpfile_given = join(self.test_file_dir, (base_name + ".inp"))
        inpfile_totest = join(analysis_dir, (self.mesh_name + ".inp"))
        fcc_print("Checking FEM inp file write...")
        fcc_print(f"Writing {inpfile_totest} for {base_name}")
        error = fea.write_inp_file()
        self.assertFalse(error, "Writing failed")

        fcc_print(f"Comparing {inpfile_given} to {inpfile_totest}")
        ret = testtools.compare_inp_files(inpfile_given, inpfile_totest)
        self.assertFalse(ret, f"ccxtools write_inp_file test failed.\n{ret}")

        if test_end is True:
            # do not save and print End of tests
            return fea

        save_fc_file = join(analysis_dir, base_name + ".FCStd")
        fcc_print(f"Save FreeCAD file for {base_name} to {save_fc_file}...")
        self.document.saveAs(save_fc_file)

        fcc_print(f"\n--------------- End of FEM ccxtools {base_name}---------------")

    # ********************************************************************************************
    def result_reading_test(
        self,
        base_name,
        analysis_dir,
        fea,
        res_obj_name,
    ):
        inpfile_given = join(self.test_file_dir, (base_name + ".inp"))

        fcc_print(
            "Setting up working directory to {} in order to read simulated calculations".format(
                self.test_file_dir
            )
        )
        fea.setup_working_dir(self.test_file_dir)
        self.assertTrue(
            True if fea.working_dir == self.test_file_dir else False,
            f"Setting working directory {self.test_file_dir} failed",
        )

        fcc_print(f"Setting base name to read test {base_name}.frd file...")
        fea.set_base_name(base_name)
        self.assertTrue(
            True if fea.base_name == base_name else False,
            f"Setting base name to {base_name} failed",
        )

        fcc_print(f"Setting inp file name to read test {base_name}.frd file...")
        fea.set_inp_file_name()
        self.assertTrue(
            True if fea.inp_file_name == inpfile_given else False,
            f"Setting inp file name to {inpfile_given} failed",
        )

        fcc_print(f"Checking FEM frd file read from {base_name}...")
        fea.load_results()
        self.assertTrue(
            fea.results_present,
            f"Cannot read results from {fea.base_name}.frd frd file",
        )

        fcc_print(f"Reading stats from result object for {base_name}...")
        expected_values = join(self.test_file_dir, base_name + "_expected_values")
        ret = testtools.compare_stats(fea, expected_values, res_obj_name)
        self.assertFalse(ret, "Invalid results read from .frd file")

        save_fc_file = join(analysis_dir, base_name + ".FCStd")
        fcc_print(f"Save FreeCAD file for {base_name} to {save_fc_file}...")
        self.document.saveAs(save_fc_file)

        fcc_print(f"--------------- End of {base_name} -------------------")

    # ********************************************************************************************
    def test_read_frd_3digit_exponents(self):
        """Regression test for #29515: Windows CalculiX 3-digit exponents in .frd files."""
        import Fem
        from feminout import importCcxFrdResults

        frd_content = (
            "    1C\n"
            "    1UPGM               CalculiX\n"
            "    2C                             2                                     1\n"
            " -1         1-5.28012E-0033.06745E-003-7.70711E-003\n"
            " -1         49.10251E-004 0.00000E+00 1.00000E+00\n"
            " -3\n"
            "    3C                             1                                     1\n"
            " -1         1   11    0    1\n"
            " -2         1         4\n"
            " -3\n"
            "    1PSTEP                         1           1           1\n"
            "  100CL  101-1.25000E-002           2                     0    1           1\n"
            " -4  DISP        4    1\n"
            " -5  D1          1    2    1    0\n"
            " -5  D2          1    2    2    0\n"
            " -5  D3          1    2    3    0\n"
            " -5  ALL         1    2    0    0    1ALL\n"
            " -1         1-5.28012E-0033.06745E-003-7.70711E-003\n"
            " -1         49.10251E-004    NAN(IND)   -nan(ind)\n"
            " -3\n"
            "    1PSTEP                         1           1           1\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  STRESS      6    1\n"
            " -5  SXX         1    4    1    1\n"
            " -5  SYY         1    4    2    2\n"
            " -5  SZZ         1    4    3    3\n"
            " -5  SXY         1    4    1    2\n"
            " -5  SYZ         1    4    2    3\n"
            " -5  SZX         1    4    3    1\n"
            " -1         1-1.00000E+002-2.00000E+0023.00000E+002"
            "-4.00000E+002 5.00000E+002-6.00000E+002\n"
            " -1         4 1.00000E+000 2.00000E+000 3.00000E+000"
            " 4.00000E+000 5.00000E+000 6.00000E+000\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  TOSTRAIN    6    1\n"
            " -5  EXX         1    4    1    1\n"
            " -5  EYY         1    4    2    2\n"
            " -5  EZZ         1    4    3    3\n"
            " -5  EXY         1    4    1    2\n"
            " -5  EYZ         1    4    2    3\n"
            " -5  EZX         1    4    3    1\n"
            " -1         1-1.00000E-003-2.00000E-0033.00000E-003"
            "-4.00000E-003 5.00000E-003-6.00000E-003\n"
            " -1         4 1.00000E-004 2.00000E-004 3.00000E-004"
            " 4.00000E-004 5.00000E-004 6.00000E-004\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  PE          1    1\n"
            " -5  PE          1    1    0    0\n"
            " -1         1-1.50000E-003\n"
            " -1         4 2.50000E-003\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  NDTEMP      1    1\n"
            " -5  T           1    1    0    0\n"
            " -1         1 3.00000E+002\n"
            " -1         4-2.50000E+001\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  FLUX        4    1\n"
            " -5  F1          1    2    1    0\n"
            " -5  F2          1    2    2    0\n"
            " -5  F3          1    2    3    0\n"
            " -5  ALL         1    2    0    0    1ALL\n"
            " -1         1-1.10000E-0022.20000E-002-3.30000E-002\n"
            " -1         4 4.40000E-002 5.50000E-002 6.60000E-002\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  MAFLOW      1    1\n"
            " -5  MF          1    1    0    0\n"
            " -1         1-1.25000E-003\n"
            " -1         4 2.50000E-003\n"
            " -3\n"
            "  100CL  1012.50000E-002           2                     0    2           1\n"
            " -4  STPRES      1    1\n"
            " -5  PS          1    1    0    0\n"
            " -1         1 1.25000E+005\n"
            " -1         4-2.50000E+004\n"
            " -3\n"
            " 9999\n"
        )

        tmp_dir = tempfile.mkdtemp(prefix="fc_frd_3digit_")
        try:
            frd_path = join(tmp_dir, "three_digit.frd")
            with open(frd_path, "w", encoding="utf-8", newline="") as handle:
                handle.write(frd_content.replace("\n", "\r\n"))

            self.assertAlmostEqual(
                importCcxFrdResults._parse_frd_floats("-1.25000E-0023.06745E-003", 2)[0], -1.25e-2
            )
            parsed = importCcxFrdResults.read_frd_result(frd_path)
            self.assertAlmostEqual(parsed["Nodes"][1].x, -5.28012e-3)
            self.assertAlmostEqual(parsed["Nodes"][1].y, 3.06745e-3)
            self.assertAlmostEqual(parsed["Nodes"][1].z, -7.70711e-3)
            self.assertAlmostEqual(parsed["Nodes"][4].x, 9.10251e-4)

            self.assertEqual(len(parsed["Results"]), 2)
            disp_res = parsed["Results"][0]
            self.assertAlmostEqual(disp_res["disp"][1].x, -5.28012e-3)
            self.assertAlmostEqual(disp_res["disp"][1].y, 3.06745e-3)
            self.assertAlmostEqual(disp_res["disp"][1].z, -7.70711e-3)
            self.assertAlmostEqual(disp_res["disp"][4].x, 9.10251e-4)
            self.assertTrue(math.isnan(disp_res["disp"][4].y))
            self.assertTrue(math.isnan(disp_res["disp"][4].z))

            step_res = parsed["Results"][1]
            self.assertAlmostEqual(step_res["time"], 2.5e-2)
            for actual, expected in zip(
                step_res["stress"][1], (-100.0, -200.0, 300.0, -400.0, -600.0, 500.0)
            ):
                self.assertAlmostEqual(actual, expected)
            for actual, expected in zip(
                step_res["strain"][1], (-1e-3, -2e-3, 3e-3, -4e-3, -6e-3, 5e-3)
            ):
                self.assertAlmostEqual(actual, expected)
            self.assertAlmostEqual(step_res["peeq"][1], -1.5e-3)
            self.assertAlmostEqual(step_res["temp"][1], 300.0)
            self.assertAlmostEqual(step_res["heatflux"][1].x, -1.1e-2)
            self.assertAlmostEqual(step_res["heatflux"][1].y, 2.2e-2)
            self.assertAlmostEqual(step_res["heatflux"][1].z, -3.3e-2)
            self.assertAlmostEqual(step_res["mflow"][1], -1.25)
            self.assertAlmostEqual(step_res["mflow"][4], 2.5)
            self.assertAlmostEqual(step_res["npressure"][1], 1.25e5)
            self.assertAlmostEqual(step_res["npressure"][4], -2.5e4)

            if "BUILD_FEM_VTK" in FreeCAD.__cmake__:
                Fem.frdToVTK(frd_path, False)
                vtm_path = join(tmp_dir, "three_digitStatic.vtm")
                self.assertTrue(os.path.exists(vtm_path))

                vtm_root = ET.parse(vtm_path).getroot()
                datasets = vtm_root.findall(".//DataSet[@file]")
                self.assertTrue(datasets)
                vtu_arrays = {}
                vtu_points = []
                time_values = []
                for ds in datasets:
                    vtu_path = join(tmp_dir, ds.attrib["file"])
                    self.assertTrue(os.path.exists(vtu_path))
                    vtu_root = ET.parse(vtu_path).getroot()
                    tv = vtu_root.find(".//FieldData/DataArray[@Name='TimeValue']")
                    if tv is not None and tv.text:
                        time_values.extend(float(x) for x in tv.text.split())
                    if not vtu_points:
                        pts_node = vtu_root.find(".//Points/DataArray")
                        self.assertIsNotNone(pts_node)
                        vtu_points = [float(x) for x in pts_node.text.split()]
                    for arr in vtu_root.findall(".//PointData/DataArray"):
                        name = arr.attrib.get("Name")
                        if name and arr.text:
                            vtu_arrays[name] = [float(x) for x in arr.text.split()]

                self.assertEqual(len(time_values), 2)
                self.assertAlmostEqual(time_values[0], -1.25e-2)
                self.assertAlmostEqual(time_values[1], 2.5e-2)
                for actual, expected in zip(
                    vtu_points,
                    (-5.28012e-3, 3.06745e-3, -7.70711e-3, 9.10251e-4, 0.0, 1.0),
                ):
                    self.assertAlmostEqual(actual, expected)
                self.assertAlmostEqual(vtu_arrays["DISP"][0], -5.28012e-3)
                self.assertAlmostEqual(vtu_arrays["DISP"][1], 3.06745e-3)
                self.assertAlmostEqual(vtu_arrays["DISP"][2], -7.70711e-3)
                self.assertAlmostEqual(vtu_arrays["DISP"][3], 9.10251e-4)
                self.assertTrue(math.isnan(vtu_arrays["DISP"][4]))
                self.assertTrue(math.isnan(vtu_arrays["DISP"][5]))
                for actual, expected in zip(
                    vtu_arrays["STRESS"][:6],
                    (-100.0, -200.0, 300.0, -400.0, 500.0, -600.0),
                ):
                    self.assertAlmostEqual(actual, expected)
                for actual, expected in zip(
                    vtu_arrays["TOSTRAIN"][:6],
                    (-1e-3, -2e-3, 3e-3, -4e-3, 5e-3, -6e-3),
                ):
                    self.assertAlmostEqual(actual, expected)
                self.assertAlmostEqual(vtu_arrays["PE"][0], -1.5e-3)
                self.assertAlmostEqual(vtu_arrays["T"][0], 300.0)
                self.assertAlmostEqual(vtu_arrays["FLUX"][0], -1.1e-2)
                self.assertAlmostEqual(vtu_arrays["FLUX"][1], 2.2e-2)
                self.assertAlmostEqual(vtu_arrays["FLUX"][2], -3.3e-2)
                self.assertAlmostEqual(vtu_arrays["MF"][0], -1.25e-3)
                self.assertAlmostEqual(vtu_arrays["PS"][0], 1.25e5)
        finally:
            shutil.rmtree(tmp_dir, ignore_errors=True)


# ************************************************************************************************
def create_test_results():
    import os
    import shutil
    import unittest

    import FemGui
    from femresult import resulttools
    from femtools import ccxtools

    temp_dir = testtools.get_fem_test_tmp_dir()
    test_class = "femtest.app.test_ccxtools.TestCcxTools"  # unit test class
    stat_types = [
        "U1",
        "U2",
        "U3",
        "Uabs",
        "Sabs",
        "MaxPrin",
        "MidPrin",
        "MinPrin",
        "MaxShear",
        "Peeq",
        "Temp",
        "MFlow",
        "NPress",
    ]

    # ****************************************************************************
    # static cube
    print("create static result files")
    unittest.TextTestRunner().run(
        unittest.TestLoader().loadTestsFromName(test_class + ".test_static_analysis")
    )
    static_analysis_dir = join(temp_dir, "FEM_ccx_static")
    doc_static_cube = FreeCAD.open(join(static_analysis_dir, "cube_static.FCStd"))
    FemGui.setActiveAnalysis(doc_static_cube.Analysis)
    fea = ccxtools.FemToolsCcx()
    fea.update_objects()

    fea.reset_all()
    fea.run()
    fea.load_results()
    stats_static = []
    res_obj_static = doc_static_cube.getObject("CCX_Results")
    for s in stat_types:
        statval = resulttools.get_stats(res_obj_static, s)
        stats_static.append(f"{s}: ({statval[0]:.14g}, {statval[1]:.14g}, )\n")
    static_expected_values_file = join(static_analysis_dir, "cube_static_expected_values")
    f = open(static_expected_values_file, "w")
    for s in stats_static:
        f.write(s)
    f.close()
    frd_result_file = os.path.splitext(fea.inp_file_name)[0] + ".frd"
    dat_result_file = os.path.splitext(fea.inp_file_name)[0] + ".dat"
    frd_static_test_result_file = join(static_analysis_dir, "cube_static.frd")
    dat_static_test_result_file = join(static_analysis_dir, "cube_static.dat")
    shutil.copyfile(frd_result_file, frd_static_test_result_file)
    shutil.copyfile(dat_result_file, dat_static_test_result_file)
    print("Results copied to the appropriate FEM test dirs in: " + temp_dir)

    # ****************************************************************************
    # frequency cube
    print("create frequency result files")
    unittest.TextTestRunner().run(
        unittest.TestLoader().loadTestsFromName(test_class + ".test_freq_analysis")
    )
    frequency_analysis_dir = join(temp_dir, "FEM_ccx_frequency")
    doc_frequency_cube = FreeCAD.open(join(frequency_analysis_dir, "cube_frequency.FCStd"))
    FemGui.setActiveAnalysis(doc_frequency_cube.Analysis)
    fea = ccxtools.FemToolsCcx()
    fea.update_objects()
    fea.reset_all()
    # we should only have one result object 1 to 6 will be less than 0.01 and ignored
    fea.solver.EigenmodesCount = 7
    doc_frequency_cube.recompute()
    fea.run()
    fea.load_results()
    stats_frequency = []
    res_obj_freq = doc_frequency_cube.getObject("CCX_Mode7_Results")
    for s in stat_types:
        statval = resulttools.get_stats(res_obj_freq, s)
        stats_frequency.append(f"{s}: ({statval[0]:.14g}, {statval[1]:.14g})\n")
    frequency_expected_values_file = join(frequency_analysis_dir, "cube_frequency_expected_values")
    f = open(frequency_expected_values_file, "w")
    for s in stats_frequency:
        f.write(s)
    f.close()
    frd_result_file = os.path.splitext(fea.inp_file_name)[0] + ".frd"
    dat_result_file = os.path.splitext(fea.inp_file_name)[0] + ".dat"
    frd_frequency_test_result_file = join(frequency_analysis_dir, "cube_frequency.frd")
    dat_frequency_test_result_file = join(frequency_analysis_dir, "cube_frequency.dat")
    shutil.copyfile(frd_result_file, frd_frequency_test_result_file)
    shutil.copyfile(dat_result_file, dat_frequency_test_result_file)
    print("Results copied to the appropriate FEM test dirs in: " + temp_dir)


"""
update the results of FEM ccxtools unit tests:

from femtest.app.test_ccxtools import create_test_results
create_test_results()

copy result files
from unit_test_temp_directory/FEM_unittests/specific_test into the src directory
compare the results with git difftool
run make
start FreeCAD and run FEM unit test
if FEM unit test is fine --> commit new FEM unit test results

TODO compare the inp file of the helper with the inp file of FEM unit tests
TODO the better way: move the result creation inside the TestFem
and add some preference to deactivate this because it needs ccx
"""
