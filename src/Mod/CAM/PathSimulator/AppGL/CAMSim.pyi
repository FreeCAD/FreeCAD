# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

from typing import Any

from Base.BaseClass import BaseClass
from Base.Placement import Placement
from Base.Rotation import Rotation
from Base.Metadata import export, no_args

from Gui import Document
from Part.App.TopoShape import TopoShape
from CAM.App.Command import Command

@export(
    Include="Mod/CAM/PathSimulator/AppGL/CAMSim.h",
    FatherInclude="Base/BaseClassPy.h",
    Namespace="CAMSimulator",
    Constructor=True,
    Delete=True,
)
class CAMSim(BaseClass):
    """
    FreeCAD python wrapper of CAMSimulator

          CAMSimulator.CAMSim():

          Create a path simulator object

    Author: Shai Seger (shaise_at_g-mail)
    License: LGPL-2.1-or-later
    """

    def BeginSimulation(self, stock: TopoShape, resolution: float) -> None:
        """
        Start a simulation process on a box shape stock with given resolution
        """

    def ResetSimulation(self, document: Document, /) -> None:
        """
        Clear the simulation and all gcode commands
        """

    def AddTool(self, shape: TopoShape, toolnumber: int, diameter: float, resolution: float) -> Any:
        """
        Set the shape of the tool to be used for simulation
        """

    def SetBaseShape(self, shape: TopoShape, resolution: float) -> None:
        """
        Set the shape of the base object of the job
        """

    def AddCommand(self, command: Command, /) -> Any:
        """
        Add a path command to the simulation.
        """

    def BeginOperation(self, name: str, /) -> None:
        """
        Start the named operation; commands added after this belong to it.
        """

    def SetRotaryAxes(self, axes: list, /) -> None:
        """
        Set the machine's rotary axes, first applied first, as (name, direction, rate in degrees
        per second, sequence, head) tuples.
        """

    def SetWorkZero(self, zero: Placement, /) -> None:
        """
        Set the Job's zero, the frame the program is measured from, in stock and path
        coordinates; the work coordinates are drawn there. A reset puts it back on the origin.
        """

    def SetFrame(
        self,
        placement: Placement,
        pose: Rotation = ...,
        indexRate: float = ...,
        angles: list = ...,
        /,
    ) -> None:
        """
        Set the work plane frame of the commands added after this call, with the optional table
        pose, index rate in degrees per second, and axis angles in SetRotaryAxes order.
        """
