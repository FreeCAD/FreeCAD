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

"""Libraries of CAM assets to install one at a time: what libraries of every kind share.

A library is an index.json, at a web address or in a folder, listing its assets with each file's
sha256, and the sha256 of each earlier version. A hosted repository's address stands for
the index.json at the top of a branch (https://host/owner/repo/tree/branch). Libraries are
registered as content providers under a schema of their kind, each with a "repository" (an
address) or a "path" (a folder) and an optional "branch". An index is kept between fetches, so
a library can be listed when it cannot be reached."""

import hashlib
import http.client
import json
import os
import pathlib
import re
import tempfile
import urllib.parse
import urllib.request

import FreeCAD
from freecad.content_provider import ContentProviderRegistry

translate = FreeCAD.Qt.translate

# where this code keeps what it keeps, the only places it names CAM: its folder in FreeCAD's cache,
# and its preferences; it uses no other part of CAM, so it can move to FreeCAD itself
HOME = "CAM"
PREFERENCES = "User parameter:BaseApp/Preferences/Mod/CAM"
# seconds to wait for a web request
TIMEOUT = 20
# the most bytes read from one address
FETCH_LIMIT = 256 * 1024 * 1024
# the mode of a file saved, less the user's umask, as open() makes it
FILE_MODE = 0o644
# the index entries' keys whose values are shown as text
TEXTS = ("label", "name", "group", "category", "description", "license", "author")
# the hosts of repository pages, and of their raw files
RepositoryHosts = ("github.com", "www.github.com")
RawHost = "raw.githubusercontent.com"


# Library addresses


def registered(schema, branches=None):
    """registered(schema, branches=None) ... Return the libraries content providers register
    under schema, as (label, address) pairs, the address on the provider's branch, each library
    once; branches maps a provider's name to the branch to use instead. A provider whose data
    gives no address as text is left out."""
    found = []
    keys = set()
    for provider in ContentProviderRegistry.find(schema):
        address = provider.data.get("repository") or provider.data.get("path")
        branch = (branches or {}).get(provider.name) or provider.data.get("branch") or ""
        if isinstance(address, os.PathLike):
            address = os.fspath(address)
        if not isinstance(address, str) or not address.strip() or not isinstance(branch, str):
            continue
        address = withBranch(address.strip(), branch.strip())
        if libraryKey(address) not in keys:
            keys.add(libraryKey(address))
            found.append((provider.label or provider.name, address))
    return found


def _repositoryParts(address, hosts=RepositoryHosts):
    """Split a hosted repository's address on one of hosts into (owner, repo, rest): the
    repository's name without .git and the path parts after it. None for any other address."""
    parsed = urllib.parse.urlparse(address)
    parts = [p for p in parsed.path.split("/") if p]
    if parsed.netloc.lower() not in hosts or len(parts) < 2:
        return None
    repo = parts[1][: -len(".git")] if parts[1].endswith(".git") else parts[1]
    return parts[0], repo, parts[2:]


def withBranch(address, branch):
    """withBranch(address, branch) ... Return a library's address on branch: for a hosted
    repository, https://host/owner/repo/tree/branch, and the folder or file it named after
    its branch; any other address, or no branch, unchanged."""
    found = _repositoryParts(address) if branch else None
    if found is None:
        return address
    owner, repo, rest = found
    kept = rest[2:] if rest[:1] in (["tree"], ["blob"]) else []
    host = urllib.parse.urlparse(address).netloc
    return "https://%s/" % host + "/".join([owner, repo, "tree", branch] + kept)


