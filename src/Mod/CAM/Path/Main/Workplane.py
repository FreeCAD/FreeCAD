# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 sliptonic <shopinthewoods@gmail.com>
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

"""Named work planes held by a Job and shared between operations.

A work plane is a plain ``Part::LocalCoordinateSystem``. That object already
carries an attachment to the geometry it was derived from, the map modes that
describe a plane from a face or three points, an editable offset, a placement
that recomputes when the model moves, and a view provider that draws labelled
axes. This module creates them, files them under the Job, and resolves the
object a user picked to the Job's own copy of it.
"""

import FreeCAD
import Path
import Path.Base.Util as PathUtil

translate = FreeCAD.Qt.translate
QT_TRANSLATE_NOOP = FreeCAD.Qt.QT_TRANSLATE_NOOP

__title__ = "CAM Workplane"
__author__ = "sliptonic (Brad Collette)"
__url__ = "https://www.freecad.org"
__doc__ = "Named work planes shared between a Job's operations."


def resolveToJobModel(job, obj):
    """resolveToJobModel(job, obj) ... the Job's model that corresponds to obj.

    Operations reference the Job's Resource Clones, not the user's original
    objects. A work plane attached to the original would follow an object the
    operations never look at. Returns obj itself if it is already one of the
    Job's models, the clone of it if it is an original, and None if it belongs
    to neither."""
    if job is None or not getattr(job, "Model", None):
        return None
    for model in job.Model.Group:
        if model == obj:
            return model
        if job.Proxy.baseObject(job, model) == obj:
            return model
    return None


def suggestLabel(job, base=None, sub=None):
    """suggestLabel(job, base=None, sub=None) ... a label for a new work plane.

    A plane derived from a face is named after the face, a plane at the Job
    origin is named Workplane. A number is appended if the document already
    has an object with that label, so the suggestion is the label the plane
    actually gets."""
    if base is not None and sub:
        stem = "%s.%s" % (base.Label, sub)
    else:
        stem = "Workplane"

    taken = {o.Label for o in job.Document.Objects}
    label = stem
    index = 0
    while label in taken:
        index += 1
        label = "%s%03d" % (stem, index)
    return label


def createWorkplane(job, base=None, sub=None, label=None, placement=None):
    """createWorkplane(job, base=None, sub=None, label=None, placement=None)
    ... add a named work plane to job and return it.

    With *base* and *sub* naming a planar face, the plane is attached to it in
    FlatFace mode: its +Z is the face normal and it follows the face if the
    model changes. *base* may be the user's original object or the Job's clone
    of it; it is resolved to the clone either way.

    With *placement* and no face, the plane is attached to the Job's model at
    that placement, so it stays where it is on the part when the model is
    moved. With neither it sits at the Job origin, aligned with the Job's axes,
    attached the same way, for the user to position from there. A Job without
    a model leaves it unattached.

    Any plane can be created on any Job. Whether the machine can reach it
    is not decided here: the operation refuses to solve a tilted plane
    without rotary axes, and the post refuses to emit one, each at the
    moment it matters and naming what is missing. A plane parallel to the
    table - a datum for depths, a turned X - is useful on every machine.

    The plane carries an optional Fixture, empty by default: see
    ensureFixtureProperty()."""
    doc = job.Document
    workplane = doc.addObject("Part::LocalCoordinateSystem", "Workplane")
    workplane.Label = label or "Workplane"
    ensureFixtureProperty(workplane)

    if base is not None and sub:
        model = resolveToJobModel(job, base)
        if model is None:
            Path.Log.warning(
                "%s is not part of %s; attaching the work plane to it anyway"
                % (base.Label, job.Label)
            )
            model = base
        workplane.AttachmentSupport = [(model, sub)]
        workplane.MapMode = "FlatFace"
    else:
        target = FreeCAD.Placement(placement) if placement is not None else FreeCAD.Placement()
        models = getattr(getattr(job, "Model", None), "Group", None) or []
        if models:
            # on the part where it is now, the model's own frame its support
            model = models[0]
            workplane.AttachmentSupport = [(model, "")]
            workplane.MapMode = "ObjectXY"
            workplane.AttachmentOffset = model.Placement.inverse().multiply(target)
        else:
            workplane.Placement = target

    job.Proxy.setupWorkplanes(job)
    job.Workplanes.addObject(workplane)
    doc.recompute()
    configureView(workplane)

    if base is not None and sub:
        # FlatFace puts the origin where the global origin projects onto the
        # face, which for a tilted face is usually off the face entirely. A
        # machinist sets zero on the feature: default it to the face's
        # centroid, as an offset in the attached frame so it still follows
        # the face. Users move it from there with the attachment editor.
        try:
            face = model.Shape.getElement(sub)
            local = workplane.Placement.inverse().multVec(face.CenterOfMass)
            workplane.AttachmentOffset = FreeCAD.Placement(local, FreeCAD.Rotation())
            doc.recompute()
        except Exception as e:
            Path.Log.warning("Could not place the work plane origin on the face: %s" % e)

    return workplane


