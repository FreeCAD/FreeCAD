# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 sliptonic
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

import re
from dataclasses import dataclass, field
from typing import Any, List, Optional, Tuple

import Path
import Path.Base.Util as PathUtil
from Path.Main.Workplane import zeroPlacement

debug = False
if debug:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


def _get_effective_fixtures(processor):
    """Return the fixture list the postprocessor should use.

    If the configuration bundle contains a non-empty SELECTED_FIXTURES
    list, only those fixtures are returned (preserving job order).
    Otherwise all job fixtures are returned.
    """
    all_fixtures = processor._job.Fixtures
    selected = getattr(processor, "values", {}).get("SELECTED_FIXTURES", None)
    if selected:
        return [f for f in all_fixtures if f in selected]
    return all_fixtures


@dataclass
class Postable:
    """Uniform wrapper for every item that passes through the post-processing pipeline.

    Replaces the three ad-hoc mock classes (_FixtureSetupObject, _CommandObject,
    _RotationSetupObject) and raw document objects. All downstream code can rely on
    this single interface instead of duck-typing via hasattr.

    The wrapper copies essential data (path, label) to prevent postprocessing from
    accidentally marking the original FreeCAD document objects dirty.

    Attributes:
        item_type: One of "operation", "tool_controller", "fixture", "rotation", "command".
        label:     Human-readable name (mirrors the old .Label attribute).
        path:      Always a *copy* of the source path so mutations here never touch
                   the original FreeCAD document object.
        source:    Reference to the original object for traceability (read-only).
        data:      Extension dict. Standard keys:
                     "tool_controller" (Postable) - Present on operation items.
                     "annotations" (dict) - Present on operation items: a copy of
                       the operation-level annotations (Path.Path.Annotations).
                     "tool_number" (int/float) - Present on tool_controller items.
    """

    item_type: str
    label: str
    path: "Path.Path"
    source: Optional[object]
    data: dict = field(default_factory=dict)

    # Backward-compat properties so legacy code continues to work without changes.
    @property
    def Path(self):
        return self.path

    @Path.setter
    def Path(self, value):
        self.path = value

    @property
    def Label(self):
        return self.label

    def __getattr__(self, name):
        """Forward unknown attribute lookups to source for backward-compat.

        Legacy post scripts access attributes like .Name, .InList, .Proxy, .TypeId,
        .ToolNumber, .CoolantMode, etc. directly on items. Forwarding to source keeps
        them working without modification.

        ToolController is intercepted: returns the Postable-wrapped TC stored in
        data["tool_controller"] rather than the live document object, preventing
        callers from accidentally marking the source operation dirty.
        """
        # Use object.__getattribute__ to avoid recursion if source itself isn't set yet.
        try:
            data = object.__getattribute__(self, "data")
        except AttributeError:
            data = {}

        # Return the Postable-wrapped TC instead of the live document object.
        if name == "ToolController":
            return data.get("tool_controller", None)

        # A path the post has already placed (WrapperPost._place_operations)
        # is in world coordinates: report no Placement, so a legacy script's
        # PathUtils.getPathWithPlacement() does not apply it a second time.
        if name == "Placement" and data.get("placed"):
            import FreeCAD

            return FreeCAD.Placement()

        try:
            source = object.__getattribute__(self, "source")
        except AttributeError:
            source = None

        if source is not None:
            return getattr(source, name)

        # Provide sensible fallbacks for items that have no source document object
        # (fixture, rotation, command).  These mirror what the old mock classes provided.
        try:
            label = object.__getattribute__(self, "label")
        except AttributeError:
            label = "Unknown"

        _fallbacks = {
            "Name": label,
            "InList": [],
        }
        if name in _fallbacks:
            return _fallbacks[name]

        raise AttributeError(f"'{type(self).__name__}' object has no attribute '{name}'")


def needsTcOp(oldTc: Any, newTc: Any) -> bool:
    return (
        oldTc is None
        or oldTc.ToolNumber != newTc.ToolNumber
        or oldTc.SpindleSpeed != newTc.SpindleSpeed
        or oldTc.SpindleDir != newTc.SpindleDir
    )


