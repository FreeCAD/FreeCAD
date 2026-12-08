# SPDX-License-Identifier: LGPL-2.1-or-later

import os
import tempfile
import unittest
from unittest import mock

import FreeCAD

from ..app import support_utils


class TestParse_Diff(unittest.TestCase):
    def test_ignore_triple_minuses(self) -> None:
        diff_lines = """---
---
---""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Triple minuses should be ignored {bad_lines = }")

    def test_ignore_single_character(self) -> None:
        diff_lines = """@
@
?
*""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Single characters are not ignored {bad_lines = }")

    def test_not_ignore_single_word(self) -> None:
        diff_lines = """---
+++
@@ @@
-12,
+11""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertTrue(bad_lines, f"Single words are ignored {bad_lines = }")

    def test_ignore_double_at_sign(self) -> None:
        diff_lines = """@@
@@
@@""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Double '@' signs are not ignored {bad_lines = }")

    def test_good_float_rounding(self) -> None:
        diff_lines = """---
+++
@@ -11717 +11717 @@
-2505,2,-9.5670268990152E-01
+2505,2,-9.5670268990153E-01
@@ -12539 +12539 @@
-3327,2,-2.2462134450621E+00
+3327,2,-2.2462134450620E+00""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Good rounding failed {bad_lines = }")

    def test_ignore_bad_formatting(self) -> None:
        diff_lines = """---
