# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 sliptonic
# SPDX-FileCopyrightText: 2026 Billy Huddleston <billy@ivdc.com>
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

"""The material picker: the materials FreeCAD has and those its material libraries offer.

The library dialog of CAMAssets with the material kind. The caller names the models a material
must carry, such as Machinability for a Job's stock; with none, every material is listed. A
library's material is installed when it is picked."""

import os
import re
from typing import Optional, Tuple

import FreeCAD
import Materials
from PySide import QtGui

from CAMAssets import materials
from CAMAssets.dialog import AssetKind, Entry, LibraryDialog

translate = FreeCAD.Qt.translate


def _spaced(name):
    """A property's name in words: SurfaceSpeedHSS, Surface Speed HSS."""
    return re.sub(r"(?<=[a-z])(?=[A-Z])", " ", name)


def _valueText(value):
    if hasattr(value, "UserString"):
        return value.UserString
    if isinstance(value, float):
        return "%.4g" % value
    return str(value)


class MaterialAssets(AssetKind):
    """Materials that carry the models required: those FreeCAD has, by their library, and those
    the material libraries offer. A library's material FreeCAD has, of the same UUID, is listed
    once, as FreeCAD's."""

    libraryClass = materials.MaterialLibrary
    title = translate("CAM_MaterialPicker", "Material Library")
    nameColumn = translate("CAM_MaterialPicker", "Material")
    searchHint = translate("CAM_MaterialPicker", "Search materials")
    summaryText = translate(
        "CAM_MaterialPicker", "%d libraries · %d materials · %d installed · %d shown"
    )

    def __init__(self, required=()):
        self.required = list(required)
        if Materials.UUIDs().Machinability in self.required:
            self.valuesHeading = translate("CAM_MaterialPicker", "Cutting data")
        self.read()

    def read(self):
        """What FreeCAD has: all its materials by UUID, and those that carry the models."""
        self.known = materials.knownMaterials()
        self.local = {m.UUID: m for m in materials.localMaterials(self.required)}

    def entries(self, library):
        found = []
        byId = library.byId()
        for item in library.items:
            local = self.local.get(item["id"])
            if local is not None and local.LibraryName != library.module:
                # the same material in another library: listed there
                continue
            here = self.known.get(item["id"])
            if local is None and here is not None and here.LibraryName == library.module:
                # this library's material FreeCAD has, without the models required
                continue
            if local is None and self.required:
                if not materials.carries(item, self.required, byId, self.known):
                    continue
            # the library's name: it stays the same once installed
            name = item.get("name") or (local.Name if local is not None else item["id"])
            group = local.Directory if local is not None else item.get("category", "")
            found.append(Entry(name, group, library.label, library, item, local, ident=item["id"]))
        return found

    def localEntries(self, libraries, listed):
        labels = {f.module: f.label for f in libraries}
        return [
            Entry(
                m.Name,
                m.Directory,
                labels.get(m.LibraryName, m.LibraryName),
                local=m,
                ident=uuid,
            )
            for uuid, m in self.local.items()
            if uuid not in listed
        ]

    def stateText(self, state):
        # among the materials FreeCAD has, those to install are told apart
        if state == "absent":
            return translate("CAM_MaterialPicker", "Not installed")
        return super().stateText(state)

    def statusTip(self, entry):
        if entry.offered() and not entry.library.writable() and entry.state() != "absent":
            return (
                translate(
                    "CAM_MaterialPicker",
                    "Installed with the %s add-on; the Addon Manager updates it",
                )
                % entry.label
            )
        return ""

    def details(self, entry):
        material = entry.local
        item = entry.item or {}
        if material is not None:
            description = material.Description
            values = self.materialValues(material)
        else:
            card = getattr(entry, "card", None)
            general = card.get("General") if card else None
            if isinstance(general, dict):
                description = str(general.get("Description", ""))
            elif not hasattr(entry, "card"):
                description = translate("CAM_MaterialPicker", "Loading…")
            else:
                description = (
                    translate("CAM_MaterialPicker", "In %s. Install it to see its values.")
                    % entry.label
                )
            values = self.cardValues(card)
        if entry.state() == "absent":
            folder = ""
        elif entry.offered():
            folder = entry.localPath()
        else:
            folder = os.path.join(material.LibraryRoot, material.Directory)
        return {
            "title": entry.name,
            "description": description,
            "values": values,
            "facts": [
                (translate("CAM_MaterialPicker", "Library"), entry.label),
                (
                    translate("CAM_MaterialPicker", "Author"),
                    material.Author if material is not None else item.get("author", ""),
                ),
                (
                    translate("CAM_MaterialPicker", "License"),
                    material.License if material is not None else item.get("license", ""),
                ),
                (translate("CAM_MaterialPicker", "Saved to"), folder),
            ],
        }

    def requiredProperties(self):
        """The models required, as (model UUID, [(property name, label)]), sorted by name."""
        manager = Materials.ModelManager()
        found = []
        for uuid in self.required:
            try:
                model = manager.getModel(uuid)
            except Exception:
                continue
            found.append(
                (
                    uuid,
                    [
                        (name, prop.DisplayName if prop.DisplayName != name else _spaced(name))
                        for name, prop in sorted(model.Properties.items())
                    ],
                )
            )
        return found

    def materialValues(self, material):
        """The values of the models required, for a material FreeCAD has, as (label, text); a
        property it gives no value for is left out."""
        values = []
        for _, properties in self.requiredProperties():
            for name, label in properties:
                if material.hasPhysicalProperty(name):
                    value = material.getPhysicalValue(name)
                    if value is not None:
                        values.append((label, _valueText(value)))
        return values

    def cardValues(self, card):
        """The values of the models required, from a material's card read into a dict, as
        (label, text); a value with a unit in the user's units."""
        models = card.get("Models") if card else None
        if not isinstance(models, dict):
            return []
        values = []
        for uuid, properties in self.requiredProperties():
            block = next(
                (b for b in models.values() if isinstance(b, dict) and b.get("UUID") == uuid), None
            )
            if block is None:
                continue
            for name, label in properties:
                if name not in block:
                    continue
                value = block[name]
                try:
                    value = FreeCAD.Units.Quantity(value) if isinstance(value, str) else value
                except Exception:
                    pass  # not a quantity, shown as it is
                values.append((label, _valueText(value)))
        return values

    def fetching(self, entry):
        """The card of a library's material not installed, to show what it holds."""
        if entry.local is not None or not entry.offered() or hasattr(entry, "card"):
            return None

        def fetch():
            entry.card = entry.library.card(entry.item)

        return fetch

    def changed(self):
        materials.refresh()
        self.read()


