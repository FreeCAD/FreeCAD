# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2013 Yorik van Havre <yorik@uncreated.net>              *
# *   Copyright (c) 2019 Eliud Cabrera Castillo <e.cabrera-castillo@tum.de> *
# *   Copyright (c) 2025 FreeCAD Project Association                        *
# *                                                                         *
# *   This file is part of the FreeCAD CAx development system.              *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful,            *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with FreeCAD; if not, write to the Free Software        *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

"""Unit tests for the Draft Workbench, Coin (Pivy) tests."""

## @package test_pivy
# \ingroup drafttests
# \brief Unit tests for the Draft Workbench, Coin (Pivy) tests.

## \addtogroup drafttests
# @{

import FreeCAD as App
import FreeCADGui as Gui
from drafttests import auxiliary as aux
from drafttests import test_base
from draftutils.messages import _msg


class DraftPivy(test_base.DraftTestCaseDoc):
    """Test for the presence of Pivy and that it works with Coin3D."""

    def test_pivy_import(self):
        """Import Coin (Pivy)."""
        module = "pivy.coin"
        imported = aux.import_test(module)
        self.assertTrue(imported, "Problem importing '{}'".format(module))

    def test_pivy_draw(self):
        """Use Coin (pivy.coin) to draw a cube on the active view."""
        import pivy.coin as coin

        cube = coin.SoCube()
        _msg("  Draw cube")
        Gui.getDocument(self.doc).ActiveView.getSceneGraph().addChild(cube)
        _msg("  Adding cube to the active view scene")
        self.assertTrue(cube, "Pivy is not working properly.")

    def test_grid_transparency_updates_existing_tracker(self):
        """The grid fades as transparency rises, preserving line contrast."""
        from draftguitools import gui_trackers

        prefs = App.ParamGet("User parameter:BaseApp/Preferences/Mod/Draft")
        key = "gridTransparency"
        if key in prefs.GetInts():
            self.addCleanup(prefs.SetInt, key, prefs.GetInt(key))
        else:
            self.addCleanup(prefs.RemInt, key)
        prefs.SetInt(key, 0)

        grid = gui_trackers.gridTracker(self.doc.Name)
        try:
            Gui.updateGui()
            self.assertAlmostEqual(grid.mat1.transparency[0], 0.8)
            self.assertAlmostEqual(grid.mat2.transparency[0], 0.2)

            prefs.SetInt(key, 50)
            grid.reset()
            self.assertAlmostEqual(grid.mat1.transparency[0], 0.9)
            self.assertAlmostEqual(grid.mat2.transparency[0], 0.6)
            self.assertAlmostEqual(grid._human_material.transparency[0], 0.65)
            axis_and_label_materials = (grid._text_material, *grid._axis_materials)
            for material in axis_and_label_materials:
                self.assertAlmostEqual(material.transparency[0], 0.5)

            for percent in (95, 99, 100):
                with self.subTest(percent=percent):
                    prefs.SetInt(key, percent)
                    grid.reset()
                    self.assertAlmostEqual(grid.mat1.transparency[0], 0.99)
                    self.assertAlmostEqual(grid.mat2.transparency[0], 0.96)
                    self.assertAlmostEqual(grid._human_material.transparency[0], 0.965)
                    for material in axis_and_label_materials:
                        self.assertAlmostEqual(material.transparency[0], 0.95)
        finally:
            grid.finalize()
            Gui.updateGui()


## @}