FixtureProperty = "Fixture"


def ensureFixtureProperty(workplane):
    """ensureFixtureProperty(workplane) ... give workplane its Fixture property
    if it lacks one, as a plane from an older document does.

    A work plane may name the Fixture - the work coordinate system, G54 to
    G59.9 or G54.1 Pn - the control is to have selected while its
    operations run. Empty, the default, means the Job's own Fixture: the
    plane is expressed in whatever coordinate system the Job's output is
    in. Set, the post selects it before positioning for the plane and
    returns to the Job's Fixture afterwards. The Job's Fixtures list is
    untouched by this: that list repeats the program for several parts,
    and a plane's Fixture is selected inside each repetition."""
    if not hasattr(workplane, FixtureProperty):
        workplane.addProperty(
            "App::PropertyString",
            FixtureProperty,
            "Workplane",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "Work coordinate system (G54-G59.9, G54.1 Pn) selected while operations on "
                "this plane run. Empty: the Job's own fixture.",
            ),
        )
    return workplane


def fixtureOf(workplane):
    """fixtureOf(workplane) ... the Fixture a work plane names, or None."""
    if workplane is None:
        return None
    value = (getattr(workplane, FixtureProperty, "") or "").strip()
    return value or None


def configureView(workplane):
    """configureView(workplane) ... show a work plane as a frame the user can
    see but not click on.

    A Part::LocalCoordinateSystem draws three datum planes as well as its
    axes and origin, and every one of them is pickable in the 3D view. A
    plane made from a face sits on that face, so a click meant for the face
    - to name a depth on the Heights page, say - lands on the datum plane
    instead. The frame is for looking at; its attachment is edited from the
    tree. So the datum planes are hidden and nothing in it is selectable in
    the view. Harmless without a GUI and on a plane already configured."""
    if not FreeCAD.GuiUp:
        return
    for child in getattr(workplane, "OriginFeatures", []) or []:
        view = getattr(child, "ViewObject", None)
        if view is None:
            continue
        if hasattr(view, "Selectable"):
            view.Selectable = False
        if getattr(child, "Role", "").endswith("_Plane"):
            view.Visibility = False


def createWorkplaneFromToolAxis(job, axis, origin=None, label=None):
    """createWorkplaneFromToolAxis(job, axis, origin=None, label=None) ... an
    unattached work plane whose +Z is axis. Convenience for callers that name
    a frame by direction alone, tests in particular."""
    return createWorkplane(job, label=label, placement=PathUtil.placementFromToolAxis(axis, origin))


def workplanesOf(job):
    """workplanesOf(job) ... the Job's named work planes, in group order."""
    group = getattr(job, "Workplanes", None)
    return list(getattr(group, "Group", []) or [])


ZeroProperty = "Zero"


def setupZero(job):
    """setupZero(job) ... give job its zero if it has none, and return it.

    The document's origin is the machine's table; the Job's zero is where its
    program is measured from. It is a work plane like the others, held first
    in the Job's Workplanes, and not attached to anything: setting the origin
    moves it, not the model, the stock or the workholding, so several Jobs
    laid out on one table each keep a zero of their own. A new Job, and one
    from a document saved before Jobs had a zero, gets it at the document's
    origin, so its program is what it was."""
    if not hasattr(job, ZeroProperty):
        job.addProperty(
            "App::PropertyLink",
            ZeroProperty,
            "WCS",
            QT_TRANSLATE_NOOP(
                "App::Property",
                "The work plane the Job's program is measured from: the Job's zero",
            ),
        )
    zero = getattr(job, ZeroProperty, None)
    if zero is not None:
        return zero
    job.Proxy.setupWorkplanes(job)
    zero = job.Document.addObject("Part::LocalCoordinateSystem", "Zero")
    zero.Label = translate("CAM", "Zero")
    group = job.Workplanes
    group.Group = [zero] + [o for o in group.Group if o != zero]
    setattr(job, ZeroProperty, zero)
    configureZeroView(zero)
    return zero


