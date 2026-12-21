# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 Billy Huddleston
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


import FreeCAD
import Path
from typing import Optional, Mapping
from ...shape import ToolBitShapeFaceMill
from ..mixins import RotaryToolBitMixin, CuttingToolMixin
from .base import ToolBit


class ToolBitFaceMill(ToolBit, CuttingToolMixin, RotaryToolBitMixin):
    SHAPE_CLASS = ToolBitShapeFaceMill

    def __init__(
        self, shape: ToolBitShapeFaceMill, id: str | None = None, attrs: Optional[Mapping] = None
    ):
        Path.Log.track(f"ToolBitFaceMill __init__ called with shape: {shape}, id: {id}")
        super().__init__(shape, id=id, attrs=attrs)
        self._init_cutting_properties(self.obj)

    @property
    def summary(self) -> str:
        diameter = self.get_property_str("Diameter", "?", precision=3)
        taper_angle = self.get_property_str("TaperAngle", "?", precision=1)
        flutes = self.get_property("Flutes")
        # a sharp corner goes unnamed
        if self.get_property("CornerRadius").Value == 0:
            return FreeCAD.Qt.translate(
                "CAM", "{diameter} face mill, {taper_angle} taper, {flutes} inserts"
            ).format(diameter=diameter, taper_angle=taper_angle, flutes=flutes)
        corner_radius = self.get_property_str("CornerRadius", "?", precision=3)
        return FreeCAD.Qt.translate(
            "CAM",
            "{diameter} face mill, {taper_angle} taper, {flutes} inserts, {corner_radius} corner radius",
        ).format(
            diameter=diameter, taper_angle=taper_angle, flutes=flutes, corner_radius=corner_radius
        )
