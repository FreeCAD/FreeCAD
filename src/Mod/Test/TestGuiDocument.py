# SPDX-License-Identifier: LGPL-2.1-or-later
"""**************************************************************************
*                                                                          *
*   Copyright (c) 2024 Ondsel <development@ondsel.com>                     *
*                                                                          *
*   This file is part of FreeCAD.                                          *
*                                                                          *
*   FreeCAD is free software: you can redistribute it and/or modify it     *
*   under the terms of the GNU Lesser General Public License as            *
*   published by the Free Software Foundation, either version 2.1 of the   *
*   License, or (at your option) any later version.                        *
*                                                                          *
*   FreeCAD is distributed in the hope that it will be useful, but         *
*   WITHOUT ANY WARRANTY; without even the implied warranty of             *
*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
*   Lesser General Public License for more details.                        *
*                                                                          *
*   You should have received a copy of the GNU Lesser General Public       *
*   License along with FreeCAD. If not, see                                *
*   <https://www.gnu.org/licenses/>.                                       *
*                                                                          *
***************************************************************************/"""

import os
import tempfile
import threading
import time
import unittest
import warnings
import zipfile

import FreeCAD
import FreeCADGui
from PySide6 import QtCore, QtGui, QtWidgets

# ---------------------------------------------------------------------------
# define the functions to test the FreeCAD Gui Document code
# ---------------------------------------------------------------------------


