# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2018 Bernd Hahnebach <bernd@bimstatik.org>              *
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

__title__ = "Solver elmer FEM unit tests"
__author__ = "Bernd Hahnebach"
__url__ = "https://www.freecad.org"

import unittest
from os.path import join

import Fem
import FreeCAD
import ObjectsFem

from femsolver.elmer import writer
from femtools import geomtools
from . import support_utils as testtools
from .support_utils import fcc_print
from .support_utils import get_namefromdef


class TestSolverElmer(unittest.TestCase):
    fcc_print("import TestSolverElmer")

    # ********************************************************************************************
    def setUp(self):
        # setUp is executed before every test

        # new document
        self.document = FreeCAD.newDocument(self.__class__.__name__)

        # more inits
        self.pre_dir_name = "solver_elmer_"
        self.ending = ".sif"
        self.infilename = "case"
        self.test_file_dir = join(testtools.get_fem_test_home_dir(), "elmer")
        # set Units
        # since in Elmer writer the FreeCAD pref is used, here we need to set the FreeCAD pref
        # the use of FreeCAD.Units.setScheme would not take affect because the pref is not changed
        # see https://forum.freecad.org/viewtopic.php?t=48451
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Units")
        self.saved_unit_schema = param.GetInt("UserSchema")

    # ********************************************************************************************
    def tearDown(self):
        # set back unit unit schema
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Units")
        unit_schema = param.GetInt("UserSchema")
        if unit_schema != self.saved_unit_schema:
            fcc_print(f"Reset unit schema back to {self.saved_unit_schema}")
            param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Units")
            param.SetInt("UserSchema", self.saved_unit_schema)

        # tearDown is executed after every test
        FreeCAD.closeDocument(self.document.Name)
        fcc_print("")

    # ********************************************************************************************
    def test_00print(self):
        # since method name starts with 00 this will be run first
        # this test just prints a line with stars

        fcc_print(
            "\n{0}\n{1} run FEM TestSolverElmer tests {2}\n{0}".format(
                100 * "*", 10 * "*", 55 * "*"
            )
        )

    # ********************************************************************************************
    def set_unit_schema(self, new_unit_schema=0):
        fcc_print(
            "\nSaved unit schema: {}. Set unit schema to {}.".format(
                self.saved_unit_schema, new_unit_schema
            )
        )
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Units")
        param.SetInt("UserSchema", new_unit_schema)

    # ********************************************************************************************
    def test_box_static_0_mm(self):
        fcc_print("")
        self.set_unit_schema(0)  # mm/kg/s

        # set up the Elmer static analysis example
        from femexamples.boxanalysis_static import setup

        setup(self.document, "elmer", test_mode=True)

        # for information:
        # elmer needs gmsh mesho object
        # FIXME error message on Python solver run
        # the examples do use a gmsh mesh object thus ok

        base_name = get_namefromdef("test_")
        analysis_dir = testtools.get_fem_test_tmp_dir(self.pre_dir_name + base_name)

        # save the file
        save_fc_file = join(analysis_dir, base_name + ".FCStd")
        # fcc_print("Save FreeCAD file to {}...".format(save_fc_file))
        self.document.saveAs(save_fc_file)

        # write input files
        # fcc_print("Checking FEM input file writing for Elmer solver framework solver ...")
        w = writer.Writer(self.document.SolverElmer, analysis_dir, testmode=True)
        w.write_solver_input()

        fcc_print("Test writing STARTINFO file")
        startinfo_given = join(self.test_file_dir, "ELMERSOLVER_STARTINFO")
        startinfo_totest = join(analysis_dir, "ELMERSOLVER_STARTINFO")
        # fcc_print("Comparing {} to {}".format(startinfo_given, startinfo_totest))
        ret = testtools.compare_files(startinfo_given, startinfo_totest)
        self.assertFalse(ret, f"STARTINFO write file test failed.\n{ret}")

        fcc_print("Test writing case file")
        casefile_given = join(self.test_file_dir, base_name + self.ending)
        casefile_totest = join(analysis_dir, self.infilename + self.ending)
        # fcc_print("Comparing {} to {}".format(casefile_given, casefile_totest))
        ret = testtools.compare_files(casefile_given, casefile_totest)
        self.assertFalse(ret, f"case write file test failed.\n{ret}")

    # ********************************************************************************************
    def test_ccxcantilever_faceload_0_mm(self):
        fcc_print("")
        self.set_unit_schema(0)  # mm/kg/s
        from femexamples.ccx_cantilever_faceload import setup

        setup(self.document, "elmer", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccxcantilever_faceload_1_si(self):
        fcc_print("")
        self.set_unit_schema(1)  # SI-units m/kg/s
        from femexamples.ccx_cantilever_faceload import setup

        setup(self.document, "elmer", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccxcantilever_nodeload_0_mm(self):
        fcc_print("")
        self.set_unit_schema(0)  # mm/kg/s
        from femexamples.ccx_cantilever_nodeload import setup

        setup(self.document, "elmer", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def test_ccxcantilever_prescribeddisplacement_0_mm(self):
        fcc_print("")
        self.set_unit_schema(0)  # mm/kg/s
        from femexamples.ccx_cantilever_prescribeddisplacement import setup

        setup(self.document, "elmer", test_mode=True)
        self.input_file_writing_test(get_namefromdef("test_"))

    # ********************************************************************************************
    def input_file_writing_test(self, base_name):
        self.document.recompute()

        # get analysis working directory and save FreeCAD file
        working_dir = testtools.get_fem_test_tmp_dir(self.pre_dir_name + base_name)
        save_fc_file = join(working_dir, base_name + ".FCStd")
        # fcc_print("Save FreeCAD file to {} ...".format(save_fc_file))
        self.document.saveAs(save_fc_file)

        # write input file
        w = writer.Writer(self.document.SolverElmer, working_dir)
        w.write_solver_input()

        # compare input file with the given one
        inpfile_given = join(self.test_file_dir, base_name + self.ending)
        inpfile_totest = join(working_dir, self.infilename + self.ending)
        # fcc_print("Comparing {}  to  {}".format(inpfile_given, inpfile_totest))
        ret = testtools.compare_inp_files(inpfile_given, inpfile_totest)
        self.assertFalse(ret, f"Elmer write_inp_file for {base_name} test failed.\n{ret}")

    # ********************************************************************************************
    def _setup_electrostatic_analysis(self, shape_obj):
        analysis = ObjectsFem.makeAnalysis(self.document, "Analysis")

        mat = ObjectsFem.makeMaterialFluid(self.document, "Air")
        mat.Material = {"Name": "Air", "RelativePermittivity": "1.00059"}
        analysis.addObject(mat)

        mesh_obj = ObjectsFem.makeMeshGmsh(self.document, "FEMMeshGmsh")
        mesh_obj.Shape = shape_obj
        fem_mesh = Fem.FemMesh()
        nodes = [
            fem_mesh.addNode(0, 0, 0),
            fem_mesh.addNode(1, 0, 0),
            fem_mesh.addNode(0, 1, 0),
            fem_mesh.addNode(0, 0, 1),
        ]
        vol = fem_mesh.addVolume(nodes)
        gid = fem_mesh.addGroup("Solid1", "Volume", True)
        fem_mesh.addGroupElements(gid, [vol])
        mesh_obj.FemMesh = fem_mesh
        analysis.addObject(mesh_obj)

        solver = ObjectsFem.makeSolverElmer(self.document, "SolverElmer")
        ObjectsFem.makeEquationElectrostatic(self.document, solver)
        analysis.addObject(solver)
        return analysis, solver

    # ********************************************************************************************
    def test_electrostatic_body_reference_raises(self):
        fcc_print("")
        self.set_unit_schema(0)
        box = self.document.addObject("Part::Box", "Box")
        box.Length = box.Width = box.Height = 10
        self.document.recompute()

        analysis, solver = self._setup_electrostatic_analysis(box)
        pot = ObjectsFem.makeConstraintElectromagnetic(self.document, "FarFieldBody")
        pot.BoundaryCondition = "Dirichlet"
        pot.PotentialEnabled = True
        pot.Potential = "0 V"
        pot.FarField = True
        pot.References = [(box, ("Solid1",))]
        analysis.addObject(pot)
        self.document.recompute()

        working_dir = testtools.get_fem_test_tmp_dir(
            self.pre_dir_name + get_namefromdef("test_")
        )
        w = writer.Writer(solver, working_dir, testmode=True)
        with self.assertRaises(writer.WriteError):
            w.write_solver_input()

    # ********************************************************************************************
    def test_electrostatic_subshape_resolution_and_multi_references(self):
        fcc_print("")
        self.set_unit_schema(0)
        outer = self.document.addObject("Part::Box", "Outer")
        outer.Length = outer.Width = outer.Height = 20
        outer.Placement.Base = FreeCAD.Vector(-5, -5, -5)

        inner1 = self.document.addObject("Part::Box", "Electrode1")
        inner1.Length = inner1.Width = inner1.Height = 2
        inner1.Placement.Base = FreeCAD.Vector(0, 0, 0)

        inner2 = self.document.addObject("Part::Box", "Electrode2")
        inner2.Length = inner2.Width = inner2.Height = 2
        inner2.Placement.Base = FreeCAD.Vector(5, 0, 0)

        fusion = self.document.addObject("Part::MultiFuse", "Fusion")
        fusion.Shapes = [inner1, inner2]
        cut = self.document.addObject("Part::Cut", "Cut")
        cut.Base = outer
        cut.Tool = fusion
        self.document.recompute()

        analysis, solver = self._setup_electrostatic_analysis(cut)

        pos = ObjectsFem.makeConstraintElectromagnetic(self.document, "Positive")
        pos.BoundaryCondition = "Dirichlet"
        pos.PotentialEnabled = True
        pos.Potential = "3 V"
        pos.CapacitanceBodyEnabled = True
        pos.CapacitanceBody = 2
        pos.References = [(inner2, ("Face5",))]
        analysis.addObject(pos)

        neg = ObjectsFem.makeConstraintElectromagnetic(self.document, "Negative")
        neg.BoundaryCondition = "Dirichlet"
        neg.PotentialEnabled = True
        neg.Potential = "-3 V"
        neg.CapacitanceBodyEnabled = True
        neg.CapacitanceBody = 1
        neg.References = [(inner1, ("Face1",)), (inner1, ("Face2",))]
        analysis.addObject(neg)

        far = ObjectsFem.makeConstraintElectromagnetic(self.document, "FarField")
        far.BoundaryCondition = "Dirichlet"
        far.PotentialEnabled = True
        far.Potential = "0 V"
        far.FarField = True
        far.References = [(cut, ("Face1",))]
        analysis.addObject(far)
        self.document.recompute()

        expected_pos_face = geomtools.find_element_in_shape(cut.Shape, inner2.Shape.Face5)
        expected_neg_face1 = geomtools.find_element_in_shape(cut.Shape, inner1.Shape.Face1)
        expected_neg_face2 = geomtools.find_element_in_shape(cut.Shape, inner1.Shape.Face2)
        self.assertIsNotNone(expected_pos_face)
        self.assertIsNotNone(expected_neg_face1)
        self.assertIsNotNone(expected_neg_face2)
        # Sanity check that the pre-boolean index differs from the meshed Cut face index
        self.assertNotEqual(expected_pos_face, "Face5")

        working_dir = testtools.get_fem_test_tmp_dir(
            self.pre_dir_name + get_namefromdef("test_")
        )
        w = writer.Writer(solver, working_dir, testmode=True)
        w.write_solver_input()

        with open(join(working_dir, self.infilename + self.ending), encoding="utf-8") as f:
            sif = f.read()

        self.assertEqual(sif.count("Boundary Condition "), 4)
        self.assertIn(f'Name = String "{expected_pos_face}"', sif)
        self.assertIn(f'Name = String "{expected_neg_face1}"', sif)
        self.assertIn(f'Name = String "{expected_neg_face2}"', sif)
        self.assertIn('Name = String "Face1"', sif)
        self.assertNotIn('Name = String "Face5"', sif)

    # ********************************************************************************************
    def test_electrostatic_unmeshed_subshape_raises(self):
        fcc_print("")
        self.set_unit_schema(0)
        outer = self.document.addObject("Part::Box", "Outer")
        outer.Length = outer.Width = outer.Height = 20
        outer.Placement.Base = FreeCAD.Vector(-5, -5, -5)
        inner = self.document.addObject("Part::Box", "RemovedElectrode")
        inner.Length = inner.Width = inner.Height = 2
        cut = self.document.addObject("Part::Cut", "Cut")
        cut.Base = outer
        cut.Tool = inner
        self.document.recompute()

        analysis, solver = self._setup_electrostatic_analysis(cut)
        pot = ObjectsFem.makeConstraintElectromagnetic(self.document, "UnmeshedSolid")
        pot.BoundaryCondition = "Dirichlet"
        pot.PotentialEnabled = True
        pot.Potential = "-3 V"
        pot.References = [(inner, ("Solid1",))]
        analysis.addObject(pot)
        self.document.recompute()

        working_dir = testtools.get_fem_test_tmp_dir(
            self.pre_dir_name + get_namefromdef("test_")
        )
        w = writer.Writer(solver, working_dir, testmode=True)
        with self.assertRaises(writer.WriteError):
            w.write_solver_input()

    # ********************************************************************************************
    def test_boundary_conflict_and_multi_constraint_same_face(self):
        fcc_print("")
        self.set_unit_schema(0)
        box = self.document.addObject("Part::Box", "Box")
        box.Length = box.Width = box.Height = 10
        self.document.recompute()

        # Non-conflicting constraints on the same face keep both sections' keys and labels
        analysis, solver = self._setup_electrostatic_analysis(box)
        p1 = ObjectsFem.makeConstraintElectromagnetic(self.document, "Pot1")
        p1.BoundaryCondition = "Dirichlet"
        p1.PotentialEnabled = True
        p1.Potential = "3 V"
        p1.References = [(box, ("Face1",))]
        analysis.addObject(p1)

        charge = ObjectsFem.makeConstraintElectricChargeDensity(self.document, "SurfCharge")
        charge.Mode = "Interface"
        charge.InterfaceChargeDensity = "1 C/m^2"
        charge.References = [(box, ("Face1",))]
        analysis.addObject(charge)
        self.document.recompute()

        working_dir = testtools.get_fem_test_tmp_dir(
            self.pre_dir_name + get_namefromdef("test_")
        )
        w = writer.Writer(solver, working_dir, testmode=True)
        w.write_solver_input()
        with open(join(working_dir, self.infilename + self.ending), encoding="utf-8") as f:
            sif = f.read()
        self.assertIn('! FreeCAD Name = String "Pot1, SurfCharge"', sif)
        self.assertIn("Potential = Real 3", sif)
        self.assertIn("Surface Charge Density = Real 1", sif)

        # Conflicting Potential values on the same face raise WriteError
        p2 = ObjectsFem.makeConstraintElectromagnetic(self.document, "Pot2")
        p2.BoundaryCondition = "Dirichlet"
        p2.PotentialEnabled = True
        p2.Potential = "5 V"
        p2.References = [(box, ("Face1",))]
        analysis.addObject(p2)
        self.document.recompute()

        w2 = writer.Writer(solver, working_dir, testmode=True)
        with self.assertRaises(writer.WriteError):
            w2.write_solver_input()
