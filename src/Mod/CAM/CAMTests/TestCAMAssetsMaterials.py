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

import hashlib
import json
import os
import shutil
import tempfile
from unittest import mock

import FreeCAD
import Materials
import CAMTests.PathTestUtils as PathTestUtils
from CAMAssets import library, materials
from freecad.content_provider import ContentProvider, ContentProviderRegistry

MODULE = "CAMTestMaterials"
MACHINABILITY = "9d81fcb2-bf81-48e3-bb57-d45ecf380096"
PARENT = "5f1c7f0e-7b0c-4c55-9a8e-0a6d2c3b1a01"
CHILD = "5f1c7f0e-7b0c-4c55-9a8e-0a6d2c3b1a02"
PLAIN = "5f1c7f0e-7b0c-4c55-9a8e-0a6d2c3b1a03"
MODEL = "5f1c7f0e-7b0c-4c55-9a8e-0a6d2c3b1a04"

MACHINABLE = """---
General:
  UUID: "%s"
  Name: "CAM Test Parent"
  Author: "CAM tests"
  License: "CC0-1.0"
Models:
  Machinability:
    UUID: '%s'
    SurfaceSpeedHSS: '120 m/min'
    SurfaceSpeedCarbide: '180 m/min'
    UnitCuttingForce: '641 N/mm^2'
    ChipThicknessExponent: 0.27
""" % (
    PARENT,
    MACHINABILITY,
)
# a material that is machinable through its parent only
INHERITING = """---
General:
  UUID: "%s"
  Name: "CAM Test Child"
  Author: "CAM tests"
  License: "CC0-1.0"
Inherits:
  CAM Test Parent:
    UUID: "%s"
Models:
  CAMTestModel:
    UUID: '%s'
    TestValue: 3
""" % (
    CHILD,
    PARENT,
    MODEL,
)
UNMACHINABLE = """---
General:
  UUID: "%s"
  Name: "CAM Test Plain"
  Author: "CAM tests"
  License: "CC0-1.0"
""" % PLAIN
TEST_MODEL = """---
Model:
  Name: 'CAMTestModel'
  UUID: '%s'
  URL: ''
  Description: ''
  DOI: ''
  TestValue:
    Type: 'Float'
    Units: ''
    URL: ''
    Description: "A test value"
""" % MODEL