+++
@@ @@
-2, 3, 4, 5, 6
+2,3,4,5,6""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Formatting is not checked {bad_lines = }")

    def test_good_rounding_consecutive_changes(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505,2,-9.5670268990152E-01
+2505,2,-9.5670268990153E-01
-3327,2,-2.2462134450621E+00
+3327,2,-2.2462134450620E+00""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Good consecutive rounding changes failed {bad_lines = }")

    def test_good_rounding_space_split(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505 2 -9.5670268990152E-01
+2505 2 -9.5670268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(
            bad_lines,
            f"Good consecutive rounding changes split by space failed {bad_lines = }",
        )

    def test_bad_rounding_space_split(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505 2 -9.5670268990152E-01
+2505 2 -9.5680268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertTrue(bad_lines, f"Bad rounding split by space shouldn't pass {bad_lines = }")

    def test_good_rounding_space_with_extra_word(self) -> None:
        diff_lines = """---
+++
@@ @@
-EXTRA 2505 2 -9.5670268990152E-01
+EXTRA 2505 2 -9.5670268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertFalse(bad_lines, f"Good rounding with extra word failed {bad_lines = }")

    def test_good_and_bad_rounding(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505, 2, -9.5670268990152E-01
+2505, 2, -9.5670268990153E-01
@@ @@
-2505, 2, -9.5670268990152E-01
+2505, 2, -9.5680268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertTrue(bad_lines, f"Bad rounding split by space shouldn't pass {bad_lines = }")
        self.assertTrue(
            sum(line.startswith("@@") for line in bad_lines) == 1,
            f"Exactly one double '@' lines should be present {bad_lines = }",
        )

    def test_good_and_bad_rounding_consecutive(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505, 2, -9.5670268990152E-01
+2505, 2, -9.5670268990153E-01
-2505, 2, -9.5670268990152E-01
+2505, 2, -9.5680268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertTrue(bad_lines, f"Bad rounding shouldn't pass {bad_lines = }")
        self.assertTrue(
            len(bad_lines) == 3,
            f"Number of bad_lines should be exactly three {bad_lines = }",
        )
        self.assertTrue(
            sum(line.startswith("@@") for line in bad_lines) == 1,
            f"Exactly one double '@' lines should be present {bad_lines = }",
        )

    def test_bad_and_bad_rounding(self) -> None:
        diff_lines = """---
+++
@@ @@
-2505, 2, -9.5670268990152E-01
+2505, 2. -9.5671268990153E-01
@@ @@
-2505, 2, -9.5670268990152E-01
+2505, 2, -9.5680268990153E-01""".splitlines()
        bad_lines = support_utils.parse_diff(diff_lines=iter(diff_lines))
        self.assertTrue(bad_lines, f"Bad rounding split by space shouldn't pass {bad_lines = }")
        self.assertTrue(
            sum(line.startswith("@@") for line in bad_lines) == 2,
            f"Exactly two double '@' lines should be present {bad_lines = }",
        )


class TestTmpDirCleanup(unittest.TestCase):
    def setUp(self) -> None:
        self._param_grp = FreeCAD.ParamGet(support_utils.TEST_PARAM_PATH)
        self._had_keep_temp = support_utils.KEEP_TEMP_FILES_PARAM in self._param_grp.GetBools()
        self._prev_keep_temp = self._param_grp.GetBool(support_utils.KEEP_TEMP_FILES_PARAM, False)
        self._param_grp.SetBool(support_utils.KEEP_TEMP_FILES_PARAM, False)

    def tearDown(self) -> None:
        if self._had_keep_temp:
            self._param_grp.SetBool(support_utils.KEEP_TEMP_FILES_PARAM, self._prev_keep_temp)
        else:
            self._param_grp.RemBool(support_utils.KEEP_TEMP_FILES_PARAM)

    def test_create_tmp_dir_cleaned_up_on_success(self) -> None:
        with tempfile.TemporaryDirectory() as isolated_tmp:
            created = []

            class DummyTest(unittest.TestCase):
                def runTest(self):
                    tmp_dir = support_utils.create_fem_test_tmp_dir(self, "passing_case")
                    created.append(tmp_dir)
                    with open(os.path.join(tmp_dir, "output.txt"), "w") as handle:
                        handle.write("ok")

            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                result = unittest.TestResult()
                DummyTest().run(result)

            self.assertTrue(result.wasSuccessful())
            self.assertEqual(len(created), 1)
            self.assertFalse(os.path.exists(created[0]))
            self.assertFalse(os.path.exists(os.path.join(isolated_tmp, "FEM_unittests")))

    def test_create_tmp_dir_cleaned_up_on_failure(self) -> None:
        with tempfile.TemporaryDirectory() as isolated_tmp:
            created = []

            class FailingTest(unittest.TestCase):
                def runTest(self):
                    tmp_dir = support_utils.create_fem_test_tmp_dir(self, "failing_case")
                    created.append(tmp_dir)
                    with open(os.path.join(tmp_dir, "output.txt"), "w") as handle:
                        handle.write("fail")
                    self.fail("intentional failure")

            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                result = unittest.TestResult()
                FailingTest().run(result)

            self.assertEqual(len(result.failures), 1)
            self.assertEqual(len(created), 1)
            self.assertFalse(os.path.exists(created[0]))
            self.assertFalse(os.path.exists(os.path.join(isolated_tmp, "FEM_unittests")))

    def test_remove_tmp_dir_preserves_non_empty_parent(self) -> None:
        with tempfile.TemporaryDirectory() as isolated_tmp:
            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                first = support_utils.get_fem_test_tmp_dir("first")
                second = support_utils.get_fem_test_tmp_dir("second")
                parent = os.path.join(isolated_tmp, "FEM_unittests")

                support_utils.remove_fem_test_tmp_dir(first)
                self.assertFalse(os.path.exists(first))
                self.assertTrue(os.path.exists(second))
                self.assertTrue(os.path.exists(parent))

                support_utils.remove_fem_test_tmp_dir(second)
                self.assertFalse(os.path.exists(second))
                self.assertFalse(os.path.exists(parent))

    def test_cleanup_document_temp_working_dirs(self) -> None:
        with (
            tempfile.TemporaryDirectory() as isolated_tmp,
            tempfile.TemporaryDirectory() as outside_dir,
        ):
            temp_work_dir = tempfile.mkdtemp(prefix="fem_", dir=isolated_tmp)

            class FakeObj:
                def __init__(self, working_dir: str) -> None:
                    self.WorkingDirectory = working_dir

            class FakeDoc:
                def __init__(self, objs) -> None:
                    self.Objects = objs

            doc = FakeDoc([FakeObj(temp_work_dir), FakeObj(outside_dir), object()])

            class DummyTest(unittest.TestCase):
                def runTest(self):
                    support_utils.cleanup_document_temp_working_dirs(self, doc)

            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                result = unittest.TestResult()
                DummyTest().run(result)

            self.assertTrue(result.wasSuccessful())
            self.assertFalse(os.path.exists(temp_work_dir))
            self.assertTrue(os.path.exists(outside_dir))

    def test_keep_temp_files_preserves_created_tmp_dir(self) -> None:
        self._param_grp.SetBool(support_utils.KEEP_TEMP_FILES_PARAM, True)
        with tempfile.TemporaryDirectory() as isolated_tmp:
            created = []

            class DummyTest(unittest.TestCase):
                def runTest(self):
                    tmp_dir = support_utils.create_fem_test_tmp_dir(self, "kept_case")
                    created.append(tmp_dir)
                    with open(os.path.join(tmp_dir, "output.txt"), "w") as handle:
                        handle.write("keep")

            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                result = unittest.TestResult()
                DummyTest().run(result)

            self.assertTrue(result.wasSuccessful())
            self.assertEqual(len(created), 1)
            self.assertTrue(os.path.exists(created[0]))
            self.assertTrue(os.path.exists(os.path.join(created[0], "output.txt")))

    def test_keep_temp_files_preserves_document_temp_working_dirs(self) -> None:
        self._param_grp.SetBool(support_utils.KEEP_TEMP_FILES_PARAM, True)
        with tempfile.TemporaryDirectory() as isolated_tmp:
            temp_work_dir = tempfile.mkdtemp(prefix="fem_", dir=isolated_tmp)

            class FakeObj:
                def __init__(self, working_dir: str) -> None:
                    self.WorkingDirectory = working_dir

            class FakeDoc:
                def __init__(self, objs) -> None:
                    self.Objects = objs

            doc = FakeDoc([FakeObj(temp_work_dir)])

            class DummyTest(unittest.TestCase):
                def runTest(self):
                    support_utils.cleanup_document_temp_working_dirs(self, doc)

            with mock.patch("tempfile.gettempdir", return_value=isolated_tmp):
                result = unittest.TestResult()
                DummyTest().run(result)

            self.assertTrue(result.wasSuccessful())
            self.assertTrue(os.path.exists(temp_work_dir))
