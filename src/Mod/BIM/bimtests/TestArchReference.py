# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Furgo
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

import os
import tempfile

import Arch
import FreeCAD
from bimtests import TestArchBase


class TestArchReference(TestArchBase.TestArchBase):

    def test_makeReference(self):
        """Test the makeReference function."""
        operation = "Testing makeReference..."
        self.printTestMessage(operation)

        obj = Arch.makeReference()
        self.assertIsNotNone(obj, "makeReference failed to create an object")
        self.assertEqual(obj.Label, "External Reference", "Incorrect default label for Reference")

    def test_reference_mode_lightweight_to_normal_and_transient(self):
        """Test switching ReferenceMode from Lightweight back to Normal/Transient (#26091)."""
        with tempfile.TemporaryDirectory() as tmpdir:
            src_path = os.path.join(tmpdir, "box_source.FCStd")
            src_doc = FreeCAD.newDocument("BoxSource")
            try:
                src_doc.addObject("Part::Box", "Box")
                src_doc.recompute()
                src_doc.saveAs(src_path)
            finally:
                FreeCAD.closeDocument(src_doc.Name)
                FreeCAD.setActiveDocument(self.document.Name)

            ref = Arch.makeReference(src_path)
            self.document.recompute()
            self.assertEqual(len(ref.Shape.Solids), 1)

            ref.ReferenceMode = "Lightweight"
            self.document.recompute()
            self.assertTrue(ref.Shape.isNull())

            ref.ReferenceMode = "Normal"
            self.document.recompute()
            self.assertEqual(len(ref.Shape.Solids), 1)

            ref.ReferenceMode = "Lightweight"
            self.document.recompute()
            self.assertTrue(ref.Shape.isNull())

            ref.ReferenceMode = "Transient"
            self.document.recompute()
            self.assertEqual(len(ref.Shape.Solids), 1)
