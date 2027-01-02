# SPDX-License-Identifier: LGPL-2.1-or-later

from Metadata import export, forward_declarations
from PyObjectBase import PyObjectBase
from typing import Final

@export(
    PythonName="FreeCAD.CrashModule",
    Twin="ParsedModule",
    TwinPointer="ParsedModule",
    Include="Base/CrashReporter/Reader.h",
    Constructor=False,
    Delete=True,
)
@forward_declarations("""
    namespace Base {
        using ParsedModule = CrashReporter::ParsedModule;
    }""")
class CrashModule(PyObjectBase):
    """
    An executable or shared library that appears in the stack of a crash report.
    """

    name: Final[str] = ""
    """The file name of the module, without its path."""

    load_address: Final[int] = 0
    """The address of the start of the module in the process that crashed."""

    size: Final[int] = 0
    """The size of the module in memory, in bytes."""

    debug_id: Final[str | None] = None
    """
    The unique ID that links this build of the module to its debug symbols, in lowercase hexadecimal.
    On Windows this is the PDB GUID and age, on Linux the GNU build ID, and on macOS the Mach-O UUID.
    """

    code_id: Final[str | None] = None
    """On Windows, the timestamp and size that identify the module on a symbol server."""
