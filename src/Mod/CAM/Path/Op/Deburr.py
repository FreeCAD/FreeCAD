# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2018 sliptonic <shopinthewoods@gmail.com>               *
# *   Copyright (c) 2020-2021 Schildkroet                                   *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   This program is distributed in the hope that it will be useful,       *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with this program; if not, write to the Free Software   *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

import FreeCAD
import Path
import Path.Op.Base as PathOp
import Path.Op.EngraveBase as PathEngraveBase
import Path.Op.Util as PathOpUtil
import math

from PySide.QtCore import QT_TRANSLATE_NOOP

# lazily loaded modules
from lazy_loader.lazy_loader import LazyLoader

Part = LazyLoader("Part", globals(), "Part")

__title__ = "CAM Deburr Operation"
__author__ = "sliptonic (Brad Collette), Schildkroet"
__url__ = "https://www.freecad.org"
__doc__ = "Deburr operation."


if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())

translate = FreeCAD.Qt.translate


def toolDepthAndOffset(width, extraDepth, tool, printInfo):
    """toolDepthAndOffset(width, extraDepth, tool) ... return tuple for given\n
    parameters."""

    if not hasattr(tool, "Diameter"):
        raise ValueError("Deburr requires tool with diameter\n")

    suppressInfo = False
    if hasattr(tool, "CuttingEdgeAngle"):
        angle = float(tool.CuttingEdgeAngle)
        if Path.Geom.isRoughly(angle, 180) or Path.Geom.isRoughly(angle, 0):
            angle = 180
            toolOffset = float(tool.Diameter) / 2
        else:
            if hasattr(tool, "TipDiameter"):
                toolOffset = float(tool.TipDiameter) / 2
            elif hasattr(tool, "FlatRadius"):
                toolOffset = float(tool.FlatRadius)
            else:
                toolOffset = 0.0
                if printInfo and not suppressInfo:
                    FreeCAD.Console.PrintMessage(
                        translate(
                            "PathDeburr",
                            "The selected tool has no FlatRadius and no TipDiameter property. Assuming {0}\n",
                        ).format("Endmill" if angle == 180 else "V-Bit")
                    )
                suppressInfo = True
    else:
        angle = 180
        toolOffset = float(tool.Diameter) / 2
        if printInfo:
            FreeCAD.Console.PrintMessage(
                translate(
                    "PathDeburr",
                    "The selected tool has no CuttingEdgeAngle property. Assuming Endmill\n",
                )
            )
        suppressInfo = True

    tan = math.tan(math.radians(angle / 2))

    toolDepth = 0 if Path.Geom.isRoughly(tan, 0) else width / tan
    depth = toolDepth + extraDepth
    extraOffset = -width if angle == 180 else (extraDepth * tan)
    offset = toolOffset + extraOffset

    return (depth, offset, extraOffset, suppressInfo)


# heights closer than this (mm) are the same: a part moved in Z carries rounding in its heights
HEIGHT_TOLERANCE = 1e-4


def _isFlat(face):
    """Whether face is flat and faces straight up."""
    if not isinstance(face.Surface, Part.Plane):
        return False
    return Path.Geom.isRoughly(face.normalAt(0, 0).z, 1.0)


def _liftedLowerEdges(face):
    """Return the angled face's lower edges, where it meets the wall, lifted to the height of its
    upper edge, and whether the face is a countersunk hole's (its lower edge one closed circle,
    smaller than the upper)."""
    top = max(v.Point.z for v in face.Vertexes)
    lifted = []
    lower = []
    upper = []
    for edge in face.Edges:
        box = edge.BoundBox
        if box.ZLength > HEIGHT_TOLERANCE:
            continue  # a side edge, from the lower edge up to the upper
        if Path.Geom.isRoughly(box.ZMax, top, HEIGHT_TOLERANCE):
            upper.append(edge)
            continue
        lower.append(edge)
        moved = edge.copy()
        moved.translate(FreeCAD.Vector(0, 0, top - box.ZMax))
        lifted.append(moved)
    hole = (
        len(lower) == 1
        and lower[0].Closed
        and isinstance(lower[0].Curve, Part.Circle)
        and any(
            isinstance(e.Curve, Part.Circle) and e.Curve.Radius > lower[0].Curve.Radius
            for e in upper
        )
    )
    return lifted, hole