def pickMaterial(parent=None, required=(), current=None, title=None) -> Optional[str]:
    """pickMaterial(parent=None, required=(), current=None, title=None) ... Open the material
    library to pick one of the materials that carry every model of required, current picked;
    return the UUID of the material picked, or None if cancelled."""
    dialog = LibraryDialog(MaterialAssets(required), parent, True, current, title)
    if dialog.exec_() != QtGui.QDialog.Accepted or dialog.picked is None:
        return None
    if dialog.picked.ident not in materials.knownMaterials():
        # installed, but not read by the material system, as when its modules are turned off
        FreeCAD.Console.PrintWarning(
            translate("CAM_MaterialPicker", "FreeCAD has not loaded the material %s")
            % dialog.picked.name
            + "\n"
        )
        return None
    return dialog.picked.ident


def lookup_material_name(uuid: Optional[str]) -> Optional[str]:
    """Resolve a material UUID to its display name, or None if not found."""
    if not uuid:
        return None
    try:
        material = Materials.MaterialManager().getMaterial(uuid)
    except Exception:
        return None
    if material is None:
        return None
    return getattr(material, "Name", None) or None


def pick_machinability_material(parent=None) -> Optional[Tuple[str, str]]:
    """
    Open the picker on the materials with the Machinability model and return the chosen
    ``(uuid, name)`` pair, or ``None`` if the user cancelled.
    """
    uuid = pickMaterial(
        parent,
        [Materials.UUIDs().Machinability],
        title=translate("CAM_FeedsSpeeds", "Choose material"),
    )
    if uuid is None:
        return None
    return (uuid, lookup_material_name(uuid) or "")
