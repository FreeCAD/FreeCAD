# SPDX-License-Identifier: LGPL-2.1-or-later

from typing import Any

from Base.Metadata import export
from Base.Vector import Vector
from TechDraw.DrawViewPart import DrawViewPart


@export(
    Include="Mod/TechDraw/App/DrawAuxiliaryView.h",
    Namespace="TechDraw",
    FatherInclude="Mod/TechDraw/App/DrawViewPartPy.h",
)

class DrawAuxiliaryView(DrawViewPart):
    """
    Feature for creating and manipulating Technical Drawing broken views

    Author: WandererFan (wandererfan@gmail.com)
    License: LGPL-2.1-or-later
    """

    def getBaseView(self) -> Any:
        """baseView = getBaseView() - returns the DrawViewPart that is the base for this auxiliary view."""

    def getAutoPosition(self) -> Vector:
        """point = getAutoPosition() - returns a position on the page for the auxiliary view based on auxiliary and
        base view properties."""

    def getAlignedRotationDeg(self) -> Float:
        """numberInDegrees = getAlignedRotationDeg() - returns a rotation for the auxiliary view that will make the
           reference edge in the base view and auxiliary view parallel."""

    def autoPositionNow(self) -> None:
        """autoPositionNow() - applies a position from getAutoPosition() to the auxiliary view."""

    def isISOProjection(self) -> Boolean:
        """isISOProjection() - returns true if the auxiliary view is to be drawn according to ISO convention (first
           angle), false if the view is to be drawn using ANSI convention (third angle)."""

    def isISOArrow(self) -> Boolean:
        """isISOArrow() - returns true if the reference markings on the base view should be drawn according to ISO
        convention (single arrow), false if the markings are to be drawn using ANSI convention (2 arrrows, much like
        a section line)."""
