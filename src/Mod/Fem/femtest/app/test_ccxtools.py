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
    def test_heatflux_table(self):
        from types import SimpleNamespace

        import Fem
        import ObjectsFem
        from femsolver.calculix.calculixutils import define_masks
        from femsolver.calculix.write_constraint_heatflux import face_centre
        from femtools import loadtable

        # The same points from rows, a CSV file and a spreadsheet, with mixed units
        expected, rows, sheet = self._heatflux_table_fixture()
        csv_path = join(testtools.get_fem_test_tmp_dir("ccxtools_heatflux_table"), "flux.csv")
        with open(csv_path, "w", encoding="utf-8") as handle:
            handle.write(
                "x [mm], y [mm], z [mm], flux [W/m^2]\n0, 0, 0, 1000\n10, 0, 0, 3000\n10, 10, 0, 5000\n"
            )
        for points in (
            loadtable.points_from_rows(rows, "W/m^2", sheet),
            loadtable.points_from_csv(csv_path, "W/m^2", sheet),
            loadtable.points_from_sheet(sheet, "W/m^2"),
        ):
            self.assertEqual(points.tolist(), expected)

        # Exact on the data points, the mean halfway between two of them
        points = loadtable.points_from_rows(rows, "W/m^2", sheet)
        self.assertEqual(loadtable.interpolate(points, points[:, :3]).tolist(), [1000, 3000, 5000])
        self.assertAlmostEqual(loadtable.interpolate(points, [[5, 0, 0]], neighbours=2)[0], 2000)

        # The face numbered in *DFLUX has to be that face of the element as written in the
        # deck, checked against the C3D8 faces of the CalculiX manual
        cube = Fem.FemMesh()
        corners = [
            (0, 0, 0),
            (1, 0, 0),
            (1, 1, 0),
            (0, 1, 0),
            (0, 0, 1),
            (1, 0, 1),
            (1, 1, 1),
            (0, 1, 1),
        ]
        nodes = [cube.addNode(*map(float, corner)) for corner in corners]
        element = cube.addVolume(nodes)
        deck = join(testtools.get_fem_test_tmp_dir("ccxtools_heatflux_table"), "cube.inp")
        cube.writeABAQUS(deck, 1, False)
        with open(deck, encoding="utf-8") as handle:
            lines = handle.read().splitlines()
        row = lines[next(i for i, line in enumerate(lines) if line.startswith("*Element")) + 1]
        written = [int(cell) for cell in row.split(",")[1:]]
        getter = SimpleNamespace(
            femmesh=cube,
            femnodes_mesh=cube.Nodes,
            femelement_table={element: list(cube.getElementNodes(element))},
        )
        solver = ObjectsFem.makeSolverCalculiXCcxTools(self.document)
        masks = define_masks(solver)
        ccx_faces = {1: (1, 2, 3, 4), 2: (5, 8, 7, 6), 3: (1, 5, 6, 2), 4: (2, 6, 7, 3)}
        ccx_faces.update({5: (3, 7, 8, 4), 6: (4, 8, 5, 1)})
        for number, face in ccx_faces.items():
            points = [cube.Nodes[written[i - 1]] for i in face]
            centre = tuple(sum(p[k] for p in points) / 4 for k in range(3))
            self.assertEqual(tuple(face_centre(getter, masks, element, number)), centre)

        # The writer itself, fed with [element, face] lists as the mesh sets getter gives them
        import io

        from femsolver.calculix.write_constraint_heatflux import write_meshdata_constraint

        bottom = face_centre(getter, masks, element, 1)
        top = face_centre(getter, masks, element, 2)
        flux = ObjectsFem.makeConstraintHeatflux(self.document, "TableFlux")
        flux.ConstraintType = "Flux"
        flux.FluxDistribution = "Table"
        flux.TableSource = "Property"
        flux.TableRows = [
            "{} mm, {} mm, {} mm, 1 mW/mm^2".format(*bottom),
            "{} mm, {} mm, {} mm, 3 mW/mm^2".format(*top),
        ]
        femobj = {"HeatFluxFaces": [((flux, ("Face1",)), [[element, 1], [element, 2]], True)]}
        written = io.StringIO()
        write_meshdata_constraint(
            written, femobj, flux, SimpleNamespace(meshdatagetter=getter, solver_obj=solver)
        )
        self.assertEqual(
            written.getvalue().splitlines()[-2:], [f"{element},S1,1", f"{element},S2,3"]
        )

    # ********************************************************************************************
    def _heatflux_table_fixture(self):
        expected = [[0, 0, 0, 1000], [10, 0, 0, 3000], [10, 10, 0, 5000]]
        rows = [
            "0 mm, 0 mm, 0 mm, 1000 W/m^2",
            "1 cm, 0 mm, 0 mm, 3 kW/m^2",
            "1 cm, 1 cm, 0 mm, 5000 W/m^2",
        ]
        sheet = self.document.addObject("Spreadsheet::Sheet", "FluxTable")
        for col, text in zip("ABCD", ("x [mm]", "y [mm]", "z [mm]", "flux [W/m^2]")):
            sheet.set(f"{col}1", text)
        for row, values in enumerate(
            ([0, 0, 0, 1000], ["1 cm", 0, 0, "3 kW/m^2"], [10, 10, 0, 5000]), 2
        ):
            for col, value in zip("ABCD", values):
                sheet.set(f"{col}{row}", str(value))
        self.document.recompute()
        return expected, rows, sheet

    # ********************************************************************************************
    def test_heatflux_table_refused(self):
        from FreeCAD import Units

        from femtools import loadtable

        # A bad table is refused and the message names the header, or the row or line the
        # user sees in the sheet, the file or the property. Units shown follow the schema
        self.addCleanup(Units.setSchema, Units.getSchema())
        Units.setSchema(0)
        expected, rows, sheet = self._heatflux_table_fixture()
        tmp_dir = testtools.get_fem_test_tmp_dir("ccxtools_heatflux_table")
        header = "x [mm], y [mm], z [mm], flux [W/m^2]\n"
        csv_files = {
            "comma": header + "0, 1,5, 0, 1000\n",
            "empty": header + "0, 0, 0, 1\n\n0,, 0, 1\n",
            "kelvin": "x [mm], y [K], z [mm], flux [W/m^2]\n0, 0, 0, 1\n",
            "bom": chr(0xFEFF) + "x [K], y [mm], z [mm], flux [W/m^2]\n0, 0, 0, 1\n",
            "headless": "0, 0, 0, 1000\n10, 0, 0, 3000\n",
            "late": "\n\n\n0 mm, 0 mm, 0 mm, 1 W/m^2\n",
            "typo": "0 mm, 0 mm, 0 mm, 1000 W/m2\n1 mm, 0 mm, 0 mm, 5 W/m^2\n",
            "short": "x [mm], y [mm], z [mm]\n0, 0, 0, 1 W/m^2\n",
            "semicolon": "x [mm]; y [mm]; z [mm]; flux [W/m^2]\n0; 0; 0; 1\n",
            "plus": "x [+ 2 mm], y [mm], z [mm], flux [W/m^2]\n1, 0, 0, 5\n",
            "brackets": "x [], y [mm], z [mm], flux [W/m^2]\n1, 0, 0, 5\n",
            "bare": "x, y, z, flux\n0, 0, 0, 1000\n",
            "lonely": header,
            "void": "",
            "quoted": header + '"0\nx", 0, 0, 1\n',
            "spanning": header + '"0\n", 0, 0, 1\n0, 0, 0, zz\n',
            "greek": header + "5 " + chr(0x3BC) + "m, 0, 0, 1\n",
            "accent": header + "1 mm" + chr(0xE9) + ", 0, 0, 1\n",
            "power": header + "0, 0, 0, 5 W/m^8\n",
            "overflow": header + "0 mm^4*mm^4, 0, 0, 1\n",
            "fifth": "x [mm], y [mm], z [mm], flux [W/m^2], id\n1, 1, 1, 1, 7\n",
            "decimal": header + '"0","1,5","0","1"\n',
            "stray": header + '"' + "0" * 140000 + "\n",
            "metre": header + "5 metre, 0, 0, 1\n",
            "metres": "x [metre], y [mm], z [mm], flux [W/m^2]\n1, 0, 0, 1\n",
            "mem": header + "5 mem, 0, 0, 1\n",
            "microinch": header + "5 " + chr(0xB5) + "in, 0, 0, 1\n",
            "thousands": header + "1 000 mm, 0, 0, 1\n",
        }
        accepted = {
            "centimetre": (
                "x [cm], y [ mm ], z [mm], flux [kW/m^2]\n1, 0, 0, 3\n1 mm, 0, 0, 3\n",
                [[10, 0, 0, 3000], [1, 0, 0, 3000]],
            ),
            "nbsp": (header + "0" + chr(0xA0) + "mm, 0, 0, 1\n", [[0, 0, 0, 1]]),
            "second": ("x [mm], y [mm], z [mm], 2nd flux [W/m^2]\n0, 0, 0, 1\n", [[0, 0, 0, 1]]),
            "spatial": ("x [mm], y [mm], z [mm], 3D flux\n0, 0, 0, 1 W/m^2\n", [[0, 0, 0, 1]]),
            "noted": (
                "x [mm] [note], y [mm], z [mm], flux [W/m^2]\n0, 0, 0, 1000\n",
                [expected[0]],
            ),
        }
        for name, (text, points) in accepted.items():
            csv_files[name] = text
        for name, text in csv_files.items():
            with open(join(tmp_dir, name + ".csv"), "w", encoding="utf-8", newline="") as handle:
                handle.write(text)
        with open(join(tmp_dir, "latin.csv"), "w", encoding="latin-1", newline="") as handle:
            handle.write("x [mm], y [mm], z [mm], flux [W/m" + chr(0xB2) + "]\n0, 0, 0, 1\n")

        def from_csv(name):
            return lambda: loadtable.points_from_csv(join(tmp_dir, name + ".csv"), "W/m^2", sheet)

        def from_rows(*lines):
            return lambda: loadtable.points_from_rows(list(lines), "W/m^2", sheet)

        refused = [
            (from_csv("comma"), r"line 2 has 5 values, .* decimal comma"),
            (from_csv("empty"), r"line 4 \(0, , 0, 1\): empty cell in column y$"),
            (from_csv("kelvin"), r"header 'y \[K\]': 'K' is not a length"),
            (from_csv("bom"), r"header 'x \[K\]': 'K' is not a length"),
            (from_csv("headless"), r"line 1 \(0, 0, 0, 1000\) reads as data"),
            (from_csv("late"), r"line 4 \(0 mm, .*\) reads as data"),
            (from_csv("typo"), r"line 1 \(.*W/m2\) reads as data"),
            (from_csv("short"), r"header has 3 columns"),
            (from_csv("semicolon"), r"header has 1 column \(.*\), .* the separator is a comma"),
            (from_csv("plus"), r"header 'x \[\+ 2 mm\]': '\+ 2 mm' is not unit names joined"),
            (from_csv("brackets"), r"header 'x \[\]': no unit between the brackets, like \[mm\]"),
            (from_csv("void"), r"void.csv is empty, give a header"),
            (from_csv("bare"), r"line 2 \(0, 0, 0, 1000\): column x has no unit, .* '\[mm\]'$"),
            (from_csv("lonely"), r"Load table has no point"),
            (from_csv("quoted"), r"line 2 \(0 x, 0, 0, 1\): '0 x' is not a number"),
            (from_csv("spanning"), r"line 4 \(0, 0, 0, zz\)"),
            (from_csv("greek"), r"line 2 .*: '\Sm' is not a unit FreeCAD reads, like mm"),
            (from_csv("accent"), r"line 2 .*: 'mm\S' is not a unit FreeCAD reads, like mm"),
            (from_csv("power"), r"'W/m\^8' has an exponent FreeCAD can't hold"),
            (from_csv("metre"), r"line 2 .*: 'metre' is not a unit FreeCAD reads, like mm"),
            (from_csv("metres"), r"header 'x \[metre\]': 'metre' is not a unit FreeCAD reads"),
            (from_csv("mem"), r"'mem' is not a unit FreeCAD reads"),
            (from_csv("microinch"), r"'\Sin' is not a unit FreeCAD reads"),
            (from_csv("thousands"), r"'1 000 mm' has a space inside a number"),
            (from_csv("overflow"), r"'mm\^4\*mm\^4' has an exponent FreeCAD can't hold"),
            (from_csv("fifth"), r"header has 5 columns"),
            (from_csv("decimal"), r"line 2 .*: '1,5' has a decimal comma"),
            (from_csv("stray"), r"Load table line 2 of .*stray.csv: field larger"),
            (from_csv("latin"), r"latin.csv is not UTF-8 text"),
            (from_csv("missing"), r"missing.csv can't be read"),
            (lambda: loadtable.points_from_csv("", "W/m^2", sheet), r"has no CSV file"),
            (lambda: loadtable.points_from_sheet(None, "W/m^2"), r"has no spreadsheet"),
            (from_rows("0, 0, 0, 1000"), r"column x has no unit, write it in the cell like '1 mm'"),
            (from_rows("1 mm, 0 mm, 0 mm, 1000"), r"column value has no unit, .* like '1 W/m\^2'$"),
            (from_rows("0 mm, 0 mm, 0 mm, 1 W/m^-9"), r"'W/m\^-9' has an exponent FreeCAD can't"),
            (from_rows("5 mm^257, 0 mm, 0 mm, 1 W/m^2"), r"'mm\^257' is not unit names joined"),
            (from_rows('1 ", 0 mm, 0 mm, 1 W/m^2'), r"""'"' is not unit names joined by \*"""),
            (from_rows("0 mm, 0 mm, 0 mm, 4 W/(m^2)"), r"'W/\(m\^2\)' is not unit names joined"),
            (from_rows("0 mm, 0 mm, 0 mm, 5 qq"), r"'qq' is not a unit FreeCAD reads, like W/m\^2"),
            (
                from_rows("0 mm, 0 mm, 0 mm, " + "9" * 60 + " qq"),
                r"\(0 mm, 0 mm, 0 mm, 9{37}\.\.\.\)",
            ),
            (
                from_rows(rows[0], "", "1 cm, 0 mm, 0 mm, 3 mmW/mm^2"),
                r"row 3 \(1 cm, 0 mm, 0 mm, 3 mmW/mm\^2\): 'mmW/mm\^2' is not a unit",
            ),
            (from_rows("0 mm, 1,5 mm, 0 mm, 1000 W/m^2"), r"row 1 has 5 values"),
            (from_rows("0 mm, 0 mm, 0 mm, 1e999 W/m^2"), r"row 1 .*: '1e999 W/m\^2' is not finite"),
            (from_rows("0 mm, 0 mm, 0 mm, 10 mm"), r"'10 mm' does not have the dimension"),
            (from_rows("0 mm, 0 K, 0 mm, 1 W/m^2"), r"row 1 .*: '0 K' is not a length"),
            (from_rows("0 mm, 0 mm, 0 mm, 2 + 3 W/m^2"), r"'\+ 3 W/m\^2' is not unit names"),
            (from_rows(), r"Load table has no point"),
        ]
        for call, message in refused:
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                call()
        for name, (text, points) in accepted.items():
            with self.subTest(name=name):
                self.assertEqual(from_csv(name)().tolist(), points)
        self.assertEqual(
            loadtable.points_from_rows([rows[0] + ","], "W/m^2", sheet).tolist(), [expected[0]]
        )
        # A unit is built left to right, / divides by the next name and 1/ by the 1st one
        signed = from_rows(
            "1 mm^7/mm^7*mm, 0 mm, 0 mm, 1 W/m^2", "1 1/mm^-7*mm^-6, 0 mm, 0 mm, 1 W/m^2"
        )
        self.assertEqual(signed().tolist(), [[1, 0, 0, 1], [1, 0, 0, 1]])

        # Sheets refused as a whole : blank header row, no unit anywhere, stale or in error
        def table(name, cells):
            new = self.document.addObject("Spreadsheet::Sheet", name)
            for row, values in cells.items():
                for col, text in zip("ABCDEFG", values):
                    new.set(f"{col}{row}", text)
            self.document.recompute()
            return new

        names = ("x [mm]", "y [mm]", "z [mm]", "flux [W/m^2]")
        wide = table("WideTable", {1: names + ("id",), 2: ("0", "0", "0", "1", "7")})
        self.assertEqual(loadtable.points_from_sheet(wide, "W/m^2").tolist(), [[0, 0, 0, 1]])
        broken = table("BrokenTable", {1: names, 2: ("0", "0", "0", "1", "", "", "=1/0")})
        with self.assertRaisesRegex(ValueError, r"'BrokenTable' has an error in a cell"):
            loadtable.points_from_sheet(broken, "W/m^2")
        blank = table("BlankHeaderTable", {2: names})
        with self.assertRaisesRegex(ValueError, r"row 1 is empty, it has to be the header"):
            loadtable.points_from_sheet(blank, "W/m^2")
        unitless = table("UnitlessTable", {1: ("x", "y", "z", "flux"), 2: ("0", "0", "0", "1")})
        with self.assertRaisesRegex(
            ValueError, r"row 2 \(0, 0, 0, 1\): column x has no unit, .* header like '\[mm\]'$"
        ):
            loadtable.points_from_sheet(unitless, "W/m^2")
        source = table("SourceTable", {1: ("7",)})
        stale = table("StaleTable", {1: names, 2: ("=SourceTable.A1", "1", "1", "1")})
        for cell, text, message in (
            ("A2", "99", r"'StaleTable' is not recomputed, recompute it$"),
            ("A2", "=1/0", r"'StaleTable' has an error in a cell, check its formulas"),
            ("SourceTable", "8", r"'StaleTable', it depends on 'SourceTable' which is not"),
        ):
            stale.set("A2", "=SourceTable.A1")
            self.document.recompute()
            if cell == "SourceTable":
                source.set("A1", text)
            else:
                stale.set(cell, text)
                if text.startswith("="):
                    self.document.recompute()
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                loadtable.points_from_sheet(stale, "W/m^2")
        self.document.recompute()
        group = self.document.addObject("App::DocumentObjectGroup", "NotATable")
        with self.assertRaisesRegex(ValueError, r"object 'NotATable' is not a spreadsheet"):
            loadtable.points_from_sheet(group, "W/m^2")

        # A gap in any column of a sheet row is refused, a blank row is skipped
        for cell, back, message in (
            ("B3", "0", r"row 3 \(1 cm, , 0, 3 kW/m\^2\): empty cell in column y$"),
            ("A3", "1 cm", r"row 3 \(, 0, 0, 3 kW/m\^2\): empty cell in column x$"),
        ):
            sheet.set(cell, "")
            self.document.recompute()
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                loadtable.points_from_sheet(sheet, "W/m^2")
            sheet.set(cell, back)
        for col in "ABCD":
            sheet.set(f"{col}3", "")
        self.document.recompute()
        points = loadtable.points_from_sheet(sheet, "W/m^2")
        self.assertEqual(points.tolist(), [expected[0], expected[2]])
        sheet.set("A4", "")
        self.document.recompute()
        gap = r"row 4 \(, 10, 0, 5000\): empty cell in column x$"
        with self.assertRaisesRegex(ValueError, gap):
            loadtable.points_from_sheet(sheet, "W/m^2")
        headless = table("HeadlessTable", {1: ("0", "=2*3", "0", "1"), 2: ("5", "0", "0", "2")})
        with self.assertRaisesRegex(ValueError, r"row 1 \(0, 2 \* 3, 0, 1\) reads as data"):
            loadtable.points_from_sheet(headless, "W/m^2")
        # A text cell typed 'x [K] is stored ''x [K], only the 1st apostrophe is a marker
        sheet.set("A4", "10")
        for cell, text, message in (
            ("D1", "flux [mmW/mm^2]", r"header 'flux \[mmW/mm\^2\]': 'mmW/mm\^2' is not a unit"),
            (
                "D1",
                "flux [mm]",
                r"header 'flux \[mm\]': 'mm' is not a unit of the value, like W/m\^2",
            ),
            ("A1", "''x [K]", r"header ''x \[K\]': 'K' is not a length"),
        ):
            sheet.set(cell, text)
            self.document.recompute()
            with self.subTest(message=message), self.assertRaisesRegex(ValueError, message):
                loadtable.points_from_sheet(sheet, "t/s^3")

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
