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

"""The library dialog: the assets of one kind the registered libraries offer, and those here.

One dialog serves every kind of asset; what differs between kinds is an AssetKind: its library
class, its columns, its filter, what its details show and what follows an install. The dialog
installs, updates and removes; in pick mode, OK also picks one, installing it first."""

import os
import threading
import time
import urllib.parse

import FreeCAD
import FreeCADGui
from PySide import QtCore, QtGui

from CAMAssets import library as assets
from Path.Base.Gui.Util import rowHover

translate = FreeCAD.Qt.translate

# the states each of the Show filter's choices lists, in the order the .ui gives them
SHOW = (None, ("absent",), ("local", "current", "update", "modified"), ("update",))
# the tallest a picture is shown in the details, in pixels
PICTURE_HEIGHT = 180
# how faint the details' section lines and labels are: the alpha of the text color, 0 to 255
FAINT_LINE = 70
FAINT_TEXT = 150
# how long the note that assets were installed stays up, in milliseconds
INSTALLED_NOTE_MS = 5000
# the libraries fetched this session, by address; later the copies kept are listed, so the
# dialog opens at once
_fetched = set()


class Entry:
    """An asset listed: a library's (library and item), one here (local, as its kind has it,
    and path, when it can be removed), or both."""

    def __init__(
        self, name, group, label, library=None, item=None, local=None, path=None, ident=None
    ):
        # what the asset is to its kind: its index id, or what ident gives
        self.ident = ident or (item["id"] if item is not None else path or name)
        self.name = name
        self.group = group
        self.label = label
        self.library = library
        self.item = item
        self.local = local
        self.path = path
        # worked out once: the list is made again after an install or a removal
        self._state = None

    def key(self):
        """The entry's row: the same asset in two libraries is two rows."""
        return (self.library.address if self.library is not None else self.label, self.ident)

    def offered(self):
        return self.library is not None and self.item is not None

    def state(self):
        """ "absent", "current", "update" or "modified" for a library's asset, as its library
        says; "local" for one here that no library lists."""
        if self._state is None:
            self._state = self.library.status(self.item) if self.offered() else "local"
        return self._state

    def installable(self):
        return (
            self.offered()
            and self.state() in ("absent", "update", "modified")
            and self.library.writable()
        )

    def removable(self):
        if self.offered():
            return self.library.writable() and self.state() != "absent"
        return self.path is not None

    def localPath(self):
        return self.library.localPath(self.item) if self.offered() else self.path


class AssetKind:
    """What the library dialog shows of one kind of asset. Each kind overrides what differs."""

    # the library class of the kind
    libraryClass = None
    # the window's title
    title = ""
    # the heading of the list's name column
    nameColumn = ""
    # the search field's hint
    searchHint = ""
    # the list's columns, after the name and before the status
    columns = ()
    # the heading of the details' values
    valuesHeading = translate("CAM_AssetLibrary", "Values")
    # the summary: libraries, assets listed, assets installed, assets shown
    summaryText = ""
    # said when no library of the kind is registered
    noLibraryText = ""

    def libraries(self):
        return self.libraryClass.libraries()

    def entries(self, library):
        """The entries of a library read."""
        return [
            Entry(
                item.get("label") or item.get("name") or item["id"],
                item.get("group", ""),
                library.label,
                library,
                item,
            )
            for item in library.items
        ]

    def localEntries(self, libraries, listed):
        """Entries for assets here no library lists; listed holds the idents of those listed."""
        return []

    def cells(self, entry):
        """The texts of the columns between the name and the status."""
        return []

    def icon(self, entry):
        return None

    def tooltip(self, entry):
        return entry.name

    def filterText(self):
        """The text of the filter's choice that lets every asset through; empty for a kind with
        no filter."""
        return ""

    def filterValue(self, entry):
        """The entry's value the filter picks on."""
        return ""

    def searchText(self, entry):
        return " ".join((entry.name, entry.group, entry.label))

    def stateText(self, state):
        return {
            "local": "",
            "absent": "",
            "current": translate("CAM_AssetLibrary", "Installed"),
            "update": translate("CAM_AssetLibrary", "Update available"),
            "modified": translate("CAM_AssetLibrary", "Changed here"),
        }[state]

    def statusTip(self, entry):
        return ""

    def details(self, entry):
        """What the details show of an entry: title, picture (a QPixmap or None), description,
        values and facts, each a list of (label, text)."""
        return {"title": entry.name, "picture": None, "description": "", "values": [], "facts": []}

    def remove(self, entry):
        """Delete an asset here that no library lists."""
        os.remove(entry.path)

    def fetching(self, entry):
        """What an entry's details still need from the network, as a function the dialog runs
        away from the GUI thread, so a slow network never stops FreeCAD; it must not touch Qt.
        None when they need nothing. The details are shown again once it is done."""
        return None

    def changed(self):
        """Called after assets were installed or removed."""

    def installedNote(self, names):
        """The note shown after assets were installed in manage mode; empty for none."""
        return ""


