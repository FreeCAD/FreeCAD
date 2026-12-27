# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Billy Huddleston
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

from PySide import QtGui, QtCore
import FreeCAD
import Path
import json
from typing import Optional, Dict, List, Tuple, Any, Iterable, get_origin, get_args
from dataclasses import dataclass, field as dc_field, fields
from enum import Enum
from Machine.models.machine import (
    Machine,
    MachineFactory,
    LinearAxis,
    RotaryAxis,
    Toolhead,
    ToolheadType,
    AxisRole,
    WrapStrategy,
    RotationStrategy,
)
from Path.Main.Gui.Editor import CodeEditor
from Path.Post.Processor import (
    PostProcessor,
    PostProcessorFactory,
    SCOPE_JOB,
    SCOPE_MACHINE,
    properties_in_scope,
)
from Machine.ui.editor.postprocessor_properties import PostProcessorPropertyManager
from Machine.ui.editor.output_options_layout import build_output_options
from Machine.models.validate import Severity, validate_machine
import re

translate = FreeCAD.Qt.translate

debug = False
if debug:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


# ============================================================================
# Post processor swap: plan, validate, choose, apply
# ============================================================================

SCOPE_PROCESSING = "processing"
SCOPE_PROPERTY = "property"

# Why a row is in the plan.
SOURCE_POST = "post"  # the new post supplies a different value than the machine has
SOURCE_RESET = "reset"  # the new post has no opinion; the machine differs from the global default

# Who is responsible for the difference shown in a row.
CHANGED_BY_POST = "post"  # new post supplies the value, or the current value is the old post's
CHANGED_BY_USER = "user"  # the current value is the user's own edit


@dataclass
class PostSwapChange:
    scope: str  # SCOPE_PROCESSING | SCOPE_PROPERTY
    key: str  # ProcessingOptions field name, or property name
    label: str
    current: Any
    target: Any  # validated and translated from raw values if needed
    source: str  # SOURCE_POST | SOURCE_RESET
    help: str = ""
    stored: bool = True  # property only: False if the machine had no saved value
    changed_by: str = CHANGED_BY_POST  # CHANGED_BY_POST | CHANGED_BY_USER
    overwrites_user: bool = False  # applying a post value would replace a user edit


@dataclass
class PostSwapPlan:
    changes: List[PostSwapChange] = dc_field(default_factory=list)
    errors: List[str] = dc_field(default_factory=list)


def _is_number(value: Any) -> bool:
    return isinstance(value, (int, float)) and not isinstance(value, bool)


def translate_processing_value(name: str, global_default: Any, value: Any) -> Any:
    """Translate raw value into a ProcessingOptions field name

    global_default is the field's built-in default and gives the expected
    type.  Returns the value or raises ValueError.

    Enums accept a member, a raw value, or a member name, so a post author
    who writes the name "T_M6" instead of ToolChangeFormat.T_M6 still works.
    """
    if isinstance(global_default, Enum):
        enum_cls = type(global_default)
        if isinstance(value, enum_cls):
            return value
        # A member of an identically named enum loaded through another import path
        # is not an instance of enum_cls, so match foreign members by name/value too.
        if isinstance(value, Enum):
            if value.name in enum_cls.__members__:
                return enum_cls.__members__[value.name]
            value = value.value
        if isinstance(value, str):
            text = value.strip()
            if "." in text:  # "ToolChangeFormat.T_M6"
                text = text.rsplit(".", 1)[1]
            for member_name, member in enum_cls.__members__.items():
                if member_name == text or member_name.lower() == text.lower():
                    return member
        try:
            return enum_cls(value)
        except ValueError:
            pass
        valid = ", ".join(enum_cls.__members__)
        raise ValueError(f"{value!r} is not a valid {enum_cls.__name__} (valid: {valid})")

    if isinstance(global_default, bool):
        if isinstance(value, int) and value in (0, 1):
            return bool(value)
        raise ValueError(f"expected True or False, got {value!r}")

    if global_default is None or isinstance(global_default, tuple):
        # return_to: None or an (x, y, z) triple
        if value is None:
            return None
        if (
            isinstance(value, (tuple, list))
            and len(value) == 3
            and all(_is_number(v) for v in value)
        ):
            return tuple(float(v) for v in value)
        raise ValueError(f"expected None or an (x, y, z) triple of numbers, got {value!r}")

    if isinstance(global_default, int):
        if isinstance(value, int) and not isinstance(value, bool):
            return value
        raise ValueError(f"expected an integer, got {value!r}")

    if isinstance(global_default, float):
        if _is_number(value):
            return float(value)
        raise ValueError(f"expected a number, got {value!r}")

    if isinstance(global_default, str):
        if isinstance(value, str):
            return value
        raise ValueError(f"expected a string, got {value!r}")

    return value


def validate_property_value(prop: dict, value: Any) -> Any:
    """Validate value against one property-schema entry or raise ValueError."""
    ptype = prop.get("type")

    if ptype == "bool":
        if not isinstance(value, bool):
            raise ValueError(f"expected True or False, got {value!r}")
        return value

    if ptype in ("int", "float"):
        if not _is_number(value):
            raise ValueError(f"expected a number, got {value!r}")
        if ptype == "int":
            if isinstance(value, float) and not value.is_integer():
                raise ValueError(f"expected an integer, got {value!r}")
            value = int(value)
        else:
            value = float(value)
        lo, hi = prop.get("min"), prop.get("max")
        if lo is not None and value < lo:
            raise ValueError(f"{value!r} is below the minimum {lo!r}")
        if hi is not None and value > hi:
            raise ValueError(f"{value!r} is above the maximum {hi!r}")
        return value

    if ptype in ("str", "text", "file"):
        if not isinstance(value, str):
            raise ValueError(f"expected a string, got {value!r}")
        return value

    if ptype == "choice":
        allowed = [c[0] if isinstance(c, (tuple, list)) else c for c in prop.get("choices", [])]
        if allowed and value not in allowed:
            raise ValueError(f"{value!r} is not one of {allowed!r}")
        return value

    return value  # unknown type: nothing to check


def _processing_overrides(options: Iterable[Any], errors: List[str]) -> Dict[str, Any]:
    """Turn get_default_processing_options() output into {name: raw value}."""
    result: Dict[str, Any] = {}
    for opt in options or []:
        if not isinstance(opt, dict) or not opt.get("name") or "default" not in opt:
            msg = f"Malformed processing option entry: {opt!r}"
            Path.Log.error(msg)
            errors.append(msg)
            continue
        result[opt["name"]] = opt["default"]
    return result


def _schema_defaults(schema: Optional[Iterable[dict]]) -> Dict[str, dict]:
    return {p["name"]: p for p in (schema or []) if isinstance(p, dict) and p.get("name")}


def build_post_swap_plan(
    machine,
    new_options,
    new_schema,
    base_schema,
    old_options=None,
    old_schema=None,
    labels: Optional[Dict[str, str]] = None,
) -> PostSwapPlan:
    """Compare the machine's current settings with what the new post would bring.

    Args:
        machine: the Machine being edited (read only here).
        new_options: new post's get_default_processing_options().
        new_schema: new post's property schema, already filtered to the scopes
            the editor shows.
        base_schema: the common (base class) schema, same filtering; defines
            which new-post defaults count as overrides.
        old_options / old_schema: same for the post being replaced.  Used only
            to tell values left over from the old post apart from the user's
            own edits (PostSwapChange.changed_by).
        labels: optional {field name: display label}.

    A row appears only when applying it would change something.
    """
    labels = labels or {}
    plan = PostSwapPlan()

    _plan_processing(plan, machine, new_options, old_options, labels)
    _plan_properties(plan, machine, new_schema, base_schema, old_schema, labels)
    return plan


def _plan_processing(plan, machine, new_options, old_options, labels):
    processing = machine.processing
    global_defaults = type(processing)()  # built-in defaults, no post applied
    names = {f.name for f in fields(processing)}

    new_over = _processing_overrides(new_options, plan.errors)
    old_over = _processing_overrides(old_options, [])  # old post errors

    for name in new_over:
        if name not in names:
            msg = f"Unknown processing option {name!r} in post processor defaults"
            Path.Log.warning(msg)
            plan.errors.append(msg)

    for name in sorted(names):
        gdefault = getattr(global_defaults, name)
        current = getattr(processing, name)

        if name in new_over:
            try:
                target = translate_processing_value(name, gdefault, new_over[name])
            except ValueError as e:
                msg = f"Processing option {name!r}: {e}"
                Path.Log.error(msg)
                plan.errors.append(msg)
                continue  # leave this field as the user has it
            source = SOURCE_POST
        else:
            target = gdefault
            source = SOURCE_RESET

        # where the machine dialog was edited
        if current == gdefault:
            current_by = None
        else:
            current_by = CHANGED_BY_USER
            if name in old_over:
                try:
                    if current == translate_processing_value(name, gdefault, old_over[name]):
                        current_by = CHANGED_BY_POST
                except ValueError:
                    # The old post's own default is invalid, so it cannot be where this value
                    # came from: leave it attributed to the user.
                    pass

        if source == SOURCE_POST:
            changed_by = CHANGED_BY_POST
            overwrites = current_by == CHANGED_BY_USER
        else:
            changed_by = current_by or CHANGED_BY_USER
            overwrites = False

        if current != target:
            plan.changes.append(
                PostSwapChange(
                    scope=SCOPE_PROCESSING,
                    key=name,
                    label=labels.get(name, name),
                    current=current,
                    target=target,
                    source=source,
                    changed_by=changed_by,
                    overwrites_user=overwrites,
                )
            )


def _plan_properties(plan, machine, new_schema, base_schema, old_schema, labels):
    stored = machine.postprocessor_properties
    base = _schema_defaults(base_schema)
    old = _schema_defaults(old_schema)

    for name, prop in _schema_defaults(new_schema).items():
        try:
            target = validate_property_value(prop, prop.get("default"))
        except ValueError as e:
            msg = f"Property {name!r} default: {e}"
            Path.Log.error(msg)
            plan.errors.append(msg)
            continue

        is_stored = name in stored
        if is_stored:
            current = stored[name]
        elif name in old:
            current = old[name].get("default")
        elif name in base:
            current = base[name].get("default")
        else:
            continue  # no options to compare

        if current == target:
            continue

        # how the current value was set
        base_default = base[name].get("default") if name in base else None
        if name in base and current == base_default:
            current_by = None
        elif name in old and current == old[name].get("default"):
            current_by = CHANGED_BY_POST
        else:
            current_by = CHANGED_BY_USER

        is_override = name not in base or base_default != prop.get("default")
        if is_override:
            source, changed_by = SOURCE_POST, CHANGED_BY_POST
            overwrites = current_by == CHANGED_BY_USER
        else:
            source = SOURCE_RESET
            changed_by = current_by or CHANGED_BY_USER
            overwrites = False

        plan.changes.append(
            PostSwapChange(
                scope=SCOPE_PROPERTY,
                key=name,
                label=prop.get("label") or labels.get(name, name),
                current=current,
                target=target,
                source=source,
                help=prop.get("help", ""),
                stored=is_stored,
                changed_by=changed_by,
                overwrites_user=overwrites,
            )
        )


def apply_post_swap_changes(
    machine, accepted: Iterable[PostSwapChange], rejected: Iterable[PostSwapChange] = ()
) -> None:
    """Write the accepted changes to the machine.

    Rejected property rows whose value was never saved are pinned to the value
    the user had, so "keep current" survives the new post's different default.
    Each change is independent: one failure is logged and the rest still apply.
    """
    for change in accepted:
        try:
            if change.scope == SCOPE_PROCESSING:
                setattr(machine.processing, change.key, change.target)
            else:
                machine.postprocessor_properties[change.key] = change.target
        except Exception as e:  # defensive: values were validated in build_post_swap_plan
            Path.Log.error(f"Could not apply {change.key}: {e}")
    for change in rejected:
        if change.scope == SCOPE_PROPERTY and not change.stored:
            try:
                machine.postprocessor_properties[change.key] = change.current
            except Exception as e:
                Path.Log.error(f"Could not keep {change.key}: {e}")


def _format_post_swap_value(value) -> str:
    if isinstance(value, Enum):
        return value.name
    if isinstance(value, bool):
        return (
            translate("CAM_MachineEditor", "On") if value else translate("CAM_MachineEditor", "Off")
        )
    if value is None:
        return translate("CAM_MachineEditor", "(none)")
    if isinstance(value, str):
        return _format_post_swap_text(value)
    return str(value)


def _format_post_swap_text(value: str) -> str:
    """Display the post property using the display value, not the internal python name"""
    if value == "":
        return translate("CAM_MachineEditor", "(empty)")
    value = value.replace("\r\n", "\n")
    if "\n" in value:
        if value.startswith("\n"):
            value = "\u00b6" + value
        if value.endswith("\n"):
            value += "\u00b6"
        return value
    # One line: quote it only when spaces at the ends would otherwise be invisible.
    return repr(value) if value != value.strip() else value


def _post_swap_get_first_line(text: str) -> str:
    """The first line with content, plus an ellipsis if there is more for collapsed rows."""
    lines = text.split("\n")
    first = next((l for l in lines if l.strip(" \u00b6")), lines[0])
    return first + " \u2026" if len(lines) > 1 else first


def _post_swap_row_text(label, current, target, limit=20):
    """Return (from_text, to_text, two_line) for a popup row."""
    cur = _format_post_swap_value(current)
    tgt = _format_post_swap_value(target)
    multiline = "\n" in cur or "\n" in tgt
    return cur, tgt, multiline or len(f"{label}: {cur} \u2192 {tgt}") > limit


# Dark grey with light text, so the old value reads the same on light and dark themes.
POST_SWAP_OLD_STYLE = (
    "background-color: #3a3a3a; color: #f2f2f2; border-radius: 3px; padding: 2px 5px;"
)
POST_SWAP_NEW_STYLE = "padding: 2px 5px;"


class _PostSwapValueLabel(QtGui.QLabel):
    """One value line.  Wraps when expanded, shows a single elided line when collapsed.

    The old value is drawn in a tinted box; the new value is bold.
    """

    def __init__(self, text, is_new, tooltip="", parent=None):
        super().__init__(parent)
        self._text = text
        self._collapsed = False
        self._rendered_width = -1
        self.setTextFormat(QtCore.Qt.PlainText)
        self.setStyleSheet(POST_SWAP_NEW_STYLE if is_new else POST_SWAP_OLD_STYLE)
        if is_new:
            font = self.font()
            font.setBold(True)
            self.setFont(font)
        self.setWordWrap(True)
        self.setMinimumWidth(40)
        self.setSizePolicy(QtGui.QSizePolicy.Ignored, QtGui.QSizePolicy.Preferred)
        if tooltip:
            self.setToolTip(tooltip)
        self._render()

    def set_collapsed(self, collapsed: bool):
        self._collapsed = collapsed
        self.setWordWrap(not collapsed)
        self._rendered_width = -1
        self._render()
        self.updateGeometry()

    def _render(self):
        if not self._collapsed:
            out_text = re.sub(r"([/\\,;:_.\-])", "\\1\u200b", self._text)
            self.setText(out_text)
            return
        metrics = QtGui.QFontMetrics(self.font())
        available = max(self.width() - 14, 20)  # minus the label's padding
        self._rendered_width = self.width()
        # Add zero-width spaces so long unbroken values (paths, lists) can wrap.
        self.setText(
            metrics.elidedText(
                _post_swap_get_first_line(self._text), QtCore.Qt.ElideMiddle, available
            )
        )

    def resizeEvent(self, event):
        super().resizeEvent(event)
        if self._collapsed and self.width() != self._rendered_width:
            self._render()


class _PostSwapNameLabel(QtGui.QLabel):
    """Fixed-width, wrapping parameter name.  Clicking it toggles its checkbox."""

    def __init__(self, text, checkbox, parent=None):
        super().__init__(text, parent)
        self._checkbox = checkbox
        self.setWordWrap(True)
        self.setFixedWidth(190)
        self.setSizePolicy(QtGui.QSizePolicy.Fixed, QtGui.QSizePolicy.Preferred)

    def mouseReleaseEvent(self, event):
        if event.button() == QtCore.Qt.LeftButton:
            self._checkbox.toggle()
        super().mouseReleaseEvent(event)


