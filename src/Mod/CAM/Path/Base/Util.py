# SPDX-License-Identifier: LGPL-2.1-or-later
# ***************************************************************************
# *   Copyright (c) 2017 sliptonic <shopinthewoods@gmail.com>               *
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

"""
The purpose of this file is to collect some handy functions. The reason they
are not in Path.Base.Utils (and there is this confusing naming going on) is that
PathUtils depends on PathJob. Which makes it impossible to use the functions
and classes defined there in PathJob.

So if you add to this file and think about importing anything from PathScripts
other than Path.Log, then it probably doesn't belong here.
"""

import Constants
import FreeCAD
import Part
import Path
import Path.Geom

translate = FreeCAD.Qt.translate

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


def _getProperty(obj, prop):
    o = obj
    attr = obj
    name = None
    for name in prop.split("."):
        o = attr
        if not hasattr(o, name):
            break
        attr = getattr(o, name)

    if o == attr:
        Path.Log.debug(translate("PathGui", "%s has no property %s (%s)") % (obj.Label, prop, name))
        return (None, None, None)

    # Path.Log.debug("found property %s of %s (%s: %s)" % (prop, obj.Label, name, attr))
    return (o, attr, name)


def getProperty(obj, prop):
    """getProperty(obj, prop) ... answer obj's property defined by its canonical name."""
    o, attr, name = _getProperty(obj, prop)
    return attr


def getPropertyValueString(obj, prop):
    """getPropertyValueString(obj, prop) ... answer a string representation of an object's property's value."""
    attr = getProperty(obj, prop)
    if hasattr(attr, "UserString"):
        return attr.UserString
    return str(attr)


def setProperty(obj, prop, value):
    """setProperty(obj, prop, value) ... set the property value of obj's property defined by its canonical name."""
    o, attr, name = _getProperty(obj, prop)
    if attr is not None and isinstance(value, str):
        if isinstance(attr, bool):
            value = value.lower() in ["true", "1", "yes", "ok"]
        elif isinstance(attr, int):
            value = int(value, 0)
    elif isinstance(attr, int) and isinstance(value, float) and value.is_integer():
        value = int(value)
    if o and name:
        setattr(o, name, value)


# NotValidBaseTypeIds = ['Sketcher::SketchObject']
NotValidBaseTypeIds = []


def isValidBaseObject(obj):
    """isValidBaseObject(obj) ... returns true if the object can be used as a base for a job."""
    if hasattr(obj, "getParentGeoFeatureGroup") and obj.getParentGeoFeatureGroup():
        # Can't link to anything inside a geo feature group anymore
        Path.Log.debug("%s is inside a geo feature group" % obj.Label)
        return False
    if hasattr(obj, "BitBody") and hasattr(obj, "ShapeName"):
        # ToolBit's are not valid base objects
        return False
    if hasattr(obj, "ToolBitID"):
        return False
    if any(hasattr(ob, "ToolBitID") for ob in getattr(obj, "InListRecursive", [])):
        return False
    if obj.TypeId in NotValidBaseTypeIds:
        Path.Log.debug("%s is blacklisted (%s)" % (obj.Label, obj.TypeId))
        return False
    if hasattr(obj, "Sheets") or hasattr(obj, "TagText"):  # Arch.Panels and Arch.PanelCut
        Path.Log.debug("%s is not an Arch.Panel" % (obj.Label))
        return False
    import Part

    return not Part.getShape(obj).isNull()


def isSolid(obj):
    """isSolid(obj) ... return True if the object is a valid solid."""
    import Part

    shape = Part.getShape(obj)
    return not shape.isNull() and shape.Volume and shape.isClosed()


def opProperty(op, prop, default=None):
    """opProperty(op, prop) ... return the value of property prop of the underlying operation (or None if prop does not exist)"""
    if hasattr(op, prop):
        return getattr(op, prop)
    if hasattr(op, "Base"):
        return opProperty(op.Base, prop, default)
    return default


