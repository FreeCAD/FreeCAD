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

import unittest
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
    def test_thermomech_bimetal_temperature_tables(self):
        import Materials
        from femexamples.thermomech_bimetal import setup
        from femtools import materialtables

        setup(self.document, "ccxtools", test_mode=True)
        copper = self.document.MaterialCopper
        manager = Materials.MaterialManager()
        # Both cards have empty cells and fall in temperature
        elastic_card = manager.getMaterial("1b714d0b-ed2b-4130-86cf-f2282658e2be")
        thermal_card = manager.getMaterial("12cc83fb-d1d4-460e-a8fc-5236afef6ad0")
        copper.ElasticTable = materialtables.rows_from_material(elastic_card, "ElasticTable")
        for table in ("ConductivityTable", "SpecificHeatTable", "ExpansionTable"):
            setattr(copper, table, materialtables.rows_from_material(thermal_card, table))
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_temperature_table_rows(self):
        from femtools import materialtables

        read = materialtables.sorted_rows
        rows = read(["400 K, 17.5 µm/m/K", "+300 K, -1.65e-05 1/K"], "ExpansionTable", "Copper")
        self.assertEqual([temperature for temperature, _cells in rows], [300.0, 400.0])
        self.assertAlmostEqual(rows[0][1][0].getValueAs("1/K").Value, -1.65e-05)
        self.assertAlmostEqual(rows[1][1][0].getValueAs("1/K").Value, 1.75e-05)
        rows = read(["300 K, 120 GPa, .34"], "ElasticTable", "Copper")
        self.assertAlmostEqual(rows[0][1][1].Value, 0.34)
        expansions = (
            "1.65e-05 1/K;1.65e-05 /K;16.5e-6/K;1.65e-05 K^-1;1.65e-05 K^(-1);16.5 µm/(m*K)"
        )
        # The Greek letter is the other mu of a keyboard
        for cell in expansions.split(";") + ["16.5 \N{GREEK SMALL LETTER MU}m/m/K"]:
            rows = read([f"300K, {cell}"], "ExpansionTable", "Copper")
            self.assertAlmostEqual(rows[0][1][0].getValueAs("1/K").Value, 1.65e-05, places=12)
        moduli = ["210 GPa", "2.1E5 N/mm^2", "210000000.0 kg/(mm*s^2)", "210e9 J/m^3"]
        # A factor after the bracket, a / inside it
        moduli += ["210e9 kg/(s^2)/m", "210e9 N/(m^3/m)"]
        for cell in moduli:
            rows = read([f"300 K, {cell}, 0.3"], "ElasticTable", "Steel")
            self.assertAlmostEqual(rows[0][1][0].getValueAs("MPa").Value, 210000)
        # An empty item left by the list editor is no row, 0 K is a temperature
        rows = read(["0 K, 400 W/m/K", " "], "ConductivityTable", "Copper")
        self.assertEqual([temperature for temperature, _cells in rows], [0.0])
        # Rows are typed by hand, a wrong one is named with the form to use
        wrong = [
            ("ConductivityTable", "abc"),
            ("ConductivityTable", "300 K, 401 foo"),
            ("ConductivityTable", "300 K"),
            ("ConductivityTable", "300, 401 W/m/K"),
            ("ConductivityTable", "300 K, 5 V"),
            ("ConductivityTable", "1,5 K, 401 W/m/K"),
            # The parser reads a bare unit as 1 of it, an empty cell as a tiny number
            ("ConductivityTable", "300 K, W/m/K"),
            ("ConductivityTable", "K, 401 W/m/K"),
            ("ElasticTable", "300 K, 119000 MPa, "),
            ("ConductivityTable", "300 K, 1/0 W/m/K"),
            ("ConductivityTable", "1e400 K, 401 W/m/K"),
            ("ConductivityTable", "-5 K, 401 W/m/K"),
            ("ElasticTable", "300 K, 119000 MPa"),
            ("ElasticTable", "300 K, 119000 MPa, 0,34"),
            ("ElasticTable", "300 K, 119000 MPa, 0.34 MPa"),
        ]
        good = {"ConductivityTable": "290 K, 400 W/m/K", "ElasticTable": "290 K, 120 GPa, 0.34"}
        for table, row in wrong:
            with self.assertRaises(ValueError) as caught:
                read([good[table], row], table, "Copper")
            self.assertIn(f"Copper, {table}: can't read the row '{row}'", str(caught.exception))
        # The message says which cell is wrong and why, a temperature typed in C is a charge
        reasons = [
            (
                "ElasticTable",
                "250.0 s*A, 0.05 kg/(mm*s^2), 0.0",
                "'250.0 s*A' is an ElectricCharge, a Temperature is expected. C is the coulomb",
            ),
            (
                "ConductivityTable",
                "300 K, 5 V",
                "'5 V' is an ElectricPotential, a ThermalConductivity",
            ),
            ("ElasticTable", "300 K, 119000 MPa, 0.34 MPa", "'0.34 MPa' is a Pressure, a ratio"),
            ("ElasticTable", "300 K, 119000 MPa", "2 cells, 3 expected"),
            ("ConductivityTable", "300 K, W/m/K", "'W/m/K' doesn't start with a number"),
            ("ConductivityTable", "300 K, 1/0 W/m/K", "'1/0 W/m/K' isn't one number"),
            ("ConductivityTable", "1e400 K, 401 W/m/K", "'1e400 K' isn't finite"),
            ("ConductivityTable", "-5 K, 401 W/m/K", "below 0 K"),
            # A unit FreeCAD has no name for, a typo away from W/m/K
            ("ConductivityTable", "300 K, 401 W/mK", "'401 W/mK' isn't a ThermalConductivity"),
            (
                "ExpansionTable",
                "300 K, 1.7e-5 1/C",
                "'1.7e-5 1/C' isn't a ThermalExpansionCoefficient",
            ),
            ("ElasticTable", "300 K, 210000, 0.3", "'210000' has no unit, a Pressure is expected"),
            ("ElasticTable", "300 K, 119000 MPa, ", "a cell is empty"),
            # Units.Quantity adds up what stands side by side, or leaves Python on a unit mismatch
            ("ConductivityTable", "300 K 400 K, 401 W/m/K", "'300 K 400 K' isn't one number"),
            ("ConductivityTable", "300 K, 401 W/m/K 350 K", "'401 W/m/K 350 K' isn't one number"),
            ("ConductivityTable", "300 Kelvin, 401 W/m/K", "'300 Kelvin' isn't one number"),
            ("ConductivityTable", "20 Cel, 401 W/m/K", "'20 Cel' isn't one number"),
            ("ConductivityTable", "300 e, 401 W/m/K", "'300 e' isn't one number"),
            # e is a number for the parser, Units.Unit leaves Python on this one too
            ("ConductivityTable", "300 eCeAK, 401 W/m/K", "'300 eCeAK' isn't one number"),
            ("ConductivityTable", "\N{FULLWIDTH DIGIT THREE}00 K, 401 W/m/K", "isn't one number"),
            ("ConductivityTable", "300 K, 401 /", "'401 /' isn't one number"),
            ("ElasticTable", "300 K, 119 000 MPa, 0.34", "'119 000 MPa' isn't one number"),
            ("ElasticTable", "300 + 5 K, 119000 MPa, 0.34", "'300 + 5 K' isn't one number"),
            ("ElasticTable", "300 K, 210 m^9, 0.34", "'210 m^9' isn't one number"),
            ("ExpansionTable", "300 K, 1/K", "'1/K' isn't one number"),
            # 1/(K*mm/m) for the parser, (1/K)*mm/m for a reader
            ("ExpansionTable", "300 K, 1.6e-05 /K*mm/m", "'1.6e-05 /K*mm/m' isn't one number"),
            ("ExpansionTable", "300 K, 1.6e-05 1/K 1.7e-05 1/K", "1.7e-05 1/K' isn't one number"),
            ("ExpansionTable", "300 K, 1.6e-05 1/K 300 K", "'1.6e-05 1/K 300 K' isn't one number"),
            ("ElasticTable", "300 K, 210 m^7*m, 0.34", "'210 m^7*m' isn't one number"),
            ("ElasticTable", "300 K, 210 m^(4+5), 0.34", "'210 m^(4+5)' isn't one number"),
            # The parser drops a character it doesn't know
            ("ConductivityTable", "300 K², 401 W/m/K", "'300 K²' isn't one number"),
            ("ConductivityTable", "300 Kµ, 401 W/m/K", "'300 Kµ' isn't one number"),
            ("ElasticTable", "300 K, 210 GPa, 0.3 µaa", "'0.3 µaa' isn't one number"),
            ("ElasticTable", "300 K, 210 GPa, 30 [%]", "'30 [%]' isn't one number"),
            ("ConductivityTable", "300 K\nfoo, 401 W/m/K", "isn't one number"),
        ]
        for table, row, reason in reasons:
            with self.assertRaises(ValueError) as caught:
                read([row], table, "Copper")
            self.assertIn(reason, str(caught.exception))
            self.assertIn(f"Edit it in the {table} property of Copper as", str(caught.exception))

    # ********************************************************************************************
    def test_temperature_table_editor_row(self):
        import Materials
        from FreeCAD import Units
        from femtools import materialtables

        # The array editor keeps the number typed and gives it the unit of the column
        card = Materials.MaterialManager().getMaterial("1b714d0b-ed2b-4130-86cf-f2282658e2be")
        column = card.PropertyObjects["ElasticProperties"].Columns[0]
        self.assertEqual(column.Name, "Temperature")
        typed = Units.Quantity(250, Units.Quantity("1 " + column.Units).Unit)
        cells = (typed, Units.Quantity("210 GPa"), Units.Quantity("0.3"))
        row = ", ".join(str(cell) for cell in cells)
        if typed.Unit.Type == "Temperature":
            rows = materialtables.sorted_rows([row], "ElasticTable", "Steel")
            self.assertEqual(rows[0][0], 250.0)
        else:
            # FIXME the models declare this column in C, read as coulomb, it waits on Materials
            self.assertEqual(column.Units, "C")
            with self.assertRaises(ValueError) as caught:
                materialtables.sorted_rows([row], "ElasticTable", "Steel")
            self.assertIn("C is the coulomb", str(caught.exception))
            self.assertIn("ElasticTable property of Steel", str(caught.exception))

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
