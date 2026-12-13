#!/usr/bin/python3

# SPDX-License-Identifier: LGPL-2.1-or-later
# ***************************************************************************
# *                                                                         *
# *   Copyright (c) 2010 Werner Mayer <wmayer@users.sourceforge.net>        *
# *   Copyright (c) 2025 The FreeCAD project association AISBL              *
# *                                                                         *
# *   This file is part of FreeCAD.                                         *
# *                                                                         *
# *   FreeCAD is free software: you can redistribute it and/or modify it    *
# *   under the terms of the GNU Lesser General Public License as           *
# *   published by the Free Software Foundation, either version 2.1 of the  *
# *   License, or (at your option) any later version.                       *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful, but        *
# *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
# *   Lesser General Public License for more details.                       *
# *                                                                         *
# *   You should have received a copy of the GNU Lesser General Public      *
# *   License along with FreeCAD. If not, see                               *
# *   <https://www.gnu.org/licenses/>.                                      *
# *                                                                         *
# ***************************************************************************

Usage = """updatets - update all .ts files found in the source directories

Usage:
   updatets

Authors:
  (c) 2010 Werner Mayer
  (c) 2019-2025 FreeCAD Volunteers
  Licence: LGPL-2.0-or-later

Version: 2025.8.15
"""

import os, sys
import subprocess
import re
import pathlib
import shutil

directories = [
    {"tsname": "App", "workingdir": "./src/App", "tsdir": "Resources/translations"},
    {"tsname": "Base", "workingdir": "./src/Base", "tsdir": "Resources/translations"},
    {"tsname": "FreeCAD", "workingdir": "./src/Gui", "tsdir": "Language"},
    {
        "tsname": "Arch",
        "workingdir": "./src/Mod/BIM/",
        "tsdir": "Resources/translations",
    },
    {
        "tsname": "Assembly",
        "workingdir": "./src/Mod/Assembly/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Draft",
        "workingdir": "./src/Mod/Draft/",
        "tsdir": "Resources/translations",
    },
    {
        "tsname": "Fem",
        "workingdir": "./src/Mod/Fem/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Inspection",
        "workingdir": "./src/Mod/Inspection/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Material",
        "workingdir": "./src/Mod/Material/Gui",
        "tsdir": "Resources/translations",
    },
    {
        "tsname": "Measure",
        "workingdir": "./src/Mod/Measure/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Mesh",
        "workingdir": "./src/Mod/Mesh/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "MeshPart",
        "workingdir": "./src/Mod/MeshPart/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "OpenSCAD",
        "workingdir": "./src/Mod/OpenSCAD/",
        "tsdir": "Resources/translations",
    },
    {
        "tsname": "PartDesign",
        "workingdir": "./src/Mod/PartDesign/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Part",
        "workingdir": "./src/Mod/Part/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "CAM",
        "workingdir": "./src/Mod/CAM/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Points",
        "workingdir": "./src/Mod/Points/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "ReverseEngineering",
        "workingdir": "./src/Mod/ReverseEngineering/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Robot",
        "workingdir": "./src/Mod/Robot/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Sketcher",
        "workingdir": "./src/Mod/Sketcher/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Spreadsheet",
        "workingdir": "./src/Mod/Spreadsheet/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "StartPage",
        "workingdir": "./src/Mod/Start/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Surface",
        "workingdir": "./src/Mod/Surface/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "TechDraw",
        "workingdir": "./src/Mod/TechDraw/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Test",
        "workingdir": "./src/Mod/Test/",
        "tsdir": "Gui/Resources/translations",
    },
    {
        "tsname": "Tux",
        "workingdir": "./src/Mod/Tux/",
        "tsdir": "Resources/translations",
    },
    {
        "tsname": "Help",
        "workingdir": "./src/Mod/Help/",
        "tsdir": "Resources/translations",
    },
]

LUPDATE = ""
LCONVERT = ""

failure_log = {}


def find_tools():

    print(Usage + "\nFirst, let's find all necessary tools on your system")
    global LUPDATE, LCONVERT

    LUPDATE = shutil.which("lupdate6") or shutil.which("lupdate")
    if not LUPDATE:
        raise RuntimeError("Cannot find lupdate6 or lupdate")
    p = subprocess.run([LUPDATE, "-version"], check=True, stdout=subprocess.PIPE)
    lupdate_version = p.stdout.decode()
    result = re.search(r"\b(\d+)\.(\d+)\.(\d+)", lupdate_version)
    if not result:
        raise RuntimeError(f"Failed to parse version from {lupdate_version}")
    if int(result.group(1)) != 6:
        raise RuntimeError(f"Unsupported lupdate version {result.group(0)}: Qt 6 is required")
    print(f"Found Qt {result.group(0)}")

    LCONVERT = shutil.which("lconvert6") or shutil.which("lconvert")
    if not LCONVERT:
        raise RuntimeError("Cannot find lconvert6 or lconvert")
    subprocess.run([LCONVERT, "-h"], check=True, stdout=subprocess.DEVNULL)
    print(
        "\nAll Qt tools have been found!\n",
        "\t" + LUPDATE + "\n",
        "\t" + LCONVERT + "\n",
    )
    print("==============================================\n")