def toolControllerForOp(op):
    """toolControllerForOp(op) ... return the tool controller used by the op.
    If the op doesn't have its own tool controller but has a Base object, return its tool controller.
    Otherwise return None."""
    return opProperty(op, "ToolController")


def coolantModeForOp(op):
    """coolantModeForOp(op) ... return the coolant mode used by the op.
    If the op doesn't have its own coolant mode but has a Base object, return its coolant mode.
    Otherwise return "None"."""
    return opProperty(op, "CoolantMode", "None")


def activeForOp(op):
    """activeForOp(op) ... return the active property used by the op.
    If the op doesn't have its own active property but has a Base object, return its active property.
    Otherwise return True."""
    return opProperty(op, "Active", True)


def getPublicObject(obj):
    """getPublicObject(obj) ... returns the object which should be used to reference a feature of the given object."""
    if hasattr(obj, "getParentGeoFeatureGroup"):
        body = obj.getParentGeoFeatureGroup()
        if body:
            return getPublicObject(body)
    return obj


def clearExpressionEngine(obj):
    """clearExpressionEngine(obj) ... removes all expressions from obj.

    There is currently a bug that invalidates the DAG if an object
    is deleted that still has one or more expressions attached to it.
    Use this function to remove all expressions before deletion."""
    if hasattr(obj, "ExpressionEngine"):
        for attr, expr in obj.ExpressionEngine:
            obj.setExpression(attr, None)


def baseOp(obj):
    """baseOp(obj) ... return the base operation underlying the given path object"""
    if (
        getattr(obj, "Proxy", None)
        and obj.Proxy.__module__.startswith("Path.Dressup")
        and getattr(obj, "Base", None)
    ):
        return baseOp(obj.Base)
    elif hasattr(obj, "isDerivedFrom") and obj.isDerivedFrom("App::Link"):
        return baseOp(obj.LinkedObject)
    return obj


def findParentJob(obj):
    """retrieves a parent job object for an operation or other Path object"""
    Path.Log.track()

    jobSubNames = ("Operations", "Model", "Stock", "SetupSheet", "Tools", "Workplanes")
    jobModule = "Path.Main.Job"
    if getattr(obj, "Proxy", None) and obj.Proxy.__module__ == jobModule:
        return obj

    # we need to traverse the document tree in reverse order:
    #
    #    Job <- Operations <- Dressup <- Operation
    #        <- Model <- Body
    #        <- Stock <- Body
    #        <- SetupSheet
    #        <- Tools <- ToolController
    #        <- Workplanes <- Workplane

    for i in obj.InList:
        if (
            getattr(i, "Proxy", None)
            and i.Proxy.__module__ == jobModule
            and any(obj == getattr(i, prop, None) for prop in jobSubNames)
        ):
            return i

        if (
            (i.isDerivedFrom("App::DocumentObjectGroup") and obj in i.Group)
            or (i.isDerivedFrom("Path::Feature") and obj == getattr(i, "Base", None))
            or (
                i.isDerivedFrom("Path::Feature")
                and getattr(i, "Proxy", None)
                and "Path.Tool.Controller" in i.Proxy.__module__
            )
        ):
            grandParent = findParentJob(i)
            if grandParent is not None:
                return grandParent

    return None


ZeroProperty = "Zero"


def zeroOf(job):
    """zeroOf(job) ... the work plane that is job's zero, or None."""
    return getattr(job, ZeroProperty, None) if job is not None else None


def zeroPlacement(job):
    """zeroPlacement(job) ... where job's program is measured from, in the
    document: its zero's placement, or the document's origin without one."""
    zero = zeroOf(job)
    if zero is None:
        return FreeCAD.Placement()
    return FreeCAD.Placement(zero.Placement)


