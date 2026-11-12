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
import time

import FreeCAD
import FreeCADGui
import Path
from PySide import QtCore, QtGui

from CAMAssets import library as assets
from Machine.models import library
from Machine.models.machine import MachineFactory
from Path.Base.Gui.Util import rowHover

translate = FreeCAD.Qt.translate

# the list's column of a machine's status
STATE_COLUMN = 4
# marks a machine whose file includes its 3D model, before its name; the list's icon size, set in
# the .ui, lets its detail show
MODEL_ICON = ":/icons/CAM_MachineModel.svg"
# how long the note that machines were installed stays up, in milliseconds
INSTALLED_NOTE_MS = 5000
# the width of the picked machine's thumbnail in the details
THUMBNAIL_WIDTH = 240
# the states each of the Show filter's choices lists, in the order the .ui gives them
SHOW = (None, ("absent",), ("current", "update", "modified"), ("update",))
# the details' values, by the key of the index entry's fact each shows
FACTS = ("postprocessor", "library", "file", "model", "license", "folder")


def _stateText(state):
    return {
        "absent": "",
        "current": translate("CAM_MachineLibrary", "Installed"),
        "update": translate("CAM_MachineLibrary", "Update available"),
        "modified": translate("CAM_MachineLibrary", "Changed here"),
    }[state]


