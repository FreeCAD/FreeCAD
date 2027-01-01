# SPDX-License-Identifier: LGPL-2.1-or-later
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

"""Unit tests for the IFC helpers of the BIM workbench (need ifcopenshell)."""

import os
import tempfile
import unittest

import FreeCAD
from bimtests import TestArchBase

try:
    import ifcopenshell
    import ifcopenshell.api

    _HAS_IFCOPENSHELL = True
except ImportError:
    _HAS_IFCOPENSHELL = False


def _make_wall_file():
    """Returns an in-memory IFC4 file containing one wall with a body representation"""

    run = ifcopenshell.api.run
    model = run("project.create_file", version="IFC4")
    project = run("root.create_entity", model, ifc_class="IfcProject", name="Project")
    run("unit.assign_unit", model)
    ctx = run("context.add_context", model, context_type="Model")
    body = run(
        "context.add_context",
        model,
        context_type="Model",
        context_identifier="Body",
        target_view="MODEL_VIEW",
        parent=ctx,
    )
    site = run("root.create_entity", model, ifc_class="IfcSite")
    building = run("root.create_entity", model, ifc_class="IfcBuilding")
    storey = run("root.create_entity", model, ifc_class="IfcBuildingStorey")
    run("aggregate.assign_object", model, relating_object=project, products=[site])
    run("aggregate.assign_object", model, relating_object=site, products=[building])
    run("aggregate.assign_object", model, relating_object=building, products=[storey])
    wall = run("root.create_entity", model, ifc_class="IfcWall", name="TestWall")
    rep = run(
        "geometry.add_wall_representation",
        model,
        context=body,
        length=5,
        height=3,
        thickness=0.2,
    )
    run("geometry.assign_representation", model, product=wall, representation=rep)
    run("spatial.assign_container", model, relating_structure=storey, products=[wall])
    return model, wall


@unittest.skipUnless(_HAS_IFCOPENSHELL, "ifcopenshell not available")
class TestArchIfc(TestArchBase.TestArchBase):

    def _check_imported_wall(self):
        walls = [o for o in self.document.Objects if o.Label == "TestWall"]
        self.assertEqual(len(walls), 1, "the IFC wall was not imported")
        self.assertFalse(walls[0].Shape.isNull())
        self.assertAlmostEqual(walls[0].Shape.Volume, 5000 * 3000 * 200, delta=1)

    def test_legacy_import_multicore(self):
        """The legacy (non-native) IFC importer must work with IfcOpenShell 0.8.
        https://github.com/FreeCAD/FreeCAD/issues/33854"""
        from importers import importIFC, importIFCHelper

        model, _ = _make_wall_file()
        path = os.path.join(tempfile.mkdtemp(), "legacy_import.ifc")
        model.write(path)
        prefs = importIFCHelper.getPreferences()
        importIFC.insert(path, self.document.Name, preferences=prefs)
        self._check_imported_wall()

    def test_legacy_import_singlecore(self):
        """Same as above, through the single-core code path of importIFC.insert.
        https://github.com/FreeCAD/FreeCAD/issues/33854"""
        from importers import importIFC, importIFCHelper

        model, _ = _make_wall_file()
        prefs = importIFCHelper.getPreferences()
        importIFC.insert(model, self.document.Name, preferences=prefs)
        self._check_imported_wall()

    def _export_objects(self, name, objects, ifc_type):
        """Exports the objects. Returns { ifc_type object name: name of container it is in }"""
        from importers import exportIFC
        import ifcopenshell.util.element

        path = os.path.join(tempfile.mkdtemp(), name + ".ifc")
        exportIFC.export(objects, path)

        model = ifcopenshell.open(path)
        return {
            child.Name: ifcopenshell.util.element.get_parent(child).Name
            for child in model.by_type(ifc_type)
        }

    def test_export_objects_in_their_own_container(self):
        """https://github.com/FreeCAD/FreeCAD/issues/21399"""
        import Arch

        sites = []
        for site_i in range(2):
            buildings = []
            for building_i in range(2):
                wall = Arch.makeWall(None, 1000, 200, 3000)
                levels = [Arch.makeFloor([wall], name=f"Level{site_i}{building_i}0")]
                levels.append(Arch.makeFloor(name=f"Level{site_i}{building_i}1"))
                buildings.append(Arch.makeBuilding(levels, name=f"Building{site_i}{building_i}"))
            sites.append(Arch.makeSite(buildings, name=f"Site{site_i}"))
        loose = Arch.makeFloor(name="Loose")
        self.document.recompute()
        
        self.assertEqual(
            self._export_objects("sites", sites, "IfcBuilding"),
            {
                "Building00": "Site0",
                "Building01": "Site0",
                "Building10": "Site1",
                "Building11": "Site1",
            },
        )
        self.assertEqual(
            self._export_objects("buildings", sites[0], "IfcBuildingStorey"),
            {
                "Level000": "Building00",
                "Level001": "Building00",
                "Level010": "Building01",
                "Level011": "Building01",
            },
        )
        # A storey outside of the buildings goes to the first one of the file
        self.assertEqual(
            self._export_objects("loose", [buildings[0], loose], "IfcBuildingStorey"),
            {
                "Level100": "Building10",
                "Level101": "Building10",
                "Loose": "Building10",
            }
        )