def _wrap_tc(tc: Any) -> Postable:
    """Wrap a FreeCAD ToolController document object in a Postable.

    Always generates the toolchange path from TC attributes to ensure commands are
    present even if the document hasn't been recomputed (tc.Path may be empty).
    """
    from Path.Base.Generator import toolchange

    if tc.Path and tc.Path.Commands:
        path = Path.Path(tc.Path.Commands)
    else:
        try:
            spindle_dir = (
                tc.Tool.Proxy.get_spindle_direction()
                if tc.Tool
                else toolchange.SpindleDirection.OFF
            )
            commands = toolchange.generate(
                toolnumber=tc.ToolNumber,
                toollabel=tc.Label,
                spindlespeed=tc.SpindleSpeed if tc.SpindleSpeed else 0,
                spindledirection=spindle_dir,
            )
            path = Path.Path(commands)
        except Exception:
            path = Path.Path([Path.Command("M6", {"T": int(tc.ToolNumber)})])

    return Postable(
        item_type="tool_controller",
        label=tc.Label,
        path=path,
        source=tc,
        data={"tool_number": tc.ToolNumber},
    )


def _wrap_op(op: Any) -> Postable:
    """Wrap a FreeCAD operation document object in a Postable.

    Creates a safe wrapper that copies essential operation data (path, ToolController)
    so downstream postprocessing code can read from the copy rather than the live
    document object. This prevents postprocessing from accidentally marking operations
    dirty.

    Data keys populated:
        "tool_controller" (Postable) - Present when the operation has a ToolController.
        "annotations" (dict) - The operation-level annotations (op.Path.Annotations).
    """
    # The pipeline replaces `path` several times, so keep the operation-level
    # annotations in `data`, where they stay for the life of the Postable.
    data = {"annotations": dict(op.Path.Annotations) if op.Path else {}}
    raw_tc = PathUtil.toolControllerForOp(op)
    if raw_tc is not None:
        data["tool_controller"] = _wrap_tc(raw_tc)

    # For a don't-interpret-text-blob: data={'str': blob}
    return Postable(
        item_type="operation",
        label=op.Label,
        path=Path.Path(op.Path.Commands) if op.Path else Path.Path([]),
        source=op,
        data=data,
    )


def create_fixture_setup(processor: Any, order: int, fixture: str) -> Postable:
    c1 = Path.Command(fixture)
    commands = [c1]

    if order != 0:
        # measured from the Job's zero, as the operations are
        clearance_z = (
            processor._job.Stock.Shape.BoundBox.ZMax
            + processor._job.SetupSheet.ClearanceHeightOffset.Value
            - zeroPlacement(processor._job).Base.z
        )
        commands.append(Path.Command(f"G0 Z{clearance_z}"))

    postable = Postable(
        item_type="fixture",
        label="Fixture",
        path=Path.Path(commands),
        source=None,
    )
    return postable


def build_postlist_by_fixture(processor: Any) -> list:
    """Build postlist ordered by fixture (work coordinate system).

    Wraps operations early to prevent accessing live document objects, which can
    mark operations dirty during postprocessing.

    Args:
        processor: The postprocessor object with job and operations

    Returns:
        List of tuples: [(fixture_name, [postable_items])]
    """
    Path.Log.debug("Ordering by Fixture")
    postlist = []
    wcslist = _get_effective_fixtures(processor)
    currTc = None

    for index, f in enumerate(wcslist):
        sublist = [create_fixture_setup(processor, index, f)]

        for obj in processor._operations:
            if not PathUtil.activeForOp(obj):
                continue

            # Wrap early: all further access uses the Postable copy, not the raw document object.
            wrapped_op = _wrap_op(obj)

            tc_postable = wrapped_op.ToolController
            if tc_postable is not None:
                if needsTcOp(currTc, tc_postable):
                    sublist.append(_wrap_tc(tc_postable.source))
                    Path.Log.debug(f"Appending TC: {tc_postable.source.Name}")
                    currTc = tc_postable
            sublist.append(wrapped_op)

        postlist.append((f, sublist))

    return postlist