def libraryName(address):
    """libraryName(address) ... Return a library's display name: a hosted repository's name,
    with its branch when one is given, or the name of the folder holding the index."""
    found = _repositoryParts(address)
    if found is not None:
        _, name, rest = found
        if len(rest) >= 2 and rest[0] == "tree":
            return "%s (%s)" % (name, rest[1])
        return name
    parsed = urllib.parse.urlparse(address)
    host = parsed.netloc.lower()
    parts = [p for p in parsed.path.split("/") if p]
    if host == RawHost and len(parts) >= 3:
        return parts[1] if parts[2] in ("HEAD", "main", "master") else "%s (%s)" % tuple(parts[1:3])
    path = urllib.request.url2pathname(parsed.path) if parsed.scheme == "file" else address
    if parsed.scheme in ("http", "https"):
        path = parsed.path
    path = path.rstrip("/\\")
    if path.lower().endswith(".json"):
        path = os.path.dirname(path)
    return os.path.basename(path) or address


def libraryKey(address):
    """libraryKey(address) ... Return a key that is the same for two addresses of one library: a
    hosted repository's owner and name on any branch, or else its index's address."""
    found = _repositoryParts(address, RepositoryHosts + (RawHost,))
    if found is not None:
        return "repository:%s/%s" % (found[0].lower(), found[1].lower())
    return indexAddress(address)


def indexAddress(address):
    """indexAddress(address) ... Return the address of a library's index.json.

    - https://host/owner/repo: the index at the top of its default branch, as the host
      serves it raw; with /tree/branch[/folder], that branch and folder; with /blob/..., that
      file.
    - a folder: the index.json in it.
    - anything else: unchanged."""
    parsed = urllib.parse.urlparse(address)
    if parsed.scheme in ("http", "https") and parsed.netloc.lower() in RepositoryHosts:
        found = _repositoryParts(address)
        if found is None:
            return address
        owner, repo, rest = found
        if rest[:1] in (["tree"], ["blob"]) and len(rest) >= 2:
            ref, path = rest[1], rest[2:]
        else:
            ref, path = "HEAD", []
        if not path or not path[-1].endswith(".json"):
            path = path + ["index.json"]
        return "https://%s/%s/%s/%s/%s" % (RawHost, owner, repo, ref, "/".join(path))
    # not by its scheme: a Windows path's drive letter reads as one
    if os.path.isdir(os.path.expanduser(address)):
        return os.path.join(os.path.expanduser(address), "index.json")
    return address


def entryAddress(index, relative):
    """entryAddress(index, relative) ... Return the address of an index entry's file, given
    relative to the index's address. None when an index on the web gives one off it, such as a
    file on this computer."""
    scheme = urllib.parse.urlparse(index).scheme
    if scheme == "file":
        return urllib.parse.urljoin(index, relative)
    if scheme in ("http", "https"):
        address = urllib.parse.urljoin(index, relative)
        return address if urllib.parse.urlparse(address).scheme in ("http", "https") else None
    return os.path.join(os.path.dirname(os.path.expanduser(index)), relative)


def fetch(address):
    """fetch(address) ... Return the bytes at a web address, a file:// address or a path. Raises
    OSError if they cannot be read, ValueError for more than FETCH_LIMIT."""
    parsed = urllib.parse.urlparse(address)
    if parsed.scheme in ("http", "https"):
        # a space or other character a web address cannot hold, quoted
        address = urllib.parse.quote(address, safe=":/?#[]@!$&'()*+,;=%~")
        request = urllib.request.Request(address, headers={"User-Agent": "FreeCAD " + HOME})
        try:
            with urllib.request.urlopen(request, timeout=TIMEOUT) as response:
                data = response.read(FETCH_LIMIT + 1)
        except http.client.HTTPException as e:
            raise OSError("%s: %s" % (address, e))
    else:
        if parsed.scheme == "file":
            address = urllib.request.url2pathname(parsed.path)
        with open(os.path.expanduser(address), "rb") as f:
            data = f.read(FETCH_LIMIT + 1)
    if len(data) > FETCH_LIMIT:
        raise ValueError(translate("CAM", "%s holds more than %d bytes") % (address, FETCH_LIMIT))
    return data


