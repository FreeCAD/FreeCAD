# SPDX-License-Identifier: LGPL-2.1-or-later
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

"""The Machine Library: the machines of every registered library, each installed alone."""

import html
import os

import FreeCAD
from PySide import QtCore, QtGui

from CAMAssets import library as assets
from CAMAssets.dialog import AssetKind, Entry, LibraryDialog
from Machine.models import library
from Machine.models.machine import MachineFactory

translate = FreeCAD.Qt.translate

# marks a machine whose file includes its 3D model, before its name
MODEL_ICON = ":/icons/CAM_MachineModel.svg"
# the width of the picked machine's thumbnail in the details
THUMBNAIL_WIDTH = 240


class MachineAssets(AssetKind):
    """Machines: saved as templates, from which the Machine Editor makes machines."""

    libraryClass = library.MachineLibrary
    title = translate("CAM_MachineLibrary", "Machine Library")
    nameColumn = translate("CAM_MachineLibrary", "Machine")
    searchHint = translate("CAM_MachineLibrary", "Search machines, makers, controllers")
    columns = (
        translate("CAM_MachineLibrary", "Maker"),
        translate("CAM_MachineLibrary", "Axes"),
        translate("CAM_MachineLibrary", "Units"),
    )
    summaryText = translate(
        "CAM_MachineLibrary", "%d libraries · %d machines · %d installed · %d shown"
    )
    noLibraryText = translate("CAM_MachineLibrary", "No machine library is known.")

    def __init__(self):
        # the thumbnail of each machine picked, by its file's address: its bytes as fetched,
        # away from the GUI thread, and as a pixmap, or None
        self.pictures = {}
        self.thumbnails = {}

    def localEntries(self, libraries, listed):
        """The templates saved from a library that no library lists now, as when the library
        was removed; they can be removed."""
        found = []
        for folder, path in library.orphans(libraries):
            group = path.parent.relative_to(folder).as_posix()
            # its library's folder, removed with the folders it leaves empty
            entry = Entry(path.stem, "" if group == "." else group, folder.name, path=str(path))
            entry.local = str(folder)
            found.append(entry)
        return found

    def cells(self, entry):
        item = entry.item or {}
        return [str(item.get(k) or "") for k in ("maker", "axes", "units")]

    def icon(self, entry):
        if entry.item is not None and library.modelFiles(entry.item):
            # a machine whose file brings its 3D model, for the simulator's machine view
            return QtGui.QIcon(MODEL_ICON)
        return None

    def tooltip(self, entry):
        item = entry.item or {}
        tip = [entry.name, item.get("description")]
        if library.modelFiles(item):
            tip.append(translate("CAM_MachineLibrary", "Includes a 3D model"))
        # as rich text, so a long description wraps
        return "<p>%s</p>" % "<br>".join(html.escape(t) for t in tip if t)

    def filterText(self):
        return translate("CAM_MachineLibrary", "Axes: any")

    def filterValue(self, entry):
        return str((entry.item or {}).get("axes") or "")

    def searchText(self, entry):
        item = entry.item or {}
        return " ".join(
            [entry.name] + [str(item.get(k, "")) for k in ("maker", "description", "postprocessor")]
        )

    def stateText(self, state):
        if state == "local":
            return translate("CAM_MachineLibrary", "Installed")
        return super().stateText(state)

    def statusTip(self, entry):
        if not entry.offered():
            return translate("CAM_MachineLibrary", "No registered library lists it now")
        return ""

    def details(self, entry):
        item = entry.item or {}
        # the maker in front, unless the machine's name already starts with it
        maker, name = item.get("maker", ""), entry.name
        return {
            "title": name if not maker or name.startswith(maker) else maker + " " + name,
            "picture": self.thumbnailOf(item) if item else None,
            "description": item.get("description", ""),
            "facts": [
                (
                    translate("CAM_MachineLibrary", "Post"),
                    (item.get("postprocessor") or "-") if item else "",
                ),
                (translate("CAM_MachineLibrary", "Library"), entry.label),
                (
                    translate("CAM_MachineLibrary", "File"),
                    os.path.basename(item["file"]) if item else "",
                ),
                (
                    translate("CAM_MachineLibrary", "3D model"),
                    "\n".join(os.path.basename(e["file"]) for e in library.modelFiles(item)),
                ),
                (translate("CAM_MachineLibrary", "License"), item.get("license", "")),
                (
                    translate("CAM_MachineLibrary", "Saved to"),
                    entry.localPath() if entry.state() != "absent" else "",
                ),
            ],
        }

    def fetching(self, entry):
        item = entry.item
        if item is None or not item.get("thumbnail") or item["url"] in self.pictures:
            return None

        def fetch():
            self.pictures[item["url"]] = library.thumbnail(item)

        return fetch

    def thumbnailOf(self, item):
        """The machine's thumbnail at the details' width, once fetched, or None."""
        if item["url"] not in self.thumbnails and item["url"] in self.pictures:
            pixmap = QtGui.QPixmap()
            data = self.pictures[item["url"]]
            if data and pixmap.loadFromData(data):
                pixmap = pixmap.scaledToWidth(THUMBNAIL_WIDTH, QtCore.Qt.SmoothTransformation)
            else:
                pixmap = None
            self.thumbnails[item["url"]] = pixmap
        return self.thumbnails.get(item["url"])

    def remove(self, entry):
        # the library is gone: its folder goes too once empty
        assets.removeFile(entry.path, os.path.dirname(entry.local))

    def changed(self):
        # a library's folder joins or leaves the Machine Editor's templates
        MachineFactory.rescan_addon_dirs()

    def installedNote(self, names):
        return translate(
            "CAM_MachineLibrary",
            "Installed as templates: %s\n\nAdd a machine from one with the Machine Editor's "
            "Template list.",
        ) % ", ".join(names)


class MachineLibraryDialog(LibraryDialog):
    """The Machine Library; installed holds the paths of the templates saved."""

    def __init__(self, parent=None):
        super().__init__(MachineAssets(), parent)
