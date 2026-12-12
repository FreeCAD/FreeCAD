# SPDX-License-Identifier: LGPL-2.1-or-later

"""Check that importing FreeCAD in a host Python interpreter keeps the caller's globals."""

import os
import re
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

utils = "caller"
module_dir = sys.argv[1]
sys.path.insert(0, module_dir)
if sys.platform == "win32":
    os.add_dll_directory(module_dir)
user_directory = TemporaryDirectory(prefix="FreeCAD-PythonImportKeepsCallerGlobals-")
os.environ["FREECAD_USER_HOME"] = user_directory.name
os.environ["FREECAD_USER_DATA"] = user_directory.name


def load():
    import FreeCAD


if "in_function" in sys.argv:
    load()
else:
    import FreeCAD

missing = [name for name in ("re", "Path", "utils") if name not in globals()]
if missing:
    sys.exit(f"import FreeCAD removed {missing} from the caller")
if re.sub("a", "b", "a") != "b" or Path is not sys.modules["pathlib"].Path or utils != "caller":
    sys.exit("import FreeCAD changed the caller's globals")
if "Transient" in globals() or "_globals_before_init" in globals():
    sys.exit("import FreeCAD left its own helpers behind")