def writeAtomically(path, data):
    """writeAtomically(path, data) ... Write data to path in one step, so a reader never finds
    it half written. Raises OSError if it cannot be written."""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    handle, temporary = tempfile.mkstemp(dir=os.path.dirname(path))
    try:
        with os.fdopen(handle, "wb") as f:
            f.write(data)
        # as open() would make it, not readable only by its owner as mkstemp leaves it
        umask = os.umask(0)
        os.umask(umask)
        os.chmod(temporary, FILE_MODE & ~umask)
        os.replace(temporary, path)
    finally:
        if os.path.exists(temporary):
            os.remove(temporary)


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


def safePath(folder, relative):
    """safePath(folder, relative) ... relative, a path with / between its parts, in folder: each
    part a name every system takes, a part that would climb out of folder left out."""
    parts = relative.replace("\\", "/").split("/")
    return str(pathlib.Path(folder, *(safeName(p) for p in parts if p not in ("", ".", ".."))))


# Indexes


def cachedIndexPath(address, kept):
    """cachedIndexPath(address, kept) ... Return where a library's index is kept between fetches,
    in the cache folder named kept."""
    return keptPath(kept, hashlib.sha1(indexAddress(address).encode("utf-8")).hexdigest() + ".json")


def keptPath(kept, name):
    """keptPath(kept, name) ... Where a file named name is kept, in the cache folder named kept."""
    return os.path.join(FreeCAD.getUserCachePath(), HOME, kept, name)


def fetchKept(kept, name, fetching):
    """fetchKept(kept, name, fetching) ... The bytes kept as name in the cache folder kept, else
    those fetching() returns, then kept there; None when neither can be had. For files that do
    not change under their name, such as one named by its sha256."""
    path = keptPath(kept, name)
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError:
        pass
    try:
        data = fetching()
    except (OSError, ValueError):
        return None
    try:
        writeAtomically(path, data)
    except OSError:
        pass  # the kept copy only saves a later fetch
    return data


def fetchIndex(address, kept):
    """fetchIndex(address, kept) ... Fetch a library's index, keep a copy, and return its bytes.
    Raises OSError or ValueError if it cannot be fetched or is not JSON."""
    data = fetch(indexAddress(address))
    json.loads(data.decode("utf-8"))
    try:
        writeAtomically(cachedIndexPath(address, kept), data)
    except OSError:
        pass  # the kept copy is only for when the index cannot be fetched
    return data


def parseIndex(data, address, newest):
    """parseIndex(data, address, newest) ... A library's index from its bytes. Raises ValueError
    for one not laid out as an index, or one newer than format newest."""
    try:
        index = json.loads(data.decode("utf-8"))
    except ValueError as e:
        raise ValueError(translate("CAM", "No library at %s: %s") % (address, e))
    if (
        not isinstance(index, dict)
        or not isinstance(index.get("format", 0), int)
        or not isinstance(index.get("items", []), list)
    ):
        raise ValueError(translate("CAM", "%s is not a library's index") % address)
    if index.get("format", 0) > newest:
        raise ValueError(
            translate("CAM", "%s is a library for a newer FreeCAD (format %s)")
            % (address, index.get("format"))
        )
    return index


def readIndex(address, kept, newest, online=True):
    """readIndex(address, kept, newest, online=True) ... Return a library's index, a dict with
    its items, and when it is the copy kept earlier, that copy's time (seconds since the epoch),
    else None. The index is fetched and, once read, kept; the kept copy is read when it cannot be
    fetched or read, or online is False. Raises ValueError for an index neither fetched nor kept,
    one not laid out as an index, or one newer than format newest."""
    failed = None
    if online:
        try:
            data = fetch(indexAddress(address))
            index = parseIndex(data, address, newest)
        except (OSError, ValueError) as e:
            failed = e
        else:
            try:
                writeAtomically(cachedIndexPath(address, kept), data)
            except OSError:
                pass  # the kept copy is only for when the index cannot be fetched
            return index, None
    path = cachedIndexPath(address, kept)
    try:
        with open(path, "rb") as f:
            data = f.read()
    except OSError:
        raise ValueError(
            translate("CAM", "No library at %s: %s")
            % (address, failed or translate("CAM", "not fetched yet"))
        )
    return parseIndex(data, address, newest), os.path.getmtime(path)