class PostSwapDialog(QtGui.QDialog):
    """Checklist of differences between the machine and the new post's defaults.

    After exec_() returns Accepted, accepted_changes() gives the checked rows.
    """

    def __init__(self, plan: PostSwapPlan, new_post: str, parent=None):
        super().__init__(parent)
        self.setWindowTitle(translate("CAM_MachineEditor", "Switch Post Processor"))
        self.setMinimumWidth(560)
        self.resize(720, 520)
        self._items: List[Tuple[QtGui.QCheckBox, PostSwapChange]] = []

        layout = QtGui.QVBoxLayout(self)

        intro = translate(
            "CAM_MachineEditor",
            "Switching to '{post}' changes the settings below. Checked items will be "
            "changed; unchecked items keep their current value.",
        ).format(post=new_post)
        label = QtGui.QLabel(intro)
        label.setWordWrap(True)
        layout.addWidget(label)

        buttons = QtGui.QHBoxLayout()
        all_btn = QtGui.QPushButton(translate("CAM_MachineEditor", "All"))
        none_btn = QtGui.QPushButton(translate("CAM_MachineEditor", "None"))
        keep_btn = QtGui.QPushButton(translate("CAM_MachineEditor", "Keep user changes"))
        keep_btn.setToolTip(
            translate(
                "CAM_MachineEditor",
                "Check only what the post processor changed, leaving everything you set "
                "yourself as it is",
            )
        )
        all_btn.clicked.connect(lambda: self._set_all(True))
        none_btn.clicked.connect(lambda: self._set_all(False))
        keep_btn.clicked.connect(self._keep_user_changes)
        buttons.addWidget(all_btn)
        buttons.addWidget(none_btn)
        buttons.addWidget(keep_btn)
        buttons.addStretch()
        layout.addLayout(buttons)

        # Scrollable list
        container = QtGui.QWidget()
        box = QtGui.QVBoxLayout(container)
        groups = [
            (
                SCOPE_PROCESSING,
                SOURCE_POST,
                translate("CAM_MachineEditor", "Processing options set by the new post"),
            ),
            (
                SCOPE_PROCESSING,
                None,
                translate("CAM_MachineEditor", "Processing options: reset to global default"),
            ),
            (
                SCOPE_PROPERTY,
                SOURCE_POST,
                translate("CAM_MachineEditor", "Post properties set by the new post"),
            ),
            (
                SCOPE_PROPERTY,
                None,
                translate("CAM_MachineEditor", "Post properties: reset to global default"),
            ),
        ]
        # One grid for every section so the columns line up between sections:
        # [expand toggle] [checkbox] [parameter name, fixed width, wraps] [old / new] [who]
        grid = QtGui.QGridLayout()
        grid.setHorizontalSpacing(10)
        grid.setVerticalSpacing(4)
        grid.setColumnStretch(3, 1)
        grid_row = 0
        for scope, source, title in groups:
            rows = [
                c
                for c in plan.changes
                if c.scope == scope and ((c.source == SOURCE_POST) == (source == SOURCE_POST))
            ]
            if not rows:
                continue
            header = QtGui.QLabel(f"<b>{title}</b>")
            grid.addWidget(header, grid_row, 0, 1, 5)
            grid_row += 1
            for change in rows:
                from_text, to_text, two_line = _post_swap_row_text(
                    change.label, change.current, change.target
                )
                full = f"{change.help or change.key}\n{from_text}\n{to_text}"

                cb = QtGui.QCheckBox()
                cb.setChecked(True)  # take every change unless the user unchecks it
                cb.setToolTip(full)
                name = _PostSwapNameLabel(f"{change.label}:", cb)
                name.setToolTip(full)

                if change.changed_by == CHANGED_BY_USER:
                    tag_text = translate("CAM_MachineEditor", "changed by user")
                else:
                    tag_text = translate("CAM_MachineEditor", "changed by post processor")
                if change.overwrites_user:
                    tag_text += "\n" + translate("CAM_MachineEditor", "(replaces your change)")
                tag = QtGui.QLabel(tag_text)
                tag.setAlignment(QtCore.Qt.AlignRight | QtCore.Qt.AlignTop)
                font = tag.font()
                font.setItalic(True)
                tag.setFont(font)
                tag.setMinimumWidth(tag.sizeHint().width())
                tag.setToolTip(full)

                span = 2 if two_line else 1
                top = QtCore.Qt.AlignTop
                grid.addWidget(cb, grid_row, 1, span, 1, top)
                grid.addWidget(name, grid_row, 2, span, 1, top)
                grid.addWidget(tag, grid_row, 4, span, 1)

                if not two_line:
                    old_label = QtGui.QLabel(from_text)
                    old_label.setStyleSheet(POST_SWAP_OLD_STYLE)
                    new_label = QtGui.QLabel(to_text)
                    new_label.setStyleSheet(POST_SWAP_NEW_STYLE)
                    bold = new_label.font()
                    bold.setBold(True)
                    new_label.setFont(bold)
                    for lab in (old_label, new_label):
                        lab.setTextFormat(QtCore.Qt.PlainText)
                        lab.setToolTip(full)
                    pair = QtGui.QHBoxLayout()
                    pair.setContentsMargins(0, 0, 0, 0)
                    pair.setSpacing(6)
                    pair.addWidget(old_label)
                    pair.addWidget(new_label)
                    pair.addStretch()
                    grid.addLayout(pair, grid_row, 3)
                else:
                    old_label = _PostSwapValueLabel(from_text, False, tooltip=full)
                    new_label = _PostSwapValueLabel(to_text, True, tooltip=full)
                    grid.addWidget(old_label, grid_row, 3)
                    grid.addWidget(new_label, grid_row + 1, 3)

                    if (
                        "\n" in from_text
                        or "\n" in to_text
                        or max(len(from_text), len(to_text))
                        > 40  # lines longer than this are collapsed by default
                    ):
                        toggle = QtGui.QToolButton()
                        toggle.setAutoRaise(True)
                        toggle.setCheckable(True)
                        toggle.setToolTip(
                            translate("CAM_MachineEditor", "Show or hide the full values")
                        )

                        def on_toggled(expanded, t=toggle, labels=(old_label, new_label)):
                            t.setArrowType(
                                QtCore.Qt.DownArrow if expanded else QtCore.Qt.RightArrow
                            )
                            for lab in labels:
                                lab.set_collapsed(not expanded)

                        toggle.toggled.connect(on_toggled)
                        on_toggled(False)  # long values start collapsed
                        grid.addWidget(toggle, grid_row, 0, span, 1, top)
                grid_row += span
                self._items.append((cb, change))
        box.addLayout(grid)
        box.addStretch()

        scroll = QtGui.QScrollArea()
        scroll.setWidgetResizable(True)
        scroll.setHorizontalScrollBarPolicy(QtCore.Qt.ScrollBarAlwaysOff)
        scroll.setWidget(container)
        layout.addWidget(scroll, 1)

        if plan.errors:
            warn = QtGui.QLabel(
                translate("CAM_MachineEditor", "Ignored (invalid) defaults from the post:")
                + "\n"
                + "\n".join(f"\u2022 {e}" for e in plan.errors)
            )
            warn.setWordWrap(True)
            layout.addWidget(warn)

        bb = QtGui.QDialogButtonBox(QtGui.QDialogButtonBox.Ok | QtGui.QDialogButtonBox.Cancel)
        bb.button(QtGui.QDialogButtonBox.Ok).setText(translate("CAM_MachineEditor", "Switch"))
        bb.accepted.connect(self.accept)
        bb.rejected.connect(self.reject)
        bottom = QtGui.QHBoxLayout()
        legend = QtGui.QLabel(translate("CAM_MachineEditor", "dark grey box is old value"))
        legend.setStyleSheet("font-style: italic;")
        bottom.addWidget(legend)
        bottom.addStretch()
        bottom.addWidget(bb)
        layout.addLayout(bottom)

    def _set_all(self, checked: bool):
        for cb, _ in self._items:
            cb.setChecked(checked)

    def _keep_user_changes(self):
        """Check what the post processor changed; leave the user's own values alone.

        That excludes rows that would reset a user edit, and post values that would
        replace one.
        """
        for cb, change in self._items:
            cb.setChecked(change.changed_by == CHANGED_BY_POST and not change.overwrites_user)

    def accepted_changes(self):
        return [change for cb, change in self._items if cb.isChecked()]

    def rejected_changes(self):
        return [change for cb, change in self._items if not cb.isChecked()]


class _VerticalScrollArea(QtGui.QScrollArea):
    """Scroll area that scrolls only vertically.

    It is never narrower than its contents, so the vertical scrollbar does
    not also bring up a horizontal one.
    """

    def minimumSizeHint(self):
        hint = super().minimumSizeHint()
        if self.widget() is not None:
            width = self.widget().minimumSizeHint().width()
            width += self.verticalScrollBar().sizeHint().width() + 2 * self.frameWidth()
            hint.setWidth(max(hint.width(), width))
        return hint

    def eventFilter(self, obj, event):
        # Contents changed size, e.g. new axis pages: ask the dialog for room again
        if obj is self.widget() and event.type() == QtCore.QEvent.LayoutRequest:
            self.updateGeometry()
        return super().eventFilter(obj, event)


