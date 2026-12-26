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

"""Material libraries: material cards (.FCMat) to download one at a time.

The libraries are those registered as content providers under SCHEMA. Each names the module
its materials are a library of in FreeCAD's material system, the name its add-on registers its
folder under. A material downloaded is saved in a folder for its module in FreeCAD's user data,
which is registered as that module's library unless an add-on registers its own folder for it:
then the materials come with the add-on, and none shows twice. Downloading a material brings the
models of its library FreeCAD does not know, and its parent when only the library has it."""

import os
import pathlib

import FreeCAD
import Materials
import yaml
from CAMAssets import library as assets
from CAMAssets.library import safeName, safePath

translate = FreeCAD.Qt.translate

# the content provider schema material libraries are registered under
SCHEMA = "freecad:material:library"
# the cache folder the cards of materials not installed are kept in, to show what they hold
CARDS = "MaterialCards"
# the folder, in FreeCAD's user data, that holds a folder of downloads for each module
DOWNLOADS = "MaterialLibraries"
# the material system's parameters of each module's library, by the module's name
MODULES = "User parameter:BaseApp/Preferences/Mod/Material/Resources/Modules"
# the folders of a module's download folder, and the index keys of the repository folders they
# copy, for materials and for models
MATERIALS = "Materials"
MODELS = "Models"


class MaterialLibrary(assets.Library):
    """A material library: items are its materials, models the models its index lists, module
    its name in the material system (the module its provider gives, else the provider's name)."""

    SCHEMA = SCHEMA
    KEPT = "MaterialIndexes"
    KINDS = ("material", "model")
    BRANCHES = "MaterialLibraryBranches"

    def __init__(self, label, address, provider=None):
        super().__init__(label, address, provider)
        module = provider.data.get("module") if provider is not None else None
        self.module = module.strip() if isinstance(module, str) and module.strip() else self.name
        self.models = []
        self.roots = {}

    def read(self, online=True):
        super().read(online)
        self.roots = {
            MATERIALS: self.index.get("materials", ""),
            MODELS: self.index.get("models", ""),
        }
        self.models = [i for i in self.items if i.get("kind") == "model"]
        self.items = [i for i in self.items if i.get("kind", "material") == "material"]

    def addonFolder(self):
        """The folder an add-on registers for this library's module, when it is there and not
        this library's download folder; else None."""
        registered = moduleParameters(self.module).GetString("ModuleDir", "")
        ours = os.path.normcase(os.path.realpath(self.folder(MATERIALS)))
        if os.path.isdir(registered) and os.path.normcase(os.path.realpath(registered)) != ours:
            return registered
        return None

    def writable(self):
        return self.addonFolder() is None

    def folder(self, kind=MATERIALS):
        """The download folder of this library's materials (kind MATERIALS) or models (MODELS)."""
        return str(
            pathlib.Path(FreeCAD.getUserAppDataDir(), DOWNLOADS, safeName(self.module), kind)
        )

    def localPath(self, item, kind=MATERIALS):
        """Where an item of kind is: in an add-on's folder for a material, when one registers the
        module, else in the download folder; at its path below the repository folder of its
        kind."""
        root = self.roots.get(kind, "").replace("\\", "/").strip("/")
        relative = item["file"].replace("\\", "/")
        if root and relative.startswith(root + "/"):
            relative = relative[len(root) + 1 :]
        folder = (self.addonFolder() if kind == MATERIALS else None) or self.folder(kind)
        return safePath(folder, relative)

    def check(self, item, data):
        """The card must be the material the index lists: its own UUID, not only one it names,
        such as its parent's."""
        try:
            general = yaml.safe_load(data.decode("utf-8")).get("General")
            uuid = general.get("UUID")
        except (ValueError, AttributeError, yaml.YAMLError):
            uuid = None
        if uuid != item["id"]:
            raise ValueError(
                translate("CAM_MaterialLibrary", "%s is not a material card") % item["url"]
            )

    def card(self, item):
        """A material's card read into a dict, to show a material not installed: from the cache,
        else fetched and kept there by its sha256. None when it cannot be fetched or read."""
        data = assets.fetchKept(CARDS, item["sha256"] + ".FCMat", lambda: assets.fetchChecked(item))
        if data is None:
            return None
        try:
            card = yaml.safe_load(data.decode("utf-8"))
        except (ValueError, yaml.YAMLError):
            return None
        return card if isinstance(card, dict) else None

    def download(self, item):
        """Save a material in the download folder, with the models of the library FreeCAD does
        not know and each parent only the library has; register the folder as its module's
        library. Return the material's path. Raises ValueError for a library whose materials
        come with an add-on, or a file that is not the one the index lists or not a material
        card; OSError if one cannot be fetched or saved. Call refresh() after."""
        if not self.writable():
            raise ValueError(
                translate("CAM_MaterialLibrary", "The materials of %s come with its add-on")
                % self.label
            )
        path = super().download(item)
        try:
            models = set(Materials.ModelManager().Models)
            for model in self.models:
                saved = self.localPath(model, MODELS)
                if model["id"] not in models and assets.fileSha256(saved) != model["sha256"]:
                    assets.writeAtomically(saved, assets.fetchChecked(model))
            # every parent up the line, so one missed before is fetched again
            known = set(knownMaterials())
            byId = self.byId()
            seen = {item["id"]}
            parent = byId.get(item.get("parent", ""))
            while parent is not None and parent["id"] not in known | seen:
                seen.add(parent["id"])
                if self.status(parent) == "absent":
                    super().download(parent)
                parent = byId.get(parent.get("parent", ""))
        finally:
            # the card saved is FreeCAD's, even when a model or a parent could not be
            self.register()
        return path

    def register(self):
        """Register the download folder as the library of its module, unless an add-on
        registers its own."""
        if not self.writable():
            return
        parameters = moduleParameters(self.module)
        parameters.SetString("ModuleDir", self.folder(MATERIALS))
        if os.path.isdir(self.folder(MODELS)):
            parameters.SetString("ModuleModelDir", self.folder(MODELS))


def moduleParameters(module):
    """The material system's parameters of a module's library; a / in its name, which would
    make a group the material system does not read, becomes _."""
    return FreeCAD.ParamGet(MODULES + "/" + safeName(module))


def knownMaterials():
    """The materials FreeCAD has, by UUID."""
    return dict(Materials.MaterialManager().Materials)


def carries(item, required, byId, known):
    """carries(item, required, byId, known) ... Whether a library's material carries every model
    of required, its parents' included: a parent from the library (byId) or one FreeCAD has
    (known). A material whose index entry lists no models carries none."""
    models = set()
    seen = set()
    while item is not None and item["id"] not in seen:
        seen.add(item["id"])
        listed = item.get("models")
        if isinstance(listed, list):
            models.update(m for m in listed if isinstance(m, str))
        parent = item.get("parent")
        if not isinstance(parent, str) or not parent:
            break
        if parent in known:
            models |= set(known[parent].PhysicalModels) | set(known[parent].AppearanceModels)
            break
        item = byId.get(parent)
    return set(required) <= models


def localMaterials(required):
    """The materials FreeCAD has that carry every model of required (any for none)."""
    manager = Materials.MaterialManager()
    if not required:
        return list(manager.Materials.values())
    found = Materials.MaterialFilter()
    found.Name = "required"
    found.RequiredModels = list(required)
    return manager.filterMaterials(found)


def refresh():
    """refresh() ... Have the material system read its libraries again, after downloads. Models
    new to FreeCAD are read at its next start; until then, a material shows the values of the
    models it already knew."""
    Materials.MaterialManager().refresh()