def listedItems(index, address, kinds, default):
    """listedItems(index, address, kinds, default) ... Return the items of an index whose kind
    (default when none is given) is one of kinds, each a dict as the index has it plus url (its
    file's address) and index (the library's address). One without its id, file or sha256, or
    whose file is off the web for an index on the web, is left out; a text it gives that is not
    text, such as a group of null, is dropped."""
    where = indexAddress(address)
    items = []
    for item in index.get("items", []):
        if not isinstance(item, dict) or not all(
            isinstance(item.get(key), str) and item[key] for key in ("id", "file", "sha256")
        ):
            continue
        if item.get("kind", default) not in kinds:
            continue
        url = entryAddress(where, item["file"])
        if url is None:
            continue
        texts = {k: v for k, v in item.items() if k in TEXTS and not isinstance(v, str)}
        items.append(
            dict({k: v for k, v in item.items() if k not in texts}, url=url, index=address)
        )
    return items


# Local copies and their state


def fileSha256(path):
    """fileSha256(path) ... The sha256 of a file's bytes, or None if it cannot be read."""
    try:
        with open(path, "rb") as f:
            return hashlib.sha256(f.read()).hexdigest()
    except OSError:
        return None


def history(item):
    """history(item) ... Return the sha256s an index item was published with before, oldest
    first. An entry is a sha256 or, in indexes that record it, {"sha256", "commit"}."""
    listed = item.get("history")
    if not isinstance(listed, list):
        return []
    return [e.get("sha256") if isinstance(e, dict) else e for e in listed]


def state(sha, item):
    """state(sha, item) ... Compare a file of sha256 sha with an index item: "current" if it is
    the library's file now, "update" if the library published it before, "modified" if it never
    did."""
    if sha == item["sha256"]:
        return "current"
    return "update" if sha in history(item) else "modified"


def fetchChecked(item):
    """fetchChecked(item) ... Return the bytes of an index item's file. Raises OSError if they
    cannot be fetched, ValueError if they are not the file the index lists."""
    data = fetch(item["url"])
    if hashlib.sha256(data).hexdigest() != item["sha256"]:
        raise ValueError(translate("CAM", "%s is not the file the library lists") % item["url"])
    return data


# A library of one kind