class DataclassGUIGenerator:
    """Generates Qt widgets dynamically from dataclass definitions.

    This class introspects dataclass fields and creates appropriate GUI widgets
    based on field types. It supports nested dataclasses, creating grouped layouts
    for better organization.
    """

    # Fields that should use multi-line text editors instead of single-line
    MULTILINE_FIELDS = {
        "preamble",
        "postamble",
        "pre_job",
        "post_job",
        "pre_operation",
        "post_operation",
        "pre_tool_change",
        "post_tool_change",
        "tool_return",
        "pre_fixture_change",
        "post_fixture_change",
        "pre_rotary_move",
        "post_rotary_move",
        "pre_toolhead_change",
        "post_toolhead_change",
        "safetyblock",
        "drill_cycles_to_translate",
        "suppress_commands",
    }

    # Field display name overrides
    FIELD_LABELS = {
        # Legacy labels (for backward compatibility) - non-conflicting only
        "blank_lines": translate("CAM_MachineEditor", "Include Blank Lines"),
        "path_labels": translate("CAM_MachineEditor", "Path Labels"),
        "machine_name": translate("CAM_MachineEditor", "Include Machine Name"),
        "output_double_parameters": translate("CAM_MachineEditor", "Output Duplicate Axis Values"),
        "doubles": translate("CAM_MachineEditor", "Output Duplicate Axis Values"),
        "adaptive": translate("CAM_MachineEditor", "Adaptive Output"),
        "axis_precision": translate("CAM_MachineEditor", "Axis Precision"),
        "feed_precision": translate("CAM_MachineEditor", "Feed Precision"),
        "toolhead_decimals": translate("CAM_MachineEditor", "Toolhead Decimals"),
        "comment_symbol": translate("CAM_MachineEditor", "Comment Symbol"),
        "modal": translate("CAM_MachineEditor", "Modal Output (Suppress Repeats)"),
        "translate_drill_cycles": translate("CAM_MachineEditor", "Translate Drill Cycles"),
        "translate_rapid_moves": translate("CAM_MachineEditor", "Translate Rapid Moves"),
        "split_arcs": translate("CAM_MachineEditor", "Split Arcs"),
        "xy_before_z_after_tool_change": translate(
            "CAM_MachineEditor", "XY Before Z After Tool Change"
        ),
        "show_editor": translate("CAM_MachineEditor", "Show Editor After Generation"),
        "list_tools_in_preamble": translate("CAM_MachineEditor", "List Tools in Preamble"),
        "show_machine_units": translate("CAM_MachineEditor", "Show Machine Units"),
        "show_operation_labels": translate("CAM_MachineEditor", "Show Operation Labels"),
        "tool_before_change": translate("CAM_MachineEditor", "Output T Before M6"),
        "chipbreaking_amount": translate("CAM_MachineEditor", "Chipbreaking Amount (mm)"),
        "toolhead_wait": translate("CAM_MachineEditor", "Toolhead Wait Time (seconds)"),
        "postprocessor_file_name": translate("CAM_MachineEditor", "Post Processor"),
        "postprocessor_args": translate("CAM_MachineEditor", "Post Processor Arguments"),
        "use_tlo": translate("CAM_MachineEditor", "Use Tool Length Offset"),
        "output_tool_length_offset": translate(
            "CAM_MachineEditor", "Output Tool Length Offset (G43)"
        ),
        "remote_post": translate("CAM_MachineEditor", "Enable Remote Posting"),
        "stop_toolhead_for_tool_change": translate(
            "CAM_MachineEditor", "Stop Toolhead for Tool Change"
        ),
        "enable_coolant": translate("CAM_MachineEditor", "Enable Coolant"),
        "enable_machine_specific_commands": translate(
            "CAM_MachineEditor", "Enable Machine-Specific Commands"
        ),
        # New nested structure labels
        "units": translate("CAM_MachineEditor", "Output Units"),
        "header": translate("CAM_MachineEditor", "Header Options"),
        "comments": translate("CAM_MachineEditor", "Comment Options"),
        "formatting": translate("CAM_MachineEditor", "Formatting Options"),
        "precision": translate("CAM_MachineEditor", "Precision Options"),
        "duplicates": translate("CAM_MachineEditor", "Duplicate Output Options"),
        "output_header": translate("CAM_MachineEditor", "Output Header"),
        # Header field labels
        "include_date": translate("CAM_MachineEditor", "Include Date"),
        "include_description": translate("CAM_MachineEditor", "Include Description"),
        "include_document_name": translate("CAM_MachineEditor", "Include Document Name"),
        "include_machine_name": translate("CAM_MachineEditor", "Include Machine Name"),
        "include_project_file": translate("CAM_MachineEditor", "Include Project File"),
        "include_units": translate("CAM_MachineEditor", "Include Units"),
        "include_tool_list": translate("CAM_MachineEditor", "Include Tool List"),
        "include_fixture_list": translate("CAM_MachineEditor", "Include Fixture List"),
        # Comment field labels
        "enabled": translate("CAM_MachineEditor", "Enable Comments"),
        "symbol": translate("CAM_MachineEditor", "Comment Symbol"),
        "include_operation_labels": translate("CAM_MachineEditor", "Include Operation Labels"),
        "include_blank_lines": translate("CAM_MachineEditor", "Include Blank Lines"),
        "output_bcnc_comments": translate("CAM_MachineEditor", "Output bCNC Comments"),
        # Formatting field labels
        "line_numbers": translate("CAM_MachineEditor", "Line Numbers"),
        "line_number_start": translate("CAM_MachineEditor", "Line Number Start"),
        "line_number_prefix": translate("CAM_MachineEditor", "Line Number Prefix"),
        "line_increment": translate("CAM_MachineEditor", "Line Increment"),
        "command_space": translate("CAM_MachineEditor", "Command Space"),
        "end_of_line_chars": translate("CAM_MachineEditor", "End of Line Chars"),
        # Precision field labels
        "axis": translate("CAM_MachineEditor", "Axis Precision"),
        "feed": translate("CAM_MachineEditor", "Feed Precision"),
        "toolhead": translate("CAM_MachineEditor", "Toolhead Precision"),
        # Duplicate field labels
        "commands": translate("CAM_MachineEditor", "Duplicate Commands"),
        "parameters": translate("CAM_MachineEditor", "Duplicate Parameters"),
        # Kinematics field labels
        "kinematics": translate("CAM_MachineEditor", "Kinematics"),
        "base_frame": translate("CAM_MachineEditor", "Base Frame"),
        "origin": translate("CAM_MachineEditor", "Origin"),
        "orientation_quaternion": translate("CAM_MachineEditor", "Orientation Quaternion"),
        "tcp_supported": translate("CAM_MachineEditor", "TCP Supported"),
        "rotation_strategy": translate("CAM_MachineEditor", "Rotation Strategy"),
        "notes": translate("CAM_MachineEditor", "Kinematics Notes"),
        # Axis field labels
        "role": translate("CAM_MachineEditor", "Role"),
        "parent": translate("CAM_MachineEditor", "Parent Axis"),
        "sequence": translate("CAM_MachineEditor", "Sequence"),
        "joint_origin": translate("CAM_MachineEditor", "Joint Origin"),
        "joint_axis": translate("CAM_MachineEditor", "Joint Axis"),
        "solution_preference": translate("CAM_MachineEditor", "Solution Preference"),
        "allow_flip": translate("CAM_MachineEditor", "Allow Flip"),
        "wrap_strategy": translate("CAM_MachineEditor", "Wrap Strategy"),
    }

    # Field tooltips, shown on the field and its label
    FIELD_TOOLTIPS = {
        "xy_before_z_after_tool_change": translate(
            "CAM_MachineEditor",
            "After a tool change, the first XY rapid goes before the Z rapids, so the tool moves "
            "over the part before it comes down. Only rapids are reordered.\n\n"
            "This assumes the tool change leaves the tool at a safe height. Leave it off if it "
            "does not, such as a manual change that only pauses the program (M0), or a machine "
            "that homes Z at the bottom.",
        ),
    }

    @staticmethod
    def get_field_label(field_name: str) -> str:
        """Get a human-readable label for a field name."""
        if field_name in DataclassGUIGenerator.FIELD_LABELS:
            return DataclassGUIGenerator.FIELD_LABELS[field_name]
        # Convert snake_case to Title Case
        return " ".join(word.capitalize() for word in field_name.split("_"))

    @staticmethod
    def _get_enum_tooltip(combo: QtGui.QComboBox) -> None:
        """Show the selected enum member's tooltip if it has a tooltip parameter
        otherwise use the combo box's tooltip"""
        member = combo.itemData(combo.currentIndex())
        if hasattr(member, "tooltip"):
            combo.setToolTip(member.tooltip or "")

    @staticmethod
    def create_widget_for_field(
        field_name: str, field_type: type, current_value: Any
    ) -> QtGui.QWidget:
        """Create an appropriate widget for a dataclass field.

        Args:
            field_name: Name of the field
            field_type: Type annotation of the field
            current_value: Current value of the field

        Returns:
            Tuple of (widget, getter_function) where getter returns the current value
        """
        origin = get_origin(field_type)

        # Handle Optional types
        if origin is type(None) or (origin and str(origin).startswith("typing.Union")):
            args = get_args(field_type)
            if args:
                # Get the non-None type
                field_type = next((arg for arg in args if arg is not type(None)), args[0])
                origin = get_origin(field_type)

        # Boolean -> Checkbox
        if field_type is bool:
            widget = QtGui.QCheckBox()
            widget.setChecked(current_value if current_value is not None else False)
            widget.value_getter = lambda: widget.isChecked()
            return widget

        # Enum -> ComboBox
        if isinstance(field_type, type) and issubclass(field_type, Enum):
            widget = QtGui.QComboBox()
            for member in field_type:
                # Enums can have ``label`` or ``tooltip`` properties; fall back to the value
                text = getattr(member, "label", None)
                if text is None:
                    text = member.value if hasattr(member, "value") else str(member)
                widget.addItem(str(text), member)
                tooltip = getattr(member, "tooltip", None)
                if tooltip:
                    widget.setItemData(widget.count() - 1, tooltip, QtCore.Qt.ToolTipRole)
            if current_value:
                index = widget.findData(current_value)
                if index >= 0:
                    widget.setCurrentIndex(index)
            widget.value_getter = lambda: widget.itemData(widget.currentIndex())
            DataclassGUIGenerator._get_enum_tooltip(widget)
            widget.currentIndexChanged.connect(
                lambda _i, w=widget: DataclassGUIGenerator._get_enum_tooltip(w)
            )
            return widget

        # List[str] -> Multi-line text area
        if origin is list:
            args = get_args(field_type)
            if args and args[0] is str:
                widget = QtGui.QPlainTextEdit()
                widget.setMaximumHeight(100)
                if current_value:
                    widget.setPlainText("\n".join(current_value))
                else:
                    widget.setPlainText("")
                widget.value_getter = lambda: [
                    line.strip() for line in widget.toPlainText().split("\n") if line.strip()
                ]
                return widget

        # Int -> SpinBox
        if field_type is int:
            widget = QtGui.QSpinBox()
            widget.setRange(-999999, 999999)
            widget.setValue(current_value if current_value is not None else 0)
            widget.value_getter = lambda: widget.value()
            return widget

        # Float -> DoubleSpinBox
        if field_type is float:
            widget = QtGui.QDoubleSpinBox()
            widget.setRange(-999999.0, 999999.0)
            widget.setDecimals(4)
            widget.setValue(current_value if current_value is not None else 0.0)
            widget.value_getter = lambda: widget.value()
            return widget

        # String -> LineEdit or PlainTextEdit
        if field_type is str:
            if field_name in DataclassGUIGenerator.MULTILINE_FIELDS:
                widget = QtGui.QPlainTextEdit()
                widget.setMaximumHeight(100)
                widget.setPlainText(current_value if current_value else "")
                widget.value_getter = lambda: widget.toPlainText()
            else:
                widget = QtGui.QLineEdit()
                widget.setText(current_value if current_value else "")
                widget.value_getter = lambda: widget.text()
            return widget

        # Fallback to string representation
        widget = QtGui.QLineEdit()
        widget.setText(str(current_value) if current_value is not None else "")
        widget.value_getter = lambda: widget.text()
        return widget

    @staticmethod
    def create_group_for_dataclass(
        dataclass_instance: Any, group_title: str
    ) -> tuple[QtGui.QGroupBox, Dict[str, QtGui.QWidget]]:
        """Create a QGroupBox with widgets for all fields in a dataclass.

        Args:
            dataclass_instance: Instance of a dataclass
            group_title: Title for the group box

        Returns:
            Tuple of (QGroupBox, dict mapping field_name to widget)
        """
        group = QtGui.QGroupBox(group_title)
        layout = QtGui.QFormLayout(group)
        widgets = {}

        for field in fields(dataclass_instance):
            # Skip private fields and complex types we don't handle
            if field.name.startswith("_"):
                continue

            current_value = getattr(dataclass_instance, field.name)
            field_type = field.type

            # Skip parameter_functions and other callable/complex types
            if field.name in ["parameter_functions", "parameter_order"]:
                continue

            widget = DataclassGUIGenerator.create_widget_for_field(
                field.name, field_type, current_value
            )

            label = DataclassGUIGenerator.get_field_label(field.name)
            layout.addRow(label, widget)
            tooltip = DataclassGUIGenerator.FIELD_TOOLTIPS.get(field.name)
            if tooltip:
                # Rich text so Qt wraps it
                tooltip = QtGui.Qt.convertFromPlainText(tooltip, QtCore.Qt.WhiteSpaceNormal)
                widget.setToolTip(tooltip)
                layout.labelForField(widget).setToolTip(tooltip)
            widgets[field.name] = widget

        return group, widgets


# The community machine collection, by its Addon Manager catalog name.  The addon
# installs into a Mod directory of the same name, which is the namespace in the template tree.
MACHINES_ADDON = "Machines"
MACHINES_ADDON_URL = "https://github.com/FreeCAD/Machines"
MACHINES_ADDON_HINT_PARAM = "ShowMachinesAddonHint"


def machines_addon_hint_wanted(addon_tree, enabled) -> bool:
    """True if the hint for the Machines addon should show.

    addon_tree is the result of MachineFactory.get_addon_machine_tree().
    enabled is False after the user dismissed the hint.
    """
    return enabled and not any(namespace == MACHINES_ADDON for namespace, _ in addon_tree)


