# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 baidakovil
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


"""
Unit tests for WebGL export functionality. Gui tests are in `TestWebGLExportGui.py`.
"""

import json
import os
import tempfile
import unittest
from unittest.mock import patch, mock_open

import FreeCAD as App
import Draft
import Mesh
import Part
from BIM.importers import importWebGL
from .TestArchBase import TestArchBase


class TestWebGLExport(TestArchBase):

    def setUp(self):
        """Using TestArchBase setUp to initialize the document for convenience,
        but also create a temporary directory for tests."""
        super().setUp()
        self.test_dir = tempfile.mkdtemp()
        self.test_template_content = """
        <!DOCTYPE html>
        <html>
        <head><title>$pagetitle</title></head>
        <body>WebGL Content: $data</body>
        </html>
        """

    def tearDown(self):
        import shutil

        shutil.rmtree(self.test_dir, ignore_errors=True)
        super().tearDown()

    def test_actual_default_template_readable_and_valid(self):
        """Test that the actual default template can be read and contains
        required placeholders"""
        operation = "Testing actual default template reading and validation"
        self.printTestMessage(operation)
        # Test with real configuration - no mocks
        with patch(
            "BIM.importers.importWebGL.params.get_param", return_value=False
        ):  # Disable custom template
            result = importWebGL.getHTMLTemplate()

            if result is not None:  # Only test if template exists
                self.assertIsInstance(result, str)

                # Check for basic HTML structure
                self.assertIn("<html", result.lower())
                self.assertIn("$pagetitle", result.lower())
                self.assertIn("$data", result.lower())

    def test_custom_template_with_real_file(self):
        """Test custom template functionality with real temporary file"""
        operation = "Testing custom template with real file"
        self.printTestMessage(operation)
        # Create real temporary template file
        custom_path = os.path.join(self.test_dir, "custom_template.html")
        with open(custom_path, "w", encoding="utf-8") as f:
            f.write(self.test_template_content)

        with patch("BIM.importers.importWebGL.params.get_param") as mock_params:
            mock_params.side_effect = lambda param, path=None: {
                "useCustomWebGLExportTemplate": True,
                "WebGLTemplateCustomPath": custom_path,
            }.get(param, False)

            result = importWebGL.getHTMLTemplate()
            self.assertIsNotNone(result)
            self.assertEqual(result.strip(), self.test_template_content.strip())

    def test_default_template_logic_when_custom_disabled(self):
        """Test code path when custom template is disabled"""
        operation = "Testing default template logic when custom is disabled"
        self.printTestMessage(operation)
        with patch("BIM.importers.importWebGL.params.get_param", return_value=False):
            with patch("os.path.isfile", return_value=True):
                with patch(
                    "builtins.open",
                    mock_open(read_data=self.test_template_content),
                ):
                    result = importWebGL.getHTMLTemplate()
                    self.assertIsNotNone(result)
                    if result is not None:
                        self.assertIn("WebGL Content", result)

    def test_custom_template_not_found_headless_mode(self):
        """Test behavior when custom template not found in headless mode"""
        operation = "Testing custom template not found in headless mode"
        self.printTestMessage(operation)
        with patch("BIM.importers.importWebGL.params.get_param") as mock_params:
            mock_params.side_effect = lambda param, path=None: {
                "useCustomWebGLExportTemplate": True,
                "WebGLTemplateCustomPath": "/nonexistent/template.html",
            }.get(param, False)

            with patch("BIM.importers.importWebGL.FreeCADGui", None):  # Simulate headless mode
                result = importWebGL.getHTMLTemplate()
                self.assertIsNone(result)

    def export_objects(self, objects):
        """Export without compression and return the data written for each object"""
        path = os.path.join(self.test_dir, "test.html")
        with (
            patch("BIM.importers.importWebGL.getHTMLTemplate", return_value="$data"),
            patch("BIM.importers.importWebGL.populate_camera"),
            patch("BIM.importers.importWebGL.disableCompression", True),
        ):
            self.assertTrue(importWebGL.export(objects, path))
        with open(path, encoding="utf-8") as file:
            return json.load(file)["objects"]

    def get_triangles(self, data, indices):
        triangles = []
        for index in indices:
            corners = data["facets"][3 * index : 3 * index + 3]
            self.assertEqual(len(corners), 3, "Facet index out of range")
            triangles.append(
                [App.Vector(*map(float, data["verts"][3 * i : 3 * i + 3])) for i in corners]
            )
        return triangles

    def assert_faces_exported(self, shape):
        """Check that each face gets its own triangles and is fully covered by them"""
        obj = self.document.addObject("Part::Feature", "Shape")
        obj.Shape = shape
        (data,) = self.export_objects([obj])
        self.assertEqual(len(data["facesToFacets"]), len(shape.Faces))
        exported = [index for indices in data["facesToFacets"] for index in indices]
        self.assertEqual(sorted(exported), list(range(len(data["facets"]) // 3)))
        for face, indices in zip(shape.Faces, data["facesToFacets"]):
            area = 0
            for a, b, c in self.get_triangles(data, indices):
                area += (b - a).cross(c - a).Length / 2
                for point in (a, b, c):
                    self.assertLess(face.distToShape(Part.Vertex(point))[0], 1e-4)
            self.assertAlmostEqual(area, face.Area, delta=1e-4 * face.Area)

    def test_export_box(self):
        self.printTestMessage("Testing export of a box")
        self.assert_faces_exported(Part.makeBox(10, 20, 30))

    def test_export_cut_of_rotated_boxes(self):
        self.printTestMessage("Testing export of a cut of rotated boxes")
        box = Part.makeBox(10, 20, 30)
        tool = Part.makeBox(5, 5, 40, App.Vector(3, 4, -5))
        for angle in range(15, 360, 30):
            rotation = App.Rotation(App.Vector(1, 2, 3), angle)
            matrix = App.Placement(App.Vector(100, 30, 7), rotation).toMatrix()
            self.assert_faces_exported(box.transformed(matrix).cut(tool.transformed(matrix)))

    def test_export_boxes_touching_at_edge(self):
        self.printTestMessage("Testing export of boxes that touch at an edge")
        box = Part.makeBox(10, 10, 10)
        other = Part.makeBox(10, 10, 10, App.Vector(10, 10, 0))
        self.assert_faces_exported(Part.makeCompound([box, other]))

    def test_export_solids_sharing_face(self):
        self.printTestMessage("Testing export of solids that share a face")
        box = Part.makeBox(10, 10, 10)
        other = Part.makeBox(10, 10, 10, App.Vector(10, 0, 0))
        shape = box.generalFuse([other])[0]
        self.assertEqual(len(shape.Faces), 11)
        self.assert_faces_exported(shape)

    def test_export_same_shape_twice(self):
        self.printTestMessage("Testing export of a compound with the same shape twice")
        box = Part.makeBox(10, 10, 10)
        other = Part.makeBox(5, 5, 5, App.Vector(20, 0, 0))
        self.assert_faces_exported(Part.makeCompound([box, box, other]))

    def test_export_single_face(self):
        self.printTestMessage("Testing export of a single face")
        obj = self.document.addObject("Part::Feature", "Face")
        obj.Shape = Part.makePlane(10, 20)
        (data,) = self.export_objects([obj])
        self.assertEqual(data["facesToFacets"], [])
        self.assertEqual(len(data["facets"]), 6)
        self.assertEqual(len(data["verts"]), 12)

    def test_export_mesh(self):
        self.printTestMessage("Testing export of a mesh")
        obj = self.document.addObject("Mesh::Feature", "Mesh")
        obj.Mesh = Mesh.createBox(10, 20, 30)
        (data,) = self.export_objects([obj])
        self.assertEqual(data["facesToFacets"], [])
        self.assertEqual(len(data["facets"]), 3 * obj.Mesh.CountFacets)
        self.assertEqual(len(data["verts"]), 3 * obj.Mesh.CountPoints)

    def test_export_skips_objects_without_geometry(self):
        self.printTestMessage("Testing export of an object without geometry")
        box = self.document.addObject("Part::Box", "Box")
        text = Draft.make_text(["Text"])
        self.document.recompute()
        for objects in ([box, text], [text, box]):
            self.assertEqual([data["name"] for data in self.export_objects(objects)], ["Box"])


if __name__ == "__main__":
    # Allow running tests directly
    unittest.main(verbosity=2)