def update_translation(entry):

    global LUPDATE, LCONVERT
    cur = os.getcwd()
    os.chdir(entry["workingdir"])
    tsBasename = os.path.join(entry["tsdir"], entry["tsname"])

    # Qt 6 lupdate handles all supported source languages directly.
    # For Windows compatibility, do most of the work in Python:
    extensions = [
        "java",
        "jui",
        "ui",
        "c",
        "c++",
        "cc",
        "cpp",
        "cxx",
        "ch",
        "h",
        "h++",
        "hh",
        "hpp",
        "hxx",
        "js",
        "qs",
        "qml",
        "qrc",
        "py",
    ]
    starting_root = os.getcwd()
    with open("files_to_translate.txt", "w", encoding="utf-8") as file_list:
        for root, dirs, files in os.walk(starting_root):
            for f in files:
                if pathlib.Path(f).suffix[1:] in extensions:
                    file_list.write(os.path.join(root, f) + "\n")

    try:
        p = subprocess.run(
            [
                LUPDATE,
                "@files_to_translate.txt",
                "-I",
                "./",
                "-recursive",
                "-no-sort",
                "-ts",
                f"{tsBasename}.ts",
            ],
            capture_output=True,
            timeout=10,
            encoding="utf-8",
        )
        p.check_returncode()
        if not p.stdout:
            raise RuntimeError(p.stderr if p.stderr else "No output from lupdate")
    except subprocess.TimeoutExpired:
        failure_log[entry["tsname"]] = "Subprocess timeout"
        os.chdir(cur)
        return
    except Exception as e:
        failure_log[entry["tsname"]] = str(e)
        diagnose_qt6_failure(entry)
        os.chdir(cur)
        return

    with open(f"{cur}/tsupdate_stdout.log", "a", encoding="utf-8") as f:
        f.write(p.stdout)
        print(p.stdout, flush=True)

    with open(f"{cur}/tsupdate_stderr.log", "a", encoding="utf-8") as f:
        f.write(p.stderr)

    # Strip out obsolete strings, and make sure there are no translations in the main *.ts file
    subprocess.run(
        [
            LCONVERT,
            "-drop-translations",
            "-i",
            f"{tsBasename}.ts",
            "-o",
            f"{tsBasename}.ts",
        ]
    )

    os.chdir(cur)


def diagnose_qt6_failure(entry):

    global LUPDATE

    extensions = [
        "java",
        "jui",
        "ui",
        "c",
        "c++",
        "cc",
        "cpp",
        "cxx",
        "ch",
        "h",
        "h++",
        "hh",
        "hpp",
        "hxx",
        "js",
        "qs",
        "qml",
        "qrc",
        "py",
    ]
    file_to_check = []
    starting_root = os.getcwd()
    print(f"Starting scan for failing files in {starting_root}...")
    for root, dirs, files in os.walk(starting_root):
        for f in files:
            if pathlib.Path(f).suffix[1:] in extensions:
                file_to_check.append(os.path.join(root, f))

    for file in file_to_check:
        try:
            print(f"Checking {file}...", flush=True)
            p = subprocess.run(
                [
                    LUPDATE,
                    file,
                    "-I",
                    "./",
                    "-recursive",
                    "-no-sort",
                    "-ts",
                    f"{file}_check_for_failures.ts",
                ],
                capture_output=True,
                timeout=5,
                encoding="utf-8",
            )
            p.check_returncode()
            if not p.stdout:
                raise RuntimeError(
                    p.stderr if p.stderr else f"No output from lupdate for file {file}"
                )
        except subprocess.TimeoutExpired:
            print(f"  ERROR: lupdate locked up processing {file}")
        except Exception as e:
            print(f"  ERROR processing {file}: {str(e)}")
        pathlib.Path(f"{file}_check_for_failures.ts").unlink(missing_ok=True)


def main(mod=None):

    find_tools()
    path = os.path.realpath(__file__)
    path = os.path.dirname(path)
    os.chdir(path)
    os.chdir("..")
    os.chdir("..")
    print("\n\n\n BEGINNING TRANSLATION EXTRACTION \n\n")
    if mod:
        for i in directories:
            if i["tsname"] == mod:
                print("WARNING - Updating", mod, "ONLY")
                update_translation(i)
                break
    else:
        for i in directories:
            update_translation(i)

    if failure_log:
        for mod, reason in failure_log.items():
            print(f"ERROR: Failed to update {mod}: {reason}")
        print("Other extracted mods (if any) were updated successfully.")
        print("stderr output from lupdate can be found in tsupdate_stderr.log")
        print("stdout output from lupdate can be found in tsupdate_stdout.log")
        raise SystemExit(1)
    else:
        print("SUCCESS: All translations updated successfully")

    print(
        "\nIf updatets.py was run successfully, the next step is to run ./src/Tools/updatecrowdin.py"
    )


if __name__ == "__main__":
    if len(sys.argv[1:]) > 0:
        main(sys.argv[1])
    else:
        main()