class TestGuiDocument(unittest.TestCase):
    def setUp(self):
        # Create a new document
        self.doc = FreeCAD.newDocument("TestDoc")

    def tearDown(self):
        # Close the document
        if self.doc is not None and self.doc.Name in FreeCAD.listDocuments():
            FreeCAD.closeDocument(self.doc.Name)

    def _findAutoSaver(self):
        app = QtWidgets.QApplication.instance()
        self.assertIsNotNone(app)

        for child in app.children():
            meta_object = child.metaObject() if hasattr(child, "metaObject") else None
            if meta_object and meta_object.className() == "Gui::AutoSaver":
                return child

        raise self.failureException("Gui::AutoSaver was not found in the QApplication object tree")

    def _recoveryArchive(self):
        return os.path.join(self.doc.TransientDir, "fc_recovery_file.fcstd")

    def _removeRecoveryArchive(self):
        archive = self._recoveryArchive()
        if os.path.exists(archive):
            os.remove(archive)

    def _invokeAutoSaverFlush(self):
        invoked = QtCore.QMetaObject.invokeMethod(
            self._findAutoSaver(),
            "flushPendingSave",
            QtCore.Qt.ConnectionType.DirectConnection,
            QtCore.Q_ARG(str, self.doc.Name),
        )
        self.assertTrue(invoked)

    def _processEventsUntil(self, predicate, timeout=3.0):
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline:
            QtWidgets.QApplication.processEvents(QtCore.QEventLoop.ProcessEventsFlag.AllEvents, 50)
            if predicate():
                return True
            time.sleep(0.01)

        return predicate()

    def _assertRecoveryArchiveContains(self, expected_label=None):
        archive = self._recoveryArchive()
        self.assertTrue(os.path.isfile(archive))

        with zipfile.ZipFile(archive) as recovery:
            self.assertIn("Document.xml", recovery.namelist())
            self.assertIn("GuiDocument.xml", recovery.namelist())

            if expected_label is not None:
                document_xml = recovery.read("Document.xml").decode("utf-8", errors="replace")
                self.assertIn(expected_label, document_xml)

    def _writeArchiveWithoutGuiDocument(self, source_path, target_path):
        with zipfile.ZipFile(source_path, "r") as source:
            self.assertIn("Document.xml", source.namelist())
            self.assertIn("GuiDocument.xml", source.namelist())

            with zipfile.ZipFile(target_path, "w") as target:
                for item in source.infolist():
                    if item.filename == "GuiDocument.xml":
                        continue

                    target.writestr(item, source.read(item.filename))

        with zipfile.ZipFile(target_path, "r") as target:
            self.assertIn("Document.xml", target.namelist())
            self.assertNotIn("GuiDocument.xml", target.namelist())

    def testPropertyEditorSelectsQuotedEnum(self):
        obj = self.doc.addObject("App::VarSet", "QuoteTest")
        obj.addProperty("App::PropertyEnumeration", "Size", "Example")
        sizes = ["1/4 in", '3/8"', 'Ø 1/2"', "5/8 in"]
        obj.Size = sizes
        FreeCADGui.Selection.addSelection(obj)

        editor = FreeCADGui.getMainWindow().findChild(QtWidgets.QTreeView, "propertyEditorData")
        self.assertIsNotNone(editor)
        model = editor.model()
        role = QtCore.Qt.ItemDataRole.EditRole

        # Find the initial value independently of the translated property name.
        def sizeIndexes():
            return model.match(
                model.index(0, 1), role, sizes[0], 1, QtCore.Qt.MatchFlag.MatchRecursive
            )

        self.assertTrue(self._processEventsUntil(sizeIndexes))
        index = sizeIndexes()[0]
        for size in sizes[1:]:
            with self.subTest(size=size):
                self.assertTrue(model.setData(index, size, role))
                self.assertEqual(obj.Size, size)

    def testGetTreeRootObject(self):
        # Create objects at the root level
        group1 = self.doc.addObject("App::DocumentObjectGroup", "Group1")
        group2 = self.doc.addObject("App::DocumentObjectGroup", "Group2")
        obj1 = self.doc.addObject("App::FeaturePython", "RootObject1")
        part1 = self.doc.addObject("App::Part", "Part1")

        # Create App::Parts and groups with objects in them
        part1_obj = part1.newObject("App::FeaturePython", "Part1_Object")
        group3 = group2.newObject("App::DocumentObjectGroup", "Group1")
        group1_obj = group3.newObject("App::FeaturePython", "Group1_Object")

        # Fetch the root objects using getTreeRootObjects
        root_objects = FreeCADGui.getDocument("TestDoc").TreeRootObjects

        # Check if the new function returns the correct root objects
        expected_root_objects = [group1, group2, obj1, part1]
        self.assertEqual(set(root_objects), set(expected_root_objects))

    def testIssue30418(self):
        class ViewProvider:
            def __init__(self, vobj):
                vobj.Proxy = self

            def attach(self, vobj):
                self.ViewObject = vobj
                self.Object = vobj.Object

            def setEdit(self, vobj, mode):
                return True

            def unsetEdit(self, vobj, mode):
                obj = vobj.Object
                doc = obj.Document
                doc.removeObject(obj.Name)
                return True

        gui = FreeCADGui.getDocument(self.doc)

        self.doc.openTransaction("Add object")
        obj = self.doc.addObject("App::FeaturePython", "Object")
        ViewProvider(obj.ViewObject)
        self.doc.commitTransaction()
        gui.setEdit(obj, 0)
        self.doc.undo()

        self.assertTrue(True)

    def testIssue33181(self):
        self.doc.addObject("App::FeaturePython", "Object")

        with tempfile.TemporaryDirectory() as temp_dir:
            path = os.path.join(temp_dir, "hidden.FCStd")
            self.doc.saveCopy(path)
            hidden_doc = FreeCAD.openDocument(path, hidden=True, temporary=True)
            try:
                FreeCAD.setActiveDocument(self.doc.Name)
                hidden_doc.restore()

                gui = FreeCADGui.getDocument(hidden_doc.Name)
                self.assertEqual(gui.mdiViewsOfType("Gui::View3DInventor"), [])
                self.assertEqual(FreeCAD.ActiveDocument, self.doc)
            finally:
                FreeCAD.closeDocument(hidden_doc.Name)

    def testViewObjectRequiresMainThread(self):
        obj = self.doc.addObject("App::FeaturePython", "ThreadGuard")

        result = {}

        def access_view_object():
            try:
                _ = obj.ViewObject
            except Exception as exc:  # pragma: no cover - exercised through assertion below
                result["exception"] = exc

        worker = threading.Thread(target=access_view_object)
        worker.start()
        worker.join()

        self.assertIn("exception", result)
        self.assertIsInstance(result["exception"], RuntimeError)
        self.assertIn("main thread", str(result["exception"]).lower())

    def testRefreshFallsBackToSyncForFeaturePython(self):
        params = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Document")
        old_async = params.GetBool("EnableAsyncRecompute", True)

        class RefreshProxy:
            def __init__(self):
                self.executed_thread_id = None

            def execute(self, obj):
                self.executed_thread_id = threading.get_ident()
                time.sleep(0.05)

        proxy = RefreshProxy()
        obj = self.doc.addObject("App::FeaturePython", "PythonFeature")
        obj.Proxy = proxy
        obj.touch()

        try:
            params.SetBool("EnableAsyncRecompute", True)

            start = time.monotonic()
            FreeCADGui.runCommand("Std_Refresh", 0)
            elapsed = time.monotonic() - start
        finally:
            params.SetBool("EnableAsyncRecompute", old_async)

        self.assertEqual(proxy.executed_thread_id, threading.get_ident())
        self.assertGreaterEqual(elapsed, 0.04)

    def testSaveCommandDoesNotUseDeprecatedAPI(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            self.doc.saveAs(os.path.join(temp_dir, "TestDoc.FCStd"))
            self.doc.addObject("App::FeaturePython", "ModifiedObject")

            with warnings.catch_warnings(record=True) as caught_warnings:
                warnings.simplefilter("always", DeprecationWarning)
                FreeCADGui.runCommand("Std_Save", 0)

            deprecations = [
                warning
                for warning in caught_warnings
                if issubclass(warning.category, DeprecationWarning)
            ]
            self.assertEqual(deprecations, [])

    def testRecoverySnapshotIncludesGuiDocument(self):
        self.doc.addObject("App::FeaturePython", "RecoveryGuiObject")

        self.assertTrue(FreeCAD.writeRecoverySnapshotToTransientDir(self.doc))

        self._assertRecoveryArchiveContains()

    def testRestoreWithoutGuiDocumentFitsViewAndRestoresVisibility(self):
        try:
            from pivy import coin  # noqa: F401
        except ImportError as exc:
            raise unittest.SkipTest(f"Coin bindings are unavailable: {exc}") from exc

        try:
            import Part  # noqa: F401
        except ImportError as exc:
            raise unittest.SkipTest(f"Part workbench objects are unavailable: {exc}") from exc

        visible_box = self.doc.addObject("Part::Box", "VisibleBox")
        hidden_cylinder = self.doc.addObject("Part::Cylinder", "HiddenCylinder")

        visible_box.Length = 25
        visible_box.Width = 20
        visible_box.Height = 15
        visible_box.Placement.Base = FreeCAD.Vector(80, 35, 45)
        visible_box.Visibility = True
        visible_box.ViewObject.Visibility = True

        hidden_cylinder.Radius = 5
        hidden_cylinder.Height = 20
        hidden_cylinder.Placement.Base = FreeCAD.Vector(120, 50, 55)
        hidden_cylinder.Visibility = False
        hidden_cylinder.ViewObject.Visibility = False

        self.doc.recompute()

        with tempfile.TemporaryDirectory() as temp_dir:
            source_path = os.path.join(temp_dir, "with_gui_document.FCStd")
            target_path = os.path.join(temp_dir, "without_gui_document.FCStd")

            self.doc.saveAs(source_path)
            self._writeArchiveWithoutGuiDocument(source_path, target_path)

            FreeCAD.closeDocument(self.doc.Name)
            self.doc = None

            restored_doc = FreeCAD.openDocument(target_path)
            self.doc = restored_doc
            try:
                FreeCAD.setActiveDocument(restored_doc.Name)

                view = FreeCADGui.getDocument(restored_doc.Name).ActiveView
                self.assertIsNotNone(view)

                self.assertTrue(restored_doc.VisibleBox.ViewObject.Visibility)
                self.assertFalse(restored_doc.HiddenCylinder.Visibility)
                self.assertFalse(restored_doc.HiddenCylinder.ViewObject.Visibility)

                def cameraIsFitted():
                    position = view.getCameraNode().position.getValue().getValue()
                    return sum(abs(component) for component in position) > 10.0

                self.assertTrue(self._processEventsUntil(cameraIsFitted), view.getCamera())
            finally:
                if self.doc is not None and self.doc.Name in FreeCAD.listDocuments():
                    FreeCAD.closeDocument(self.doc.Name)
                self.doc = None

    def testAutoSaverFlushWritesRecoverySnapshot(self):
        obj = self.doc.addObject("App::FeaturePython", "AutoSaveGuiObject")
        obj.Label = "AutoSaveImmediate"
        self._removeRecoveryArchive()

        self._invokeAutoSaverFlush()

        self._assertRecoveryArchiveContains(expected_label="AutoSaveImmediate")

    def testAutoSaverRetriesWhenDocumentBecomesStable(self):
        obj = self.doc.addObject("App::FeaturePython", "AutoSaveBlockedObject")
        self._removeRecoveryArchive()

        self.doc.openTransaction("AutoSaveBlocked")
        obj.Label = "AutoSaveRetried"
        self._invokeAutoSaverFlush()

        self.assertFalse(os.path.exists(self._recoveryArchive()))

        self.doc.abortTransaction()

        self.assertTrue(self._processEventsUntil(lambda: os.path.exists(self._recoveryArchive())))
        self._assertRecoveryArchiveContains()

    def testAutoSaverStableSignalDoesNotBypassTimeout(self):
        obj = self.doc.addObject("App::FeaturePython", "AutoSaveStableObject")
        self._removeRecoveryArchive()

        self.doc.openTransaction("AutoSaveStable")
        obj.Label = "AutoSaveStillPending"
        self.doc.commitTransaction()

        QtWidgets.QApplication.processEvents(QtCore.QEventLoop.ProcessEventsFlag.AllEvents, 50)
        self.assertFalse(os.path.exists(self._recoveryArchive()))

    def testAutoSaverCoalescesBlockedFlushesToLatestCommittedState(self):
        obj = self.doc.addObject("App::FeaturePython", "AutoSaveChurnObject")
        self._removeRecoveryArchive()

        self.doc.openTransaction("AutoSaveChurn")
        for index in range(8):
            obj.Label = f"AutoSaveBurst{index}"
            self._invokeAutoSaverFlush()

        self.assertFalse(os.path.exists(self._recoveryArchive()))

        self.doc.commitTransaction()

        self.assertTrue(self._processEventsUntil(lambda: os.path.exists(self._recoveryArchive())))
        self._assertRecoveryArchiveContains(expected_label="AutoSaveBurst7")

    def testSaveDispatchesToFocusedMacroEditor(self):
        with tempfile.TemporaryDirectory() as temp_dir:

            self.doc.saveAs(os.path.join(temp_dir, "TestDoc.FCStd"))
            doc_path = self.doc.FileName

            macro_path = os.path.join(temp_dir, "test_macro.FCMacro")
            with open(macro_path, "w", encoding="utf-8") as macro_file:
                macro_file.write("# original\n")

            FreeCADGui.open(macro_path)

            main_window = FreeCADGui.getMainWindow()

            def active_type_id():
                view = main_window.getActiveWindow()
                return view.getTypeId() if view else ""

            self.assertTrue(self._processEventsUntil(lambda: "EditorView" in active_type_id()))

            editor = main_window.getActiveWindow()

            self.assertIn("EditorView", editor.getTypeId())

            text_edits = [
                widget
                for widget in main_window.findChildren(QtWidgets.QPlainTextEdit)
                if widget.toPlainText().startswith("# original")
            ]

            self.assertEqual(len(text_edits), 1)

            text_edit = text_edits[0]

            def closeEditor():
                text_edit.document().setModified(False)
                main_window.removeWindow(editor)
                QtCore.QCoreApplication.sendPostedEvents(None, QtCore.QEvent.Type.DeferredDelete)

            self.addCleanup(closeEditor)

            text_edit.insertPlainText("# modified\n")

            QtWidgets.QApplication.processEvents(
                QtCore.QEventLoop.ProcessEventsFlag.AllEvents,
                50,
            )

            self.assertTrue(editor.supportMessage("Save"))

            gui_doc = FreeCADGui.getDocument(self.doc.Name)

            self.doc.addObject("App::FeaturePython", "ModifiedObject")

            self.assertTrue(gui_doc.Modified)

            doc_mtime_before = os.stat(doc_path).st_mtime_ns

            FreeCADGui.runCommand("Std_Save", 0)

            with open(macro_path, encoding="utf-8") as macro_file:
                macro_contents = macro_file.read()

            self.assertIn("# modified", macro_contents)
            self.assertTrue(gui_doc.Modified)

            doc_mtime_after = os.stat(doc_path).st_mtime_ns

            # Std_Save must reach the focused macro editor, not the active document,
            # the macro is written and the document is left untouched
            self.assertEqual(doc_mtime_after, doc_mtime_before)


class TestGuiOpenFiles(unittest.TestCase):
    """Opening files from macOS Finder: Open With, double-click, Dock drop (QFileOpenEvent)."""

    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp_dir.cleanup)
        self.docs_before = set(FreeCAD.listDocuments())
        self.addCleanup(self._closeNewDocuments)

    def _closeNewDocuments(self):
        for name in self._newDocuments():
            FreeCAD.closeDocument(name)

    def _newDocuments(self):
        return set(FreeCAD.listDocuments()) - self.docs_before

    def _saveEmptyDocument(self, name):
        doc = FreeCAD.newDocument(name)
        path = os.path.join(self.temp_dir.name, name + ".FCStd")
        doc.saveAs(path)
        FreeCAD.closeDocument(doc.Name)
        return path

    def _sendFileOpenEvent(self, path):
        # Sends what macOS sends when a file is opened from Finder: Open With, double-click, Dock
        # drop. Closes every modal dialog the event opens, so that a test fails instead of hanging,
        # and returns them as (class name, message box text) in the order they were opened.
        dialogs = []
        modal_before = QtWidgets.QApplication.activeModalWidget()

        def closeDialog():
            dialog = QtWidgets.QApplication.activeModalWidget()
            if dialog is None or dialog is modal_before:
                return
            text = dialog.text() if isinstance(dialog, QtWidgets.QMessageBox) else ""
            dialogs.append((dialog.metaObject().className(), text))
            dialog.reject()

        timer = QtCore.QTimer()
        timer.timeout.connect(closeDialog)
        timer.start(50)
        try:
            app = QtWidgets.QApplication.instance()
            QtWidgets.QApplication.sendEvent(app, QtGui.QFileOpenEvent(path))
        finally:
            timer.stop()
        return dialogs

    def testFileOpenEventOpensDocument(self):
        path = self._saveEmptyDocument("FinderDocument")
        self.assertEqual(self._sendFileOpenEvent(path), [])
        self.assertEqual(self._newDocuments(), {"FinderDocument"})

    def testFileOpenEventOpensBackupAsDocument(self):
        # a backup has no import type, File > Open opens it as a document
        saved = self._saveEmptyDocument("FinderBackup")
        backup = os.path.join(self.temp_dir.name, "FinderBackup.FCBak")
        os.rename(saved, backup)

        self.assertEqual(self._sendFileOpenEvent(backup), [])
        self.assertEqual(self._newDocuments(), {"FinderBackup"})

    def testFileOpenEventOpensImportableFile(self):
        try:
            import Part
        except ImportError:
            self.skipTest("Part workbench is not available")
        path = os.path.join(self.temp_dir.name, "FinderBox.brep")
        Part.makeBox(1, 2, 3).exportBrep(path)

        self.assertEqual(self._sendFileOpenEvent(path), [])

        new_docs = self._newDocuments()
        self.assertEqual(len(new_docs), 1)
        doc = FreeCAD.getDocument(new_docs.pop())
        shapes = [obj for obj in doc.Objects if obj.isDerivedFrom("Part::Feature")]
        self.assertEqual(len(shapes), 1)
        self.assertAlmostEqual(shapes[0].Shape.Volume, 6.0)

    def testFileOpenEventOpensMacroInEditorWithoutRunningIt(self):
        marker = os.path.join(self.temp_dir.name, "macro_ran")
        path = os.path.join(self.temp_dir.name, "finder_macro.py")
        with open(path, "w", encoding="utf-8") as macro_file:
            macro_file.write(f"open({marker!r}, 'w').close()\n")
        main_window = FreeCADGui.getMainWindow()

        self.assertEqual(self._sendFileOpenEvent(path), [])

        editor = main_window.getActiveWindow()
        self.assertIsNotNone(editor)
        self.assertIn("EditorView", editor.getTypeId())

        def closeEditor():
            main_window.removeWindow(editor)
            QtCore.QCoreApplication.sendPostedEvents(None, QtCore.QEvent.Type.DeferredDelete)

        self.addCleanup(closeEditor)
        self.assertFalse(os.path.exists(marker), "a macro opened from Finder must not be run")

    def testFileOpenEventReportsUnsupportedFile(self):
        path = os.path.join(self.temp_dir.name, "FinderDrawing.notafreecadtype")
        with open(path, "w", encoding="utf-8") as unsupported_file:
            unsupported_file.write("no module imports this\n")

        dialogs = self._sendFileOpenEvent(path)

        # File > Open's message. Not the title: macOS message boxes have none.
        message = QtCore.QCoreApplication.translate(
            "StdCmdOpen", "Loading the file %1 is not supported"
        ).replace("%1", path)
        self.assertEqual(dialogs, [("QMessageBox", message)])
        self.assertEqual(self._newDocuments(), set())

    def testFileOpenEventCancelledModuleChoiceOpensNothing(self):
        # a type that more than one module imports makes FreeCAD ask which one to use
        ext = next(
            (
                ext
                for ext, modules in sorted(FreeCAD.getImportType().items())
                if isinstance(modules, list) and len(set(modules)) > 1
            ),
            None,
        )
        if ext is None:
            self.skipTest("no file type with more than one import module")
        path = os.path.join(self.temp_dir.name, "FinderChoice." + ext)
        open(path, "w", encoding="utf-8").close()

        dialogs = self._sendFileOpenEvent(path)

        self.assertEqual([class_name for class_name, _ in dialogs], ["Gui::SelectModule"])
        self.assertEqual(self._newDocuments(), set())
