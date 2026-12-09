# SPDX-License-Identifier: LGPL-2.1-or-later
"""GUI regression tests for Std_ToggleBottomPanels state synchronization."""

import unittest

import FreeCAD
import FreeCADGui
from PySide import QtCore, QtWidgets


class TestToggleBottomPanelsGui(unittest.TestCase):
    def setUp(self):
        if not FreeCAD.GuiUp:
            self.skipTest("Requires GUI mode")

        self.mw = FreeCADGui.getMainWindow()
        self.button = self.mw.findChild(QtWidgets.QToolButton, "toggleBottomPanelsButton")
        self.assertIsNotNone(self.button, "toggleBottomPanelsButton not found")

        self._gui_param = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Gui")
        self._saved_hidden_pref = self._gui_param.GetString("HiddenBottomWidgets", "")
        self._has_hidden_pref = (
            self._gui_param.GetString("HiddenBottomWidgets", "__UNSET__") != "__UNSET__"
        )

        self._initial_bottom_states = [
            (dock, dock.isVisibleTo(self.mw))
            for dock in self.mw.findChildren(QtWidgets.QDockWidget)
            if self.mw.dockWidgetArea(dock) == QtCore.Qt.BottomDockWidgetArea
            and not dock.isFloating()
        ]
        self._created_docks = []

    def tearDown(self):
        for dock in self._created_docks:
            try:
                self.mw.removeDockWidget(dock)
                dock.deleteLater()
            except RuntimeError:
                pass
        self._pump()

        for dock, was_visible in self._initial_bottom_states:
            try:
                dock.setVisible(was_visible)
            except RuntimeError:
                pass

        if self._has_hidden_pref:
            self._gui_param.SetString("HiddenBottomWidgets", self._saved_hidden_pref)
        else:
            self._gui_param.RemString("HiddenBottomWidgets")
        self._pump()

    def _pump(self):
        QtWidgets.QApplication.processEvents()
        QtWidgets.QApplication.sendPostedEvents(None, QtCore.QEvent.DeferredDelete)
        QtWidgets.QApplication.processEvents()

    def _hide_all_bottom_docks(self):
        for dock in self.mw.findChildren(QtWidgets.QDockWidget):
            if (
                self.mw.dockWidgetArea(dock) == QtCore.Qt.BottomDockWidgetArea
                and not dock.isFloating()
            ):
                dock.hide()
        self._pump()

    def _make_dock(self, name, area=QtCore.Qt.BottomDockWidgetArea):
        dock = QtWidgets.QDockWidget(name, self.mw)
        dock.setObjectName(name)
        dock.setWidget(QtWidgets.QLabel(name, dock))
        self.mw.addDockWidget(area, dock)
        self._created_docks.append(dock)
        self._pump()
        return dock

    def test_closing_bottom_panel_unchecks_button(self):
        self._hide_all_bottom_docks()
        self.assertFalse(self.button.isChecked())

        dock = self._make_dock("TestBottomCloseDock")
        dock.show()
        self._pump()
        self.assertTrue(self.button.isChecked())

        # Closing via close() or View -> Panels toggleViewAction should uncheck
        dock.close()
        self._pump()
        self.assertFalse(self.button.isChecked())

        dock.toggleViewAction().trigger()
        self._pump()
        self.assertTrue(self.button.isChecked())

        dock.toggleViewAction().trigger()
        self._pump()
        self.assertFalse(self.button.isChecked())

    def test_moving_floating_and_deleting_bottom_panel_updates_button(self):
        self._hide_all_bottom_docks()
        self.assertFalse(self.button.isChecked())

        dock = self._make_dock("TestBottomMoveDock")
        dock.show()
        self._pump()
        self.assertTrue(self.button.isChecked())

        # Floating removes the panel from the bottom dock area
        dock.setFloating(True)
        self._pump()
        self.assertFalse(self.button.isChecked())

        dock.setFloating(False)
        self._pump()
        self.assertTrue(self.button.isChecked())

        # Moving to another dock area unchecks the bottom panels button
        self.mw.addDockWidget(QtCore.Qt.RightDockWidgetArea, dock)
        self._pump()
        self.assertFalse(self.button.isChecked())

        # Moving back to the bottom dock area re-checks it
        self.mw.addDockWidget(QtCore.Qt.BottomDockWidgetArea, dock)
        self._pump()
        self.assertTrue(self.button.isChecked())

        # Deleting the last visible bottom dock unchecks it
        self._created_docks.remove(dock)
        dock.deleteLater()
        self._pump()
        self.assertFalse(self.button.isChecked())

    def test_tabified_bottom_panels_stay_checked_until_last_closed(self):
        self._hide_all_bottom_docks()
        dock1 = self._make_dock("TestBottomTab1")
        dock2 = self._make_dock("TestBottomTab2")
        self.mw.tabifyDockWidget(dock1, dock2)
        dock1.show()
        dock2.show()
        self._pump()
        self.assertTrue(self.button.isChecked())

        dock1.close()
        self._pump()
        self.assertTrue(self.button.isChecked())

        dock2.close()
        self._pump()
        self.assertFalse(self.button.isChecked())

    def test_toggle_command_syncs_button_and_restores_panel(self):
        self._hide_all_bottom_docks()
        dock = self._make_dock("TestBottomCmdDock")
        dock.show()
        self._pump()
        self.assertTrue(self.button.isChecked())

        FreeCADGui.runCommand("Std_ToggleBottomPanels")
        self._pump()
        self.assertFalse(dock.isVisibleTo(self.mw))
        self.assertFalse(self.button.isChecked())

        FreeCADGui.runCommand("Std_ToggleBottomPanels")
        self._pump()
        self.assertTrue(dock.isVisibleTo(self.mw))
        self.assertTrue(self.button.isChecked())