class MachineEditorDialog(QtGui.QDialog):
    """A dialog to edit machine JSON assets with proper form fields."""

    # Todo - Make this a json schema driven form in the future
    MACHINE_TYPES = {
        "custom": {
            "name": translate("CAM_MachineEditor", "Custom Machine"),
            "linear": [],
            "rotary": [],
        },
        "xz": {
            "name": translate("CAM_MachineEditor", "2-Axis Lathe (X, Z)"),
            "linear": ["X", "Z"],
            "rotary": [],
        },
        "xyz": {
            "name": translate("CAM_MachineEditor", "3-Axis Mill (XYZ)"),
            "linear": ["X", "Y", "Z"],
            "rotary": [],
        },
        "xyza": {
            "name": translate("CAM_MachineEditor", "4-Axis Mill (XYZ + A)"),
            "linear": ["X", "Y", "Z"],
            "rotary": ["A"],
        },
        "xyzb": {
            "name": translate("CAM_MachineEditor", "4-Axis Mill (XYZ + B)"),
            "linear": ["X", "Y", "Z"],
            "rotary": ["B"],
        },
        "xyzac": {
            "name": translate("CAM_MachineEditor", "5-Axis Mill (XYZ + A, C)"),
            "linear": ["X", "Y", "Z"],
            "rotary": ["A", "C"],
        },
        "xyzbc": {
            "name": translate("CAM_MachineEditor", "5-Axis Mill (XYZ + B, C)"),
            "linear": ["X", "Y", "Z"],
            "rotary": ["B", "C"],
        },
    }

    ROTATIONAL_AXIS_OPTIONS = [
        ("+X", [1, 0, 0]),
        ("-X", [-1, 0, 0]),
        ("+Y", [0, 1, 0]),
        ("-Y", [0, -1, 0]),
        ("+Z", [0, 0, 1]),
        ("-Z", [0, 0, -1]),
    ]

    def __init__(self, machine_filename: Optional[str] = None, parent=None, machine=None):
        super().__init__(parent)
        # Only the height is fixed: the layout sets the minimum width from the tabs
        self.setMinimumHeight(400)
        # Start no taller than the screen, so the bottom buttons stay reachable
        # at high display scaling. Tabs that do not fit scroll.
        screen_height = self.screen().availableGeometry().height()
        self.resize(700, min(800, int(screen_height * 0.9)))

        self.current_units = "metric"
        self.is_new_machine = machine_filename is None  # Track if creating new machine

        # Initialize machine object first (needed by setup methods)
        self.filename = machine_filename
        self.machine = None  # Store the Machine object

        if machine is not None:
            # An in-memory machine not yet saved to disk (e.g. an import)
            self.machine = machine
        elif machine_filename:
            self.machine = MachineFactory.load_configuration(machine_filename)
        else:
            self.machine = Machine(name="New Machine")

        # Set window title with machine name
        title = translate("CAM_MachineEditor", "Machine Editor")
        if self.machine and self.machine.name:
            title += f" - {self.machine.name}"
        self.setWindowTitle(title)

        # Initialize widget and processor caches
        self.post_widgets = {}
        self.processor = {}

        self.layout = QtGui.QVBoxLayout(self)

        # Tab widget for sections
        self.tabs = QtGui.QTabWidget()
        self.layout.addWidget(self.tabs)

        # Machine tab
        self.machine_tab = QtGui.QWidget()
        self.tabs.addTab(self.machine_tab, translate("CAM_MachineEditor", "Machine"))
        self.setup_machine_tab()

        # Toolheads tab
        self.toolheads_tab = QtGui.QWidget()
        self.tabs.addTab(self.toolheads_tab, translate("CAM_MachineEditor", "Toolheads"))
        self.setup_toolheads_tab()

        # Postprocessor tab
        self.postprocessor_tab = QtGui.QWidget()
        self.tabs.addTab(self.postprocessor_tab, translate("CAM_MachineEditor", "Postprocessor"))
        self.setup_postprocessor_tab()

        # Output & Processing tab (combined)
        self.output_tab = QtGui.QWidget()
        self.tabs.addTab(self.output_tab, translate("CAM_MachineEditor", "Options"))
        self.setup_output_tab()

        # Check experimental flag for machine post processor
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        self.enable_machine_postprocessor = param.GetBool("EnableMachinePostprocessor", True)
        self.tabs.setTabVisible(
            self.tabs.indexOf(self.postprocessor_tab), self.enable_machine_postprocessor
        )
        self.tabs.setTabVisible(
            self.tabs.indexOf(self.output_tab), self.enable_machine_postprocessor
        )
        # Text editor (initially hidden)
        self.text_editor = CodeEditor()

        p = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Editor")
        font = QtGui.QFont()
        font.setFamily(p.GetString("Font", "Courier"))
        font.setFixedPitch(True)
        font.setPointSize(p.GetInt("FontSize", 10))

        self.text_editor.setFont(font)
        self.layout.addWidget(self.text_editor)
        self.text_editor.hide()

        button_layout = QtGui.QHBoxLayout()

        self.toggle_button = QtGui.QPushButton(translate("CAM_MachineEditor", "Edit as Text"))
        self.toggle_button.clicked.connect(self.toggle_editor_mode)
        button_layout.addWidget(self.toggle_button)

        self.validate_button = QtGui.QPushButton(translate("CAM_MachineEditor", "Validate"))
        self.validate_button.setToolTip(
            translate(
                "CAM_MachineEditor",
                "Check this machine for problems that would stop it loading or "
                "would silently drop settings",
            )
        )
        self.validate_button.clicked.connect(self.validate_current_machine)
        button_layout.addWidget(self.validate_button)

        button_layout.addStretch()

        buttons = QtGui.QDialogButtonBox(
            QtGui.QDialogButtonBox.Save | QtGui.QDialogButtonBox.Close,
            QtCore.Qt.Horizontal,
        )
        buttons.button(QtGui.QDialogButtonBox.Save).setText(translate("CAM_MachineEditor", "Save"))
        buttons.button(QtGui.QDialogButtonBox.Close).setText(
            translate("CAM_MachineEditor", "Close")
        )
        buttons.accepted.connect(self.accept)
        buttons.rejected.connect(self.reject)
        button_layout.addWidget(buttons)

        self.layout.addLayout(button_layout)
        self.text_mode = False

        # Populate GUI from machine object
        self.populate_from_machine(self.machine)

        # Set focus and select the name field for new machines
        if not machine_filename:
            self.name_edit.setFocus()
            self.name_edit.selectAll()

    def normalize_text(self, edit, suffix, axis=None, field=None):
        """Normalize and validate text input for numeric fields with units.

        Parses user input, converts between metric/imperial units, and ensures
        proper formatting. Updates stored data for axes configuration.

        Args:
            edit: QLineEdit widget to update
            suffix: Unit suffix (e.g., "mm", "in", "deg")
            axis: Axis identifier for data storage
            field: Field name for data storage
        """
        text = edit.text().strip()
        if not text:
            edit.setText("0 " + suffix)
            return

        # Parse input manually based on machine units
        machine_units = self.units_combo.itemData(self.units_combo.currentIndex())

        # Split number and unit
        match = re.match(r"^([+-]?\d*\.?\d+)\s*(.*)$", text)
        if not match:
            edit.setText("0 " + suffix)
            return

        num_str, unit_str = match.groups()
        try:
            value = float(num_str)
        except ValueError:
            edit.setText("0 " + suffix)
            return

        # Determine if this is a rotary axis by checking the suffix
        is_angular = suffix in ["deg", "deg/min"]

        # Convert to internal mm (or degrees for angles)
        if is_angular:
            # For rotary axes, always use degrees, no unit conversion
            if unit_str.strip():
                if unit_str.strip() in ["deg", "degree", "degrees", "°"]:
                    internal_value = value
                else:
                    # Unknown unit for angles, assume degrees
                    internal_value = value
            else:
                # No unit, assume degrees
                internal_value = value
        else:
            # Linear axes
            if unit_str.strip():
                if unit_str.strip() in ["mm", "millimeter", "millimeters"]:
                    internal_value = value
                elif unit_str.strip() in ["in", "inch", "inches", '"']:
                    internal_value = value * 25.4
                elif unit_str.strip() in ["cm", "centimeter", "centimeters"]:
                    internal_value = value * 10
                elif unit_str.strip() in ["m", "meter", "meters"]:
                    internal_value = value * 1000
                else:
                    # Unknown unit, assume machine units
                    if machine_units == "metric":
                        internal_value = value  # assume mm
                    else:
                        internal_value = value * 25.4  # assume in
            else:
                # No unit, assume machine units
                if machine_units == "metric":
                    internal_value = value  # assume mm
                else:
                    internal_value = value * 25.4  # assume in

        # Convert to display units
        if suffix == "mm":
            display_value = round(internal_value, 2)
        elif suffix == "in":
            display_value = round(internal_value / 25.4, 2)
        elif suffix == "mm/min":
            display_value = round(internal_value, 2)
        elif suffix == "in/min":
            display_value = round(internal_value / 25.4, 2)
        elif suffix == "deg":
            display_value = round(internal_value, 2)
        elif suffix == "deg/min":
            display_value = round(internal_value, 2)
        else:
            display_value = round(internal_value, 2)

        edit.setText(f"{display_value:.2f} {suffix}")

        # Update machine's axis directly (store in metric)
        if axis and field and self.machine:
            # Find the axis in machine.linear_axes or machine.rotary_axes (both are dicts)
            if axis in self.machine.linear_axes:
                ax = self.machine.linear_axes[axis]
                if field == "min":
                    ax.min_limit = internal_value
                elif field == "max":
                    ax.max_limit = internal_value
                elif field == "max_velocity":
                    ax.max_velocity = internal_value
            elif axis in self.machine.rotary_axes:
                ax = self.machine.rotary_axes[axis]
                if field == "min":
                    ax.min_limit = internal_value
                elif field == "max":
                    ax.max_limit = internal_value
                elif field == "max_velocity":
                    ax.max_velocity = internal_value

    # Signal handlers that update self.machine directly
    def _on_name_changed(self, text):
        """Update machine name when text changes."""
        if self.machine:
            self.machine.name = text
            # Update window title with new name
            title = translate("CAM_MachineEditor", "Machine Editor")
            if self.machine.name:
                title += f" - {self.machine.name}"
            self.setWindowTitle(title)

    def _on_rotary_sequence_changed(self, axis_name, value):
        """Update rotary axis sequence."""
        if self.machine and axis_name in self.machine.rotary_axes:
            self.machine.rotary_axes[axis_name].sequence = value

    def _on_rotary_joint_changed(self, axis_name, combo):
        """Update rotary axis joint/rotation vector."""
        if self.machine and axis_name in self.machine.rotary_axes:
            vector = combo.itemData(combo.currentIndex())
            self.machine.rotary_axes[axis_name].rotation_vector = FreeCAD.Vector(*vector)

    def _on_linear_direction_changed(self, axis_name, combo):
        """Update linear axis direction vector."""
        if self.machine and axis_name in self.machine.linear_axes:
            vector = combo.itemData(combo.currentIndex())
            self.machine.linear_axes[axis_name].direction_vector = FreeCAD.Vector(*vector)

    def _on_rotary_prefer_positive_changed(self, axis_name, checked):
        """Update rotary axis prefer_positive."""
        if self.machine and axis_name in self.machine.rotary_axes:
            self.machine.rotary_axes[axis_name].prefer_positive = checked

    def _on_axis_role_changed(self, axis_name, combo, axis_type):
        """Update axis role."""
        if self.machine:
            role = combo.itemData(combo.currentIndex())
            if axis_type == "linear" and axis_name in self.machine.linear_axes:
                self.machine.linear_axes[axis_name].role = role
            elif axis_type == "rotary" and axis_name in self.machine.rotary_axes:
                self.machine.rotary_axes[axis_name].role = role

    def _on_axis_parent_changed(self, axis_name, combo, axis_type):
        """Update axis parent relationship.

        BaseFrame is the implicit kinematic root.  Selecting it sets
        parent=None which means the axis is a direct child of BaseFrame.
        """
        if self.machine:
            parent = combo.itemData(combo.currentIndex())
            if axis_type == "linear" and axis_name in self.machine.linear_axes:
                self.machine.linear_axes[axis_name].parent = parent
            elif axis_type == "rotary" and axis_name in self.machine.rotary_axes:
                self.machine.rotary_axes[axis_name].parent = parent

    def _on_axis_sequence_changed(self, axis_name, value, axis_type):
        """Update axis sequence."""
        if self.machine:
            if axis_type == "linear" and axis_name in self.machine.linear_axes:
                self.machine.linear_axes[axis_name].sequence = value
            elif axis_type == "rotary" and axis_name in self.machine.rotary_axes:
                self.machine.rotary_axes[axis_name].sequence = value

    def _on_joint_origin_changed(self, axis_name, origin_values, axis_type):
        """Update axis joint origin."""
        if self.machine:
            if axis_type == "linear" and axis_name in self.machine.linear_axes:
                self.machine.linear_axes[axis_name].joint_origin = origin_values
            elif axis_type == "rotary" and axis_name in self.machine.rotary_axes:
                self.machine.rotary_axes[axis_name].joint_origin = origin_values

    def _on_solution_preference_changed(self, axis_name, combo):
        """Update rotary axis solution preference."""
        if self.machine and axis_name in self.machine.rotary_axes:
            preference = combo.itemData(combo.currentIndex())
            self.machine.rotary_axes[axis_name].solution_preference = preference

    def _on_allow_flip_changed(self, axis_name, checked):
        """Update rotary axis allow flip setting."""
        if self.machine and axis_name in self.machine.rotary_axes:
            self.machine.rotary_axes[axis_name].allow_flip = checked

    def _on_wrap_strategy_changed(self, axis_name, combo):
        """Update rotary axis wrap strategy."""
        if self.machine and axis_name in self.machine.rotary_axes:
            strategy = combo.itemData(combo.currentIndex())
            self.machine.rotary_axes[axis_name].wrap_strategy = strategy

    def _on_kinematics_field_changed(self, field_name, value):
        """Update kinematics field."""
        if self.machine:
            if field_name == "tcp_supported":
                self.machine.kinematics.tcp_supported = value
            elif field_name == "rotation_strategy":
                self.machine.kinematics.rotation_strategy = value
            elif field_name == "notes":
                self.machine.kinematics.notes = value

    def _on_toolhead_field_changed(self, toolhead_index, field_name, value):
        """Update toolhead field in Machine object when UI field changes.

        Args:
            toolhead_index: Index of the toolhead in machine.toolheads
            field_name: Name of the field being updated
            value: New value for the field
        """
        if self.machine and toolhead_index < len(self.machine.toolheads):
            toolhead = self.machine.toolheads[toolhead_index]
            setattr(toolhead, field_name, value)

            # Update visibility if toolhead type changed
            if field_name == "toolhead_type":
                self._update_toolhead_type_visibility(toolhead_index)

    def _update_toolhead_type_visibility(self, toolhead_index):
        """Update visibility of type-specific fields based on toolhead type."""
        if toolhead_index >= len(self.toolhead_edits):
            return

        edits = self.toolhead_edits[toolhead_index]
        toolhead_type = edits["type"].itemData(edits["type"].currentIndex())

        # Show/hide RPM fields (only for rotary toolheads)
        show_rpm = toolhead_type == ToolheadType.ROTARY
        edits["rpm_widget"].setVisible(show_rpm)

        # Show/hide laser fields
        show_laser = toolhead_type == ToolheadType.LASER
        edits["laser_widget"].setVisible(show_laser)

        # Show/hide waterjet fields
        show_waterjet = toolhead_type == ToolheadType.WATERJET
        edits["waterjet_widget"].setVisible(show_waterjet)

        # Show/hide plasma fields
        show_plasma = toolhead_type == ToolheadType.PLASMA
        edits["plasma_widget"].setVisible(show_plasma)

        # Show/hide coolant fields (only for rotary toolheads)
        show_coolant = toolhead_type == ToolheadType.ROTARY
        edits["coolant_widget"].setVisible(show_coolant)

        # Hide type-specific group if no type-specific fields are visible
        type_specific_visible = show_rpm or show_laser or show_waterjet or show_plasma
        edits["type_specific_group"].setVisible(type_specific_visible)

    def _add_toolhead(self):
        """Add a new toolhead to the machine."""
        if self.machine and len(self.machine.toolheads) < 9:
            new_index = len(self.machine.toolheads) + 1
            new_toolhead = Toolhead(
                name=f"Toolhead {new_index}",
                toolhead_type=ToolheadType.ROTARY,
                id=f"toolhead{new_index}",
                max_power_kw=3.0,
                max_rpm=24000,
                min_rpm=6000,
                tool_change="manual",
            )
            self.machine.toolheads.append(new_toolhead)
            self.update_toolheads()
            self._update_toolhead_button_state()
            # Set focus to the new tab
            self.toolheads_tabs.setCurrentIndex(len(self.machine.toolheads) - 1)

    def _remove_toolhead(self, index):
        """Remove a toolhead from the machine with confirmation.

        Args:
            index: Index of the tab/toolhead to remove
        """
        if not self.machine or len(self.machine.toolheads) == 0:
            return  # Nothing to remove

        reply = QtGui.QMessageBox.question(
            self,
            translate("CAM_MachineEditor", "Remove Toolhead"),
            translate("CAM_MachineEditor", "Remove toolhead? This action cannot be undone."),
            QtGui.QMessageBox.Yes | QtGui.QMessageBox.No,
            QtGui.QMessageBox.No,
        )

        if reply == QtGui.QMessageBox.Yes:
            self.machine.toolheads.pop(index)
            self.update_toolheads()
            self._update_toolhead_button_state()

    def _update_toolhead_button_state(self):
        """Enable/disable the add toolhead button based on count."""
        if self.machine:
            toolhead_count = len(self.machine.toolheads)
            should_enable = toolhead_count < 9
            self.add_toolhead_button.setEnabled(should_enable)
            Path.Log.debug(
                f"Toolhead button state: count={toolhead_count}, enabled={should_enable}"
            )
        else:
            self.add_toolhead_button.setEnabled(True)
            Path.Log.debug("Toolhead button state: no machine, enabled=True")

    def _on_manufacturer_changed(self, text):
        """Update manufacturer when text changes."""
        if self.machine:
            self.machine.manufacturer = text

    def _on_description_changed(self, text):
        """Update description when text changes."""
        if self.machine:
            self.machine.description = text

    def _populate_template_tree(self, parent_item, tree_items, doc_icon, folder_icon):
        """Recursively add ('file'|'dir', name, data) items under parent_item."""
        for kind, name, data in tree_items:
            if kind == "file":
                item = QtGui.QStandardItem(doc_icon, name)
                item.setData(data, QtCore.Qt.UserRole)
                parent_item.appendRow(item)
            elif kind == "dir":
                item = QtGui.QStandardItem(folder_icon, name)
                item.setFlags(QtCore.Qt.ItemIsEnabled)
                item.setData(None, QtCore.Qt.UserRole)
                parent_item.appendRow(item)
                self._populate_template_tree(item, data, doc_icon, folder_icon)

    def _populate_template_model(self):
        """Fill the template model: Custom, user machines, built-ins, then addon folders.

        Returns the addon machine tree, so the caller can check which addons are present.
        """
        self.template_model.clear()

        style = QtGui.QApplication.style()
        doc_icon = style.standardIcon(QtGui.QStyle.SP_FileIcon)
        folder_icon = style.standardIcon(QtGui.QStyle.SP_DirIcon)

        # "Custom" entry (no icon, no path)
        custom_item = QtGui.QStandardItem(translate("CAM_MachineEditor", "Custom"))
        custom_item.setData(None, QtCore.Qt.UserRole)
        self.template_model.appendRow(custom_item)

        # User's saved machines — document icon
        for name, filename in MachineFactory.list_configuration_files():
            user_path = MachineFactory.get_config_directory() / filename
            item = QtGui.QStandardItem(doc_icon, name)
            item.setData(str(user_path), QtCore.Qt.UserRole)
            self.template_model.appendRow(item)

        # Built-in templates — document icon
        for name, filepath in MachineFactory.list_builtin_templates():
            item = QtGui.QStandardItem(doc_icon, name)
            item.setData(filepath, QtCore.Qt.UserRole)
            self.template_model.appendRow(item)

        # Addon templates — folder per addon, recursive tree
        addon_tree = MachineFactory.get_addon_machine_tree()
        for namespace, subtree in addon_tree:
            ns_item = QtGui.QStandardItem(folder_icon, namespace)
            ns_item.setFlags(QtCore.Qt.ItemIsEnabled)  # visible but not selectable
            ns_item.setData(None, QtCore.Qt.UserRole)
            self.template_model.appendRow(ns_item)
            self._populate_template_tree(ns_item, subtree, doc_icon, folder_icon)

        self._template_tree_view.expandAll()
        return addon_tree

    @staticmethod
    def _machines_addon_hint_enabled():
        param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        return param.GetBool(MACHINES_ADDON_HINT_PARAM, True)

    def _make_machines_addon_hint(self):
        """An information banner that points to the Machines addon."""
        label = QtGui.QLabel()
        label.setObjectName("machinesAddonHint")
        label.setStyleSheet(
            "QLabel { background-color: #d9ecff; color: #000000; padding: 6px; "
            "border: 1px solid #7fb2e5; border-radius: 4px; }"
        )
        label.setWordWrap(True)
        label.setTextFormat(QtCore.Qt.RichText)
        message = translate(
            "CAM_MachineEditor",
            "Community-maintained machine definitions are available in the Machines addon.",
        )
        open_text = translate("CAM_MachineEditor", "Open Addon Manager")
        dismiss_text = translate("CAM_MachineEditor", "Do not show again")
        label.setText(
            f'{message} <a href="open">{open_text}</a> · <a href="dismiss">{dismiss_text}</a>'
        )
        label.linkActivated.connect(self._on_machines_addon_hint_link)
        return label

    def _on_machines_addon_hint_link(self, link):
        if link == "dismiss":
            param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
            param.SetBool(MACHINES_ADDON_HINT_PARAM, False)
            self.machines_addon_hint.hide()
        elif link == "open":
            self._open_machines_addon()

    def _open_machines_addon(self):
        """Open the Addon Manager with the Machines addon selected.

        SelectedAddon is an Addon Manager preference that it reads, and clears, at launch.
        If the Addon Manager is not available, open the addon repository in a browser.
        """
        import FreeCADGui

        if FreeCADGui.Command.get("Std_AddonMgr") is None:
            QtGui.QDesktopServices.openUrl(QtCore.QUrl(MACHINES_ADDON_URL))
            return
        try:
            FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Addons").SetString(
                "SelectedAddon", MACHINES_ADDON
            )
            FreeCADGui.runCommand("Std_AddonMgr")
        except Exception as e:
            Path.Log.warning(f"Could not open the Addon Manager: {e}")
            QtGui.QDesktopServices.openUrl(QtCore.QUrl(MACHINES_ADDON_URL))

    def _refresh_after_addon_install(self):
        """Scan for addon machines again; if the Machines addon is now present,
        reload the template list and hide the hint."""
        MachineFactory.rescan_addon_dirs()
        addon_tree = MachineFactory.get_addon_machine_tree()
        if machines_addon_hint_wanted(addon_tree, True):
            return
        text = self.template_combo.currentText()
        self._populate_template_model()
        self.template_combo.setEditText(text)
        self.machines_addon_hint.hide()

    def changeEvent(self, event):
        # The Addon Manager gives no signal when it closes. When this dialog becomes
        # active again, look for a new install of the Machines addon.
        super().changeEvent(event)
        if (
            event.type() == QtCore.QEvent.ActivationChange
            and self.isActiveWindow()
            and getattr(self, "machines_addon_hint", None) is not None
            and not self.machines_addon_hint.isHidden()
        ):
            self._refresh_after_addon_install()

    def _on_template_tree_clicked(self, model_index):
        """Handle a click in the template tree popup.

        Folder items (non-selectable) are toggled expand/collapse;
        Leaf items (selectable) load the template and close the popup.
        """
        if not (model_index.flags() & QtCore.Qt.ItemIsSelectable):
            # Folder node: toggle expansion, keep popup open
            if self._template_tree_view.isExpanded(model_index):
                self._template_tree_view.collapse(model_index)
            else:
                self._template_tree_view.expand(model_index)

    def _on_template_activated(self, _row):
        model_index = self._template_tree_view.currentIndex()
        if model_index.flags() & QtCore.Qt.ItemIsSelectable:
            self._load_template(model_index)

    def _load_template(self, model_index):

        template_path = model_index.data(QtCore.Qt.UserRole)
        display_text = model_index.data(QtCore.Qt.DisplayRole) or ""

        if template_path is None:
            self.machine = Machine(name="New Machine")
            display_text = translate("CAM_MachineEditor", "Custom")
        else:
            try:
                self.machine = MachineFactory.load_configuration(template_path)
                self.machine.name = "New Machine"
            except Exception as e:
                Path.Log.error(f"Failed to load template: {e}")
                QtGui.QMessageBox.warning(
                    self,
                    translate("CAM_MachineEditor", "Template Load Error"),
                    translate("CAM_MachineEditor", "Could not load template"),
                )
                return

        self.template_combo.setEditText(display_text)
        self.template_combo.hidePopup()
        self.populate_from_machine(self.machine)
        self.name_edit.setFocus()
        self.name_edit.selectAll()

    def _on_units_changed(self, index):
        """Update units and refresh axes display."""
        if self.machine:
            units = self.units_combo.itemData(index)
            self.machine.configuration_units = units
            self.current_units = units
            self.update_axes()

    def _on_type_changed(self, index):
        """Update machine type and refresh axes.

        Delegates to Machine._initialize_from_machine_type so that proper
        kinematic parent chains, roles, and sequences are applied.
        """
        if self.machine:
            machine_type = self.type_combo.itemData(index)

            if machine_type == "custom":
                # Custom type: clear all axes; user builds from scratch
                self.machine.linear_axes = {}
                self.machine.rotary_axes = {}
            else:
                # Use the canonical initializer which sets correct parent
                # chains, roles, and sequences for each machine topology.
                self.machine._initialize_from_machine_type(machine_type)

            self.update_axes()

    def setup_machine_tab(self):
        """Set up the machine configuration tab with form fields.

        Creates input fields for machine name, manufacturer, description,
        units, type, kinematics, and axes configuration. Connects change
        handlers for dynamic updates.
        """
        # Use scroll area so the tab does not set the dialog's height
        self.machine_scroll = _VerticalScrollArea()
        self.machine_scroll.setWidgetResizable(True)
        scroll_widget = QtGui.QWidget()
        layout = QtGui.QFormLayout(scroll_widget)
        self.machine_scroll.setWidget(scroll_widget)

        tab_layout = QtGui.QVBoxLayout(self.machine_tab)
        tab_layout.addWidget(self.machine_scroll)

        self.name_edit = QtGui.QLineEdit()
        self.name_edit.textChanged.connect(self._on_name_changed)
        layout.addRow(translate("CAM_MachineEditor", "Name"), self.name_edit)

        # Template selector (only for new machines)
        if self.is_new_machine:
            self.template_model = QtGui.QStandardItemModel()

            self._template_tree_view = QtGui.QTreeView()
            self._template_tree_view.setHeaderHidden(True)

            self.template_combo = QtGui.QComboBox()
            self.template_combo.setEditable(True)
            self.template_combo.lineEdit().setReadOnly(True)
            self.template_combo.setView(self._template_tree_view)
            self.template_combo.setModel(self.template_model)

            addon_tree = self._populate_template_model()
            self.template_combo.setCurrentIndex(0)
            self.template_combo.setEditText(translate("CAM_MachineEditor", "Custom"))

            self._template_tree_view.clicked.connect(self._on_template_tree_clicked)
            self.template_combo.activated.connect(self._on_template_activated)
            self.template_combo.setToolTip(
                translate("CAM_MachineEditor", "Load settings from an existing machine template")
            )
            layout.addRow(translate("CAM_MachineEditor", "Template"), self.template_combo)

            self.machines_addon_hint = self._make_machines_addon_hint()
            layout.addRow(self.machines_addon_hint)
            self.machines_addon_hint.setVisible(
                machines_addon_hint_wanted(addon_tree, self._machines_addon_hint_enabled())
            )

        self.manufacturer_edit = QtGui.QLineEdit()
        self.manufacturer_edit.textChanged.connect(self._on_manufacturer_changed)
        layout.addRow(translate("CAM_MachineEditor", "Manufacturer"), self.manufacturer_edit)

        self.description_edit = QtGui.QLineEdit()
        self.description_edit.textChanged.connect(self._on_description_changed)
        layout.addRow(translate("CAM_MachineEditor", "Description"), self.description_edit)

        self.units_combo = QtGui.QComboBox()
        self.units_combo.addItem(translate("CAM_MachineEditor", "Metric"), "metric")
        self.units_combo.addItem(translate("CAM_MachineEditor", "Imperial"), "imperial")
        self.units_combo.currentIndexChanged.connect(self._on_units_changed)
        layout.addRow(translate("CAM_MachineEditor", "Units"), self.units_combo)

        self.type_combo = QtGui.QComboBox()
        for key, value in self.MACHINE_TYPES.items():
            self.type_combo.addItem(value["name"], key)
        self.type_combo.currentIndexChanged.connect(self._on_type_changed)
        layout.addRow(translate("CAM_MachineEditor", "Type"), self.type_combo)

        # Kinematics group
        self.kinematics_group = QtGui.QGroupBox(translate("CAM_MachineEditor", "Kinematics"))
        kinematics_layout = QtGui.QFormLayout(self.kinematics_group)

        # TCP/DWO support
        self.tcp_supported_check = QtGui.QCheckBox()
        self.tcp_supported_check.toggled.connect(
            lambda v: self._on_kinematics_field_changed("tcp_supported", v)
        )
        kinematics_layout.addRow(
            translate("CAM_MachineEditor", "TCP Supported"), self.tcp_supported_check
        )

        # How the control handles an operation on a tilted work plane
        self.rotation_strategy_combo = QtGui.QComboBox()
        for member, label in (
            (RotationStrategy.NONE, translate("CAM_MachineEditor", "Not declared")),
            (RotationStrategy.DWO, translate("CAM_MachineEditor", "Dynamic work offset (DWO)")),
            (RotationStrategy.TWP, translate("CAM_MachineEditor", "Tilted work plane (TWP)")),
            (
                RotationStrategy.POST_TRANSFORM,
                translate("CAM_MachineEditor", "Post transform"),
            ),
        ):
            self.rotation_strategy_combo.addItem(label, member)
        self.rotation_strategy_combo.setToolTip(
            translate(
                "CAM_MachineEditor",
                "How the control runs an operation on a tilted work plane. DWO: the post "
                "commands the rotary axes and the control applies its pivot offsets. TWP: "
                "the post declares the plane and the control positions the rotary axes. "
                "Post transform: the post commands the rotary axes and rotates the path about "
                "the work offset's zero, which has to lie on the rotary axes. "
                "A machine with rotary axes and no strategy cannot post such an operation. "
                "The command the plane is declared with comes from the post-processor.",
            )
        )
        self.rotation_strategy_combo.currentIndexChanged.connect(
            lambda i: self._on_kinematics_field_changed(
                "rotation_strategy", self.rotation_strategy_combo.itemData(i)
            )
        )
        kinematics_layout.addRow(
            translate("CAM_MachineEditor", "Rotation Strategy"), self.rotation_strategy_combo
        )

        # Notes
        self.kinematics_notes_edit = QtGui.QLineEdit()
        self.kinematics_notes_edit.textChanged.connect(
            lambda: self._on_kinematics_field_changed("notes", self.kinematics_notes_edit.text())
        )
        kinematics_layout.addRow(
            translate("CAM_MachineEditor", "Notes"), self.kinematics_notes_edit
        )

        layout.addRow(self.kinematics_group)

        # Axes group – list/detail pattern
        self.axes_group = QtGui.QGroupBox(translate("CAM_MachineEditor", "Axes"))
        axes_outer = QtGui.QHBoxLayout(self.axes_group)

        # Left: axis list
        self.axes_list = QtGui.QListWidget()
        self.axes_list.setMaximumWidth(160)
        self.axes_list.currentRowChanged.connect(self._on_axis_selected)

        # Right: detail pages (one per axis, switched on selection)
        self.axes_stack = QtGui.QStackedWidget()

        axes_outer.addWidget(self.axes_list)
        axes_outer.addWidget(self.axes_stack, 1)

        self.axes_group.setVisible(False)  # Initially hidden, shown when axes are configured
        layout.addRow(self.axes_group)

    def setup_toolheads_tab(self):
        """Set up the toolheads tab.

        Holds the "Add Toolhead" button bar and the tabbed interface with one
        tab per toolhead, populated by update_toolheads().
        """
        layout = QtGui.QVBoxLayout(self.toolheads_tab)

        # Button bar for toolhead actions
        button_bar = QtGui.QHBoxLayout()
        button_bar.addStretch()
        self.add_toolhead_button = QtGui.QPushButton(translate("CAM_MachineEditor", "Add Toolhead"))
        self.add_toolhead_button.setToolTip(translate("CAM_MachineEditor", "Add Toolhead"))
        self.add_toolhead_button.clicked.connect(self._add_toolhead)
        self.add_toolhead_button.setEnabled(True)
        button_bar.addWidget(self.add_toolhead_button)
        layout.addLayout(button_bar)

        self.toolheads_tabs = QtGui.QTabWidget()
        self.toolheads_tabs.setTabsClosable(True)
        self.toolheads_tabs.tabCloseRequested.connect(self._remove_toolhead)

        layout.addWidget(self.toolheads_tabs)

    def update_axes(self):
        """Update the axes configuration UI based on machine type and units.

        Uses a list/detail pattern: the left-hand QListWidget shows every
        axis (e.g. "X (linear)") and clicking one shows the corresponding
        detail form in the QStackedWidget on the right.
        """
        # Get current units for suffixes and conversion
        units = self.units_combo.itemData(self.units_combo.currentIndex())
        length_suffix = " mm" if units == "metric" else " in"
        vel_suffix = " mm/min" if units == "metric" else " in/min"
        angle_suffix = " deg"
        angle_vel_suffix = " deg/min"

        # Convert saved data if units changed
        if hasattr(self, "current_units") and self.current_units != units:
            self.current_units = units

        # Clear references before deleting widgets
        self.axis_edits = {}

        # Clear existing list items and stacked pages
        self.axes_list.blockSignals(True)
        self.axes_list.clear()
        while self.axes_stack.count():
            w = self.axes_stack.widget(0)
            self.axes_stack.removeWidget(w)
            w.blockSignals(True)
            w.deleteLater()
        self.axes_list.blockSignals(False)

        # Get current type
        type_key = self.type_combo.itemData(self.type_combo.currentIndex())
        if not type_key:
            return
        config = self.MACHINE_TYPES[type_key]

        # Check if machine has axes (from loaded machine or from type config)
        linear_axes = list(self.machine.linear_axes.keys()) if self.machine else []
        rotary_axes = list(self.machine.rotary_axes.keys()) if self.machine else []
        all_axis_names = linear_axes + rotary_axes

        # If no axes in machine, try to get from type config
        if not all_axis_names:
            config_axes = config.get("linear", []) + config.get("rotary", [])
            if not config_axes:
                self.axes_group.setVisible(False)
                return
            all_axis_names = config_axes

        # Show axes group since we have axes
        self.axes_group.setVisible(True)

        # Build one list item + one detail page per axis
        for axis in linear_axes:
            self.axes_list.addItem(f"{axis} (linear)")
            page = self._build_linear_axis_page(
                axis, all_axis_names, units, length_suffix, vel_suffix
            )
            self.axes_stack.addWidget(page)

        for axis in rotary_axes:
            self.axes_list.addItem(f"{axis} (rotary)")
            page = self._build_rotary_axis_page(
                axis, all_axis_names, angle_suffix, angle_vel_suffix
            )
            self.axes_stack.addWidget(page)

        # Select first axis by default
        if self.axes_list.count():
            self.axes_list.setCurrentRow(0)

    def _on_axis_selected(self, row):
        """Switch the detail page when the user clicks an axis in the list."""
        if 0 <= row < self.axes_stack.count():
            self.axes_stack.setCurrentIndex(row)

    # ------------------------------------------------------------------
    # Axis detail-page builders
    # ------------------------------------------------------------------

    def _build_linear_axis_page(self, axis, all_axis_names, units, length_suffix, vel_suffix):
        """Build and return a QWidget detail page for a single linear axis."""
        axis_obj = self.machine.linear_axes[axis]
        page = QtGui.QWidget()
        form = QtGui.QFormLayout(page)

        # Role
        role_combo = QtGui.QComboBox()
        for role in AxisRole:
            if role in [AxisRole.TABLE_LINEAR, AxisRole.HEAD_LINEAR]:
                role_combo.addItem(role.value.replace("_", " ").title(), role)
        idx = role_combo.findData(axis_obj.role)
        if idx >= 0:
            role_combo.setCurrentIndex(idx)
        role_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=role_combo: self._on_axis_role_changed(ax, c, "linear")
        )
        form.addRow(translate("CAM_MachineEditor", "Role"), role_combo)

        # Parent
        parent_combo = QtGui.QComboBox()
        parent_combo.addItem("BaseFrame", None)
        for other in all_axis_names:
            if other != axis:
                parent_combo.addItem(other, other)
        if axis_obj.parent:
            pi = parent_combo.findData(axis_obj.parent)
            if pi >= 0:
                parent_combo.setCurrentIndex(pi)
        parent_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=parent_combo: self._on_axis_parent_changed(ax, c, "linear")
        )
        form.addRow(translate("CAM_MachineEditor", "Parent"), parent_combo)

        # Sequence
        sequence_spin = QtGui.QSpinBox()
        sequence_spin.setRange(0, 10)
        sequence_spin.setValue(axis_obj.sequence)
        sequence_spin.valueChanged.connect(
            lambda v, ax=axis: self._on_axis_sequence_changed(ax, v, "linear")
        )
        form.addRow(translate("CAM_MachineEditor", "Sequence"), sequence_spin)

        # Direction
        direction_combo = QtGui.QComboBox()
        for label, vector in self.ROTATIONAL_AXIS_OPTIONS:
            direction_combo.addItem(label, vector)
        direction_vec = [
            axis_obj.direction_vector.x,
            axis_obj.direction_vector.y,
            axis_obj.direction_vector.z,
        ]
        for i, (_label, vector) in enumerate(self.ROTATIONAL_AXIS_OPTIONS):
            if vector == direction_vec:
                direction_combo.setCurrentIndex(i)
                break
        direction_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=direction_combo: self._on_linear_direction_changed(ax, c)
        )
        form.addRow(translate("CAM_MachineEditor", "Direction"), direction_combo)

        # Limits & velocity
        converted_min = axis_obj.min_limit if units == "metric" else axis_obj.min_limit / 25.4
        min_edit = QtGui.QLineEdit()
        min_edit.setText(f"{converted_min:.2f}{length_suffix}")
        min_edit.editingFinished.connect(
            lambda e=min_edit, s=length_suffix.strip(), ax=axis: self.normalize_text(
                e, s, ax, "min"
            )
        )
        form.addRow(translate("CAM_MachineEditor", "Min Limit"), min_edit)

        converted_max = axis_obj.max_limit if units == "metric" else axis_obj.max_limit / 25.4
        max_edit = QtGui.QLineEdit()
        max_edit.setText(f"{converted_max:.2f}{length_suffix}")
        max_edit.editingFinished.connect(
            lambda e=max_edit, s=length_suffix.strip(), ax=axis: self.normalize_text(
                e, s, ax, "max"
            )
        )
        form.addRow(translate("CAM_MachineEditor", "Max Limit"), max_edit)

        converted_vel = axis_obj.max_velocity if units == "metric" else axis_obj.max_velocity / 25.4
        vel_edit = QtGui.QLineEdit()
        vel_edit.setText(f"{converted_vel:.2f}{vel_suffix}")
        vel_edit.editingFinished.connect(
            lambda e=vel_edit, s=vel_suffix.strip(), ax=axis: self.normalize_text(
                e, s, ax, "max_velocity"
            )
        )
        form.addRow(translate("CAM_MachineEditor", "Max Velocity"), vel_edit)

        # Joint origin
        origin_x_spin = QtGui.QDoubleSpinBox()
        origin_x_spin.setRange(-9999, 9999)
        origin_x_spin.setDecimals(3)
        origin_x_spin.setValue(axis_obj.joint_origin[0])

        origin_y_spin = QtGui.QDoubleSpinBox()
        origin_y_spin.setRange(-9999, 9999)
        origin_y_spin.setDecimals(3)
        origin_y_spin.setValue(axis_obj.joint_origin[1])

        origin_z_spin = QtGui.QDoubleSpinBox()
        origin_z_spin.setRange(-9999, 9999)
        origin_z_spin.setDecimals(3)
        origin_z_spin.setValue(axis_obj.joint_origin[2])

        def _update_origin(ax, xv, yv, zv):
            self._on_joint_origin_changed(ax, [xv, yv, zv], "linear")

        origin_x_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, v, origin_y_spin.value(), origin_z_spin.value())
        )
        origin_y_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, origin_x_spin.value(), v, origin_z_spin.value())
        )
        origin_z_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, origin_x_spin.value(), origin_y_spin.value(), v)
        )

        origin_row = QtGui.QHBoxLayout()
        origin_row.addWidget(QtGui.QLabel("X"))
        origin_row.addWidget(origin_x_spin)
        origin_row.addWidget(QtGui.QLabel("Y"))
        origin_row.addWidget(origin_y_spin)
        origin_row.addWidget(QtGui.QLabel("Z"))
        origin_row.addWidget(origin_z_spin)
        form.addRow(translate("CAM_MachineEditor", "Joint Origin"), origin_row)

        form.addItem(
            QtGui.QSpacerItem(0, 0, QtGui.QSizePolicy.Minimum, QtGui.QSizePolicy.Expanding)
        )

        self.axis_edits[axis] = {
            "role": role_combo,
            "parent": parent_combo,
            "sequence": sequence_spin,
            "direction": direction_combo,
            "min": min_edit,
            "max": max_edit,
            "max_velocity": vel_edit,
            "origin_x": origin_x_spin,
            "origin_y": origin_y_spin,
            "origin_z": origin_z_spin,
            "type": "linear",
        }
        return page

    def _build_rotary_axis_page(self, axis, all_axis_names, angle_suffix, angle_vel_suffix):
        """Build and return a QWidget detail page for a single rotary axis."""
        axis_obj = self.machine.rotary_axes[axis]
        page = QtGui.QWidget()
        form = QtGui.QFormLayout(page)

        # Role
        role_combo = QtGui.QComboBox()
        for role in AxisRole:
            if role in [AxisRole.TABLE_ROTARY, AxisRole.HEAD_ROTARY]:
                role_combo.addItem(role.value.replace("_", " ").title(), role)
        idx = role_combo.findData(axis_obj.role)
        if idx >= 0:
            role_combo.setCurrentIndex(idx)
        role_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=role_combo: self._on_axis_role_changed(ax, c, "rotary")
        )
        form.addRow(translate("CAM_MachineEditor", "Role"), role_combo)

        # Parent
        parent_combo = QtGui.QComboBox()
        parent_combo.addItem("BaseFrame", None)
        for other in all_axis_names:
            if other != axis:
                parent_combo.addItem(other, other)
        if axis_obj.parent:
            pi = parent_combo.findData(axis_obj.parent)
            if pi >= 0:
                parent_combo.setCurrentIndex(pi)
        parent_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=parent_combo: self._on_axis_parent_changed(ax, c, "rotary")
        )
        form.addRow(translate("CAM_MachineEditor", "Parent"), parent_combo)

        # Sequence
        sequence_spin = QtGui.QSpinBox()
        sequence_spin.setRange(0, 10)
        sequence_spin.setValue(axis_obj.sequence)
        sequence_spin.valueChanged.connect(
            lambda v, ax=axis: self._on_axis_sequence_changed(ax, v, "rotary")
        )
        form.addRow(translate("CAM_MachineEditor", "Sequence"), sequence_spin)

        # Limits & velocity
        min_edit = QtGui.QLineEdit()
        min_edit.setText(f"{axis_obj.min_limit:.2f}{angle_suffix}")
        min_edit.editingFinished.connect(
            lambda e=min_edit, s=angle_suffix.strip(), ax=axis: self.normalize_text(e, s, ax, "min")
        )
        form.addRow(translate("CAM_MachineEditor", "Min Limit"), min_edit)

        max_edit = QtGui.QLineEdit()
        max_edit.setText(f"{axis_obj.max_limit:.2f}{angle_suffix}")
        max_edit.editingFinished.connect(
            lambda e=max_edit, s=angle_suffix.strip(), ax=axis: self.normalize_text(e, s, ax, "max")
        )
        form.addRow(translate("CAM_MachineEditor", "Max Limit"), max_edit)

        vel_edit = QtGui.QLineEdit()
        vel_edit.setText(f"{axis_obj.max_velocity:.2f}{angle_vel_suffix}")
        vel_edit.editingFinished.connect(
            lambda e=vel_edit, s=angle_vel_suffix.strip(), ax=axis: self.normalize_text(
                e, s, ax, "max_velocity"
            )
        )
        form.addRow(translate("CAM_MachineEditor", "Max Velocity"), vel_edit)

        # Rotation vector (joint axis)
        joint_combo = QtGui.QComboBox()
        for label, vector in self.ROTATIONAL_AXIS_OPTIONS:
            joint_combo.addItem(label, vector)
        rotation_vec = [
            axis_obj.rotation_vector.x,
            axis_obj.rotation_vector.y,
            axis_obj.rotation_vector.z,
        ]
        for i, (_label, vector) in enumerate(self.ROTATIONAL_AXIS_OPTIONS):
            if vector == rotation_vec:
                joint_combo.setCurrentIndex(i)
                break
        joint_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=joint_combo: self._on_rotary_joint_changed(ax, c)
        )
        form.addRow(translate("CAM_MachineEditor", "Rotation Axis"), joint_combo)

        # Joint origin
        origin_x_spin = QtGui.QDoubleSpinBox()
        origin_x_spin.setRange(-9999, 9999)
        origin_x_spin.setDecimals(3)
        origin_x_spin.setValue(axis_obj.joint_origin[0])

        origin_y_spin = QtGui.QDoubleSpinBox()
        origin_y_spin.setRange(-9999, 9999)
        origin_y_spin.setDecimals(3)
        origin_y_spin.setValue(axis_obj.joint_origin[1])

        origin_z_spin = QtGui.QDoubleSpinBox()
        origin_z_spin.setRange(-9999, 9999)
        origin_z_spin.setDecimals(3)
        origin_z_spin.setValue(axis_obj.joint_origin[2])

        def _update_origin(ax, xv, yv, zv):
            self._on_joint_origin_changed(ax, [xv, yv, zv], "rotary")

        origin_x_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, v, origin_y_spin.value(), origin_z_spin.value())
        )
        origin_y_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, origin_x_spin.value(), v, origin_z_spin.value())
        )
        origin_z_spin.valueChanged.connect(
            lambda v, ax=axis: _update_origin(ax, origin_x_spin.value(), origin_y_spin.value(), v)
        )

        origin_row = QtGui.QHBoxLayout()
        origin_row.addWidget(QtGui.QLabel("X"))
        origin_row.addWidget(origin_x_spin)
        origin_row.addWidget(QtGui.QLabel("Y"))
        origin_row.addWidget(origin_y_spin)
        origin_row.addWidget(QtGui.QLabel("Z"))
        origin_row.addWidget(origin_z_spin)
        form.addRow(translate("CAM_MachineEditor", "Joint Origin"), origin_row)

        # Solution preference
        solution_combo = QtGui.QComboBox()
        solution_combo.addItem("Shortest", "shortest")
        solution_combo.addItem("Positive", "positive")
        solution_combo.addItem("Negative", "negative")
        si = solution_combo.findData(axis_obj.solution_preference)
        if si >= 0:
            solution_combo.setCurrentIndex(si)
        solution_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=solution_combo: self._on_solution_preference_changed(ax, c)
        )
        form.addRow(translate("CAM_MachineEditor", "Solution Preference"), solution_combo)

        # Allow flip
        allow_flip_check = QtGui.QCheckBox()
        allow_flip_check.setChecked(axis_obj.allow_flip)
        allow_flip_check.toggled.connect(
            lambda checked, ax=axis: self._on_allow_flip_changed(ax, checked)
        )
        form.addRow(translate("CAM_MachineEditor", "Allow Flip"), allow_flip_check)

        # Legacy prefer_positive
        prefer_positive_check = QtGui.QCheckBox()
        prefer_positive_check.setChecked(axis_obj.prefer_positive)
        prefer_positive_check.stateChanged.connect(
            lambda state, ax=axis: self._on_rotary_prefer_positive_changed(
                ax, state == QtCore.Qt.Checked
            )
        )
        form.addRow(translate("CAM_MachineEditor", "Prefer Positive"), prefer_positive_check)

        # Wrap strategy
        wrap_combo = QtGui.QComboBox()
        for member in WrapStrategy:
            wrap_combo.addItem(member.value.title(), member)
        wi = wrap_combo.findData(axis_obj.wrap_strategy)
        if wi >= 0:
            wrap_combo.setCurrentIndex(wi)
        wrap_combo.currentIndexChanged.connect(
            lambda _idx, ax=axis, c=wrap_combo: self._on_wrap_strategy_changed(ax, c)
        )
        form.addRow(translate("CAM_MachineEditor", "Wrap Strategy"), wrap_combo)

        form.addItem(
            QtGui.QSpacerItem(0, 0, QtGui.QSizePolicy.Minimum, QtGui.QSizePolicy.Expanding)
        )

        self.axis_edits[axis] = {
            "role": role_combo,
            "parent": parent_combo,
            "sequence": sequence_spin,
            "min": min_edit,
            "max": max_edit,
            "max_velocity": vel_edit,
            "joint": joint_combo,
            "origin_x": origin_x_spin,
            "origin_y": origin_y_spin,
            "origin_z": origin_z_spin,
            "solution": solution_combo,
            "allow_flip": allow_flip_check,
            "prefer_positive": prefer_positive_check,
            "wrap_strategy": wrap_combo,
            "type": "rotary",
        }
        return page

    def update_toolheads(self):
        """Update the toolhead configuration UI based on toolhead count.

        Dynamically creates tabbed interface for multiple toolheads with
        input fields for type, name, ID, power, speed, and type-specific parameters.
        Updates Machine.toolheads directly.
        """
        initial_count = len(self.machine.toolheads) if self.machine else 0
        Path.Log.debug(f"update_toolheads() called with {initial_count} existing toolheads")

        # Clear existing toolhead tabs - this properly disconnects signals
        while self.toolheads_tabs.count() > 0:
            tab = self.toolheads_tabs.widget(0)
            if tab:
                tab.blockSignals(True)
                tab.deleteLater()
            self.toolheads_tabs.removeTab(0)

        self.toolhead_edits = []
        count = len(self.machine.toolheads) if self.machine else 0
        Path.Log.debug(f"Toolhead count: {count}")

        for i in range(count):
            tab = QtGui.QWidget()
            layout = QtGui.QFormLayout(tab)

            # Get toolhead object or use defaults
            toolhead = (
                self.machine.toolheads[i]
                if self.machine and i < len(self.machine.toolheads)
                else None
            )

            # Toolhead type selection
            type_combo = QtGui.QComboBox()
            for toolhead_type in ToolheadType:
                type_combo.addItem(toolhead_type.display_name, toolhead_type)

            if toolhead:
                index = type_combo.findData(toolhead.toolhead_type)
                if index >= 0:
                    type_combo.setCurrentIndex(index)

            type_combo.currentIndexChanged.connect(
                lambda idx, toolhead_idx=i, combo=type_combo: self._on_toolhead_field_changed(
                    toolhead_idx, "toolhead_type", combo.itemData(combo.currentIndex())
                )
            )
            layout.addRow("Type", type_combo)

            # Name field
            name_edit = QtGui.QLineEdit()
            name_edit.setText(toolhead.name if toolhead else f"Toolhead {i+1}")
            name_edit.textChanged.connect(
                lambda text, idx=i: self._on_toolhead_field_changed(idx, "name", text)
            )
            layout.addRow("Name", name_edit)

            # ID field
            id_edit = QtGui.QLineEdit()
            id_edit.setText(toolhead.id if toolhead and toolhead.id else f"toolhead{i+1}")
            id_edit.textChanged.connect(
                lambda text, idx=i: self._on_toolhead_field_changed(idx, "id", text)
            )
            layout.addRow("ID", id_edit)

            # Tool change method
            tool_change_combo = QtGui.QComboBox()
            tool_change_options = [
                ("Manual", "manual"),
                ("Automatic", "automatic"),
                ("Probe", "probe"),
                ("Fixed", "fixed"),
                ("None", "none"),
            ]
            for label, value in tool_change_options:
                tool_change_combo.addItem(label, value)

            if toolhead and toolhead.tool_change:
                index = tool_change_combo.findData(toolhead.tool_change)
                if index >= 0:
                    tool_change_combo.setCurrentIndex(index)

            tool_change_combo.currentIndexChanged.connect(
                lambda idx, toolhead_idx=i, combo=tool_change_combo: self._on_toolhead_field_changed(
                    toolhead_idx, "tool_change", combo.itemData(combo.currentIndex())
                )
            )
            layout.addRow("Tool Change", tool_change_combo)

            # Power specification
            max_power_edit = QtGui.QDoubleSpinBox()
            max_power_edit.setRange(0, 100)
            max_power_edit.setValue(toolhead.max_power_kw if toolhead else 3.0)
            max_power_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "max_power_kw", value)
            )
            layout.addRow("Max Power (kW)", max_power_edit)

            # Type-specific fields container
            type_specific_group = QtGui.QGroupBox("Type-Specific Settings")
            type_specific_layout = QtGui.QVBoxLayout(type_specific_group)

            # Rotary toolhead fields (RPM)
            rpm_widget = QtGui.QWidget()
            rpm_layout = QtGui.QFormLayout(rpm_widget)

            max_rpm_edit = QtGui.QSpinBox()
            max_rpm_edit.setRange(0, 100000)
            max_rpm_edit.setValue(int(toolhead.max_rpm) if toolhead else 24000)
            max_rpm_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "max_rpm", value)
            )
            rpm_layout.addRow("Max RPM", max_rpm_edit)

            min_rpm_edit = QtGui.QSpinBox()
            min_rpm_edit.setRange(0, 100000)
            min_rpm_edit.setValue(int(toolhead.min_rpm) if toolhead else 6000)
            min_rpm_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "min_rpm", value)
            )
            rpm_layout.addRow("Min RPM", min_rpm_edit)

            type_specific_layout.addWidget(rpm_widget)

            # Laser toolhead fields
            laser_widget = QtGui.QWidget()
            laser_layout = QtGui.QFormLayout(laser_widget)

            wavelength_edit = QtGui.QDoubleSpinBox()
            wavelength_edit.setRange(200, 2000)
            wavelength_edit.setDecimals(1)
            wavelength_edit.setValue(
                toolhead.laser_wavelength
                if toolhead and toolhead.laser_wavelength is not None
                else 1064.0
            )
            wavelength_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "laser_wavelength", value)
            )
            laser_layout.addRow("Wavelength (nm)", wavelength_edit)

            type_specific_layout.addWidget(laser_widget)

            # Waterjet toolhead fields
            waterjet_widget = QtGui.QWidget()
            waterjet_layout = QtGui.QFormLayout(waterjet_widget)

            pressure_edit = QtGui.QDoubleSpinBox()
            pressure_edit.setRange(0, 10000)
            pressure_edit.setDecimals(0)
            pressure_edit.setValue(
                toolhead.waterjet_pressure
                if toolhead and toolhead.waterjet_pressure is not None
                else 4000.0
            )
            pressure_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(
                    idx, "waterjet_pressure", value
                )
            )
            waterjet_layout.addRow("Pressure (bar)", pressure_edit)

            type_specific_layout.addWidget(waterjet_widget)

            # Plasma toolhead fields
            plasma_widget = QtGui.QWidget()
            plasma_layout = QtGui.QFormLayout(plasma_widget)

            amperage_edit = QtGui.QDoubleSpinBox()
            amperage_edit.setRange(0, 500)
            amperage_edit.setDecimals(1)
            amperage_edit.setValue(
                toolhead.plasma_amperage
                if toolhead and toolhead.plasma_amperage is not None
                else 45.0
            )
            amperage_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "plasma_amperage", value)
            )
            plasma_layout.addRow("Amperage", amperage_edit)

            type_specific_layout.addWidget(plasma_widget)

            # Coolant fields
            coolant_widget = QtGui.QWidget()
            coolant_layout = QtGui.QFormLayout(coolant_widget)

            coolant_flood_check = QtGui.QCheckBox()
            coolant_flood_check.setChecked(toolhead.coolant_flood if toolhead else False)
            coolant_flood_check.toggled.connect(
                lambda checked, idx=i: self._on_toolhead_field_changed(
                    idx, "coolant_flood", checked
                )
            )
            coolant_layout.addRow("Coolant Flood", coolant_flood_check)

            coolant_mist_check = QtGui.QCheckBox()
            coolant_mist_check.setChecked(toolhead.coolant_mist if toolhead else False)
            coolant_mist_check.toggled.connect(
                lambda checked, idx=i: self._on_toolhead_field_changed(idx, "coolant_mist", checked)
            )
            coolant_layout.addRow("Coolant Mist", coolant_mist_check)

            coolant_delay_edit = QtGui.QDoubleSpinBox()
            coolant_delay_edit.setRange(0, 60)
            coolant_delay_edit.setDecimals(1)
            coolant_delay_edit.setValue(toolhead.coolant_delay if toolhead else 0.0)
            coolant_delay_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "coolant_delay", value)
            )
            coolant_layout.addRow("Coolant Delay (s)", coolant_delay_edit)

            # Wait time field
            wait_edit = QtGui.QDoubleSpinBox()
            wait_edit.setRange(0, 60)
            wait_edit.setDecimals(1)
            wait_edit.setValue(toolhead.toolhead_wait if toolhead else 0.0)
            wait_edit.valueChanged.connect(
                lambda value, idx=i: self._on_toolhead_field_changed(idx, "toolhead_wait", value)
            )
            coolant_layout.addRow("Wait Time (s)", wait_edit)

            type_specific_layout.addWidget(coolant_widget)

            layout.addWidget(type_specific_group)

            # Add tab to toolheads tabs, in a scroll area so it does not set the dialog's height
            scroll = QtGui.QScrollArea()
            scroll.setWidgetResizable(True)
            scroll.setWidget(tab)
            self.toolheads_tabs.addTab(scroll, toolhead.name if toolhead else f"Toolhead {i+1}")

            # Store widget references for updates
            self.toolhead_edits.append(
                {
                    "type": type_combo,
                    "name": name_edit,
                    "id": id_edit,
                    "max_power_kw": max_power_edit,
                    "max_rpm": max_rpm_edit,
                    "min_rpm": min_rpm_edit,
                    "wavelength": wavelength_edit,
                    "pressure": pressure_edit,
                    "amperage": amperage_edit,
                    "coolant_flood": coolant_flood_check,
                    "coolant_mist": coolant_mist_check,
                    "coolant_delay": coolant_delay_edit,
                    "wait": wait_edit,
                    "rpm_widget": rpm_widget,
                    "laser_widget": laser_widget,
                    "waterjet_widget": waterjet_widget,
                    "plasma_widget": plasma_widget,
                    "coolant_widget": coolant_widget,
                    "type_specific_group": type_specific_group,
                }
            )

            # Update visibility based on initial toolhead type
            self._update_toolhead_type_visibility(i)

        # Update button state
        self._update_toolhead_button_state()
        final_count = len(self.machine.toolheads) if self.machine else 0
        Path.Log.debug(f"update_toolheads() completed with {final_count} toolheads")

    def setup_output_tab(self):
        """Set up the combined output and processing options tab.

        Uses the shared ``build_output_options`` helper so that the same
        layout is produced in the Machine Editor and the Post-Processing
        dialog.
        """
        # Use scroll area for all the options
        scroll = QtGui.QScrollArea()
        scroll.setWidgetResizable(True)
        scroll_widget = QtGui.QWidget()
        layout = QtGui.QVBoxLayout(scroll_widget)
        scroll.setWidget(scroll_widget)

        tab_layout = QtGui.QVBoxLayout(self.output_tab)
        tab_layout.addWidget(scroll)

        if self.machine:
            section_widgets = build_output_options(self.machine, layout)

            # Wire every generated widget back to the Machine object so
            # that edits are persisted in real-time (same as before).
            output_sections = ("header", "comments", "formatting", "precision", "duplicates")
            for section_name, widgets in section_widgets.items():
                if section_name == "main":
                    # Main output fields use a dedicated handler
                    for field_name, widget in widgets.items():
                        self._connect_main_output_widget(field_name, widget)
                elif section_name == "processing":
                    self._connect_widgets_to_machine(widgets, "processing")
                elif section_name in output_sections:
                    self._connect_widgets_to_machine(widgets, f"output.{section_name}")

        layout.addStretch()

    def _on_output_field_changed(self, field_name: str, value):
        """Handle changes to main output option fields."""
        if self.machine and hasattr(self.machine.output, field_name):
            # Special handling for units field - convert string to enum
            if field_name == "units":
                from Machine.models.machine import OutputUnits

                value = OutputUnits.METRIC if value == "metric" else OutputUnits.IMPERIAL
            setattr(self.machine.output, field_name, value)

    def _connect_main_output_widget(self, field_name, widget):
        """Connect a main-section output widget to _on_output_field_changed.

        The shared layout builder creates these widgets but does not connect
        them to any model — that is the caller's responsibility.
        """
        if isinstance(widget, QtGui.QCheckBox):
            widget.toggled.connect(
                lambda checked, fn=field_name: self._on_output_field_changed(fn, checked)
            )
        elif isinstance(widget, QtGui.QComboBox):
            widget.currentIndexChanged.connect(
                lambda idx, w=widget, fn=field_name: self._on_output_field_changed(
                    fn, w.itemData(idx)
                )
            )

    def setup_postprocessor_tab(self):
        """Set up the postprocessor configuration tab with selector and properties."""
        # Use scroll area for all the options
        scroll = QtGui.QScrollArea()
        scroll.setWidgetResizable(True)
        scroll_widget = QtGui.QWidget()
        layout = QtGui.QVBoxLayout(scroll_widget)
        scroll.setWidget(scroll_widget)

        main_layout = QtGui.QVBoxLayout(self.postprocessor_tab)
        main_layout.addWidget(scroll)

        # === Postprocessor Selection ===
        selector_group = QtGui.QGroupBox(translate("CAM_MachineEditor", "Postprocessor Selection"))
        selector_layout = QtGui.QFormLayout(selector_group)
        layout.addWidget(selector_group)

        # Postprocessor combo box
        self.post_processor_combo = QtGui.QComboBox()
        self.post_processor_combo.setEditable(False)
        self.postProcessorDefaultTooltip = translate(
            "CAM_MachineEditor", "Select the postprocessor file for this machine"
        )
        self.post_processor_combo.setToolTip(self.postProcessorDefaultTooltip)

        # Populate postprocessor list - only show new-style machine post processors
        self.post_processor_combo.clear()
        postProcessors = Path.Preferences.allEnabledMachinePostProcessors([""])
        for post in postProcessors:
            self.post_processor_combo.addItem(post)

        # Ensure generic post processor is always available as fallback
        if self.post_processor_combo.findText("generic") < 0:
            self.post_processor_combo.addItem("generic")

        Path.Log.info(
            f"Machine Editor: Showing {self.post_processor_combo.count()} machine postprocessors"
        )

        # Connect signals
        self._current_post_name = ""
        self.post_processor_combo.currentIndexChanged.connect(self._on_post_processor_changed)

        selector_layout.addRow(
            translate("CAM_MachineEditor", "Post Processor:"), self.post_processor_combo
        )

        # === Postprocessor Properties ===
        self.post_properties_group = QtGui.QGroupBox(
            translate("CAM_MachineEditor", "Postprocessor Configuration")
        )
        self.post_properties_layout = QtGui.QFormLayout(self.post_properties_group)
        self.post_properties_widgets = {}  # Store widgets for property access
        self.post_properties_group.setVisible(False)  # Hidden until postprocessor selected
        layout.addWidget(self.post_properties_group)

        layout.addStretch()

    def _connect_widgets_to_machine(self, widgets: Dict[str, QtGui.QWidget], parent_path: str):
        """Connect widgets to update Machine object fields.

        Args:
            widgets: Dictionary of field_name -> widget
            parent_path: Path to parent object (e.g., 'output', 'precision')
        """
        for field_name, widget in widgets.items():
            field_path = f"{parent_path}.{field_name}"

            # Store widget for later population
            self.post_widgets[field_path] = widget

            # Connect based on widget type
            if isinstance(widget, QtGui.QCheckBox):
                # Use a wrapper to avoid lambda capture issues
                def make_checkbox_handler(path):
                    def handler(state):
                        # Qt.Checked = 2, Qt.Unchecked = 0
                        value = state == 2
                        self._update_machine_field(path, value)

                    return handler

                handler_func = make_checkbox_handler(field_path)
                widget.stateChanged.connect(handler_func)
            elif isinstance(widget, QtGui.QLineEdit):

                def make_lineedit_handler(path):
                    def handler(text):
                        self._update_machine_field(path, text)

                    return handler

                widget.textChanged.connect(make_lineedit_handler(field_path))
            elif isinstance(widget, QtGui.QPlainTextEdit):

                def make_plaintext_handler(path, w):
                    def handler():
                        self._update_machine_field(path, w.value_getter())

                    return handler

                widget.textChanged.connect(make_plaintext_handler(field_path, widget))
            elif isinstance(widget, (QtGui.QSpinBox, QtGui.QDoubleSpinBox)):

                def make_spinbox_handler(path):
                    def handler(value):
                        self._update_machine_field(path, value)

                    return handler

                widget.valueChanged.connect(make_spinbox_handler(field_path))
            elif isinstance(widget, QtGui.QComboBox):

                def make_combo_handler(path, w):
                    def handler(index):
                        self._update_machine_field(path, w.value_getter())

                    return handler

                widget.currentIndexChanged.connect(make_combo_handler(field_path, widget))

    def _update_machine_field(self, field_path, value):
        """Update a nested field in the machine object using dot notation."""
        if not self.machine:
            return

        try:
            parts = field_path.split(".")
            obj = self.machine

            # Navigate to the parent object
            for part in parts[:-1]:
                obj = getattr(obj, part)

            # Set the final field
            final_field = parts[-1]
            current_value = getattr(obj, final_field, None)

            # Only update if value actually changed
            if current_value != value:
                setattr(obj, final_field, value)
        except Exception as e:
            Path.Log.error(f"Error updating {field_path}: {e}")

    def _populate_post_widgets_from_machine(self, machine: Machine):
        """Populate dynamically generated post-processor widgets from machine object.

        This updates all the nested dataclass widgets (output, precision, formatting,
        blocks, processing) and top-level machine post-processing options.

        Args:
            machine: Machine object to read values from
        """

        # Helper to set widget value without triggering signals
        def set_widget_value_silent(widget, value):
            try:
                _set_widget_value(widget, value)
            except Exception as e:
                Path.Log.error(f"Could not show {value!r} in {widget!r}: {e}")

        def _set_widget_value(widget, value):
            if isinstance(widget, QtGui.QCheckBox):
                widget.blockSignals(True)
                widget.setChecked(value)
                widget.blockSignals(False)
            elif isinstance(widget, QtGui.QLineEdit):
                widget.blockSignals(True)
                widget.setText(str(value) if value is not None else "")
                widget.blockSignals(False)
            elif isinstance(widget, QtGui.QPlainTextEdit):
                widget.blockSignals(True)
                if isinstance(value, list):
                    widget.setPlainText("\n".join(value))
                else:
                    widget.setPlainText(str(value) if value is not None else "")
                widget.blockSignals(False)
            elif isinstance(widget, QtGui.QSpinBox):
                widget.blockSignals(True)
                widget.setValue(int(value) if value is not None else 0)
                widget.blockSignals(False)
            elif isinstance(widget, QtGui.QDoubleSpinBox):
                widget.blockSignals(True)
                widget.setValue(float(value) if value is not None else 0.0)
                widget.blockSignals(False)
            elif isinstance(widget, QtGui.QComboBox):
                widget.blockSignals(True)
                enum_value = value.value if hasattr(value, "value") else value  # Enum
                # Find the item with this value
                for i in range(widget.count()):
                    item_data = widget.itemData(i)
                    item_value = getattr(item_data, "value", item_data)
                    if (
                        item_data == value
                        or item_value == enum_value
                        or widget.itemText(i) == str(enum_value)
                    ):
                        widget.setCurrentIndex(i)
                        break
                widget.blockSignals(False)
                DataclassGUIGenerator._get_enum_tooltip(widget)

        # Update nested dataclass fields
        dataclass_groups = [
            ("output", machine.output),
            ("processing", machine.processing),
        ]

        for group_name, dataclass_obj in dataclass_groups:
            if dataclass_obj is None:
                continue

            # Get all fields from the dataclass
            from dataclasses import fields as dataclass_fields

            for field in dataclass_fields(dataclass_obj):
                widget_key = f"{group_name}.{field.name}"
                # Find the widget in post_widgets (it might be stored with or without the parent path)
                widget = None
                if widget_key in self.post_widgets:
                    widget = self.post_widgets[widget_key]
                elif field.name in self.post_widgets:
                    widget = self.post_widgets[field.name]

                if widget:
                    value = getattr(dataclass_obj, field.name)
                    set_widget_value_silent(widget, value)

        # Update top-level machine post-processing fields
        top_level_fields = [
            "use_tlo",
            "stop_toolhead_for_tool_change",
            "enable_coolant",
            "enable_machine_specific_commands",
        ]

        for field_name in top_level_fields:
            if field_name in self.post_widgets:
                widget = self.post_widgets[field_name]
                value = getattr(machine, field_name, None)
                if value is not None:
                    set_widget_value_silent(widget, value)

    def getPostProcessor(self, name):
        if name not in self.processor:
            processor = PostProcessorFactory.get_post_processor(None, name)
            self.processor[name] = processor
            return processor
        return self.processor[name]

    def setPostProcessorTooltip(self, widget, name, default):
        processor = self.getPostProcessor(name)
        if processor.tooltip:
            widget.setToolTip(processor.tooltip)
        else:
            widget.setToolTip(default)

    def updatePostProcessorTooltip(self):
        name = str(self.post_processor_combo.currentText())
        if name:
            self.setPostProcessorTooltip(
                self.post_processor_combo, name, self.postProcessorDefaultTooltip
            )
        else:
            self.post_processor_combo.setToolTip(self.postProcessorDefaultTooltip)
            # self.post_processor_args_edit.setToolTip(self.postProcessorArgsDefaultTooltip)

    def _post_swap_inputs(self, name):
        """Return (processing option overrides, property schema, error messages) for a post."""
        options, schema, errors = [], [], []
        if not name:
            return options, schema, errors
        try:
            processor = self.getPostProcessor(name)
        except Exception as e:
            msg = f"Could not load post processor {name!r}: {e}"
            Path.Log.error(msg)
            return options, schema, [msg]

        def call(method_name):
            # Ask the instance first: that works for classmethods, staticmethods and
            # plain methods alike.  Fall back to the class.
            method = getattr(processor, method_name, None)
            if method is None:
                method = getattr(type(processor), method_name)
            return method()

        try:
            options = list(call("get_default_processing_options") or [])
        except Exception as e:
            msg = f"Post {name!r}: get_default_processing_options failed: {e}"
            Path.Log.error(msg)
            errors.append(msg)
        try:
            schema = properties_in_scope(call("get_full_property_schema"), SCOPE_MACHINE, SCOPE_JOB)
        except Exception as e:
            msg = f"Post {name!r}: get_full_property_schema failed: {e}"
            Path.Log.error(msg)
            errors.append(msg)
        Path.Log.info(
            f"Post {name!r} ({type(processor).__name__}) supplies {len(options)} processing "
            f"default(s) and {len(schema)} propert(y/ies)"
        )
        return options, schema, errors

    def _build_post_swap_plan(self, old_name, new_name):
        new_options, new_schema, new_errors = self._post_swap_inputs(new_name)
        old_options, old_schema, _ = self._post_swap_inputs(old_name)
        base_schema = properties_in_scope(
            PostProcessor.get_common_property_schema(), SCOPE_MACHINE, SCOPE_JOB
        )
        plan = build_post_swap_plan(
            self.machine,
            new_options,
            new_schema,
            base_schema,
            old_options,
            old_schema,
            labels=DataclassGUIGenerator.FIELD_LABELS,
        )
        plan.errors[:0] = new_errors
        return plan

    def _revert_post_selection(self, name):
        """Revert post values"""
        self.post_processor_combo.blockSignals(True)
        index = self.post_processor_combo.findText(name, QtCore.Qt.MatchFixedString)
        self.post_processor_combo.setCurrentIndex(max(index, 0))
        self.post_processor_combo.blockSignals(False)
        self.updatePostProcessorTooltip()

    def _on_post_processor_changed(self, _index=None):
        """The user picked a different post processor."""
        if not self.machine:
            return

        new_name = str(self.post_processor_combo.currentText())
        old_name = self._current_post_name
        if new_name == old_name:
            return

        accepted, rejected = [], []
        try:
            plan = self._build_post_swap_plan(old_name, new_name)
            Path.Log.info(
                f"Post swap {old_name!r} -> {new_name!r}: {len(plan.changes)} difference(s), "
                f"{len(plan.errors)} invalid default(s)"
            )
            if old_name and plan.changes:
                dialog = PostSwapDialog(plan, new_name, parent=self)
                if dialog.exec_() != QtGui.QDialog.Accepted:
                    self._revert_post_selection(old_name)
                    return
                accepted = dialog.accepted_changes()
                rejected = dialog.rejected_changes()
            else:
                # Nothing to compare against when no post was selected before (or nothing
                # differs): take the post's defaults without the popup.
                accepted = list(plan.changes)
                if plan.errors:
                    QtGui.QMessageBox.warning(
                        self,
                        translate("CAM_MachineEditor", "Post Processor Defaults"),
                        translate(
                            "CAM_MachineEditor",
                            "Some defaults supplied by '{post}' were ignored:",
                        ).format(post=new_name)
                        + "\n\n"
                        + "\n".join(plan.errors),
                    )
        except Exception as e:
            # Catch broken posts so they do not mess up the machine
            Path.Log.error(f"Could not compare settings for post {new_name!r}: {e}")
            accepted, rejected = [], []

        try:
            self.machine.postprocessor_file_name = new_name
            self._current_post_name = new_name
            apply_post_swap_changes(self.machine, accepted, rejected)
        except Exception as e:
            Path.Log.error(f"Could not apply settings for post {new_name!r}: {e}")
        finally:
            self.updatePostProcessorTooltip()
            self.updatePostProcessorProperties()
            if hasattr(self, "post_widgets"):
                self._populate_post_widgets_from_machine(self.machine)

    def updatePostProcessorProperties(self):
        """Dynamically update postprocessor properties UI based on selected postprocessor's schema."""
        # Clear existing property widgets
        for i in reversed(range(self.post_properties_layout.count())):
            item = self.post_properties_layout.itemAt(i)
            if item.widget():
                item.widget().deleteLater()
            elif item.layout():
                self.post_properties_layout.removeItem(item)

        self.post_properties_widgets.clear()

        # Get selected postprocessor
        post_name = str(self.post_processor_combo.currentText())
        if not post_name:
            self.post_properties_group.setVisible(False)
            return

        # Try to get the postprocessor class and its property schema
        try:
            processor = self.getPostProcessor(post_name)
            if processor is None:
                self.post_properties_group.setVisible(False)
                return

            # Get property schema from the processor class
            processor_class = processor.__class__

            # Use get_full_property_schema if available (includes common + specific properties)
            # Fall back to get_property_schema for backward compatibility
            if hasattr(processor_class, "get_full_property_schema"):
                schema = processor_class.get_full_property_schema()
            elif hasattr(processor_class, "get_property_schema"):
                schema = processor_class.get_property_schema()
            else:
                self.post_properties_group.setVisible(False)
                return

            if not schema:
                self.post_properties_group.setVisible(False)
                return

            # Create widgets for each property in the schema.  The machine
            # editor owns the "machine" and "job" scopes: "machine" properties
            # are only editable here, "job" properties get their default here
            # and can be overridden per run in the post-processing dialog.
            # "run" and "internal" properties never appear in this editor.
            for prop in properties_in_scope(schema, SCOPE_MACHINE, SCOPE_JOB):
                prop_name = prop.get("name")
                prop_label = prop.get("label", prop_name)
                prop_default = prop.get("default")
                prop_help = prop.get("help", "")
                prop_type = prop.get("type")

                # Get current value from machine config or use default
                current_value = self.machine.postprocessor_properties.get(prop_name, prop_default)

                # Create appropriate widget based on type
                widget = PostProcessorPropertyManager.create_property_widget(prop, current_value)
                if widget:
                    widget.setToolTip(prop_help)
                    self.post_properties_layout.addRow(prop_label, widget)
                    self.post_properties_widgets[prop_name] = widget

                    # Connect widget to update machine properties
                    PostProcessorPropertyManager.connect_property_widget(
                        widget, prop_name, prop_type, self.machine
                    )

            self.post_properties_group.setVisible(True)

        except Exception as e:
            Path.Log.warning(f"Failed to load postprocessor properties for {post_name}: {e}")
            self.post_properties_group.setVisible(False)

    def populate_kinematics_fields(self):
        """Populate kinematics fields from machine object."""
        if not self.machine:
            return

        kinematics = self.machine.kinematics
        self.tcp_supported_check.setChecked(kinematics.tcp_supported)
        self.rotation_strategy_combo.setCurrentIndex(
            max(0, self.rotation_strategy_combo.findData(kinematics.rotation_strategy))
        )

        # Notes
        self.kinematics_notes_edit.setText(self.machine.kinematics.notes)

    def populate_from_machine(self, machine: Machine):
        """Populate UI fields from Machine object.

        Args:
            machine: Machine object containing configuration
        """
        self.name_edit.setText(machine.name)
        self.manufacturer_edit.setText(machine.manufacturer)
        self.description_edit.setText(machine.description)
        units = machine.configuration_units

        # Populate kinematics fields
        self.populate_kinematics_fields()
        self.units_combo.blockSignals(True)
        index = self.units_combo.findData(units)
        if index >= 0:
            self.units_combo.setCurrentIndex(index)
        self.units_combo.blockSignals(False)
        self.current_units = units
        machine_type = machine.machine_type
        self.type_combo.blockSignals(True)
        index = self.type_combo.findData(machine_type)
        if index >= 0:
            self.type_combo.setCurrentIndex(index)
        self.type_combo.blockSignals(False)

        # Post processor selection (in Postprocessor tab)
        if self.enable_machine_postprocessor:
            post_processor = machine.postprocessor_file_name
            self.post_processor_combo.blockSignals(True)
            index = self.post_processor_combo.findText(post_processor, QtCore.Qt.MatchFixedString)
            if index >= 0:
                self.post_processor_combo.setCurrentIndex(index)
            else:
                self.post_processor_combo.setCurrentIndex(0)
            self.post_processor_combo.blockSignals(False)
            # The combo always shows an item, ignore when there is no post selected
            self._current_post_name = (
                str(self.post_processor_combo.currentText()) if index >= 0 else ""
            )

            # Trigger property loading after setting postprocessor
            self.updatePostProcessorTooltip()
            self.updatePostProcessorProperties()

        # Get units for suffixes in populate
        self.update_toolheads()  # Update toolheads UI
        self._update_toolhead_button_state()

        # Update axes to show joint details from loaded machine
        self.update_axes()

        # Post processor configuration - populate dynamically generated widgets
        if self.enable_machine_postprocessor and hasattr(self, "post_widgets"):
            # Update all post-processor widgets from machine object
            self._populate_post_widgets_from_machine(machine)

    def to_machine(self) -> Machine:
        """Convert UI state to Machine object.

        Returns:
            Machine object with configuration from UI
        """
        # The machine object is already up-to-date from signal handlers
        # (both axes and toolheads update in real-time)
        return self.machine

    def to_data(self) -> Dict[str, Any]:
        """Convert UI state to machine data dictionary.

        Returns:
            Dict containing complete machine configuration in JSON format
        """
        # Update machine from UI first (toolheads need to be synchronized)
        machine = self.to_machine()

        # Use Machine's to_dict method for serialization
        return machine.to_dict()

    def toggle_editor_mode(self):
        """Toggle between form view and text editor view."""
        if self.text_mode:
            # Switching from text to form mode
            try:
                # Parse JSON from text editor
                json_text = self.text_editor.toPlainText()
                data = json.loads(json_text)
                # Create Machine object from JSON and populate form
                self.machine = Machine.from_dict(data)
                self.populate_from_machine(self.machine)
                # Show form, hide editor
                self.tabs.show()
                self.text_editor.hide()
                self.toggle_button.setText(translate("CAM_MachineEditor", "Edit as Text"))
                self.text_mode = False
            except json.JSONDecodeError as e:
                QtGui.QMessageBox.critical(
                    self,
                    translate("CAM_MachineEditor", "JSON Error"),
                    translate("CAM_MachineEditor", "Invalid JSON: {}").format(str(e)),
                )
            except Exception as e:
                QtGui.QMessageBox.critical(
                    self,
                    translate("CAM_MachineEditor", "Error"),
                    translate("CAM_MachineEditor", "Failed to parse data: {}").format(str(e)),
                )
        else:
            # Switching from form to text mode
            try:
                # self.machine is already up-to-date from signal handlers
                # Just serialize it to JSON
                data = self.machine.to_dict()
                json_text = json.dumps(data, indent=4, sort_keys=True)
                self.text_editor.setPlainText(json_text)
                # Hide form, show editor
                self.tabs.hide()
                self.text_editor.show()
                self.toggle_button.setText(translate("CAM_MachineEditor", "Edit as Form"))
                self.text_mode = True
            except Exception as e:
                QtGui.QMessageBox.critical(
                    self,
                    translate("CAM_MachineEditor", "Error"),
                    translate("CAM_MachineEditor", "Failed to generate JSON: {}").format(str(e)),
                )

    def _current_machine_and_raw(self):
        """Return (machine, raw_dict) for whatever is currently in the editor.

        In text mode the JSON buffer is the truth and has not been parsed yet.
        Otherwise ``self.machine`` is kept current by the field signal handlers,
        and the dict is produced from it -- which means the dropped-data check
        cannot fire, since there is no on-disk document to compare against.

        Raises:
            json.JSONDecodeError: the text buffer is not valid JSON.
            Exception: the document does not load into a Machine.
        """
        if self.text_mode:
            raw = json.loads(self.text_editor.toPlainText())
            return Machine.from_dict(raw), raw
        return self.machine, None

    def validate_current_machine(self):
        """Run the shared validator against the machine being edited.

        Uses the same checks as the command line validator, so a definition
        that passes here will pass CI in the machine repository.
        """
        try:
            machine, raw = self._current_machine_and_raw()
        except json.JSONDecodeError as exc:
            QtGui.QMessageBox.critical(
                self,
                translate("CAM_MachineEditor", "Validation"),
                translate("CAM_MachineEditor", "Invalid JSON: {}").format(str(exc)),
            )
            return
        except Exception as exc:
            QtGui.QMessageBox.critical(
                self,
                translate("CAM_MachineEditor", "Validation"),
                translate("CAM_MachineEditor", "This machine does not load: {}").format(str(exc)),
            )
            return

        if machine is None:
            return

        findings = validate_machine(machine, raw=raw, source=self.filename)

        errors = [f for f in findings if f.severity is Severity.ERROR]
        warnings = [f for f in findings if f.severity is Severity.WARNING]

        if not errors and not warnings:
            QtGui.QMessageBox.information(
                self,
                translate("CAM_MachineEditor", "Validation"),
                translate("CAM_MachineEditor", "No problems found."),
            )
            return

        if errors:
            icon = QtGui.QMessageBox.Critical
            summary = translate("CAM_MachineEditor", "{} error(s) and {} warning(s) found.").format(
                len(errors), len(warnings)
            )
        else:
            icon = QtGui.QMessageBox.Warning
            summary = translate("CAM_MachineEditor", "{} warning(s) found.").format(len(warnings))

        box = QtGui.QMessageBox(self)
        box.setIcon(icon)
        box.setWindowTitle(translate("CAM_MachineEditor", "Validation"))
        box.setText(summary)
        box.setDetailedText("\n\n".join(f"[{f.severity.value}] {f.message}" for f in findings))
        box.exec_()

    def accept(self):
        """Handle save and close action."""
        # Check for duplicate machine names when creating new machines
        if self.text_mode:
            try:
                json_text = self.text_editor.toPlainText()
                data = json.loads(json_text)
                machine_name = data.get("machine", {}).get("name", "")
            except json.JSONDecodeError:
                machine_name = ""
        else:
            machine_name = self.name_edit.text().strip()

        # Check for duplicate machine names
        if machine_name:
            existing_machines = MachineFactory.list_configurations()
            # Case-insensitive check to match get_machine behavior
            machine_name_lower = machine_name.lower()
            existing_names_lower = [name.lower() for name in existing_machines]

            # For existing machines, allow keeping the same name (case-insensitive)
            current_name_allowed = False
            if self.filename:
                try:
                    current_machine = MachineFactory.load_configuration(self.filename)
                    current_name = current_machine.name.lower()
                    if machine_name_lower == current_name:
                        current_name_allowed = True
                except Exception:
                    # Failed to load current machine configuration, assume name is not allowed
                    pass

            if machine_name_lower in existing_names_lower and not current_name_allowed:
                QtGui.QMessageBox.warning(
                    self,
                    translate("CAM_MachineEditor", "Duplicate Machine Name"),
                    translate(
                        "CAM_MachineEditor",
                        "A machine with the name '{}' already exists. Please choose a different name.",
                    ).format(machine_name),
                )
                return

        try:
            if self.text_mode:
                # If in text mode, parse JSON and update Machine
                json_text = self.text_editor.toPlainText()
                data = json.loads(json_text)
                self.machine = Machine.from_dict(data)

            # self.machine is already up-to-date from signal handlers, just save it
            if self.filename:
                saved_path = MachineFactory.save_configuration(self.machine, self.filename)
            else:
                saved_path = MachineFactory.save_configuration(self.machine)
                self.filename = saved_path.name
            self.path = str(saved_path)  # Keep for compatibility

        except json.JSONDecodeError as e:
            QtGui.QMessageBox.critical(
                self,
                translate("CAM_MachineEditor", "JSON Error"),
                translate("CAM_MachineEditor", "Invalid JSON: {}").format(str(e)),
            )
            return
        except Exception as e:
            QtGui.QMessageBox.critical(
                self,
                translate("CAM_MachineEditor", "Error"),
                translate("CAM_MachineEditor", "Failed to save: {}").format(str(e)),
            )
            return
        super().accept()
