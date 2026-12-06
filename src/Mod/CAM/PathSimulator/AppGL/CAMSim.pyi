# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

from typing import Any

from Base.BaseClass import BaseClass
from Base.Placement import Placement
from Base.Rotation import Rotation
from Base.Vector import Vector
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

    def BeginSimulation(self, stock: TopoShape, resolution: float, detail: float = 0) -> None:
        """
        Start a simulation process on a box shape stock with given resolution (quality 1 to 10).
        detail: the rays' spacing near the model, mm; 0 for automatic, below 0 for none.
        """

    def ResetSimulation(self, document: Document, /) -> None:
        """
        Clear the simulation and all gcode commands
        """

    def AddTool(
        self,
        shape: list[float],
        toolnumber: int,
        diameter: float,
        resolution: float,
        name: str = "",
    ) -> Any:
        """
        Set the shape of the tool to be used for simulation: its outline as a flat list of radius,
        height pairs. name is shown while the tool is in the spindle.
        """

    def SetUnits(self, units: str, /) -> None:
        """
        Set the units lengths and feeds are shown in, the post's: "metric" (mm, mm/min),
        "imperial" (in, in/min), or "" for the user's unit schema.
        """

    def PlannedRays(self) -> tuple[float, float, int] | None:
        """
        The dexel stock's ray spacing and its closest near the model, mm, and how many times
        the closer rays halved less than asked to keep within memory; None until the stock is
        set up.
        """

    def SetBaseShape(self, shape: TopoShape, resolution: float) -> None:
        """
        Set the shape of the base object of the job
        """

    def AddCommand(self, command: Command, listed: bool = True, /) -> Any:
        """
        Add a path command to the simulation. With listed False it is left out of the program
        window, as the simulator's own lines the post never writes.
        """

    def BeginOperation(self, name: str, next: int = 0, roughing: bool = False, /) -> None:
        """
        Start the named operation; commands added after this belong to it. next is the next tool
        number, 0 for none. A roughing operation gets no closer rays near the model.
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
        program: Placement = ...,
        /,
    ) -> None:
        """
        Set the work plane frame of the commands added after this call, with the optional table
        pose, index rate in degrees per second, axis angles in SetRotaryAxes order, and the frame
        as the program writes it, measured from the Job's zero (the readouts show positions so).
        """
