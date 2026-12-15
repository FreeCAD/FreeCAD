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

import Arch
import FreeCAD
from bimtests import TestArchBase


class TestArchSchedule(TestArchBase.TestArchBase):

    def test_schedule_includes_merged_walls(self):
        """A wall merged into another wall is still part of the schedule."""
        wall1 = Arch.makeWall(None, length=4000, width=200, height=3000)
        wall2 = Arch.makeWall(None, length=2000, width=200, height=3000)
        wall2.Placement.Base = FreeCAD.Vector(4000, 0, 0)
        wall1.Additions = [wall2]
        self.document.recompute()

        schedule = Arch.makeSchedule()
        schedule.Operation = ["Wall length"]
        schedule.Value = ["Length"]
        schedule.Unit = ["m"]
        schedule.Objects = [""]
        schedule.Filter = [""]
        self.document.recompute()

        self.assertEqual(schedule.Proxy.data.get("B2"), "6.0")

    def test_makeSchedule(self):
        """Test the makeSchedule function."""
        operation = "Testing makeSchedule..."
        self.printTestMessage(operation)

        obj = Arch.makeSchedule()
        self.assertIsNotNone(obj, "makeSchedule failed to create an object")
        self.assertEqual(obj.Label, "Schedule", "Incorrect default label for Schedule")
