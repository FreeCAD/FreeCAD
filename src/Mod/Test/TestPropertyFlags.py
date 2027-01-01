# SPDX-License-Identifier: LGPL-2.1-or-later

"""Run with FreeCADCmd -t TestPropertyFlags."""

import unittest

import FreeCAD as App


class TestPropertyFlags(unittest.TestCase):
    def setUp(self):
        self.doc = App.newDocument("TestPropertyFlags")
        self.obj = self.doc.addObject("App::VarSet", "VarSet")
        self.obj.addProperty("App::PropertyBool", "Test")

    def tearDown(self):
        if self.doc is not None:
            App.closeDocument(self.doc.Name)

    def test(self):
        FlagList = [
            "Touched",
            "Immutable",
            "ReadOnly",
            "Hidden",
            "Transient",
            "MaterialEdit",
            "NoMaterialListEdit",
            "Output",
            "Input",
            "LockDynamic",
            "NoModify",
            "PartialTrigger",
            "NoRecompute",
            "CopyOnChange",
            "UserEdit",
            "DisableNotify",
            "Busy",
            "PropDynamic",
            "PropNoPersist",
            "PropNoRecompute",
            "PropReadOnly",
            "PropTransient",
            "PropHidden",
            "PropOutput",
            "PropInput",
            "User1",
            "User2",
            "User3",
        ]

        SpecialFlags = [
            "PropStaticBegin",
            "PropDynamic",
            "PropNoRecompute",
            "PropReadOnly",
            "PropTransient",
            "PropOutput",
            "PropHidden",
            "PropNoPersist",
            "Busy",
        ]

        SettableFlags = [i for i in FlagList if i not in SpecialFlags]

        negativeFlagList = ["-" + i for i in FlagList]

        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic"])
        self.obj.Test = False

        self.assertEqual(
            self.obj.getPropertyStatus("Test", format="str"), ["Touched", "PropDynamic"]
        )
        self.assertEqual(self.obj.getPropertyStatus("Test"), [21])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="int"), [0, 21])
        self.obj.setPropertyStatus("Test", ["-Touched"])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic"])

        self.obj.setPropertyStatus("Test", ["User3"])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic", "User3"])

        self.obj.setPropertyStatus("Test", ["-User3"])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic"])

        self.obj.setPropertyStatus("Test", [31])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic", "User3"])

        self.obj.setPropertyStatus("Test", [-31])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic"])

        with self.assertRaises(ValueError):
            self.obj.setPropertyStatus("Test", ["User4"])

        with self.assertRaises(ValueError):
            self.obj.setPropertyStatus("Test", [33])

        self.assertEqual(self.obj.getPropertyStatus("Test"), [21])
        self.assertEqual(self.obj.getPropertyStatus("Test", format="str"), ["PropDynamic"])

        self.obj.setPropertyStatus("Test", FlagList)
        ret = self.obj.getPropertyStatus("Test", format="str")
        for i in SettableFlags:
            self.assertTrue(i in ret, msg=f"{i}")

        self.obj.setPropertyStatus("Test", negativeFlagList)

        ret = self.obj.getPropertyStatus("Test", format="str")
        for i in SettableFlags:
            self.assertTrue(i not in ret, msg=f"{i}")

        # try to set/clear forbidden bits
        ret = [i for i in self.obj.getPropertyStatus("Test", format="str") if i in SpecialFlags]
        self.obj.setPropertyStatus("Test", SpecialFlags)
        ret2 = [i for i in self.obj.getPropertyStatus("Test", format="str") if i in SpecialFlags]
        self.assertEqual(ret, ret2)

        negativeSpecialFlags = ["-" + i for i in SpecialFlags]
        ret = [i for i in self.obj.getPropertyStatus("Test", format="str") if i in SpecialFlags]
        self.obj.setPropertyStatus("Test", negativeSpecialFlags)
        ret2 = [i for i in self.obj.getPropertyStatus("Test", format="str") if i in SpecialFlags]
        self.assertEqual(ret, ret2)

        with self.assertRaises(TypeError):
            self.obj.getPropertyStatus("Test", "str")

        with self.assertRaises(ValueError):
            self.obj.getPropertyStatus("Test", format="string")
        self.obj.getPropertyStatus("Test", format="int")

        self.assertEqual(
            self.obj.getPropertyStatus("Test"), self.obj.getPropertyStatus("Test", format="legacy")
        )
