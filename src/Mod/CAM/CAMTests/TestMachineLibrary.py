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

import CAMTests.PathTestUtils as PathTestUtils
from CAMAssets import library as assets
from freecad.content_provider import ContentProvider, ContentProviderRegistry
from Machine.models import library
from Machine.models.machine import MachineFactory


def _machine(name):
    return json.dumps({"version": 1, "machine": {"name": name, "axes": {}}}).encode()


class TestMachineLibrary(PathTestUtils.PathTestBase):
    """A library of machines: listed from its index, one installed alone and checked."""

    def setUp(self):
        self.dir = tempfile.mkdtemp()
        self.lib = os.path.join(self.dir, "lib")
        self.here = os.path.join(self.dir, "here")
        os.makedirs(os.path.join(self.lib, "Machines", "Generic"))
        os.makedirs(self.here)
        self.items = []
        for name in ("Grbl", "LinuxCNC"):
            data = _machine(name)
            path = "Machines/Generic/%s.fcm" % name
            with open(os.path.join(self.lib, path), "wb") as f:
                f.write(data)
            self.items.append(
                {
                    "id": "Generic/" + name,
                    "kind": "machine",
                    "file": path,
                    "sha256": hashlib.sha256(data).hexdigest(),
                    "label": name,
                    "group": "Generic",
                }
            )
        self.writeIndex()
        self.cache = mock.patch.object(
            assets, "cachedIndexPath", lambda *a: os.path.join(self.dir, "kept.json")
        )
        self.cache.start()

    def tearDown(self):
        self.cache.stop()
        shutil.rmtree(self.dir)

    def writeIndex(self, items=None, format=1):
        with open(os.path.join(self.lib, "index.json"), "w") as f:
            json.dump({"format": format, "items": self.items if items is None else items}, f)

    def library(self, read=True):
        """The library, saving its machines in here."""
        found = library.MachineLibrary("Lib", self.lib)
        found.folder = lambda: self.here
        if read:
            found.read()
        return found

    def test00_listed(self):
        """Each machine of the index is listed with its file's address."""
        found = self.library()
        self.assertEqual([i["label"] for i in found.items], ["Grbl", "LinuxCNC"])
        self.assertTrue(os.path.isfile(found.items[0]["url"]))
        self.assertIsNone(found.keptAt)
        self.assertIsNone(found.error)

    def test01_installed_alone(self):
        """Installing one machine saves that file only, and it is then current here."""
        found = self.library()
        item = found.items[0]
        self.assertEqual(found.status(item), "absent")
        path = found.download(item)
        self.assertEqual(os.listdir(self.here), ["Generic"])
        self.assertEqual(path, os.path.join(self.here, "Generic", "Grbl.fcm"))
        self.assertEqual(found.status(item), "current")

    def test02_states(self):
        """A machine changed here, or an earlier version the library had, is told apart."""
        found = self.library()
        item = found.items[0]
        path = found.download(item)
        old = _machine("Grbl old")
        with open(path, "wb") as f:
            f.write(old)
        self.assertEqual(found.status(item), "modified")
        item["history"] = [{"sha256": hashlib.sha256(old).hexdigest()}]
        self.assertEqual(found.status(item), "update")

    def test03_refused(self):
        """A file that is not the one listed, or not a machine definition, is not saved."""
        found = self.library()
        item = found.items[0]
        with open(item["url"], "wb") as f:
            f.write(_machine("changed"))
        with self.assertRaises(ValueError):
            found.download(item)
        data = b'{"not": "a machine"}'
        with open(item["url"], "wb") as f:
            f.write(data)
        item["sha256"] = hashlib.sha256(data).hexdigest()
        with self.assertRaises(ValueError):
            found.download(item)
        self.assertEqual(os.listdir(self.here), [])

    def test04_kept_and_newer(self):
        """The index kept is listed when the library cannot be read, and said to be; a newer one
        is refused."""
        self.library()
        os.remove(os.path.join(self.lib, "index.json"))
        found = self.library()
        self.assertEqual(len(found.items), 2)
        self.assertIsNotNone(found.keptAt)
        # the kept copy read on purpose is not offline
        found.read(online=False)
        self.assertIsNone(found.keptAt)
        os.remove(os.path.join(self.dir, "kept.json"))
        found.read()
        self.assertIsNotNone(found.error)
        self.assertEqual(found.items, [])
        self.writeIndex()
        found.read()
        self.assertIsNone(found.error)
        self.assertEqual(len(found.items), 2)
        os.remove(os.path.join(self.lib, "index.json"))
        os.remove(os.path.join(self.dir, "kept.json"))
        self.writeIndex(format=library.MachineLibrary.INDEX_FORMAT + 1)
        self.assertIsNotNone(self.library().error)

    def test05_listed_from_the_registry(self):
        """The machine libraries are those registered under the machine schema; each that lists
        branches is on the branch picked for it, else on the branch it registers."""
        machines = library.MachineLibrary
        picks = ContentProvider(
            schema=library.SCHEMA,
            name="TestPicks",
            label="Picks",
            data={"repository": self.lib, "branch": "Stable", "branches": ["Stable", "Latest"]},
        )
        other = ContentProvider(
            schema=library.SCHEMA,
            name="TestOther",
            label="Other",
            data={"repository": "https://github.com/o/r", "branches": ["main", "dev"]},
        )
        fixed = ContentProvider(
            schema=library.SCHEMA, name="TestFixed", label="Fixed", data={"repository": self.lib}
        )
        listed = [fixed, picks, other]
        try:
            with mock.patch.object(ContentProviderRegistry, "find", return_value=listed):
                self.assertEqual(
                    machines.pickable(),
                    {
                        "TestPicks": ("Picks", ["Stable", "Latest"]),
                        "TestOther": ("Other", ["main", "dev"]),
                    },
                )
                # each library knows its provider, on any branch
                found = {f.label: f for f in machines.libraries()}
                self.assertEqual(found["Other"].branches(), ["main", "dev"])
                # its folder is named after its provider, never after its label, which may be
                # translated
                self.assertEqual(os.path.basename(found["Other"].folder()), "TestOther")
                self.assertEqual(found["Other"].onBranch(), "main")
                self.assertEqual(found["Fixed"].branches(), [])
                with mock.patch.object(assets, "registered", return_value=[]) as registered:
                    # one with no branch picked is on the one it registers, else the first it lists
                    machines.libraries()
                    registered.assert_called_with(
                        library.SCHEMA, {"TestPicks": "Stable", "TestOther": "main"}
                    )
                    # each library keeps its own pick
                    machines.setBranch("TestPicks", " Latest ")
                    machines.setBranch("TestOther", "dev")
                    self.assertEqual(machines.branch("TestPicks"), "Latest")
                    machines.libraries()
                    registered.assert_called_with(
                        library.SCHEMA, {"TestPicks": "Latest", "TestOther": "dev"}
                    )
                    # a pick the library no longer lists is not used
                    machines.setBranch("TestPicks", "Gone")
                    self.assertEqual(machines.branch("TestPicks"), "")
                    machines.setBranch("TestPicks", "")
                    self.assertEqual(machines.branch("TestPicks"), "")
                    machines.libraries()
                    registered.assert_called_with(
                        library.SCHEMA, {"TestPicks": "Stable", "TestOther": "dev"}
                    )
        finally:
            machines.setBranch("TestPicks", "")
            machines.setBranch("TestOther", "")

    def test06_templates(self):
        """A library's machines are saved as templates, in a folder of its own in FreeCAD's user
        data, which the Machine Editor lists among its templates. One that no library lists
        now is found as such."""
        user = mock.patch.object(FreeCAD, "getUserAppDataDir", return_value=self.dir + os.sep)
        with user:
            self.assertEqual(library.templateFolders(), [])
            found = library.MachineLibrary("Some/Library", self.lib)
            found.read()
            folder = found.folder()
            self.assertEqual(
                folder, os.path.join(self.dir, "CAM", "MachineTemplates", "Some_Library")
            )
            path = found.download(found.items[0])
            self.assertEqual([str(f) for f in library.templateFolders()], [folder])
            self.assertEqual(library.orphans([found]), [])
            self.assertEqual([str(p) for _, p in library.orphans([])], [path])
            kept = list(MachineFactory._addon_machine_dirs)
            try:
                MachineFactory.rescan_addon_dirs()
                tree = dict(MachineFactory.get_addon_machine_tree())
                self.assertEqual(
                    tree["Some_Library"], [("dir", "Generic", [("file", "Grbl", path)])]
                )
            finally:
                MachineFactory._addon_machine_dirs[:] = kept
                MachineFactory.rescan_addon_dirs()

    def test07_model(self):
        """A machine's 3D model is each entry of its files whose role is model."""
        model = {"role": "model", "file": "Machines/Generic/Grbl.FCStd"}
        part = {"role": "model", "file": "Machines/Generic/Spindle.FCStd"}
        files = [{"role": "other"}, model, part]
        self.assertEqual(library.modelFiles({"files": files}), [model, part])
        self.assertEqual(library.modelFiles({"files": []}), [])
        self.assertEqual(library.modelFiles({}), [])

    def test08_thumbnail(self):
        """A machine's thumbnail is read from the library's thumbnails folder; one from the web
        is kept, and read from there offline."""
        picture = b"\x89PNG picture"
        os.makedirs(os.path.join(self.lib, "thumbnails", "Generic"))
        with open(os.path.join(self.lib, "thumbnails", "Generic", "Grbl.png"), "wb") as f:
            f.write(picture)
        item = self.library().items[0]
        self.assertIsNone(library.thumbnail(item))
        item["thumbnail"] = "thumbnails/Generic/Grbl.png"
        self.assertEqual(library.thumbnail(item), picture)
        web = dict(item, index="https://github.com/o/r")
        cache = mock.patch.object(FreeCAD, "getUserCachePath", return_value=self.dir)
        with cache, mock.patch.object(assets, "fetch", return_value=picture) as fetched:
            self.assertEqual(library.thumbnail(web), picture)
            fetched.side_effect = OSError("offline")
            self.assertEqual(library.thumbnail(web), picture)
            self.assertEqual(fetched.call_count, 1)

    def test09_same_name_in_two_groups(self):
        """A machine is saved in the folders of its group, so two of one file name in two groups
        are kept apart; a group cannot climb out of the folder."""
        found = self.library(read=False)
        item = {"file": "Machines/Generic/Mill.fcm", "group": "Community/Generic"}
        other = {"file": "Machines/Acme/Mill.fcm", "group": "Vendor/Acme"}
        self.assertEqual(
            found.localPath(item), os.path.join(self.here, "Community", "Generic", "Mill.fcm")
        )
        self.assertNotEqual(found.localPath(item), found.localPath(other))
        climbing = {"file": "Mill.fcm", "group": "../../C:/outside"}
        self.assertEqual(
            found.localPath(climbing), os.path.join(self.here, "C_", "outside", "Mill.fcm")
        )
        self.assertEqual(found.localPath({"file": "Mill.fcm"}), os.path.join(self.here, "Mill.fcm"))

    def test10_removed(self):
        """Removing a machine deletes its template and the group folders it leaves empty, not the
        library's folder."""
        found = self.library()
        item = found.items[0]
        found.download(item)
        found.remove(item)
        self.assertEqual(found.status(item), "absent")
        self.assertEqual(os.listdir(self.here), [])

    def test11_safe_names(self):
        """A library's label, a group and a file name become names every system takes."""
        self.assertEqual(library.safeName("Acme: Mills"), "Acme_ Mills")
        self.assertEqual(library.safeName('a<b>c"d|e?f*g\\h/i'), "a_b_c_d_e_f_g_h_i")
        self.assertEqual(library.safeName("Mills. "), "Mills")
        self.assertEqual(library.safeName("con"), "_con")
        self.assertEqual(library.safeName("COM1.fcm"), "_COM1.fcm")
        self.assertEqual(library.safeName("Console"), "Console")
        self.assertEqual(library.safeName(""), "_")
        item = {"file": "Machines/Mill?.fcm", "group": "Acme: Mills"}
        self.assertEqual(
            self.library(read=False).localPath(item),
            os.path.join(self.here, "Acme_ Mills", "Mill_.fcm"),
        )