class _Fetched(QtCore.QObject):
    """Brings word of a fetch done away from the GUI thread back to it."""

    done = QtCore.Signal(object)


class LibraryDialog:
    """Lists the assets of a kind the registered libraries offer, by library and folder, and
    those here. Install saves those picked, Remove deletes them; installed holds the paths
    saved. In pick mode OK picks one, installing it first: picked is then its entry."""

    def __init__(self, kind, parent=None, pick=False, current=None, title=None):
        self.kind = kind
        self.pick = pick
        self.current = current
        self.dialog = FreeCADGui.PySideUic.loadUi(":/panels/DlgAssetLibrary.ui")
        self.dialog.setParent(parent or FreeCADGui.getMainWindow(), self.dialog.windowFlags())
        self.dialog.setWindowTitle(title or kind.title)
        self.installed = []
        self.picked = None
        # the assets the Install button can remove
        self.removable = set()
        # those installed while the assets picked now stay picked: removable only once another
        # pick, so the button that just installed them does not remove them at the next click
        self.fresh = set()
        self.libraries = []
        self.entries = []
        # the entries whose details are being fetched, by key
        self.fetching = set()
        self.fetched = _Fetched(self.dialog)
        self.fetched.done.connect(self.detailsFetched)
        for name in (
            "libraryPick",
            "branchPick",
            "search",
            "filterPick",
            "showPick",
            "tree",
            "details",
            "title",
            "thumbnail",
            "descriptionHeading",
            "descriptionArea",
            "description",
            "valuesLine",
            "valuesHeading",
            "factsLine",
            "factsHeading",
            "summary",
            "updateAllButton",
            "installButton",
            "buttonBox",
        ):
            setattr(self, name, getattr(self.dialog, name))
        self.valuesLayout = self.dialog.findChild(QtGui.QFormLayout, "valuesLayout")
        self.factsLayout = self.dialog.findChild(QtGui.QFormLayout, "factsLayout")
        self.search.setPlaceholderText(kind.searchHint)
        self.statusColumn = 1 + len(kind.columns)
        self.tree.setHeaderLabels(
            [kind.nameColumn] + list(kind.columns) + [translate("CAM_AssetLibrary", "Status")]
        )
        self.branchPick.hide()
        self.filterPick.setVisible(bool(kind.filterText()))
        font = self.title.font()
        font.setBold(True)
        font.setPointSizeF(font.pointSizeF() * 1.15)
        self.title.setFont(font)
        self.styleDetails()
        rowHover(self.tree)
        # the name takes the room the other columns leave, shortened in its middle
        header = self.tree.header()
        header.setStretchLastSection(False)
        header.setSectionResizeMode(QtGui.QHeaderView.ResizeToContents)
        header.setSectionResizeMode(0, QtGui.QHeaderView.Stretch)
        buttons = QtGui.QDialogButtonBox
        self.buttonBox.setStandardButtons(buttons.Ok | buttons.Cancel if pick else buttons.Close)
        self.okButton = self.buttonBox.button(buttons.Ok)
        # Enter presses no button: the search filters as it is typed
        for button in self.dialog.findChildren(QtGui.QPushButton):
            button.setAutoDefault(False)
            button.setDefault(False)

        self.tree.itemSelectionChanged.connect(self.pickChanged)
        self.tree.itemDoubleClicked.connect(lambda *args: self.doubleClicked())
        self.updateAllButton.clicked.connect(self.updateAll)
        self.installButton.clicked.connect(self.install)
        self.buttonBox.accepted.connect(self.accept)
        self.buttonBox.rejected.connect(self.dialog.reject)
        self.libraryPick.currentIndexChanged.connect(lambda *args: self.libraryPicked())
        self.branchPick.activated.connect(lambda *args: self.branchPicked())
        self.filterPick.currentIndexChanged.connect(lambda *args: self.fill())
        self.showPick.currentIndexChanged.connect(lambda *args: self.fill())
        self.search.textChanged.connect(lambda *args: self.fill())
        self.updatePick()
        QtCore.QTimer.singleShot(0, self.load)

    def exec_(self):
        return self.dialog.exec_()

    # Reading the libraries

    def load(self):
        """Read every library's index, fetched once a session, its kept copy when it cannot be."""
        shown = self.libraryPick.currentData()
        shown = assets.libraryKey(shown) if shown else None
        QtGui.QApplication.setOverrideCursor(QtCore.Qt.WaitCursor)
        try:
            self.libraries = self.kind.libraries()
            for found in self.libraries:
                # a library on the web is fetched once a session; one on this computer always
                web = urllib.parse.urlparse(found.address).scheme in ("http", "https")
                found.read(online=not web or found.address not in _fetched)
                if found.error:
                    FreeCAD.Console.PrintWarning(found.error + "\n")
                elif (
                    web
                    and found.keptAt is None
                    and os.path.isfile(assets.cachedIndexPath(found.address, found.KEPT))
                ):
                    # fetched and kept: read from the copy kept until FreeCAD starts again
                    _fetched.add(found.address)
            self.entries = self.listing()
        finally:
            QtGui.QApplication.restoreOverrideCursor()
        with QtCore.QSignalBlocker(self.libraryPick), QtCore.QSignalBlocker(self.filterPick):
            self.libraryPick.clear()
            self.libraryPick.addItem(translate("CAM_AssetLibrary", "All libraries"), None)
            for found in self.libraries:
                self.libraryPick.addItem(found.label, found.address)
                # the library shown before, on its new branch
                if shown and assets.libraryKey(found.address) == shown:
                    self.libraryPick.setCurrentIndex(self.libraryPick.count() - 1)
            if self.kind.filterText():
                self.filterPick.clear()
                self.filterPick.addItem(self.kind.filterText(), None)
                values = {self.kind.filterValue(e) for e in self.entries}
                for value in sorted(v for v in values if v):
                    self.filterPick.addItem(value, value)
        self.libraryPicked()

    def listing(self):
        """The entries here no library lists, then those of the libraries read."""
        entries = []
        for found in self.libraries:
            entries += self.kind.entries(found)
        entries = self.kind.localEntries(self.libraries, {e.ident for e in entries}) + entries
        self.removable.update(e.localPath() for e in entries if e.removable())
        return entries

    def library(self, address):
        return next((f for f in self.libraries if f.address == address), None)

    def libraryPicked(self):
        """Show the picked library's branch, when it lists branches to pick from."""
        found = self.library(self.libraryPick.currentData())
        branches = found.branches() if found else []
        self.branchPick.setVisible(bool(branches))
        if branches:
            with QtCore.QSignalBlocker(self.branchPick):
                self.branchPick.clear()
                self.branchPick.addItems(branches)
                self.branchPick.setCurrentText(found.onBranch())
        self.fill()

    def branchPicked(self):
        """List the picked library on the branch picked, and keep that branch."""
        found = self.library(self.libraryPick.currentData())
        picked = self.branchPick.currentText().strip()
        if found is None or not found.branches() or not picked:
            return
        found.setBranch(found.provider.name, "" if picked == found.branches()[0] else picked)
        self.load()

    # The list

    def listed(self, entry):
        """Whether the filters let an entry through."""
        value = self.filterPick.currentData() if self.filterPick.isVisible() else None
        if value and self.kind.filterValue(entry) != value:
            return False
        states = SHOW[max(0, self.showPick.currentIndex())]
        if states and entry.state() not in states:
            return False
        words = self.search.text().lower().split()
        text = self.kind.searchText(entry).lower()
        return all(w in text for w in words)

    def fill(self):
        """List the entries the filters let through, by library and folder, those picked still
        picked."""
        chosen = self.chosen()
        keep = {e.key() for e in chosen}
        # not a new pick: the assets just installed stay fresh
        with QtCore.QSignalBlocker(self.tree):
            shown = self.listEntries(keep)
        self.tree.expandAll()
        if self.tree.currentItem():
            self.tree.scrollToItem(self.tree.currentItem())
        self.counts(shown)
        self.updatePick()

    def listEntries(self, keep):
        """Fill the list; return how many assets it shows."""
        self.tree.clear()
        picked = self.libraryPick.currentData()
        tops = {}
        groups = {}
        shown = 0
        # libraries in the order listed, then by folder and name
        order = {}
        for entry in self.entries:
            order.setdefault(entry.label, len(order))
        for entry in sorted(self.entries, key=lambda e: (order[e.label], e.group, e.name.lower())):
            if picked and (entry.library is None or entry.library.address != picked):
                continue
            if not self.listed(entry):
                continue
            top = self.top(tops, entry.label, entry.library)
            if (entry.label, entry.group) not in groups:
                group = QtGui.QTreeWidgetItem(top, [entry.group or entry.label])
                group.setFlags(QtCore.Qt.ItemIsEnabled)
                groups[(entry.label, entry.group)] = group
            row = self.addRow(groups[(entry.label, entry.group)], entry)
            shown += 1
            if entry.key() in keep or (not keep and self.current and entry.ident == self.current):
                row.setSelected(True)
                self.tree.setCurrentItem(row, 0, QtCore.QItemSelectionModel.NoUpdate)
        # a library that could not be read, or is listed from its kept copy, says so even
        # when none of its assets pass the filters
        for found in self.libraries:
            if (found.error or found.keptAt is not None) and picked in (None, found.address):
                self.top(tops, found.label, found)
        return shown

    def top(self, tops, label, found):
        """The list's row of a library, added once."""
        if label in tops:
            return tops[label]
        text = label
        if found is not None and found.branches():
            # the branch it is listed on, for a library that lists branches
            text = "%s (%s)" % (label, found.onBranch())
        top = QtGui.QTreeWidgetItem([text])
        top.setFlags(QtCore.Qt.ItemIsEnabled)
        font = top.font(0)
        font.setBold(True)
        top.setFont(0, font)
        if found is not None:
            top.setToolTip(0, found.address)
            if found.error:
                top.setText(self.statusColumn, translate("CAM_AssetLibrary", "could not be read"))
                top.setToolTip(self.statusColumn, found.error)
            elif found.keptAt is not None:
                top.setText(
                    self.statusColumn,
                    translate("CAM_AssetLibrary", "offline, listed from the copy kept %s")
                    % time.strftime("%Y-%m-%d", time.localtime(found.keptAt)),
                )
        self.tree.addTopLevelItem(top)
        tops[label] = top
        return top

    def addRow(self, parent, entry):
        row = QtGui.QTreeWidgetItem(
            parent,
            [entry.name] + list(self.kind.cells(entry)) + [self.kind.stateText(entry.state())],
        )
        row.setData(0, QtCore.Qt.UserRole, entry)
        icon = self.kind.icon(entry)
        if icon is not None:
            row.setIcon(0, icon)
        row.setToolTip(0, self.kind.tooltip(entry))
        tip = self.kind.statusTip(entry)
        if tip:
            row.setToolTip(self.statusColumn, tip)
        return row

    def rows(self):
        """Every asset listed, as its row."""
        found = []
        rows = QtGui.QTreeWidgetItemIterator(self.tree)
        while rows.value():
            if rows.value().data(0, QtCore.Qt.UserRole):
                found.append(rows.value())
            rows += 1
        return found

    def counts(self, shown):
        here = sum(e.state() != "absent" for e in self.entries)
        if not self.libraries and not self.entries:
            self.summary.setText(self.kind.noLibraryText)
        else:
            self.summary.setText(
                self.kind.summaryText % (len(self.libraries), len(self.entries), here, shown)
            )
        updates = self.updates()
        self.updateAllButton.setText(
            translate("CAM_AssetLibrary", "Update all (%d)") % len(updates)
        )
        self.updateAllButton.setEnabled(bool(updates))

    def updates(self):
        return [e for e in self.entries if e.installable() and e.state() == "update"]

    # The pick

    def chosen(self):
        """The assets picked, as their entries."""
        return [
            row.data(0, QtCore.Qt.UserRole)
            for row in self.tree.selectedItems()
            if row.data(0, QtCore.Qt.UserRole)
        ]

    def removing(self, entries):
        """Whether the Install button removes entries: each is installed, not just now while it
        stays picked, and none has a newer version to install or was changed here (Replace asks
        first)."""
        return (
            bool(entries)
            and all(e.removable() for e in entries)
            and all(e.localPath() in self.removable for e in entries)
            and all(e.localPath() not in self.fresh for e in entries)
            and all(e.state() not in ("update", "modified") for e in entries)
        )

    def pickChanged(self):
        self.fresh.clear()
        self.updatePick()

    def updatePick(self):
        entries = self.chosen()
        installable = [e for e in entries if e.installable()]
        if self.removing(entries):
            self.installButton.setText(translate("CAM_AssetLibrary", "Remove"))
            self.installButton.setEnabled(True)
        else:
            states = {e.state() for e in installable}
            if states == {"update"}:
                text = translate("CAM_AssetLibrary", "Update")
            elif "modified" in states:
                text = translate("CAM_AssetLibrary", "Replace")
            else:
                text = translate("CAM_AssetLibrary", "Install")
            self.installButton.setText(text)
            self.installButton.setEnabled(bool(installable))
        if self.okButton is not None:
            entry = entries[0] if len(entries) == 1 else None
            self.okButton.setEnabled(
                entry is not None and (entry.state() != "absent" or entry.installable())
            )
        entry = entries[0] if len(entries) == 1 else None
        self.details.setVisible(entry is not None)
        if entry is not None:
            self.show(self.kind.details(entry))
            self.fetchDetails(entry)

    def fetchDetails(self, entry):
        """Fetch what an entry's details still need, away from the GUI thread."""
        work = self.kind.fetching(entry)
        if work is None or entry.key() in self.fetching:
            return
        self.fetching.add(entry.key())

        def run():
            try:
                work()
            except Exception as e:  # the details show without it
                FreeCAD.Console.PrintLog("%s: %s\n" % (entry.name, e))
            self.fetched.done.emit(entry.key())

        threading.Thread(target=run, daemon=True).start()

    def detailsFetched(self, key):
        """Show the details again, when the entry fetched for is still the one picked."""
        self.fetching.discard(key)
        entries = self.chosen()
        if len(entries) == 1 and entries[0].key() == key:
            self.show(self.kind.details(entries[0]))

    def faint(self, widget):
        """widget's text in the text color, fainter."""
        palette = widget.palette()
        color = palette.color(QtGui.QPalette.WindowText)
        color.setAlpha(FAINT_TEXT)
        palette.setColor(QtGui.QPalette.WindowText, color)
        widget.setPalette(palette)

    def styleDetails(self):
        """The details read as sections: a small heading over each, a thin line above the values
        and the source, the description without a box of its own."""
        for heading in (self.descriptionHeading, self.valuesHeading, self.factsHeading):
            heading.setText(heading.text().upper())
            font = heading.font()
            font.setBold(True)
            font.setPointSizeF(font.pointSizeF() * 0.85)
            font.setLetterSpacing(QtGui.QFont.PercentageSpacing, 108)
            heading.setFont(font)
            self.faint(heading)
        self.valuesHeading.setText(self.kind.valuesHeading.upper())
        color = self.title.palette().color(QtGui.QPalette.WindowText)
        for line in (self.valuesLine, self.factsLine):
            line.setFixedHeight(1)
            line.setStyleSheet(
                "background-color: rgba(%d, %d, %d, %d); border: none;"
                % (color.red(), color.green(), color.blue(), FAINT_LINE)
            )
        self.descriptionArea.setStyleSheet(
            "QScrollArea, QScrollArea > QWidget > QWidget { background: transparent; border: none; }"
        )
        self.descriptionArea.viewport().setAutoFillBackground(False)

    def show(self, details):
        """Show an asset's details: the description takes the room the values and the source,
        at the bottom, leave."""
        self.title.setText(details["title"])
        picture = details.get("picture")
        if picture is not None and picture.height() > PICTURE_HEIGHT:
            picture = picture.scaledToHeight(PICTURE_HEIGHT, QtCore.Qt.SmoothTransformation)
        self.thumbnail.setPixmap(picture or QtGui.QPixmap())
        self.thumbnail.setVisible(picture is not None)
        description = details.get("description") or ""
        self.description.setText(description)
        self.descriptionHeading.setVisible(bool(description))
        self.descriptionArea.setVisible(bool(description))
        self.descriptionArea.verticalScrollBar().setValue(0)
        for layout, pairs, line, heading, faint in (
            (
                self.valuesLayout,
                details.get("values", []),
                self.valuesLine,
                self.valuesHeading,
                False,
            ),
            (self.factsLayout, details.get("facts", []), self.factsLine, self.factsHeading, True),
        ):
            while layout.rowCount():
                layout.removeRow(0)
            pairs = [(label, text) for label, text in pairs if text]
            for label, text in pairs:
                name = QtGui.QLabel(label)
                if faint:
                    self.faint(name)
                value = QtGui.QLabel(text)
                value.setWordWrap(True)
                value.setTextInteractionFlags(QtCore.Qt.TextSelectableByMouse)
                layout.addRow(name, value)
            line.setVisible(bool(pairs))
            heading.setVisible(bool(pairs))
        self.details.layout().activate()

    # Installing and removing

    def save(self, entries, note=True):
        """Install entries; one changed here is replaced only once confirmed. Return the
        entries saved."""
        saved = []
        for entry in entries:
            if not entry.installable():
                continue
            if entry.state() == "modified":
                answer = QtGui.QMessageBox.question(
                    self.dialog,
                    translate("CAM_AssetLibrary", "Replace"),
                    translate("CAM_AssetLibrary", "%s is not the library's. Replace it?")
                    % entry.localPath(),
                )
                if answer != QtGui.QMessageBox.Yes:
                    continue
            QtGui.QApplication.setOverrideCursor(QtCore.Qt.WaitCursor)
            try:
                path = entry.library.download(entry.item)
            except (OSError, ValueError) as e:
                QtGui.QApplication.restoreOverrideCursor()
                QtGui.QMessageBox.warning(
                    self.dialog, translate("CAM_AssetLibrary", "Not installed"), str(e)
                )
                continue
            QtGui.QApplication.restoreOverrideCursor()
            self.installed.append(path)
            self.removable.add(path)
            self.fresh.add(path)
            saved.append(entry)
            FreeCAD.Console.PrintLog("%s saved in %s\n" % (entry.name, path))
        self.refresh()
        text = self.kind.installedNote([e.name for e in saved]) if saved and note else ""
        if text and not self.pick:
            self.note(text)
        return saved

    def remove(self, entries):
        """Delete the assets of entries; ones no library lists, which cannot be installed
        again, only once confirmed."""
        gone = [e.name for e in entries if not e.offered()]
        if gone and (
            QtGui.QMessageBox.question(
                self.dialog,
                translate("CAM_AssetLibrary", "Remove"),
                translate(
                    "CAM_AssetLibrary",
                    "No library lists %s, so it cannot be installed again. Remove it?",
                )
                % ", ".join(gone),
            )
            != QtGui.QMessageBox.Yes
        ):
            return
        for entry in entries:
            path = entry.localPath()
            try:
                if entry.offered():
                    entry.library.remove(entry.item)
                else:
                    self.kind.remove(entry)
            except OSError as e:
                QtGui.QMessageBox.warning(
                    self.dialog, translate("CAM_AssetLibrary", "Not removed"), str(e)
                )
                continue
            self.removable.discard(path)
        self.refresh()

    def refresh(self):
        """List the assets again, after some were installed or removed."""
        self.kind.changed()
        self.entries = self.listing()
        self.fill()

    def note(self, text):
        """A note that closes itself after INSTALLED_NOTE_MS, or on OK."""
        box = QtGui.QMessageBox(
            QtGui.QMessageBox.Information,
            self.dialog.windowTitle(),
            text,
            QtGui.QMessageBox.Ok,
            self.dialog,
        )
        QtCore.QTimer.singleShot(INSTALLED_NOTE_MS, box.accept)
        box.exec_()

    def install(self):
        entries = self.chosen()
        if self.removing(entries):
            self.remove(entries)
        else:
            self.save(entries)

    def updateAll(self):
        self.save(self.updates())

    def doubleClicked(self):
        if self.pick:
            self.accept()
        else:
            self.save(self.chosen())

    def accept(self):
        """Pick the asset picked, installing it first when it is not here."""
        entries = self.chosen()
        if len(entries) != 1:
            return
        entry = entries[0]
        if entry.state() == "absent":
            if not entry.installable() or not self.save([entry], note=False):
                return
            entry = next((e for e in self.entries if e.key() == entry.key()), entry)
        self.picked = entry
        self.dialog.accept()
