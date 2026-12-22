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
Unit tests for Gui WebGL export functionality. Tests both the template handling and
the main export function. Non-gui tests are in `TestWebGLExport.py`.
"""

import json
import os
import tempfile
import unittest
from unittest.mock import patch, MagicMock, mock_open

import Arch
import FreeCAD as App
import Part
from BIM.importers import importWebGL
from .TestArchBase import TestArchBase


class TestWebGLExportGui(TestArchBase):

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

    @patch("BIM.importers.importWebGL.FreeCADGui")
    def test_custom_template_not_found_gui_user_accepts_fallback(self, mock_gui):
        """Test GUI dialog when custom template not found -
        user accepts fallback"""
        operation = "Testing GUI custom template not found - user accepts fallback"
        self.printTestMessage(operation)
        from PySide import QtWidgets

        mock_gui.getMainWindow.return_value = MagicMock()

        with patch("BIM.importers.importWebGL.params.get_param") as mock_params:
            mock_params.side_effect = lambda param, path=None: {
                "useCustomWebGLExportTemplate": True,
                "WebGLTemplateCustomPath": "/nonexistent/template.html",
            }.get(param, False)

            with patch(
                "PySide.QtWidgets.QMessageBox.question",
                return_value=QtWidgets.QMessageBox.Yes,
            ):
                with patch("os.path.isfile", return_value=True):
                    with patch(
                        "builtins.open",
                        mock_open(read_data=self.test_template_content),
                    ):
                        result = importWebGL.getHTMLTemplate()
                        self.assertIsNotNone(result)

    @patch("BIM.importers.importWebGL.FreeCADGui")
    def test_custom_template_not_found_gui_user_rejects_fallback(self, mock_gui):
        """Test GUI dialog when custom template not found -
        user rejects fallback"""
        operation = "Testing GUI custom template not found - user rejects fallback"
        self.printTestMessage(operation)
        from PySide import QtWidgets

        mock_gui.getMainWindow.return_value = MagicMock()

        with patch("BIM.importers.importWebGL.params.get_param") as mock_params:
            mock_params.side_effect = lambda param, path=None: {
                "useCustomWebGLExportTemplate": True,
                "WebGLTemplateCustomPath": "/nonexistent/template.html",
            }.get(param, False)

            with patch(
                "PySide.QtWidgets.QMessageBox.question",
                return_value=QtWidgets.QMessageBox.No,
            ):
                result = importWebGL.getHTMLTemplate()
                self.assertIsNone(result)

    def test_export_returns_false_when_no_template(self):
        """Test that export function returns False when
        no template is available"""
        operation = "Testing export returns False when no template available"
        self.printTestMessage(operation)
        with patch("BIM.importers.importWebGL.getHTMLTemplate", return_value=None):
            with patch("BIM.importers.importWebGL.FreeCADGui") as mock_gui:
                # Mock the GUI components that might be accessed
                mock_active_doc = MagicMock()
                mock_active_doc.ActiveView = MagicMock()
                mock_gui.ActiveDocument = mock_active_doc

                result = importWebGL.export([], os.path.join(self.test_dir, "test.html"))
                self.assertFalse(result)

    def test_export_returns_true_when_template_available(self):
        """Test that export function returns True when template is available"""
        operation = "Testing export returns True when template available"
        self.printTestMessage(operation)
        mock_template = """<html><body>
            $pagetitle $version $data $threejs_version
            </body></html>"""

        with patch(
            "BIM.importers.importWebGL.getHTMLTemplate",
            return_value=mock_template,
        ):
            with patch("BIM.importers.importWebGL.FreeCAD.ActiveDocument") as mock_doc:
                mock_doc.Label = "Test Document"
                with patch("BIM.importers.importWebGL.FreeCADGui") as mock_gui:
                    # Mock the GUI components that might be accessed
                    mock_active_doc = MagicMock()
                    mock_active_doc.ActiveView = MagicMock()
                    mock_gui.ActiveDocument = mock_active_doc

                    # Mock the functions that populate data to return JSON-serializable values
                    with patch("BIM.importers.importWebGL.populate_camera") as mock_populate_camera:
                        with patch(
                            "BIM.importers.importWebGL.Draft.get_group_contents",
                            return_value=[],
                        ):
                            mock_populate_camera.return_value = None  # Modifies data dict in place

                            result = importWebGL.export(
                                [], os.path.join(self.test_dir, "test.html")
                            )
                            self.assertTrue(result)

    def make_colored_boxes(self):
        """Create two boxes that touch at an edge, with red top faces and blue other faces"""
        obj = self.document.addObject("Part::Feature", "Boxes")
        obj.Shape = Part.makeCompound(
            [Part.makeBox(10, 10, 10), Part.makeBox(10, 10, 10, App.Vector(10, 10, 0))]
        )
        red, blue = (1.0, 0.0, 0.0), (0.0, 0.0, 1.0)
        obj.ViewObject.DiffuseColor = [
            red if face.CenterOfMass.z > 9 else blue for face in obj.Shape.Faces
        ]
        return obj

    def export_objects(self, objects):
        """Export without compression and return the data written for each object"""
        path = os.path.join(self.test_dir, "test.html")
        with (
            patch("BIM.importers.importWebGL.getHTMLTemplate", return_value="$data"),
            patch("BIM.importers.importWebGL.disableCompression", True),
        ):
            self.assertTrue(importWebGL.export(objects, path))
        with open(path, encoding="utf-8") as file:
            return json.load(file)["objects"]

    def test_export_face_colors(self):
        """Test that each face is exported with its own color"""
        self.printTestMessage("Testing export of face colors")
        (data,) = self.export_objects([self.make_colored_boxes()])
        self.assertEqual(data["faceColors"].count("#ff0000"), 2)
        self.assertEqual(len(data["facesToFacets"]), 12)
        for color, indices in zip(data["faceColors"], data["facesToFacets"]):
            points = [i for index in indices for i in data["facets"][3 * index : 3 * index + 3]]
            self.assertEqual(len(points), 6)
            on_top = all(float(data["verts"][3 * i + 2]) == 10 for i in points)
            self.assertEqual(color, "#ff0000" if on_top else "#0000ff")

    def test_export_link_color_override(self):
        """Test that the color of a link replaces the face colors of the linked object"""
        self.printTestMessage("Testing export of a link with its own color")
        link = self.document.addObject("App::Link", "Link")
        link.LinkedObject = self.make_colored_boxes()
        self.document.recompute()
        (data,) = self.export_objects([link])
        self.assertEqual(len(data["faceColors"]), 12)

        link.ViewObject.OverrideMaterial = True
        material = link.ViewObject.ShapeAppearance[0]
        material.DiffuseColor = (0.0, 1.0, 0.0)
        link.ViewObject.ShapeAppearance = (material,)
        (data,) = self.export_objects([link])
        self.assertEqual(data["color"], "#00ff00")
        self.assertEqual(data["faceColors"], [])

    def test_export_skips_links_without_geometry(self):
        """Test that links to a level and to an empty part do not block the export"""
        self.printTestMessage("Testing export of links without geometry")
        box = self.document.addObject("Part::Box", "Box")
        level_link = self.document.addObject("App::Link", "LevelLink")
        level_link.LinkedObject = Arch.makeFloor()
        part_link = self.document.addObject("App::Link", "PartLink")
        part_link.LinkedObject = self.document.addObject("App::Part", "Part")
        self.document.recompute()
        data = self.export_objects([level_link, part_link, box])
        self.assertEqual([obj["name"] for obj in data], ["Box"])


if __name__ == "__main__":
    # Allow running tests directly
    unittest.main(verbosity=2)