class Library:
    """A registered library of one kind of asset: its label, its address, the content provider
    that registers it, and once read, its index, its items (each as listedItems() gives it),
    when its index is the copy kept because it could not be fetched (keptAt), or the error
    reading it. A class for each kind gives SCHEMA, KEPT, KINDS and BRANCHES, the folder its
    items are saved in and how one is checked."""

    # the content provider schema libraries of the kind are registered under
    SCHEMA = ""
    # the cache folder their indexes are kept in
    KEPT = ""
    # the newest index layout this FreeCAD reads
    INDEX_FORMAT = 1
    # the kinds of index items listed, the first for an item that gives none
    KINDS = ()
    # the CAM preference group of the branch picked for each library that lists branches to
    # pick from, by its provider's name
    BRANCHES = ""

    def __init__(self, label, address, provider=None):
        self.label = label
        self.address = address
        self.provider = provider
        # its name for folders and settings: its provider's, which, unlike its label, is never
        # translated and is one of a kind
        self.name = provider.name if provider is not None else label
        self.index = {}
        self.items = []
        self.keptAt = None
        self.error = None

    # The registered libraries and their branches

    @classmethod
    def pickable(cls):
        """The registered libraries that list branches to pick from, as {provider name: (label,
        branches)}, the branch it registers first."""
        found = {}
        for provider in ContentProviderRegistry.find(cls.SCHEMA):
            listed = provider.data.get("branches")
            if not isinstance(listed, (list, tuple)) or not listed:
                continue
            names = []
            for name in (provider.data.get("branch"), *listed):
                if isinstance(name, str) and name.strip() and name.strip() not in names:
                    names.append(name.strip())
            found[provider.name] = (provider.label or provider.name, names)
        return found

    @classmethod
    def _picks(cls):
        return FreeCAD.ParamGet(PREFERENCES).GetGroup(cls.BRANCHES)

    @classmethod
    def branch(cls, name):
        """The branch picked for the library registered as name, empty for the one it
        registers, or for a pick it no longer lists."""
        picked = cls._picks().GetString(name, "").strip()
        return picked if picked in cls.pickable().get(name, (None, []))[1] else ""

    @classmethod
    def setBranch(cls, name, picked):
        """Pick the branch of the library registered as name; empty for the one it registers."""
        if picked.strip():
            cls._picks().SetString(name, picked.strip())
        else:
            cls._picks().RemString(name)

    @classmethod
    def libraries(cls):
        """The registered libraries of the kind, each once, not read yet. One that lists
        branches is on the branch picked for it, else on the one it registers, else on the
        first it lists."""
        chosen = {
            name: cls.branch(name) or listed[0] for name, (_, listed) in cls.pickable().items()
        }
        providers = {}
        for provider in ContentProviderRegistry.find(cls.SCHEMA):
            where = provider.data.get("repository") or provider.data.get("path")
            if isinstance(where, os.PathLike):
                where = os.fspath(where)
            if isinstance(where, str) and where.strip():
                providers.setdefault(libraryKey(where.strip()), provider)
        return [
            cls(label, address, providers.get(libraryKey(address)))
            for label, address in registered(cls.SCHEMA, chosen or None)
        ]

    def branches(self):
        """The branches this library lists to pick from, the one it is on first used when none is
        picked; empty for a library that lists none."""
        if self.provider is None:
            return []
        return self.pickable().get(self.provider.name, (None, []))[1]

    def onBranch(self):
        """The branch this library is listed on, for one that lists branches to pick from."""
        listed = self.branches()
        return (self.branch(self.provider.name) or listed[0]) if listed else ""

    # Its index

    def read(self, online=True):
        """Read the library's index, fetched, or with online False the copy kept; on failure,
        error says why and it lists nothing."""
        self.index, self.items, self.keptAt, self.error = {}, [], None, None
        try:
            index, keptAt = readIndex(self.address, self.KEPT, self.INDEX_FORMAT, online)
        except ValueError as e:
            self.error = str(e)
            return
        self.index = index
        # the kept copy read on purpose is not a library offline
        self.keptAt = keptAt if online else None
        self.items = listedItems(index, self.address, self.KINDS, self.KINDS[0])

    def byId(self):
        return {item["id"]: item for item in self.items}

    # Its items here

    def folder(self):
        """The folder this library's items are saved in."""
        raise NotImplementedError

    def localPath(self, item):
        """Where an item is saved."""
        raise NotImplementedError

    def writable(self):
        """Whether items can be saved here; not when they come with something else, such as an
        add-on."""
        return True

    def status(self, item):
        """How an item stands here: "absent", "current" (the library's file), "update" (a
        version the library had before) or "modified" (changed here)."""
        sha = fileSha256(self.localPath(item))
        return "absent" if sha is None else state(sha, item)

    def check(self, item, data):
        """Raise ValueError when data, an item's file as fetched, is not of the kind."""

    def download(self, item):
        """Save an item and return its path. Raises OSError if it cannot be fetched or saved,
        ValueError if what is fetched is not the file the index lists, or not of the kind."""
        data = fetchChecked(item)
        self.check(item, data)
        path = self.localPath(item)
        writeAtomically(path, data)
        return path

    def remove(self, item):
        """Delete an item saved here, and the folders it leaves empty in the library's folder.
        Raises OSError if it cannot be deleted."""
        removeFile(self.localPath(item), self.folder())


def removeFile(path, folder):
    """removeFile(path, folder) ... Delete the file at path, and the folders it leaves empty up to
    folder. Raises OSError if it cannot be deleted."""
    os.remove(path)
    parent = os.path.dirname(path)
    while os.path.normpath(parent) != os.path.normpath(folder) and not os.listdir(parent):
        os.rmdir(parent)
        parent = os.path.dirname(parent)