def build_postlist_by_tool(processor: Any) -> list:
    """Build postlist ordered by tool.

    Groups operations by tool controller to minimize tool changes. Wraps operations
    early to prevent accessing live document objects.

    Args:
        processor: The postprocessor object with job and operations

    Returns:
        List of tuples: [(tool_name, [postable_items])]
    """
    Path.Log.debug("Ordering by Tool")
    postlist = []
    wcslist = _get_effective_fixtures(processor)
    toolstring = "None"
    currTc = None

    fixturelist = []
    for index, f in enumerate(wcslist):
        fixturelist.append(create_fixture_setup(processor, index, f))

    curlist = []
    sublist = []

    def commitToPostlist():
        if len(curlist) > 0:
            for fixture in fixturelist:
                sublist.append(fixture)
                # each its own: the post's steps change an item's path in place
                sublist.extend(_wrap_op(op.source) for op in curlist)
            postlist.append((toolstring, sublist))

    Path.Log.track(processor._job.PostProcessorOutputFile)
    for _, obj in enumerate(processor._operations):
        Path.Log.track(obj.Label)

        if not PathUtil.activeForOp(obj):
            Path.Log.track()
            continue

        # Wrap early: all further access uses the Postable copy, not the raw document object.
        wrapped_op = _wrap_op(obj)
        tc_postable = wrapped_op.ToolController

        if tc_postable is None or not needsTcOp(currTc, tc_postable):
            curlist.append(wrapped_op)
        else:
            commitToPostlist()

            sublist = [_wrap_tc(tc_postable.source)]
            curlist = [wrapped_op]
            currTc = tc_postable

            if "%T" in processor._job.PostProcessorOutputFile:
                toolstring = f"{tc_postable.data['tool_number']}"
            else:
                toolstring = re.sub(r"[^\w\d-]", "_", tc_postable.label)

    commitToPostlist()

    return postlist


def build_postlist_by_operation(processor: Any) -> list:
    """Build postlist ordered by operation.

    Creates separate sections for each operation with all fixtures. Wraps operations
    early to prevent accessing live document objects.

    Args:
        processor: The postprocessor object with job and operations

    Returns:
        List of tuples: [(operation_name, [postable_items])]
    """
    Path.Log.debug("Ordering by Operation")
    postlist = []
    wcslist = _get_effective_fixtures(processor)
    currTc = None

    for obj in processor._operations:
        if not PathUtil.activeForOp(obj):
            continue

        # Wrap early: all further access uses the Postable copy, not the raw document object.
        wrapped_op = _wrap_op(obj)
        Path.Log.debug(f"obj: {wrapped_op.label}")

        sublist = []

        for index, f in enumerate(wcslist):
            sublist.append(create_fixture_setup(processor, index, f))

            tc_postable = wrapped_op.ToolController
            if tc_postable is not None:
                if processor._job.SplitOutput or needsTcOp(currTc, tc_postable):
                    sublist.append(_wrap_tc(tc_postable.source))
                    currTc = tc_postable
            # each its own: the post's steps change an item's path in place
            sublist.append(_wrap_op(obj))

        postlist.append((wrapped_op.label, sublist))

    return postlist


def buildPostList(processor: Any) -> List[Tuple[str, List]]:
    """Build ordered list of postables for postprocessing.

    Determines ordering strategy based on job.OrderOutputBy and delegates to
    appropriate builder function. All operations are wrapped early to prevent
    accessing live document objects.

    Args:
        processor: The postprocessor object with job and operations

    Returns:
        List of tuples: [(section_name, [postable_items])]
    """
    orderby = processor._job.OrderOutputBy
    Path.Log.debug(f"Ordering by {orderby}")

    if orderby == "Fixture":
        postlist = build_postlist_by_fixture(processor)
    elif orderby == "Tool":
        postlist = build_postlist_by_tool(processor)
    elif orderby == "Operation":
        postlist = build_postlist_by_operation(processor)
    else:
        raise ValueError(f"Unknown order: {orderby}")

    Path.Log.debug(f"Postlist: {postlist}")

    if processor._job.SplitOutput:
        final_postlist = postlist
    else:
        final_postlist = [("allitems", [item for sublist in postlist for item in sublist[1]])]

    return final_postlist
