# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2020 Przemo Firszt <przemo@firszt.eu>                   *
# *   Copyright (c) 2020 Bernd Hahnebach <bernd@bimstatik.org>              *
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

__title__ = "Analysis Checks"
__author__ = "Przemo Firszt, Bernd Hahnebach"
__url__ = "https://www.freecad.org"

## \addtogroup FEM
#  @{

import FreeCAD

from FreeCAD import Units

from . import femutils


def _check_calculix_material_properties(solver, member, mat_obj):
    """Return the input diagnostics for one material in this analysis."""
    material = mat_obj.Material

    def required(key, *, nonzero=False, prefix=""):
        if key not in material:
            return f"{prefix}No {key} defined for at least one material.\n"
        if nonzero and not Units.Quantity(material[key]).Value:
            return f"Value of {key} is set to 0.0.\n"
        return ""

    message = ""
    solid = mat_obj.Category == "Solid"
    thermal = solver.AnalysisType == "thermomech"
    if solid:
        message += required("YoungsModulus", nonzero=True)
        message += required("PoissonRatio")  # CalculiX accepts a zero Poisson ratio.
    if (
        solver.AnalysisType == "frequency"
        or member.cons_selfweight
        or member.cons_centrif
        or (thermal and not solver.ThermoMechSteadyState)
    ):
        message += required("Density")
    if thermal:
        prefix = "Thermomechanical analysis: "
        message += required("ThermalConductivity", nonzero=True, prefix=prefix)
        if solid:
            message += required("ThermalExpansionCoefficient", prefix=prefix)
        message += required("SpecificHeat", prefix=prefix)
    return message


def _reinforcement_values(mat_obj):
    """Parse supplied postprocessing quantities, preserving missing entries."""
    matrix = mat_obj.Material
    properties = (
        ("AngleOfFriction", matrix, "matrix"),
        ("CompressiveStrength", matrix, "matrix"),
        ("YieldStrength", mat_obj.Reinforcement, "reinforcement"),
    )
    return [
        (key, component, Units.Quantity(data[key]).Value if key in data else None)
        for key, data, component in properties
    ]


def _check_reinforced_material(mat_obj):
    """Only the legacy report requires reinforcement postprocessing diagnostics."""
    message = ""
    for key, component, value in _reinforcement_values(mat_obj):
        if value is None:
            message += (
                f"No {key} defined for the {component} of at least one reinforced material.\n"
            )
        elif not value:
            message += (
                f"Value of {key} is set to 0.0 for the {component} of a reinforced material.\n"
            )
    return message


def _check_material_objects(member):
    if not member.mats_linear:
        return "No material object defined in the analysis.\n"
    if len(member.mats_linear) == 1:
        mat_obj = member.mats_linear[0]["Object"]
        if getattr(mat_obj, "References", None):
            FreeCAD.Console.PrintError(
                "Only one material object, but this one has a reference shape. "
                "The reference shape will be ignored.\n"
            )
    return ""


def check_calculix_materials(solver, member):
    """Return only the material diagnostics that prevent writing the input file."""
    message = _check_material_objects(member)
    for material in member.mats_linear:
        message += _check_calculix_material_properties(solver, member, material["Object"])
    return message


def validate_reinforcement_quantities(member):
    """Preserve errors for malformed quantities before clearing previous results."""
    for material in member.mats_linear:
        mat_obj = material["Object"]
        if femutils.is_of_type(mat_obj, "Fem::MaterialReinforced"):
            # Missing or zero values only affect the legacy postprocessing report.
            _reinforcement_values(mat_obj)


