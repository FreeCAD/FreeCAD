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

"""The cosmetic thread of a hole is shown after the file is reopened (issue #34858)."""

import os
import tempfile
import unittest

import FreeCAD as App
import FreeCADGui as Gui
import TestSketcherApp
from pivy import coin


class TestHoleThreadTextureGui(unittest.TestCase):
    def setUp(self):
        self.tmpdir = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmpdir.cleanup)
        self.path = os.path.join(self.tmpdir.name, "HoleThreadTexture.FCStd")
        self.doc = App.newDocument("PartDesignTestHoleThreadTextureGui")
        body = self.doc.addObject("PartDesign::Body", "Body")
        box = body.newObject("PartDesign::AdditiveBox", "Box")
        box.Length = box.Width = box.Height = 20
        sketch = body.newObject("Sketcher::SketchObject", "SketchHole")
        sketch.AttachmentSupport = (self.doc.getObject("XY_Plane"), [""])
        sketch.MapMode = "FlatFace"
        sketch.AttachmentOffset = App.Placement(App.Vector(0, 0, 20), App.Rotation())
        TestSketcherApp.CreateCircleSketch(sketch, (6, 10), 1)
        TestSketcherApp.CreateCircleSketch(sketch, (14, 10), 1)
        self.doc.recompute()
        hole = body.newObject("PartDesign::Hole", "Hole")
        hole.Profile = sketch
        hole.ThreadType = "ISOMetricProfile"
        hole.ThreadSize = "M6x1.0"
        hole.Threaded = True
        hole.CosmeticThread = True
        hole.Depth = 10
        self.doc.recompute()
        Gui.updateGui()

    def tearDown(self):
        App.closeDocument(self.doc.Name)
        Gui.updateGui()

    def reopen(self):
        self.doc.saveAs(self.path)
        App.closeDocument(self.doc.Name)
        Gui.updateGui()
        self.doc = App.openDocument(self.path)
        Gui.updateGui()

    def threadPoints(self):
        search = coin.SoSearchAction()
        search.setType(coin.SoTexture2.getClassTypeId())
        search.setInterest(coin.SoSearchAction.ALL)
        search.apply(self.doc.getObject("Body").ViewObject.RootNode)
        overlays = []
        for i in range(search.getPaths().getLength()):
            separator = search.getPaths().get(i).getNodeFromTail(1)
            for k in range(separator.getNumChildren()):
                child = separator.getChild(k)
                if child.isOfType(coin.SoCoordinate3.getClassTypeId()):
                    overlays.append(child.point.getNum())
        return overlays

    def testTextureIsShownAfterReopen(self):
        before = self.threadPoints()
        self.assertEqual(len(before), 1)
        self.assertGreater(before[0], 0)
        self.reopen()
        self.assertEqual(self.threadPoints(), before)
        self.assertNotIn("Touched", self.doc.getObject("Hole").State)

    def testModeledThreadHasNoTextureAfterReopen(self):
        hole = self.doc.getObject("Hole")
        hole.ModelThread = True
        self.doc.recompute()
        Gui.updateGui()
        self.assertEqual(self.threadPoints(), [])
        self.reopen()
        self.assertEqual(self.threadPoints(), [])

    def testHiddenBodyShowsTextureAfterReopen(self):
        before = self.threadPoints()
        self.doc.getObject("Body").ViewObject.Visibility = False
        self.reopen()
        self.assertEqual(self.threadPoints(), [])
        self.doc.getObject("Body").ViewObject.Visibility = True
        Gui.updateGui()
        self.assertEqual(self.threadPoints(), before)
