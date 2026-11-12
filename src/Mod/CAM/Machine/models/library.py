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

"""Machine libraries: machine definitions (.fcm) to download one at a time.

The libraries are those FreeCAD and add-ons register as content providers under SCHEMA; what
any library of CAM assets is, and how its index is read and kept, is CAMAssets.library. A
machine picked is saved as a template, in a folder for its library in FreeCAD's user data; the
Machine Editor lists it among the templates, and the user's own machines are made from it."""

import hashlib
import json
import pathlib
import urllib.parse

import FreeCAD
from CAMAssets import library as assets
from CAMAssets.library import safeName, safePath

# the content provider schema machine libraries are registered under
SCHEMA = "freecad:cam:machine:library"
# the cache folder the thumbnails fetched from a library on the web are kept in
PICTURES = "MachineThumbnails"
# the folder, in FreeCAD's user data, that holds a folder of templates for each library
TEMPLATES = ("CAM", "MachineTemplates")


class MachineLibrary(assets.Library):
    """A machine library: its machines are saved as templates, in a folder of their own."""

    SCHEMA = SCHEMA
    KEPT = "MachineIndexes"
    KINDS = ("machine",)
    BRANCHES = "MachineLibraryBranches"

    def folder(self):
        return templateFolder(self.name)

    def localPath(self, item):
        """Where a machine is saved: in the folders of its group, as the library keeps it, so two
        machines of one file name in two groups do not meet."""
        group = item.get("group") if isinstance(item.get("group"), str) else ""
        name = item["file"].replace("\\", "/").split("/")[-1]
        return safePath(self.folder(), group + "/" + name)

    def check(self, item, data):
        try:
            machine = json.loads(data.decode("utf-8"))["machine"]
            if not isinstance(machine, dict):
                raise TypeError
        except (ValueError, KeyError, TypeError):
            raise ValueError("%s is not a machine definition" % item["url"])


def templateFolder(name):
    """templateFolder(name) ... The folder the machines of the library registered as name are
    saved in, in the system's own form."""
    return str(pathlib.Path(FreeCAD.getUserAppDataDir(), *TEMPLATES, safeName(name)))


def templateFolders():
    """templateFolders() ... The template folder of each library machines were saved from."""
    root = pathlib.Path(FreeCAD.getUserAppDataDir(), *TEMPLATES)
    return sorted(p for p in root.iterdir() if p.is_dir()) if root.is_dir() else []


def orphans(libraries):
    """orphans(libraries) ... The templates saved from a library that none of libraries lists
    now, as when the library was removed, each as (its library's folder, its path). Those of a
    library that could not be read are not."""
    offered = {f.localPath(i) for f in libraries for i in f.items}
    unread = {pathlib.Path(f.folder()) for f in libraries if f.error}
    return [
        (folder, path)
        for folder in templateFolders()
        if folder not in unread
        for path in sorted(folder.rglob("*.fcm"))
        if str(path) not in offered
    ]


def modelFiles(item):
    """modelFiles(item) ... The entries of a library's machine's files that are its 3D model."""
    return [
        entry
        for entry in item.get("files") or ()
        if isinstance(entry, dict) and entry.get("role") == "model"
    ]


def thumbnail(item):
    """thumbnail(item) ... The PNG bytes of a library's machine's thumbnail, from the library's
    thumbnails folder, or None when it lists none or it cannot be read. One fetched from the web
    is kept, so it shows offline too; a new model brings a new one."""
    relative = item.get("thumbnail")
    if not isinstance(relative, str) or not relative:
        return None
    address = assets.entryAddress(assets.indexAddress(item["index"]), relative)
    if address is None:
        return None
    if urllib.parse.urlparse(address).scheme not in ("http", "https"):
        try:
            return assets.fetch(address)
        except (OSError, ValueError):
            return None
    # kept by its address and its models, so a new model brings a new one
    models = "".join(str(entry.get("sha256", "")) for entry in modelFiles(item))
    name = hashlib.sha1((address + models).encode("utf-8")).hexdigest() + ".png"
    return assets.fetchKept(PICTURES, name, lambda: assets.fetch(address))
