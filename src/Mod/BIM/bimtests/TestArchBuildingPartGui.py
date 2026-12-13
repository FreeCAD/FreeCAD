# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import os
import tempfile

import FreeCAD as App
import FreeCADGui
import Arch
import Draft
import Part
import Sketcher
from bimtests.TestArchBaseGui import TestArchBaseGui


class TestArchBuildingPartGui(TestArchBaseGui):

    def testBuildingPart(self):
        """Create a BuildingPart from a wall with a window and check its shape."""
        # Also regression test for:
        # https://github.com/FreeCAD/FreeCAD/issues/6178
        # operation = "Arch BuildingPart"
        # _msg("  Test '{}'".format(operation))
        # Most of the code below taken from testWindow function.
        line = Draft.make_line(App.Vector(0, 0, 0), App.Vector(3000, 0, 0))
        wall = Arch.makeWall(line)
        sk = App.ActiveDocument.addObject("Sketcher::SketchObject", "Sketch001")
        sk.Placement.Rotation = App.Rotation(App.Vector(1, 0, 0), 90)
        sk.addGeometry(Part.LineSegment(App.Vector(500, 800, 0), App.Vector(1500, 800, 0)))
        sk.addGeometry(Part.LineSegment(App.Vector(1500, 800, 0), App.Vector(1500, 2000, 0)))
        sk.addGeometry(Part.LineSegment(App.Vector(1500, 2000, 0), App.Vector(500, 2000, 0)))
        sk.addGeometry(Part.LineSegment(App.Vector(500, 2000, 0), App.Vector(500, 800, 0)))
        sk.addConstraint(Sketcher.Constraint("Coincident", 0, 2, 1, 1))
        sk.addConstraint(Sketcher.Constraint("Coincident", 1, 2, 2, 1))
        sk.addConstraint(Sketcher.Constraint("Coincident", 2, 2, 3, 1))
        sk.addConstraint(Sketcher.Constraint("Coincident", 3, 2, 0, 1))
        App.ActiveDocument.recompute()
        win = Arch.makeWindow(sk)
        Arch.removeComponents(win, host=wall)
        App.ActiveDocument.recompute()
        bp = Arch.makeBuildingPart()

        # Wall visibility works when standalone
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(self.doc_name, wall.Name)
        assert wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        App.ActiveDocument.recompute()
        assert not wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        assert wall.Visibility

        bp.Group = [wall]
        App.ActiveDocument.recompute()
        # Fails with OCC 7.5
        # self.assertTrue(len(bp.Shape.Faces) == 16, "'{}' failed".format(operation))

        # Wall visibility works when inside a BuildingPart
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        App.ActiveDocument.recompute()
        assert not wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        assert wall.Visibility

        # Wall visibility works when BuildingPart Toggled
        FreeCADGui.Selection.clearSelection()
        FreeCADGui.Selection.addSelection(self.doc_name, bp.Name)
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        assert not wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        assert wall.Visibility

        # Wall visibiity works inside group inside BuildingPart Toggled
        grp = App.ActiveDocument.addObject("App::DocumentObjectGroup", "Group")
        grp.Label = "Group"
        grp.Group = [wall]
        bp.Group = [grp]
        App.ActiveDocument.recompute()
        assert wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        App.ActiveDocument.recompute()
        assert not wall.Visibility
        FreeCADGui.runCommand("Std_ToggleVisibility", 0)
        App.ActiveDocument.recompute()
        assert wall.Visibility

    def _make_level(self):
        boxes = [self.document.addObject("Part::Box", "Box") for _ in range(2)]
        level = Arch.makeFloor()
        level.Group = boxes
        self.document.recompute()
        boxes[1].ViewObject.Visibility = False
        return level, *boxes

    def _hide_and_show(self, obj):
        obj.ViewObject.Visibility = False
        self.assertFalse(any(child.ViewObject.isVisible() for child in obj.Group))
        obj.ViewObject.Visibility = True

    def _assert_visible(self, *expected):
        for obj, visible in expected:
            self.assertEqual(obj.Visibility, visible, obj.Label)
            self.assertEqual(obj.ViewObject.isVisible(), visible, obj.Label)

    def test_hidden_child_stays_hidden(self):
        """Showing a level does not show the children hidden by the user, see issue 34380."""
        level, shown, hidden = self._make_level()
        for _ in range(3):
            self._hide_and_show(level)
            self._assert_visible((level, True), (shown, True), (hidden, False))
            self.assertEqual(level.HiddenChildren, [])

        hidden.ViewObject.Visibility = True
        self._hide_and_show(level)
        self._assert_visible((shown, True), (hidden, True))

    def test_hiding_level_twice_keeps_children(self):
        """Hiding a hidden level does not mark all its children as hidden by the user."""
        level, shown, hidden = self._make_level()
        level.Visibility = False
        level.Visibility = False
        level.Visibility = True
        self._assert_visible((shown, True), (hidden, False))

    def test_showing_level_twice_keeps_children(self):
        """Showing a visible level does not show its hidden children."""
        level, shown, hidden = self._make_level()
        level.Visibility = True
        self._assert_visible((shown, True), (hidden, False))

    def test_child_shown_while_level_hidden(self):
        """A child shown while its level is hidden stays visible."""
        level, shown, hidden = self._make_level()
        level.ViewObject.Visibility = False
        hidden.ViewObject.Visibility = True
        level.ViewObject.Visibility = True
        self._assert_visible((shown, True), (hidden, True))

    def test_hidden_child_in_group(self):
        """A hidden object in a group inside a level stays hidden."""
        level, shown, hidden = self._make_level()
        group = self.document.addObject("App::DocumentObjectGroup", "Group")
        group.Group = [shown, hidden]
        level.Group = [group]
        self._hide_and_show(level)
        self._assert_visible((group, True), (shown, True), (hidden, False))

    def test_visible_child_in_hidden_group(self):
        """An object shown inside a hidden group stays visible."""
        level, shown, hidden = self._make_level()
        group = self.document.addObject("App::DocumentObjectGroup", "Group")
        group.Group = [shown, hidden]
        level.Group = [group]
        group.ViewObject.Visibility = False
        shown.ViewObject.Visibility = True
        level.ViewObject.Visibility = False
        level.ViewObject.Visibility = True
        self._assert_visible((group, False), (shown, True), (hidden, False))

    def test_group_shown_while_level_hidden(self):
        """Showing a level whose groups are already visible does not hide anything later."""
        level, shown, hidden = self._make_level()
        group = self.document.addObject("App::DocumentObjectGroup", "Group")
        group.Group = [hidden]
        level.Group = [group, shown]
        level.ViewObject.Visibility = False
        group.ViewObject.Visibility = True
        shown.ViewObject.Visibility = True
        hidden.ViewObject.Visibility = False
        level.ViewObject.Visibility = True
        self._assert_visible((group, True), (shown, True), (hidden, False))

        hidden.ViewObject.Visibility = True
        shown.ViewObject.Visibility = False
        self._assert_visible((group, True), (shown, False), (hidden, True))

    def test_hidden_child_in_building(self):
        """Hidden objects and hidden levels stay hidden when a building is shown."""
        level, shown, hidden = self._make_level()
        building = Arch.makeBuilding([level])
        self._hide_and_show(building)
        self._assert_visible((level, True), (shown, True), (hidden, False))

        level.ViewObject.Visibility = False
        self._hide_and_show(building)
        self._assert_visible((level, False), (shown, False), (hidden, False))

        level.ViewObject.Visibility = True
        self._assert_visible((shown, True), (hidden, False))

    def test_child_of_hidden_level_in_building(self):
        """Showing a building does not change what a hidden level remembers."""
        level, shown, hidden = self._make_level()
        building = Arch.makeBuilding([level])
        level.ViewObject.Visibility = False
        hidden.ViewObject.Visibility = True
        self._hide_and_show(building)
        self._assert_visible((level, False), (shown, False), (hidden, True))

        hidden.ViewObject.Visibility = False
        level.ViewObject.Visibility = True
        self._assert_visible((level, True), (shown, True), (hidden, False))

    def test_level_changed_while_building_hidden(self):
        """Showing a building shows what was shown in its levels in the meantime."""
        level, shown, hidden = self._make_level()
        building = Arch.makeBuilding([level])
        building.ViewObject.Visibility = False
        level.ViewObject.Visibility = True
        hidden.ViewObject.Visibility = True
        level.ViewObject.Visibility = False
        building.ViewObject.Visibility = True
        self._assert_visible((level, True), (shown, True), (hidden, True))

    def test_door_in_level(self):
        """Doors keep their visibility when the level of their wall is shown."""
        wall = Arch.makeWall(None, 3000, 200, 3000)
        door = Arch.makeWindowPreset("Simple door", 900, 2000, 100, 100, 100, 200, 100, 0, 0)
        door.Hosts = [wall]
        level = Arch.makeFloor()
        level.Group = [wall]
        self.document.recompute()

        door.ViewObject.Visibility = False
        self._hide_and_show(level)
        self._assert_visible((wall, True), (door, False))

        wall.ViewObject.Visibility = False
        door.ViewObject.Visibility = True
        self._hide_and_show(level)
        self._assert_visible((wall, False), (door, True))

    def test_hide_all_objects(self):
        """Hiding all objects does not mark the children of a level as hidden by the user."""
        level, shown, hidden = self._make_level()
        building = Arch.makeBuilding([level])
        FreeCADGui.runCommand("Std_HideObjects", 0)
        self._assert_visible((building, False), (level, False), (shown, False), (hidden, False))
        building.ViewObject.Visibility = True
        self._assert_visible((level, True), (shown, True), (hidden, False))

    def test_undo_showing_level(self):
        """Undoing the showing of a level keeps its hidden children known."""
        level, shown, hidden = self._make_level()
        level.ViewObject.Visibility = False
        self.document.UndoMode = 1
        self.document.openTransaction("Show level")
        self.document.addObject("Part::Box", "Box")
        shown.ViewObject.Visibility = True
        level.ViewObject.Visibility = True
        self.document.commitTransaction()

        self.document.undo()
        self._assert_visible((level, False), (shown, False), (hidden, False))
        level.ViewObject.Visibility = True
        self._assert_visible((level, True), (shown, True), (hidden, False))

    def test_hidden_child_after_reload(self):
        """The hidden children are still known after saving and loading a hidden level."""
        level, shown, hidden = self._make_level()
        names = [obj.Name for obj in (level, shown, hidden)]
        level.ViewObject.Visibility = False
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "level.FCStd")
            self.document.saveCopy(path)
            doc = App.openDocument(path)
            try:
                level, shown, hidden = [doc.getObject(name) for name in names]
                level.ViewObject.Visibility = True
                self._assert_visible((level, True), (shown, True), (hidden, False))
            finally:
                App.closeDocument(doc.Name)
