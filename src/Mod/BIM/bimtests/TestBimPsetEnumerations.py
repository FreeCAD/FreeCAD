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

"""Unit tests for the enumerated IFC properties: the allowed values, and their
round trip as IfcPropertyEnumeratedValue (the latter needs ifcopenshell)."""

import csv
import os
import tempfile
import unittest

import FreeCAD

import BimIfcPsetData

try:
    import ifcopenshell

    _HAS_IFCOPENSHELL = True
except ImportError:
    _HAS_IFCOPENSHELL = False

PRESETS = os.path.join(FreeCAD.getResourceDir(), "Mod", "BIM", "Presets")


def _read(name):
    with open(os.path.join(PRESETS, name), "r") as f:
        return [row for row in csv.reader(f, delimiter=";") if row]


class TestBimPsetEnumerations(unittest.TestCase):
    def test_read_missing_file(self):
        self.assertEqual(BimIfcPsetData.readPsetEnumerations("/nonexistent/file.csv"), {})
        self.assertEqual(BimIfcPsetData.readPsetEnumerationData("/nonexistent/file.csv"), {})

    def test_read_enumerations(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "enums.csv")
            with open(path, "w") as f:
                f.write("Pset_A;Status;PEnum_ElementStatus;NEW;EXISTING\n")
                f.write("Pset_A;NoValues;PEnum_None\n")
                f.write("Pset_B;Kind;PEnum_Kind;X;Y;Z\n")
            values = BimIfcPsetData.readPsetEnumerations(path)
            data = BimIfcPsetData.readPsetEnumerationData(path)
        self.assertEqual(values[("Pset_A", "Status")], ["NEW", "EXISTING"])
        self.assertEqual(values[("Pset_B", "Kind")], ["X", "Y", "Z"])
        self.assertEqual(data[("Pset_B", "Kind")], ("PEnum_Kind", ["X", "Y", "Z"]))
        self.assertNotIn(("Pset_A", "NoValues"), values)  # a line without values is ignored

    def test_shipped_file_is_consistent_with_definitions(self):
        """every enumerated property must exist in the definitions as an IfcLabel"""

        definitions = {}
        for row in _read("pset_definitions.csv"):
            definitions[row[0]] = dict(zip(row[1::2], row[2::2]))
        enums = _read("pset_enumerations.csv")
        self.assertTrue(enums)
        keys = [(row[0], row[1]) for row in enums]
        self.assertEqual(len(keys), len(set(keys)), "duplicate enumerated property")
        for pset, prop in keys:
            self.assertIn(pset, definitions)
            self.assertEqual(definitions[pset].get(prop), "IfcLabel", f"{pset}.{prop}")
        for row in enums:
            self.assertGreater(len(row), 3)
            self.assertTrue(row[2].startswith("PEnum_"), row[:3])
            self.assertTrue(all(v and v == v.strip() for v in row[3:]), row[:2])

    def test_shipped_enumerations_are_consistent(self):
        """an enumeration name always stands for the same list of values"""

        lists = {}
        for row in _read("pset_enumerations.csv"):
            self.assertEqual(lists.setdefault(row[2], row[3:]), row[3:], row[2])

    def test_shipped_file_is_sorted(self):
        """the generator sorts its output, keeping regenerated diffs small"""

        with open(os.path.join(PRESETS, "pset_enumerations.csv"), "r") as f:
            lines = f.read().splitlines()
        self.assertEqual(lines, sorted(lines))

    def test_known_enumeration(self):
        data = BimIfcPsetData.readPsetEnumerationData(
            os.path.join(PRESETS, "pset_enumerations.csv")
        )
        name, values = data[("Pset_ConcreteElementGeneral", "AssemblyPlace")]
        self.assertEqual(name, "PEnum_AssemblyPlace")
        self.assertIn("FACTORY", values)
        self.assertEqual(data[("Pset_WallCommon", "Status")][0], "PEnum_ElementStatus")


@unittest.skipUnless(_HAS_IFCOPENSHELL, "ifcopenshell not available")
class TestBimPsetEnumerationsIfc(unittest.TestCase):
    def setUp(self):
        from importers import exportIFCHelper

        self.ifcfile = ifcopenshell.file(schema="IFC4")
        self.ifcbin = exportIFCHelper.recycler(self.ifcfile, template=False)

    def test_get_enumeration(self):
        get = self.ifcbin.getEnumeration
        self.assertEqual(
            get("Pset_WallCommon", "Status", "IfcLabel", "NEW")[0], "PEnum_ElementStatus"
        )
        self.assertIsNone(get("Pset_WallCommon", "Status", "IfcLabel", "not in the list"))
        self.assertIsNone(get("Pset_WallCommon", "Status", "IfcText", "NEW"))
        self.assertIsNone(get("Pset_WallCommon", "Reference", "IfcLabel", "NEW"))
        self.assertIsNone(get("Custom pset", "Status", "IfcLabel", "NEW"))

    def test_export_enumerated_value(self):
        name, values = self.ifcbin.getEnumeration("Pset_WallCommon", "Status", "IfcLabel", "NEW")
        p1 = self.ifcbin.createIfcPropertyEnumeratedValue("Status", name, values, "NEW")
        p2 = self.ifcbin.createIfcPropertyEnumeratedValue("Status", name, values, "DEMOLISH")
        self.assertTrue(p1.is_a("IfcPropertyEnumeratedValue"))
        self.assertEqual([v.wrappedValue for v in p1.EnumerationValues], ["NEW"])
        self.assertEqual([v.wrappedValue for v in p2.EnumerationValues], ["DEMOLISH"])
        # the enumeration is shared and holds all the allowed values
        self.assertEqual(p1.EnumerationReference.id(), p2.EnumerationReference.id())
        self.assertEqual(p1.EnumerationReference.Name, "PEnum_ElementStatus")
        self.assertEqual(
            [v.wrappedValue for v in p1.EnumerationReference.EnumerationValues], values
        )

    def test_import_enumerated_value(self):
        from importers import importIFCHelper

        name, values = self.ifcbin.getEnumeration("Pset_WallCommon", "Status", "IfcLabel", "NEW")
        single = self.ifcbin.createIfcPropertyEnumeratedValue("Status", name, values, "NEW")
        several = self.ifcfile.createIfcPropertyEnumeratedValue(
            "Several",
            None,
            [self.ifcfile.create_entity("IfcLabel", v) for v in ("NEW", "EXISTING")],
            single.EnumerationReference,
        )
        pset = self.ifcfile.createIfcPropertySet(
            ifcopenshell.guid.new(), None, "Pset_WallCommon", None, [single, several]
        )
        result = importIFCHelper.getIfcProperties(
            self.ifcfile, 0, {pset.id(): [single.id(), several.id()]}, {}
        )
        self.assertEqual(result, {"Status;;Pset_WallCommon": "IfcLabel;;NEW"})
