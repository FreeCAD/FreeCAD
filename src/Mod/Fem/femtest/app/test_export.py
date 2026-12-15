# SPDX-License-Identifier: LGPL-2.1-or-later

################################################################################
#                                                                              #
#   This file is part of the FreeCAD CAx development system.                   #
#                                                                              #
#   This program is free software; you can redistribute it and/or modify       #
#   it under the terms of the GNU Lesser General Public License (LGPL) as      #
#   published by the Free Software Foundation; either version 2.1 of the       #
#   License, or (at your option) any later version.                            #
#                                                                              #
################################################################################

"""Tests for exporting FEM meshes to other formats."""

import os
import tempfile
import unittest
from xml.etree import ElementTree as ET

import FreeCAD
import Fem

from feminout import writeFenicsXDMF


class TestExportXDMF(unittest.TestCase):
    """Export a mesh with a group of nodes to the Fenics XDMF format."""

    def setUp(self):
        self.document = FreeCAD.newDocument(self.__class__.__name__)
        self.mesh_obj = self.document.addObject("Fem::FemMeshObject", "Mesh")

        mesh = Fem.FemMesh()
        points = [
            (0, 0, 0),
            (1, 0, 0),
            (1, 1, 0),
            (0, 1, 0),
            (0, 0, 1),
            (1, 0, 1),
            (1, 1, 1),
            (0, 1, 1),
        ]
        for index, (x, y, z) in enumerate(points, 1):
            mesh.addNode(x, y, z, index)
        for first, second in [
            (1, 2),
            (2, 3),
            (3, 4),
            (4, 1),
            (5, 6),
            (6, 7),
            (7, 8),
            (8, 5),
            (1, 5),
            (2, 6),
            (3, 7),
            (4, 8),
        ]:
            mesh.addEdge(first, second)
        for face in [
            (1, 2, 3, 4),
            (5, 6, 7, 8),
            (1, 2, 6, 5),
            (2, 3, 7, 6),
            (3, 4, 8, 7),
            (4, 1, 5, 8),
        ]:
            mesh.addFace(list(face))
        for tetra in [(1, 2, 3, 6), (1, 3, 4, 8), (1, 6, 5, 8), (1, 3, 8, 6), (1, 5, 6, 8)]:
            mesh.addVolume(list(tetra))

        self.group = mesh.addGroup("VertexGroup", "Node")
        mesh.addGroupElements(self.group, [1, 7])

        self.mesh_obj.FemMesh = mesh
        self.document.recompute()

        self.directory = tempfile.mkdtemp(prefix="FemExportXDMF")
        self.filename = os.path.join(self.directory, "mesh.xdmf")

    def tearDown(self):
        FreeCAD.closeDocument(self.document.Name)
        if os.path.isfile(self.filename):
            os.remove(self.filename)
        os.rmdir(self.directory)

    def test_export_mesh_with_node_group(self):
        """A group of nodes is written as its own grid."""
        writeFenicsXDMF.write_fenics_mesh_xdmf(
            self.mesh_obj, self.filename, {self.group: (1, 0)}
        )

        domain = ET.parse(self.filename).getroot().find("Domain")
        grids = {grid.get("Name"): grid for grid in domain.findall("Grid")}
        self.assertIn("base_mesh", grids)
        self.assertIn("VertexGroup_mesh", grids)

        topology = grids["VertexGroup_mesh"].find("Topology")
        self.assertEqual(topology.get("TopologyType"), "Polyvertex")
        self.assertEqual(topology.get("NumberOfElements"), "8")

        attribute = grids["VertexGroup_mesh"].find("Attribute")
        self.assertEqual(attribute.get("Name"), "VertexGroup")
        marks = attribute.find("DataItem").text.split()
        self.assertEqual([int(mark) for mark in marks], [1, 0, 0, 0, 0, 0, 1, 0])