def check_member_for_solver_calculix(analysis, solver, mesh, member):
    """Collect all prerequisite messages for the legacy solver."""
    message = ""

    # mesh
    if not mesh:
        message += "A single mesh object must be defined in the analysis.\n"
    if mesh:
        if (
            mesh.FemMesh.VolumeCount == 0
            and mesh.FemMesh.FaceCount > 0
            and not member.geos_shellthickness
        ):
            message += (
                "FEM mesh has no volume elements, "
                "either define shell thicknesses or "
                "provide a FEM mesh with volume elements.\n"
            )
        if (
            mesh.FemMesh.VolumeCount == 0
            and mesh.FemMesh.FaceCount == 0
            and mesh.FemMesh.EdgeCount > 0
            and not member.geos_beamsection
            and not member.geos_fluidsection
        ):
            message += (
                "FEM mesh has no volume and no shell elements, "
                "either define a beam/fluid section or provide "
                "a FEM mesh with volume elements.\n"
            )
        if (
            mesh.FemMesh.VolumeCount == 0
            and mesh.FemMesh.FaceCount == 0
            and mesh.FemMesh.EdgeCount == 0
        ):
            message += (
                "FEM mesh has neither volume nor shell or edge elements. "
                "Provide a FEM mesh with elements.\n"
            )

    # material linear and nonlinear
    message += _check_material_objects(member)
    has_no_references = False
    for m in member.mats_linear:
        if len(m["Object"].References) == 0:
            if has_no_references is True:
                message += (
                    "More than one material has an empty references list "
                    "(Only one empty references list is allowed!).\n"
                )
            has_no_references = True
    mat_ref_shty = ""
    for m in member.mats_linear:
        ref_shty = femutils.get_refshape_type(m["Object"])
        if ref_shty == "Compound":
            ref_shty = "Solid"
        if not mat_ref_shty:
            mat_ref_shty = ref_shty
        if mat_ref_shty and ref_shty and ref_shty != mat_ref_shty:
            # mat_ref_shty could be empty in one material
            # only the not empty ones should have the same shape type
            message += (
                "Some material objects do not have the same reference shape type "
                "(all material objects must have the same reference shape type, "
                "at the moment).\n"
            )
    for m in member.mats_linear:
        mat_obj = m["Object"]
        message += _check_calculix_material_properties(solver, member, mat_obj)
        if femutils.is_of_type(mat_obj, "Fem::MaterialReinforced"):
            message += _check_reinforced_material(mat_obj)

    # which analysis needs which constraints
    # no check in the regard of loads existence (constraint force, pressure, self weight)
    # is done, because an analysis without loads at all is a valid analysis too
    if solver.AnalysisType == "static":
        if not (member.cons_fixed or member.cons_displacement or member.cons_rigidbody):
            message += "Static analysis: No mechanical boundary conditions defined.\n"
    if solver.AnalysisType == "thermomech":
        if not member.cons_initialtemperature:
            if not member.geos_fluidsection:
                message += "Thermomechanical analysis: No initial temperature defined.\n"

    # constraints
    # fixed
    if member.cons_fixed:
        for c in member.cons_fixed:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # displacement
    if member.cons_displacement:
        for di in member.cons_displacement:
            if len(di["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # plane rotation
    if member.cons_planerotation:
        for c in member.cons_planerotation:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # contact
    if member.cons_contact:
        for c in member.cons_contact:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # tie
    if member.cons_tie:
        for c in member.cons_tie:
            items = 0
            for reference in c["Object"].References:
                items += len(reference[1])
            if items != 2:
                message += "{} doesn't reference exactly two needed faces.\n".format(
                    c["Object"].Name
                )
    # sectionprint
    if member.cons_sectionprint:
        for c in member.cons_sectionprint:
            items = 0
            for reference in c["Object"].References:
                items += len(reference[1])
            if items != 1:
                message += "{} doesn't reference exactly one needed face.\n".format(
                    c["Object"].Name
                )
    # transform
    if member.cons_transform:
        for c in member.cons_transform:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # pressure
    if member.cons_pressure:
        for c in member.cons_pressure:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # force
    if member.cons_force:
        for c in member.cons_force:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # temperature
    if member.cons_temperature:
        for c in member.cons_temperature:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)
    # heat flux
    if member.cons_heatflux:
        for c in member.cons_heatflux:
            if len(c["Object"].References) == 0:
                message += "{} has empty references.".format(c["Object"].Name)

    # geometries
    # beam section
    if member.geos_beamsection:
        if member.geos_shellthickness:
            # this needs to be checked only once either here or in shell_thicknesses
            message += (
                "Beam sections and shell thicknesses in one analysis "
                "are not supported at the moment.\n"
            )
        if member.geos_fluidsection:
            # this needs to be checked only once either here or in shell_thicknesses
            message += (
                "Beam sections and fluid sections in one analysis "
                "are not supported at the moment.\n"
            )
        has_no_references = False
        for b in member.geos_beamsection:
            if len(b["Object"].References) == 0:
                if has_no_references is True:
                    message += (
                        "More than one beam section has an empty references "
                        "list (Only one empty references list is allowed!).\n"
                    )
                has_no_references = True
        if mesh:
            if mesh.FemMesh.FaceCount > 0 or mesh.FemMesh.VolumeCount > 0:
                message += "Beam sections defined but FEM mesh has volume or shell elements.\n"
            if mesh.FemMesh.EdgeCount == 0:
                message += "Beam sections defined but FEM mesh has no edge elements.\n"
            if not (hasattr(mesh, "Shape") or hasattr(mesh, "Part")):
                message += (
                    "Mesh without geometry link. "
                    "The mesh needs to know its geometry for the beam rotations.\n"
                )
        if len(member.geos_beamrotation) > 1:
            message += "Multiple beam rotations in one analysis are not supported at the moment.\n"
    # beam rotations
    if member.geos_beamrotation and not member.geos_beamsection:
        message += "Beam rotations in the analysis but no beam sections defined.\n"
    # shell thickness
    if member.geos_shellthickness:
        has_no_references = False
        for s in member.geos_shellthickness:
            if len(s["Object"].References) == 0:
                if has_no_references is True:
                    message += (
                        "More than one shell thickness has an empty references "
                        "list (Only one empty references list is allowed!).\n"
                    )
                has_no_references = True
        if mesh:
            if mesh.FemMesh.VolumeCount > 0:
                message += "Shell thicknesses defined but FEM mesh has volume elements.\n"
            if mesh.FemMesh.FaceCount == 0:
                message += "Shell thicknesses defined but FEM mesh has no shell elements.\n"
    # fluid section
    if member.geos_fluidsection:
        if not member.cons_selfweight:
            message += "A fluid network analysis requires self weight constraint to be applied\n"
        if solver.AnalysisType != "thermomech":
            message += "A fluid network analysis can only be done in a thermomech analysis\n"
        has_no_references = False
        for f in member.geos_fluidsection:
            if len(f["Object"].References) == 0:
                if has_no_references is True:
                    message += (
                        "More than one fluid section has an empty references list "
                        "(Only one empty references list is allowed!).\n"
                    )
                has_no_references = True
        if mesh:
            if mesh.FemMesh.FaceCount > 0 or mesh.FemMesh.VolumeCount > 0:
                message += "Fluid sections defined but FEM mesh has volume or shell elements.\n"
            if mesh.FemMesh.EdgeCount == 0:
                message += "Fluid sections defined but FEM mesh has no edge elements.\n"

    return message


##  @}
