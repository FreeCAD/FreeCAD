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

The libraries are those FreeCAD and addons register as content providers under SCHEMA; what
any library of CAM assets is, and how its index is read and kept, is CAMAssets.library. A
machine picked is saved as a template, in a folder for its library in FreeCAD's user data; the
Machine Editor lists it among the templates, and the user's own machines are made from it."""

import hashlib
import json
import os
import pathlib
import re
import urllib.parse

import FreeCAD
from CAMAssets import library as assets
from freecad.content_provider import ContentProviderRegistry
from Path import Preferences

# the content provider schema machine libraries are registered under
SCHEMA = "freecad:cam:machine:library"
# the newest index layout this FreeCAD reads
INDEX_FORMAT = 1
# the cache folder machine library indexes are kept in
KEPT = "MachineIndexes"
# the branch picked for each library that registers "branches" to pick from, by its provider's
# name; any other library is on the "branch" it registers
BRANCH_PREFERENCES = "MachineLibraryBranches"
# the cache folder the thumbnails fetched from a library on the web are kept in
PICTURES = "MachineThumbnails"
# the folder, in FreeCAD's user data, that holds a folder of templates for each library
TEMPLATES = ("CAM", "MachineTemplates")


def pickable():
    """pickable() ... The registered machine libraries that list branches to pick from, as
    {provider name: (label, branches)}, the branch it registers first."""
    found = {}
    for provider in ContentProviderRegistry.find(SCHEMA):
        listed = provider.data.get("branches")
        if not isinstance(listed, (list, tuple)) or not listed:
            continue
        names = []
        for name in (provider.data.get("branch"), *listed):
            if isinstance(name, str) and name.strip() and name.strip() not in names:
                names.append(name.strip())
        found[provider.name] = (provider.label or provider.name, names)
    return found


def pickableAt(address):
    """pickableAt(address) ... The provider name and branches of the library at address, on any
    branch, when it lists branches to pick from; else None."""
    listed = pickable()
    key = assets.libraryKey(address)
    for provider in ContentProviderRegistry.find(SCHEMA):
        where = provider.data.get("repository") or provider.data.get("path")
        if provider.name in listed and isinstance(where, str):
            if assets.libraryKey(where.strip()) == key:
                return provider.name, listed[provider.name][1]
    return None


def _picks():
    return Preferences.preferences().GetGroup(BRANCH_PREFERENCES)


def branch(name):
    """branch(name) ... The branch picked for the library registered as name, empty for the one
    it registers."""
    return _picks().GetString(name, "").strip()


def setBranch(name, picked):
    """setBranch(name, picked) ... Pick the branch of the library registered as name; empty for
    the one it registers."""
    if picked.strip():
        _picks().SetString(name, picked.strip())
    else:
        _picks().RemString(name)


def libraries():
    """libraries() ... Return the registered machine libraries as (label, address) pairs. One
    that lists branches is on the branch picked for it, else on the one it registers."""
    chosen = {name: branch(name) for name in pickable() if branch(name)}
    return assets.registered(SCHEMA, chosen or None)


def loadIndex(address, online=True):
    """loadIndex(address, online=True) ... Return the machines a library lists, each a dict as
    the index has it plus url (its file's address), and when the list is from the copy kept
    earlier, that copy's time, else None. Raises ValueError for an index that cannot be read
    (see CAMAssets.library.readIndex)."""
    index, keptAt = assets.readIndex(address, KEPT, INDEX_FORMAT, online)
    return assets.listedItems(index, address, ("machine",), "machine"), keptAt


# what a file or folder name cannot hold on every system: Windows' reserved characters, control
# characters, and its reserved device names
UNSAFE_CHARACTERS = re.compile(r'[<>:"/\\|?*\x00-\x1f]')
RESERVED_NAMES = {"CON", "PRN", "AUX", "NUL"} | {
    "%s%d" % (device, n) for device in ("COM", "LPT") for n in range(1, 10)
}


def safeName(name):
    """safeName(name) ... name as a file or folder name every system takes: a character it cannot
    hold becomes _, trailing dots and spaces go, and a reserved device name gets an _ in front."""
    name = UNSAFE_CHARACTERS.sub("_", name).rstrip(" .")
    if name.split(".")[0].upper() in RESERVED_NAMES:
        name = "_" + name
    return name or "_"


def templateFolder(label):
    """templateFolder(label) ... The folder the machines of the library labelled label are saved
    in, in the system's own form."""
    return str(pathlib.Path(FreeCAD.getUserAppDataDir(), *TEMPLATES, safeName(label)))


def templateFolders():
    """templateFolders() ... The template folder of each library machines were saved from."""
    root = pathlib.Path(FreeCAD.getUserAppDataDir(), *TEMPLATES)
    return sorted(p for p in root.iterdir() if p.is_dir()) if root.is_dir() else []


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
    kept = None
    if urllib.parse.urlparse(address).scheme in ("http", "https"):
        models = "".join(str(entry.get("sha256", "")) for entry in modelFiles(item))
        name = hashlib.sha1((address + models).encode("utf-8")).hexdigest() + ".png"
        kept = os.path.join(FreeCAD.getUserCachePath(), "CAM", PICTURES, name)
        try:
            with open(kept, "rb") as f:
                return f.read()
        except OSError:
            pass
    try:
        data = assets.fetch(address)
    except (OSError, ValueError):
        return None
    if kept:
        try:
            assets.writeAtomically(kept, data)
        except OSError:
            pass  # the kept copy only saves a later fetch
    return data


def remove(item, folder):
    """remove(item, folder) ... Delete a library's machine saved in folder, and the folders of its
    group it leaves empty. Raises OSError if it cannot be deleted."""
    path = localPath(item, folder)
    os.remove(path)
    parent = os.path.dirname(path)
    while os.path.normpath(parent) != os.path.normpath(folder) and not os.listdir(parent):
        os.rmdir(parent)
        parent = os.path.dirname(parent)


def localPath(item, folder):
    """localPath(item, folder) ... Where a library's machine is saved in folder: in the folders of
    its group, as the library keeps it, so two machines of one file name in two groups do not
    meet. A group's part that would climb out of folder is left out, and each name is made one
    every system takes."""
    group = item.get("group") if isinstance(item.get("group"), str) else ""
    parts = [
        safeName(part)
        for part in group.replace("\\", "/").split("/")
        if part not in ("", ".", "..")
    ]
    name = safeName(item["file"].replace("\\", "/").split("/")[-1])
    return str(pathlib.Path(folder, *parts, name))


def status(item, folder):
    """status(item, folder) ... How a library's machine stands in folder: "absent", "current"
    (the same file), "update" (an earlier version the library had), or "modified" (changed
    here, or another machine of that file name)."""
    sha = assets.fileSha256(localPath(item, folder))
    return "absent" if sha is None else assets.state(sha, item)


def download(item, folder):
    """download(item, folder) ... Save a library's machine in folder and return its path. Raises
    OSError if it cannot be fetched or saved, ValueError if what is fetched is not the file the
    index lists, or not a machine definition."""
    data = assets.fetchChecked(item)
    try:
        machine = json.loads(data.decode("utf-8"))["machine"]
        if not isinstance(machine, dict):
            raise TypeError
    except (ValueError, KeyError, TypeError):
        raise ValueError("%s is not a machine definition" % item["url"])
    path = localPath(item, folder)
    assets.writeAtomically(path, data)
    return path