def workplaneForOp(op):
    """workplaneForOp(op) ... returns the effective Workplane of op as a Placement.

    This is the single accessor for an operation's frame. Nothing outside this
    module should read ``op.Workplane`` directly: the property has changed
    shape twice already, and beyond indexed machining the tool axis stops being
    a property of the operation at all. One accessor can absorb those changes;
    scattered reads cannot.

    ``Workplane`` is a link to a named work plane held by the Job. No link
    means the Job's own XY, its zero's, which is ordinary Z-up milling. A document
    restored but not yet migrated may still carry the older vector or
    placement forms; those are read as they were.

    A dressup has no plane of its own: its frame is its base operation's,
    resolved here through the dressup chain every time and never stored on
    the dressup."""
    op = baseOp(op)
    if not hasattr(op, "Workplane"):
        return FreeCAD.Placement()
    wp = op.Workplane
    if wp is None:
        return zeroPlacement(findParentJob(op))
    if isinstance(wp, FreeCAD.Vector):
        return placementFromToolAxis(wp)
    if isinstance(wp, FreeCAD.Placement):
        return FreeCAD.Placement(wp)
    if hasattr(wp, "Placement"):
        return FreeCAD.Placement(wp.Placement)
    return FreeCAD.Placement()


def workplaneObjectForOp(op):
    """workplaneObjectForOp(op) ... returns the named work plane object op works in,
    or None.

    None for an operation in the Job's own XY, and for a document restored but
    not yet migrated that still carries the older vector or placement form. A
    dressup's is its base operation's, as in workplaneForOp(). Read this, not
    ``op.Workplane``, for the same reason workplaneForOp() exists."""
    wp = getattr(baseOp(op), "Workplane", None)
    if hasattr(wp, "Placement") and hasattr(wp, "Document"):
        return wp
    return None


def toolAxisForOp(op):
    """toolAxisForOp(op) ... returns the effective tool axis of op as a unit Vector.

    The direction the tool points, from the part toward the tool - the
    Workplane's local +Z. Constant for the whole operation, which is true for
    indexed machining and is the assumption that simultaneous motion removes."""
    return workplaneForOp(op).Rotation.multVec(FreeCAD.Vector(0, 0, 1))


def placementFromToolAxis(axis, origin=None):
    """placementFromToolAxis(axis, origin=None) ... builds a Workplane placement
    whose local +Z is axis.

    The rotation about that axis is not determined by the axis alone. The
    convention here is FreeCAD.Rotation(Vector(0,0,1), axis), the minimal
    rotation carrying global +Z onto axis, which is what the vector form of the
    property implied and so is what document migration must reproduce."""
    if origin is None:
        origin = FreeCAD.Vector(0, 0, 0)
    direction = FreeCAD.Vector(axis)
    if direction.Length < 1e-9:
        direction = FreeCAD.Vector(0, 0, 1)
    else:
        direction.normalize()
    return FreeCAD.Placement(origin, FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), direction))


def sameWorkplane(a, b, tol=1e-6):
    """sameWorkplane(a, b, tol=1e-6) ... True if two Workplane placements name
    the same frame for the purpose of reusing generated toolpath geometry.

    Compares tool axes only, and that is deliberate even though a work plane's
    origin is consumed. An operation generates in its plane's frame, origin
    included, and its path is stored in that frame with Placement positioning
    it. Two operations on parallel faces at different depths, or with
    different in-plane origins, therefore store their paths in frames that
    differ by a rotation about Z plus a translation, which the path
    representation carries exactly. Rest machining can reuse cleared area
    between them by moving one operation's path into the other's frame, which
    is what getClearedAreas() does. This is a named predicate so that if the
    storage convention ever changes, the callers that depend on it change
    with it."""
    axis_a = FreeCAD.Placement(a).Rotation.multVec(FreeCAD.Vector(0, 0, 1))
    axis_b = FreeCAD.Placement(b).Rotation.multVec(FreeCAD.Vector(0, 0, 1))
    return axis_a.isEqual(axis_b, tol)


def liesInPlanePerpendicularTo(sub, axis, tol=1e-6):
    """liesInPlanePerpendicularTo(sub, axis) ... True if every point of sub is
    at the same distance along axis, so the feature names a single depth."""
    if "Face" == sub.ShapeType:
        if not isinstance(sub.Surface, Part.Plane):
            return False
        normal = FreeCAD.Vector(sub.Surface.Axis)
        if normal.Length < tol:
            return False
        normal.normalize()
        return Path.Geom.isRoughly(abs(normal.dot(axis)), 1.0)

    if "Edge" == sub.ShapeType:
        try:
            points = sub.discretize(Number=8)
        except Exception:
            points = [v.Point for v in sub.Vertexes]
        if not points:
            return False
        levels = [axis.dot(p) for p in points]
        return Path.Geom.isRoughly(max(levels) - min(levels), 0.0)

    return False