class ObjectDeburr(PathEngraveBase.ObjectOp):
    """Proxy class for Deburr operation."""

    def opFeatures(self, obj):
        return (
            PathOp.FeatureTool
            | PathOp.FeatureHeights
            | PathOp.FeatureStepDown
            | PathOp.FeatureBaseEdges
            | PathOp.FeatureBaseFaces
            | PathOp.FeatureCoolant
            | PathOp.FeatureBaseGeometry
            | PathOp.FeatureLinking
        )

    def initOperation(self, obj):
        Path.Log.track(obj.Label)
        obj.addProperty(
            "App::PropertyDistance",
            "Width",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "The desired width of the chamfer"),
        )
        obj.addProperty(
            "App::PropertyDistance",
            "ExtraDepth",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "The additional depth of the toolpath"),
        )
        obj.addProperty(
            "App::PropertyEnumeration",
            "Join",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "How to join chamfer segments"),
        )
        # obj.Join = ["Round", "Miter"]
        obj.setEditorMode("Join", 2)  # hide for now
        obj.addProperty(
            "App::PropertyEnumeration",
            "Direction",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "Direction of toolpath"),
        )
        # obj.Direction = ["CW", "CCW"]
        obj.addProperty(
            "App::PropertyEnumeration",
            "Side",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "Side of base object"),
        )
        obj.Side = ["Outside", "Inside"]
        obj.setEditorMode("Side", 2)  # Hide property, it's calculated by op
        obj.addProperty(
            "App::PropertyInteger",
            "EntryPoint",
            "Deburr",
            QT_TRANSLATE_NOOP("App::Property", "The segment where the toolpath starts"),
        )

        ENUMS = self.propertyEnumerations()
        for n in ENUMS:
            setattr(obj, n[0], n[1])

    @classmethod
    def propertyEnumerations(self, dataType="data"):
        """opPropertyEnumerations(dataType="data")... return property enumeration lists of specified dataType.
        Args:
            dataType = 'data', 'raw', 'translated'
        Notes:
        'data' is list of internal string literals used in code
        'raw' is list of (translated_text, data_string) tuples
        'translated' is list of translated string literals
        """

        # Enumeration lists for App::PropertyEnumeration properties
        enums = {
            "Direction": [
                (translate("Path", "CW"), "CW"),
                (translate("Path", "CCW"), "CCW"),
            ],  # this is the direction that the profile runs
            "Join": [
                (translate("PathDeburr", "Round"), "Round"),
                (translate("PathDeburr", "Miter"), "Miter"),
            ],  # this is the direction that the profile runs
        }

        if dataType == "raw":
            return enums

        data = list()
        idx = 0 if dataType == "translated" else 1

        Path.Log.debug(enums)

        for k, v in enumerate(enums):
            # data[k] = [tup[idx] for tup in v]
            data.append((v, [tup[idx] for tup in enums[v]]))
        Path.Log.debug(data)

        return data

    def opOnDocumentRestored(self, obj):
        obj.setEditorMode("Join", 2)  # hide for now

    def opExecute(self, obj):
        Path.Log.track(obj.Label)

        if not obj.Base:
            return

        if not hasattr(self, "printInfo"):
            self.printInfo = True
        try:
            depth, offset, extraOffset, suppressInfo = toolDepthAndOffset(
                obj.Width.Value, obj.ExtraDepth.Value, self.tool, self.printInfo
            )
            self.printInfo = not suppressInfo
        except ValueError as e:
            msg = "{} \n No path will be generated".format(e)
            raise ValueError(msg)
            # QtGui.QMessageBox.information(None, "Tool Error", msg)
            # return

        Path.Log.track(obj.Label, depth, offset)

        self.basewires = []
        self.adjusted_basewires = []
        wires = []
        side = ["Outside"]
        holesOnly = True

        for base, subs in self.baseShapes(obj):
            Path.Log.debug(f"Processing base {base.Label} with {len(subs)} subs")
            # Debug: check if this is a proxy and what the shape looks like
            if hasattr(base, "_real_obj"):
                Path.Log.debug(f"  Using proxy wrapper for {base._real_obj.Label}")
            if hasattr(base, "Shape") and base.Shape:
                Path.Log.debug(
                    f"  Base shape has {len(base.Shape.Edges)} edges, {len(base.Shape.Faces)} faces"
                )
                # Check shape orientation
                if hasattr(base.Shape, "BoundBox"):
                    bbox = base.Shape.BoundBox
                    Path.Log.debug(
                        f"  Shape bbox: ({bbox.XMin:.3f},{bbox.YMin:.3f},{bbox.ZMin:.3f}) to ({bbox.XMax:.3f},{bbox.YMax:.3f},{bbox.ZMax:.3f})"
                    )
            edges = []
            basewires = []
            # wires of countersunk holes, each offset on its own
            holeWires = []

            for f in subs:
                Path.Log.debug(f"  Sub: {f}")
                sub = base.Shape.getElement(f)

                if type(sub) == Part.Edge:  # Edge
                    edges.append(sub)

                elif type(sub) == Part.Face and not _isFlat(sub):  # Angled face
                    # The face's lower edges, where it meets the wall, are lifted to the height of
                    # its upper edge to simulate the edge before it was chamfered.
                    lifted, hole = _liftedLowerEdges(sub)
                    if hole:
                        holeWires.extend(Part.Wire(e) for e in lifted)
                    else:
                        edges.extend(lifted)

                elif sub.Wires:
                    basewires.extend(sub.Wires)

                else:  # Flat face
                    basewires.append(Part.Wire(sub.Edges))

            self.edges = edges
            Path.Log.debug(f"  Found {len(edges)} edges")
            for edgelist in Part.sortEdges(edges):
                basewires.append(Part.Wire(edgelist))

            self.basewires.extend(basewires + holeWires)
            Path.Log.debug(f"  Total basewires: {len(basewires) + len(holeWires)}")

            tol = self.job.GeometryTolerance.Value if getattr(self, "job", None) else 0.01
            for w in basewires:
                self.adjusted_basewires.append(w)
                wires.extend(PathOpUtil.offsetWireCompat(w, base.Shape, offset, side, tol))
            # a countersunk hole's chamfer is cut that much closer to its wall
            for w in holeWires:
                self.adjusted_basewires.append(w)
                wires.extend(
                    PathOpUtil.offsetWireCompat(w, base.Shape, offset - 2 * extraOffset, None, tol)
                )
            holesOnly = holesOnly and bool(holeWires) and not basewires

        # Set direction of op
        forward = obj.Direction == "CW"

        # Set value of side: a countersunk hole's chamfer is cut inside it
        obj.Side = "Inside" if holesOnly else side[0]

        zValues = []
        z = 0
        if obj.StepDown.Value != 0:
            while z + obj.StepDown.Value < depth:
                z = z + obj.StepDown.Value
                zValues.append(z)

        zValues.append(depth)
        Path.Log.track(obj.Label, depth, zValues)

        if obj.EntryPoint < 0:
            obj.EntryPoint = 0

        Path.Log.debug(f"Generated {len(wires)} wires for toolpath")
        self.wires = wires
        self.buildpathocc(obj, wires, zValues, True, forward, obj.EntryPoint)

    def opRejectAddBase(self, obj, base, sub):
        """The chamfer op can only deal with features of the base model, all others are rejected."""
        return base not in self.model

    def opSetDefaultValues(self, obj, job):
        Path.Log.track(obj.Label, job.Label)
        obj.Width = "1 mm"
        obj.ExtraDepth = "0.5 mm"
        obj.Join = "Round"
        obj.setExpression("StepDown", "0 mm")
        obj.StepDown = "0 mm"
        obj.Direction = "CW"
        obj.Side = "Outside"
        obj.EntryPoint = 0


def SetupProperties():
    setup = PathOp.SetupPropertiesLinking()
    setup.append("Width")
    setup.append("ExtraDepth")
    return setup


def Create(name, obj=None, parentJob=None):
    """Create(name) ... Creates and returns a Deburr operation."""
    if obj is None:
        obj = FreeCAD.ActiveDocument.addObject("Path::FeaturePython", name)
    obj.Proxy = ObjectDeburr(obj, name, parentJob)
    return obj
