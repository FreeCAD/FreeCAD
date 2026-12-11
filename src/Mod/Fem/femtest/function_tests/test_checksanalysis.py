# SPDX-License-Identifier: LGPL-2.1-or-later

import unittest
from types import SimpleNamespace
from unittest.mock import patch

from femtools.checksanalysis import check_member_for_solver_calculix


class _Member:
    def __init__(self, *, selfweight=None, centrif=None, thermomech=False):
        empty = []
        self.mats_linear = []
        self.mats_nonlinear = []
        self.cons_selfweight = selfweight or []
        self.cons_centrif = centrif or []
        self.cons_fixed = empty
        self.cons_displacement = empty
        self.cons_rigidbody = empty
        self.cons_initialtemperature = empty
        self.cons_planerotation = empty
        self.cons_contact = empty
        self.cons_tie = empty
        self.cons_sectionprint = empty
        self.cons_transform = empty
        self.cons_pressure = empty
        self.cons_force = empty
        self.cons_temperature = empty
        self.cons_heatflux = empty
        self.geos_shellthickness = empty
        self.geos_beamsection = empty
        self.geos_fluidsection = empty
        self.geos_beamrotation = empty
        if thermomech:
            self.cons_initialtemperature = [{"Object": _Reference("InitialTemperature")}]


class _Reference:
    def __init__(self, name):
        self.Name = name
        self.References = [(None, ["Solid"])]


class TestCalculiXMaterialValidation(unittest.TestCase):
    def _check(self, analysis_type, *, density, selfweight=False, centrif=False, steady=True):
        material = SimpleNamespace(
            Category="Solid",
            Material={
                "YoungsModulus": "1 MPa",
                "PoissonRatio": "0.3",
                "ThermalConductivity": "1 W/m/K",
                "ThermalExpansionCoefficient": "1e-6 1/K",
                "SpecificHeat": "1 J/kg/K",
                **({"Density": "1 kg/m^3"} if density else {}),
            },
            References=[],
        )
        solver = SimpleNamespace(
            AnalysisType=analysis_type,
            ThermoMechSteadyState=steady,
        )
        member = _Member(
            selfweight=[{"Object": _Reference("SelfWeight")}]
            if selfweight
            else [],
            centrif=[{"Object": _Reference("Centrifugal")}]
            if centrif
            else [],
            thermomech=analysis_type == "thermomech",
        )
        member.mats_linear = [{"Object": material}]
        if analysis_type == "static":
            member.cons_fixed = [{"Object": _Reference("Fixed")}]
        mesh = SimpleNamespace(
            FemMesh=SimpleNamespace(VolumeCount=1, FaceCount=0, EdgeCount=0)
        )

        with patch("femtools.checksanalysis.femutils.get_refshape_type", return_value="Solid"):
            with patch("femtools.checksanalysis.femutils.is_of_type", return_value=False):
                return check_member_for_solver_calculix(None, solver, mesh, member)

    def test_density_required_for_all_writer_cases(self):
        cases = (
            ("frequency", {}, True),
            ("static", {"selfweight": True}, True),
            ("static", {"centrif": True}, True),
            ("thermomech", {"steady": False}, True),
            ("thermomech", {"steady": True}, False),
            ("static", {}, False),
        )
        for analysis_type, options, required in cases:
            with self.subTest(analysis_type=analysis_type, options=options):
                message = self._check(analysis_type, density=False, **options)
                self.assertEqual(
                    "No Density defined for at least one material." in message,
                    required,
                    message,
                )

    def test_density_present_is_accepted_for_all_cases(self):
        cases = (
            ("frequency", {}),
            ("static", {"selfweight": True}),
            ("static", {"centrif": True}),
            ("thermomech", {"steady": False}),
            ("thermomech", {"steady": True}),
            ("static", {}),
        )
        for analysis_type, options in cases:
            with self.subTest(analysis_type=analysis_type, options=options):
                message = self._check(analysis_type, density=True, **options)
                self.assertNotIn("No Density defined for at least one material.", message)