def depthOfFeature(sub, axis, origin=None):
    """depthOfFeature(sub, axis, origin=None) ... the depth named by a selected
    feature, measured along axis from origin, or None if it does not name one.

    A depth is a coordinate in the frame an operation generates in, and that
    frame's up direction is the tool axis. So the useful selection is a feature
    lying in a plane perpendicular to the tool axis, and the depth it names is
    its projection onto that axis.

    For the default work plane the tool axis is +Z and this is the Z level it
    has always been. That path is kept verbatim rather than expressed through
    the general one, because Path.Geom.isHorizontal() accepts shapes - a
    sphere, a surface of revolution - for which a bounding box maximum and a
    maximum over vertices are not the same number, and three-axis behaviour
    must not drift."""
    base = axis.dot(origin) if origin is not None else 0.0

    if "Vertex" == sub.ShapeType:
        # Identical to sub.Z when the tool axis is +Z and the origin is zero.
        return axis.dot(sub.Point) - base

    if Path.Geom.isRoughly(axis.z, 1.0):
        if Path.Geom.isHorizontal(sub):
            if "Edge" == sub.ShapeType:
                return sub.Vertexes[0].Z - base
            if "Face" == sub.ShapeType:
                return sub.BoundBox.ZMax - base
        return None

    if not liesInPlanePerpendicularTo(sub, axis):
        return None
    return max(axis.dot(v.Point) for v in sub.Vertexes) - base


def isPlanarFace(shape):
    """isPlanarFace(shape) ... True if shape is a face lying in a plane."""
    return getattr(shape, "ShapeType", None) == "Face" and isinstance(shape.Surface, Part.Plane)


def jobHasRotaryMachine(job):
    """jobHasRotaryMachine(job) ... True if job's machine has rotary axes.

    Any plane may be created on any Job. This says whether a tilted one can
    be reached: the operation records rotary positions only on a machine
    that has them, and the post refuses a tilted plane without them. A plane
    parallel to the table - a datum for depths, a turned X - needs none."""
    if job is None or not hasattr(job, "Proxy"):
        return False
    try:
        machine = job.Proxy.getMachine()
    except Exception:
        return False
    return bool(machine is not None and getattr(machine, "has_rotary_axes", False))


def schemaUsesMinutes(schema_id):
    """schemaUsesMinutes(schema_id) ... True if the unit schema expresses velocity per minute.

    Feed rates in G-code are per minute. A schema that displays velocity per
    second (for example the MKS schema) is unsafe for CAM: a feed the user
    reads as 100 mm/s is emitted as 100 mm/min."""
    try:
        q = FreeCAD.Units.Quantity(1, FreeCAD.Units.Velocity)
        r = FreeCAD.Units.schemaTranslate(q, schema_id)
        return "/min" in r[2]
    except (IndexError, TypeError, ValueError):
        return False


def documentUnitSchema(doc):
    """documentUnitSchema(doc) ... The unit schema index of doc, or None if unknown.

    The document's UnitSystem enumeration lists the schemas in schema-index
    order, so the position of the current value is the index that
    FreeCAD.Units.schemaTranslate expects."""
    try:
        names = doc.getEnumerationsOfProperty("UnitSystem")
        current = doc.UnitSystem
        if isinstance(current, str) and names and current in names:
            return list(names).index(current)
    except Exception:
        pass
    return None


def getPathWithPlacement(pathobj):
    """
    Applies the rotation, and then position of the obj's Placement
    to the obj's path
    """

    if pathobj.Path is None:
        return pathobj.Path

    # check for no placement or placement POS=(0,0,0), Yaw-Pitch-Roll=(0,0,0)
    # isIdentity() returns True if the placement has no displacement and no rotation
    if not hasattr(pathobj, "Placement") or pathobj.Placement.isIdentity():
        return pathobj.Path

    return applyPlacementToPath(pathobj.Placement, pathobj.Path)