class TestCAMAssetsMaterials(PathTestUtils.PathTestBase):
    """Material libraries: which materials carry a model, and downloading one with what it
    needs into a folder registered as its module's library."""

    def setUp(self):
        self.dir = tempfile.mkdtemp()
        self.repo = os.path.join(self.dir, "repo")
        self.user = os.path.join(self.dir, "user")
        items = []
        for uuid, kind, name, relative, text, extra in (
            (PARENT, "material", "CAM Test Parent", "Wood/Parent.FCMat", MACHINABLE, {}),
            (CHILD, "material", "CAM Test Child", "Wood/Child.FCMat", INHERITING, {}),
            (PLAIN, "material", "CAM Test Plain", "Plain.FCMat", UNMACHINABLE, {}),
            (MODEL, "model", "CAMTestModel", "Test/CAMTestModel.yml", TEST_MODEL, {}),
        ):
            root = "Res/Materials" if kind == "material" else "Res/Models"
            path = os.path.join(self.repo, root, relative)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            # as bytes, so the sha256 is that of the file on every system
            with open(path, "wb") as f:
                f.write(text.encode("utf-8"))
            item = {
                "id": uuid,
                "kind": kind,
                "name": name,
                "file": root + "/" + relative,
                "category": os.path.dirname(relative),
                "sha256": hashlib.sha256(text.encode("utf-8")).hexdigest(),
            }
            items.append(item)
        items[0].update(parent="", models=[MACHINABILITY])
        items[1].update(parent=PARENT, models=[MODEL])
        items[2].update(parent="", models=[])
        with open(os.path.join(self.repo, "index.json"), "w") as f:
            json.dump(
                {
                    "format": 1,
                    "materials": "Res/Materials",
                    "models": "Res/Models",
                    "items": items,
                },
                f,
            )
        self.provider = ContentProvider(
            schema=materials.SCHEMA,
            name="CAMTestMaterials",
            label="CAM Test Materials",
            data={"path": self.repo, "module": MODULE},
        )
        ContentProviderRegistry.register(self.provider)
        self.patches = [
            mock.patch.object(
                library, "cachedIndexPath", lambda *a: os.path.join(self.dir, "kept.json")
            ),
            mock.patch.object(FreeCAD, "getUserAppDataDir", lambda: self.user),
            mock.patch.object(FreeCAD, "getUserCachePath", lambda: self.dir),
        ]
        for patch in self.patches:
            patch.start()

    def tearDown(self):
        for patch in self.patches:
            patch.stop()
        ContentProviderRegistry.unregister(schema=materials.SCHEMA, name=self.provider.name)
        FreeCAD.ParamGet(materials.MODULES).RemGroup(MODULE)
        materials.refresh()
        shutil.rmtree(self.dir)

    def library(self):
        found = [f for f in materials.MaterialLibrary.libraries() if f.module == MODULE]
        self.assertEqual(len(found), 1)
        found[0].read()
        self.assertIsNone(found[0].error)
        return found[0]

    def test00_listed(self):
        """A library lists its materials and models, by the module it registers."""
        found = self.library()
        self.assertEqual(found.label, "CAM Test Materials")
        self.assertEqual({i["id"] for i in found.items}, {PARENT, CHILD, PLAIN})
        self.assertEqual([i["id"] for i in found.models], [MODEL])

    def test05_offline(self):
        """The kept index read on purpose is not offline; read because the library cannot be
        fetched, it is."""
        found = self.library()
        found.read(online=False)
        self.assertIsNone(found.keptAt)
        os.remove(os.path.join(self.repo, "index.json"))
        found.read()
        self.assertIsNone(found.error)
        self.assertIsNotNone(found.keptAt)

    def test01_carries(self):
        """A material carries its own models and those of its parent, in the library or in
        FreeCAD; one whose entry lists none carries none."""
        found = self.library()
        byId = found.byId()
        known = materials.knownMaterials()
        required = [MACHINABILITY]
        self.assertTrue(materials.carries(byId[PARENT], required, byId, known))
        self.assertTrue(materials.carries(byId[CHILD], required, byId, known))
        self.assertFalse(materials.carries(byId[PLAIN], required, byId, known))
        self.assertTrue(materials.carries(byId[PLAIN], [], byId, known))
        without = {k: v for k, v in byId[PARENT].items() if k != "models"}
        self.assertFalse(materials.carries(without, required, byId, known))

    def test02_download(self):
        """A material downloaded brings its parent and the models FreeCAD does not know; its
        folder becomes its module's library, so FreeCAD lists it."""
        found = self.library()
        child = found.byId()[CHILD]
        self.assertEqual(found.status(child), "absent")
        path = found.download(child)
        materials.refresh()
        self.assertEqual(
            path,
            os.path.join(
                self.user, materials.DOWNLOADS, MODULE, "Materials", "Wood", "Child.FCMat"
            ),
        )
        self.assertEqual(found.status(child), "current")
        self.assertEqual(found.status(found.byId()[PARENT]), "current")
        self.assertEqual(found.status(found.byId()[PLAIN]), "absent")
        model = os.path.join(self.user, materials.DOWNLOADS, MODULE, "Models", "Test")
        self.assertTrue(os.path.isfile(os.path.join(model, "CAMTestModel.yml")))
        parameters = materials.moduleParameters(MODULE)
        self.assertEqual(parameters.GetString("ModuleDir"), found.folder(materials.MATERIALS))
        self.assertEqual(parameters.GetString("ModuleModelDir"), found.folder(materials.MODELS))
        material = Materials.MaterialManager().getMaterial(CHILD)
        self.assertEqual(material.LibraryName, MODULE)
        self.assertIn(CHILD, [m.UUID for m in materials.localMaterials([MACHINABILITY])])
        # changed here, then the library's again
        with open(path, "a") as f:
            f.write("\n")
        self.assertEqual(found.status(child), "modified")

    def test03_addon(self):
        """When an add-on registers a folder for the module, its materials are the ones there,
        and none is downloaded."""
        addon = os.path.join(self.dir, "addon")
        os.makedirs(os.path.join(addon, "Wood"))
        shutil.copy(
            os.path.join(self.repo, "Res", "Materials", "Wood", "Parent.FCMat"),
            os.path.join(addon, "Wood"),
        )
        materials.moduleParameters(MODULE).SetString("ModuleDir", addon)
        found = self.library()
        self.assertEqual(found.addonFolder(), addon)
        self.assertEqual(found.status(found.byId()[PARENT]), "current")
        self.assertEqual(found.status(found.byId()[CHILD]), "absent")
        with self.assertRaises(ValueError):
            found.download(found.byId()[CHILD])

    def test07_not_its_card(self):
        """A card the index lists under another material's UUID, such as its child naming it as
        its parent, is refused."""
        found = self.library()
        parent = dict(found.byId()[PARENT])
        child = found.byId()[CHILD]
        parent.update(file=child["file"], url=child["url"], sha256=child["sha256"])
        with self.assertRaises(ValueError):
            found.download(parent)

    def test04_not_the_listed_file(self):
        """A file that is not the one the index lists is refused."""
        found = self.library()
        with open(os.path.join(self.repo, "Res", "Materials", "Plain.FCMat"), "a") as f:
            f.write("\n")
        with self.assertRaises(ValueError):
            found.download(found.byId()[PLAIN])
        self.assertEqual(found.status(found.byId()[PLAIN]), "absent")

    def test06_card(self):
        """The card of a material not installed is read without installing it, and kept, so it
        is read again offline."""
        found = self.library()
        parent = found.byId()[PARENT]
        card = found.card(parent)
        self.assertEqual(card["General"]["Name"], "CAM Test Parent")
        self.assertEqual(card["Models"]["Machinability"]["SurfaceSpeedHSS"], "120 m/min")
        self.assertEqual(found.status(parent), "absent")
        os.remove(os.path.join(self.repo, "Res", "Materials", "Wood", "Parent.FCMat"))
        self.assertEqual(found.card(parent), card)
