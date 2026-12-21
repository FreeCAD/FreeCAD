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
import Part
from bimtests import TestArchBase


class TestArchReference(TestArchBase.TestArchBase):

    def test_makeReference(self):
        """Test the makeReference function."""
        operation = "Testing makeReference..."
        self.printTestMessage(operation)

        obj = Arch.makeReference()
        self.assertIsNotNone(obj, "makeReference failed to create an object")
        self.assertEqual(obj.Label, "External Reference", "Incorrect default label for Reference")

    def test_reference_whole_object_excludes_body_children(self):
        """Test that whole-object mode does not duplicate PartDesign::Body children (#27170)."""
        with tempfile.TemporaryDirectory() as tmpdir:
            src_path = os.path.join(tmpdir, "body_source.FCStd")
            src_doc = FreeCAD.newDocument("BodySource")
            try:
                body = src_doc.addObject("PartDesign::Body", "Body")
                sketch = body.newObject("Sketcher::SketchObject", "Sketch")
                sketch.addGeometry(
                    Part.LineSegment(FreeCAD.Vector(0, 0, 0), FreeCAD.Vector(10, 0, 0)), False
                )
                sketch.addGeometry(
                    Part.LineSegment(FreeCAD.Vector(10, 0, 0), FreeCAD.Vector(10, 10, 0)), False
                )
                sketch.addGeometry(
                    Part.LineSegment(FreeCAD.Vector(10, 10, 0), FreeCAD.Vector(0, 10, 0)), False
                )
                sketch.addGeometry(
                    Part.LineSegment(FreeCAD.Vector(0, 10, 0), FreeCAD.Vector(0, 0, 0)), False
                )
                pad = body.newObject("PartDesign::Pad", "Pad")
                pad.Profile = (sketch, [""])
                pad.Length = 10.0
                src_doc.recompute()
                src_doc.saveAs(src_path)
            finally:
                FreeCAD.closeDocument(src_doc.Name)
                FreeCAD.setActiveDocument(self.document.Name)

            ref = Arch.makeReference(src_path)
            self.document.recompute()

            self.assertEqual(len(ref.Shape.Solids), 1)
            self.assertEqual(len(ref.Shape.Faces), 6)