def configureZeroView(zero):
    """configureZeroView(zero) ... draw nothing of a Job's zero in the view, nor list it in the
    tree: the Job's origin marker stands for it (see the Job's view provider), and Set origin
    moves it. Its axes stay hidden even when the zero, or the Workplanes group holding it, is
    shown. Harmless without a GUI."""
    configureView(zero)
    if not FreeCAD.GuiUp:
        return
    view = getattr(zero, "ViewObject", None)
    if view is not None and getattr(view, "ShowInTree", False):
        view.ShowInTree = False
    for child in getattr(zero, "OriginFeatures", []) or []:
        view = getattr(child, "ViewObject", None)
        if view is not None and view.Visibility:
            view.Visibility = False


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


def showFromZero(job):
    """showFromZero(job) ... draw job's paths from its zero: a path's first move starts where its
    view's StartPosition is, which is the document's origin unless set. Each operation and
    dressup, and what a dressup is made from, starts at the zero, in its own frame. Harmless
    without a GUI."""
    if not FreeCAD.GuiUp or job is None or getattr(job, "Operations", None) is None:
        return
    zero = zeroPlacement(job).Base
    seen = set()

    def show(obj):
        # an operation's Base is the geometry it is made from; a dressup's, the path it dresses
        if not isinstance(obj, FreeCAD.DocumentObject) or obj.Name in seen:
            return
        if not hasattr(obj, "Path"):
            return
        seen.add(obj.Name)
        view = getattr(obj, "ViewObject", None)
        if view is not None and hasattr(view, "StartPosition"):
            placement = getattr(obj, "Placement", None) or FreeCAD.Placement()
            start = placement.inverse().multVec(zero)
            if not view.StartPosition.isEqual(start, 1e-9):
                view.StartPosition = start
        show(getattr(obj, "Base", None))

    for op in job.Operations.Group:
        show(op)


def toProgram(job, placement):
    """toProgram(job, placement) ... placement, a frame in the document, as
    the Job's program reads it: measured from the Job's zero."""
    return zeroPlacement(job).inverse().multiply(placement)


def fromProgram(job, placement):
    """fromProgram(job, placement) ... placement, measured from the Job's zero,
    as a frame in the document: the inverse of toProgram."""
    return zeroPlacement(job).multiply(placement)


def programHeight(job, source, height):
    """programHeight(job, source, height) ... height, measured in the frame of the operation
    source, as the Job's program reads it: for a post that writes a height it read from the
    operation rather than the path."""
    placement = getattr(source, "Placement", None) or FreeCAD.Placement()
    return toProgram(job, placement).multVec(FreeCAD.Vector(0, 0, height)).z


# a placement in a Job template, by the names the stock's uses: numbers only, for a version that
# decodes a template's every list as a list of dicts fails on a list of numbers
PlacementKeys = ("posX", "posY", "posZ", "rotX", "rotY", "rotZ", "rotW")


def placementAttrs(placement):
    """placementAttrs(placement) ... placement as a Job template keeps it."""
    base = placement.Base
    return dict(zip(PlacementKeys, (base.x, base.y, base.z) + tuple(placement.Rotation.Q)))


def placementFromAttrs(attrs):
    """placementFromAttrs(attrs) ... the placement a Job template keeps in attrs, or None
    without one."""
    try:
        values = [float(attrs[key]) for key in PlacementKeys]
    except (KeyError, TypeError, ValueError):
        return None
    return FreeCAD.Placement(FreeCAD.Vector(*values[:3]), FreeCAD.Rotation(*values[3:]))


def zeroTemplateAttrs(job):
    """zeroTemplateAttrs(job) ... the Job's zero as a Job template keeps it: where it is on the
    table. The template keeps the stock measured from it, so a version without a Job zero, which
    ignores this, makes the same program."""
    zero = zeroOf(job)
    if zero is None:
        return None
    return placementAttrs(zero.Placement)


def setZeroFromTemplate(job, attrs):
    """setZeroFromTemplate(job, attrs) ... put the Job's zero where a Job template keeps it. A
    template without one, made before Jobs had a zero, leaves it at the document's origin."""
    zero = setupZero(job)
    placement = placementFromAttrs(attrs or {})
    if placement is not None:
        zero.Placement = placement


def operationsUsing(job, workplane):
    """operationsUsing(job, workplane) ... operations of job linked to workplane."""
    return [
        op
        for op in job.Operations.Group
        if getattr(op, "Workplane", None) is not None and op.Workplane == workplane
    ]