class MachineLibraryDialog:
    """Lists the machines of every registered library, grouped by library and by the folder
    each library keeps them in. Install saves the machines picked as templates, in a folder for
    each library; installed holds the paths saved."""

    def __init__(self, parent=None):
        self.dialog = FreeCADGui.PySideUic.loadUi(":/panels/DlgMachineLibrary.ui")
        self.dialog.setParent(parent or FreeCADGui.getMainWindow(), self.dialog.windowFlags())
        self.installed = []
        # the templates the Install button can remove
        self.removable = set()
        # those installed while the machines picked now stay picked: removable only once another
        # pick, so the button that just installed them does not remove them at the next click
        self.fresh = set()
        # the thumbnail of each machine picked, by its file's address: a pixmap, or None
        self.thumbnails = {}
        # each library: (label, address, its machines, when its kept index was kept or None, the
        # error reading it or None)
        self.libraries = []
        for name in (
            "libraryPick",
            "branchPick",
            "search",
            "axesPick",
            "showPick",
            "tree",
            "details",
            "title",
            "thumbnail",
            "description",
            "summary",
            "updateAllButton",
            "installButton",
        ):
            setattr(self, name, getattr(self.dialog, name))
        self.factsLayout = self.dialog.findChild(QtGui.QFormLayout, "factsLayout")
        self.facts = {key: getattr(self.dialog, key) for key in FACTS}
        # the picked library's branch, for one that lists branches to pick from
        self.branchPick.hide()
        font = self.title.font()
        font.setBold(True)
        font.setPointSizeF(font.pointSizeF() * 1.15)
        self.title.setFont(font)
        rowHover(self.tree)
        # the machine's name takes the room the other columns leave, shortened in its middle
        header = self.tree.header()
        header.setStretchLastSection(False)
        header.setSectionResizeMode(QtGui.QHeaderView.ResizeToContents)
        header.setSectionResizeMode(0, QtGui.QHeaderView.Stretch)

        self.tree.itemSelectionChanged.connect(self.pickChanged)
        self.tree.itemDoubleClicked.connect(lambda *args: self.save(self.chosen()))
        self.updateAllButton.clicked.connect(self.updateAll)
        self.installButton.clicked.connect(self.install)
        self.libraryPick.currentIndexChanged.connect(lambda *args: self.libraryPicked())
        self.branchPick.activated.connect(lambda *args: self.branchPicked())
        self.axesPick.currentIndexChanged.connect(lambda *args: self.fill())
        self.showPick.currentIndexChanged.connect(lambda *args: self.fill())
        self.search.textChanged.connect(lambda *args: self.fill())
        QtCore.QTimer.singleShot(0, self.load)

    def exec_(self):
        return self.dialog.exec_()

    def libraryPicked(self):
        """Show the picked library's branch, when it lists branches to pick from."""
        address = self.libraryPick.currentData()
        found = library.pickableAt(address) if address else None
        self.branchPick.setVisible(found is not None)
        if found is not None:
            name, branches = found
            with QtCore.QSignalBlocker(self.branchPick):
                self.branchPick.clear()
                self.branchPick.addItems(branches)
                self.branchPick.setCurrentText(self.branchOf(name, branches))
        self.fill()

    def branchOf(self, name, branches):
        """The branch a library that lists branches is listed on."""
        return library.branch(name) or branches[0]

    def branchPicked(self):
        """List the picked library on the branch picked, and keep that branch."""
        found = library.pickableAt(self.libraryPick.currentData())
        picked = self.branchPick.currentText().strip()
        if found is None or not picked:
            return
        name, branches = found
        library.setBranch(name, "" if picked == branches[0] else picked)
        self.load()

    def load(self):
        """Read every library's index, its kept copy when it cannot be fetched."""
        shown = self.libraryPick.currentData()
        shown = assets.libraryKey(shown) if shown else None
        self.libraries = []
        QtGui.QApplication.setOverrideCursor(QtCore.Qt.WaitCursor)
        try:
            for label, address in library.libraries():
                try:
                    items, keptAt = library.loadIndex(address)
                    folder = library.templateFolder(label)
                    items = [dict(item, folder=folder) for item in items]
                    self.removable.update(
                        library.localPath(item, folder)
                        for item in items
                        if library.status(item, folder) != "absent"
                    )
                    self.libraries.append((label, address, items, keptAt, None))
                except ValueError as e:
                    Path.Log.warning(str(e))
                    self.libraries.append((label, address, [], None, str(e)))
        finally:
            QtGui.QApplication.restoreOverrideCursor()
        with QtCore.QSignalBlocker(self.libraryPick), QtCore.QSignalBlocker(self.axesPick):
            self.libraryPick.clear()
            self.libraryPick.addItem(translate("CAM_MachineLibrary", "All libraries"), None)
            for label, address, *_ in self.libraries:
                self.libraryPick.addItem(label, address)
                # the library shown before, on its new branch
                if shown and assets.libraryKey(address) == shown:
                    self.libraryPick.setCurrentIndex(self.libraryPick.count() - 1)
            self.axesPick.clear()
            self.axesPick.addItem(translate("CAM_MachineLibrary", "Axes: any"), None)
            axes = {i.get("axes", "") for entry in self.libraries for i in entry[2]}
            for name in sorted(a for a in axes if a):
                self.axesPick.addItem(name, name)
        if not self.libraries:
            self.summary.setText(translate("CAM_MachineLibrary", "No machine library is known."))
        self.libraryPicked()

    def listed(self, item):
        """Whether the filters let a machine through."""
        axes = self.axesPick.currentData()
        if axes and item.get("axes") != axes:
            return False
        states = SHOW[max(0, self.showPick.currentIndex())]
        if states and library.status(item, item["folder"]) not in states:
            return False
        words = self.search.text().lower().split()
        text = " ".join(
            str(item.get(k, "")) for k in ("label", "maker", "description", "postprocessor")
        ).lower()
        return all(w in text for w in words)

    def fill(self):
        """List the machines the filters let through, grouped by library and folder."""
        self.tree.clear()
        picked = self.libraryPick.currentData()
        filtered = bool(
            self.search.text().strip()
            or self.axesPick.currentData()
            or self.showPick.currentIndex()
        )
        shown = 0
        for label, address, items, keptAt, error in self.libraries:
            if picked and address != picked:
                continue
            found = library.pickableAt(address)
            if found is not None:
                # the branch it is listed on, for a library that lists branches
                label = "%s (%s)" % (label, self.branchOf(*found))
            top = QtGui.QTreeWidgetItem([label])
            top.setFlags(QtCore.Qt.ItemIsEnabled)
            top.setToolTip(0, address)
            font = top.font(0)
            font.setBold(True)
            top.setFont(0, font)
            if error:
                top.setText(1, translate("CAM_MachineLibrary", "could not be read"))
            elif keptAt is not None:
                top.setText(
                    1,
                    translate("CAM_MachineLibrary", "offline, listed from the copy kept %s")
                    % time.strftime("%Y-%m-%d", time.localtime(keptAt)),
                )
            self.tree.addTopLevelItem(top)
            groups = {}
            for item in sorted(items, key=lambda i: (i.get("group", ""), i.get("label", ""))):
                if not self.listed(item):
                    continue
                group = item.get("group", "")
                if group not in groups:
                    groups[group] = QtGui.QTreeWidgetItem(top, [group or label])
                    groups[group].setFlags(QtCore.Qt.ItemIsEnabled)
                self.addMachine(groups[group], item, label)
                shown += 1
            # a library none of whose machines pass the filters is left out, unless unread
            if filtered and not groups and not error:
                self.tree.takeTopLevelItem(self.tree.indexOfTopLevelItem(top))
        self.tree.expandAll()
        self.counts(shown)
        self.picked()

    def addMachine(self, parent, item, label):
        row = QtGui.QTreeWidgetItem(
            parent,
            [
                item.get("label", ""),
                item.get("maker", ""),
                item.get("axes", ""),
                item.get("units", ""),
                _stateText(library.status(item, item["folder"])),
            ],
        )
        row.setData(0, QtCore.Qt.UserRole, dict(item, libraryLabel=label))
        # the whole name first, as the list may shorten it
        tip = [item.get("label"), item.get("description")]
        if library.modelFiles(item):
            # a machine whose file brings its 3D model, for the simulator's machine view
            row.setIcon(0, QtGui.QIcon(MODEL_ICON))
            tip.append(translate("CAM_MachineLibrary", "Includes a 3D model"))
        # as rich text, so a long description wraps
        row.setToolTip(0, "<p>%s</p>" % "<br>".join(html.escape(t) for t in tip if t))
        return row

    def machines(self):
        """Every machine listed, as its row."""
        found = []
        rows = QtGui.QTreeWidgetItemIterator(self.tree)
        while rows.value():
            if rows.value().data(0, QtCore.Qt.UserRole):
                found.append(rows.value())
            rows += 1
        return found

    def counts(self, shown):
        machines = sum(len(entry[2]) for entry in self.libraries)
        here = sum(
            library.status(i, i["folder"]) != "absent" for entry in self.libraries for i in entry[2]
        )
        self.summary.setText(
            translate("CAM_MachineLibrary", "%d libraries · %d machines · %d installed · %d shown")
            % (len(self.libraries), machines, here, shown)
        )
        updates = [r for r in self.machines() if self.state(r) == "update"]
        self.updateAllButton.setText(
            translate("CAM_MachineLibrary", "Update all (%d)") % len(updates)
        )
        self.updateAllButton.setEnabled(bool(updates))

    def state(self, row):
        item = row.data(0, QtCore.Qt.UserRole)
        return library.status(item, item["folder"])

    def chosen(self):
        """The machines picked, as their index entries."""
        return [
            row.data(0, QtCore.Qt.UserRole)
            for row in self.tree.selectedItems()
            if row.data(0, QtCore.Qt.UserRole)
        ]

    def removing(self, items):
        """Whether the Install button removes items: each is installed, not just now while it
        stays picked, and none has a newer version to install."""
        paths = [library.localPath(item, item["folder"]) for item in items]
        return (
            bool(items)
            and all(path in self.removable and path not in self.fresh for path in paths)
            and all(library.status(item, item["folder"]) != "update" for item in items)
        )

    def pickChanged(self):
        self.fresh.clear()
        self.picked()

    def picked(self):
        items = self.chosen()
        if self.removing(items):
            self.installButton.setText(translate("CAM_MachineLibrary", "Remove"))
            self.installButton.setToolTip(
                translate(
                    "CAM_MachineLibrary",
                    "Delete the templates picked; machines made from them are kept",
                )
            )
            self.installButton.setEnabled(True)
        else:
            self.installButton.setText(translate("CAM_MachineLibrary", "Install"))
            self.installButton.setToolTip(
                translate(
                    "CAM_MachineLibrary", "Save the machines picked as templates for new machines"
                )
            )
            self.installButton.setEnabled(
                any(library.status(item, item["folder"]) != "current" for item in items)
            )
        item = items[0] if len(items) == 1 else None
        self.details.setVisible(item is not None)
        if item is None:
            return
        thumbnail = self.thumbnailOf(item)
        self.thumbnail.setPixmap(thumbnail or QtGui.QPixmap())
        self.thumbnail.setVisible(thumbnail is not None)
        # the maker in front, unless the machine's name already starts with it
        maker, name = item.get("maker", ""), item.get("label", "")
        self.title.setText(name if not maker or name.startswith(maker) else maker + " " + name)
        self.description.setText(item.get("description", ""))
        values = {
            "postprocessor": item.get("postprocessor") or "-",
            "library": item.get("libraryLabel", ""),
            "file": os.path.basename(item["file"]),
            "model": "\n".join(
                os.path.basename(entry["file"]) for entry in library.modelFiles(item)
            ),
            "license": item.get("license", ""),
            "folder": item["folder"],
        }
        for key, value in values.items():
            self.facts[key].setText(value)
            self.factsLayout.setRowVisible(self.facts[key], bool(value))
        self.details.layout().activate()

    def thumbnailOf(self, item):
        """The machine's thumbnail at the details' width, read once, or None."""
        if item["url"] not in self.thumbnails:
            pixmap = None
            QtGui.QApplication.setOverrideCursor(QtCore.Qt.WaitCursor)
            try:
                data = library.thumbnail(item)
            finally:
                QtGui.QApplication.restoreOverrideCursor()
            if data:
                pixmap = QtGui.QPixmap()
                if pixmap.loadFromData(data):
                    pixmap = pixmap.scaledToWidth(THUMBNAIL_WIDTH, QtCore.Qt.SmoothTransformation)
                else:
                    pixmap = None
            self.thumbnails[item["url"]] = pixmap
        return self.thumbnails[item["url"]]

    def save(self, items):
        """Save items; one changed here is replaced only once confirmed."""
        saved = []
        for item in items:
            state = library.status(item, item["folder"])
            if state == "current":
                continue
            if state == "modified":
                answer = QtGui.QMessageBox.question(
                    self.dialog,
                    translate("CAM_MachineLibrary", "Replace machine"),
                    translate(
                        "CAM_MachineLibrary",
                        "The template %s is not the library's. Replace it?",
                    )
                    % library.localPath(item, item["folder"]),
                )
                if answer != QtGui.QMessageBox.Yes:
                    continue
            try:
                path = library.download(item, item["folder"])
            except (OSError, ValueError) as e:
                QtGui.QMessageBox.warning(
                    self.dialog, translate("CAM_MachineLibrary", "Machine not installed"), str(e)
                )
                continue
            self.installed.append(path)
            self.removable.add(path)
            self.fresh.add(path)
            saved.append(item.get("label", ""))
            Path.Log.info(
                translate("CAM_MachineLibrary", "%s saved in %s") % (item.get("label", ""), path)
            )
        self.refresh()
        if saved:
            self.note(
                translate(
                    "CAM_MachineLibrary",
                    "Installed as templates: %s\n\nAdd a machine from one with the Machine "
                    "Editor's Template list.",
                )
                % ", ".join(saved)
            )

    def remove(self, items):
        """Delete the templates of items."""
        for item in items:
            try:
                library.remove(item, item["folder"])
            except OSError as e:
                QtGui.QMessageBox.warning(
                    self.dialog, translate("CAM_MachineLibrary", "Template not removed"), str(e)
                )
                continue
            self.removable.discard(library.localPath(item, item["folder"]))
        self.refresh()

    def refresh(self):
        """Show each machine's status again, after templates were saved or deleted."""
        # a library's folder joins or leaves the Machine Editor's templates
        MachineFactory.rescan_addon_dirs()
        for row in self.machines():
            row.setText(STATE_COLUMN, _stateText(self.state(row)))
        self.counts(len(self.machines()))
        self.picked()

    def note(self, text):
        """A note that closes itself after INSTALLED_NOTE_MS, or on OK."""
        box = QtGui.QMessageBox(
            QtGui.QMessageBox.Information,
            translate("CAM_MachineLibrary", "Machine Library"),
            text,
            QtGui.QMessageBox.Ok,
            self.dialog,
        )
        QtCore.QTimer.singleShot(INSTALLED_NOTE_MS, box.accept)
        box.exec_()

    def install(self):
        items = self.chosen()
        if self.removing(items):
            self.remove(items)
        else:
            self.save(items)

    def updateAll(self):
        self.save(
            [
                row.data(0, QtCore.Qt.UserRole)
                for row in self.machines()
                if self.state(row) == "update"
            ]
        )