def applyPlacementToPath(placement, path):
    """
    Applies the rotation, and then position of the placement to path. GCODE_NOT_PATH_POINTS are
    left as they are, and in G91 a move's words are distances, which turn but do not shift.
    """

    commands = []
    currX = 0
    currY = 0
    currZ = 0

    # An arc is G2 or G3 as seen from +Z. A rotation that turns the path
    # over - an operation on the underside of the part, say - reverses that
    # sense: the arc's centre and end move with the rotation, and the
    # direction word is swapped so the arc still bulges the same way. (A
    # rotation that tilts the arc out of the XY plane has no exact G2/G3
    # form; the words are left as they are.)
    turned_over = placement.Rotation.multVec(FreeCAD.Vector(0, 0, 1)).z < 0
    flipped = {"G2": "G3", "G02": "G03", "G3": "G2", "G03": "G02"}

    # Angles of rotation (on A, B or C) do not need translation but may need a correction on start position, get transformed angles of 0 deg.
    cmd = Path.Command("G0 A0 B0 C0")
    tparams = cmd.transform(placement).Parameters
    trans0 = {k: tparams.get(k, 0) for k in "ABC"}
    turn = FreeCAD.Placement(FreeCAD.Vector(), placement.Rotation)
    incremental = False

    for cmd in path.Commands:
        # a line's second G word is kept as its G parameter
        words = (cmd.Name, f"G{cmd.Parameters.get('G', 0):g}")
        if any(word in Constants.GCODE_DISTANCE_MODE for word in words):
            incremental = any(word in Constants.GCODE_INCREMENTAL for word in words)
        if any(word in Constants.GCODE_NOT_PATH_POINTS for word in words):
            commands.append(cmd)
            continue
        frame = turn if incremental else placement

        if cmd.Name in Path.Geom.CmdMoveAll:
            params = cmd.Parameters
            current = (currX, currY, currZ)
            given = [params.get(k, 0 if incremental else c) for k, c in zip("XYZ", current)]
            x, y, z = given
            if incremental:
                currX, currY, currZ = (c + g for c, g in zip(current, given))
            else:
                currX, currY, currZ = given

            # A canned cycle's R is the height of its retract plane, a Z at
            # the cycle's X, Y, so it moves with the frame the way Z does.
            if "R" in params:
                params["R"] = frame.multVec(FreeCAD.Vector(x, y, params["R"])).z

            turned = placement.Rotation.multVec(FreeCAD.Vector(x, y, z))
            for key, value, word in zip("XYZ", turned, given):
                if value != word:
                    params.update({key: value})

            # Arcs need to have the I and J params rotated as well
            if cmd.Name in Path.Geom.CmdMoveArc:
                currI = i = params.get("I", 0)
                currJ = j = params.get("J", 0)

                i, j, _ = placement.Rotation.multVec(FreeCAD.Vector(i, j, 0))

                if currI != i:
                    params.update({"I": i})
                if currJ != j:
                    params.update({"J": j})
                if turned_over:
                    cmd.Name = flipped.get(cmd.Name, cmd.Name)

            cmd.Parameters = params

        # Angles of rotation (on A, B or C) do not need translation: take them out before it, or
        # Command.transform turns the placement's shift by the command's own angles.
        params = cmd.Parameters
        angles = {k: params.pop(k) for k in "ABC" if k in params}
        if angles:
            cmd.Parameters = params

        t = cmd.transform(frame)

        # Set angles of rotation on A, B or C corrected for the transformed angle of 0 deg..
        if angles:
            tparams = t.Parameters
            tparams.update({k: trans0[k] + v for k, v in angles.items()})
            t.Parameters = tparams

        commands.append(t)
    newPath = Path.Path(commands)
    # the operation-level annotations belong to the toolpath, not to a command: keep them
    newPath.Annotations = path.Annotations

    return newPath
