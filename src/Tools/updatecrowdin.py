#!/usr/bin/env python3

# SPDX-License-Identifier: LGPL-2.1-or-later
# ***************************************************************************
# *                                                                         *
# *   Copyright (c) 2015 Yorik van Havre <yorik@uncreated.net>              *
# *   Copyright (c) 2021 Benjamin Nauck <benjamin@nauck.se>                 *
# *   Copyright (c) 2021 Mattias Pierre <github@mattiaspierre.com>          *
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

"""
This utility offers several commands to interact with the FreeCAD project on
crowdin. For it to work, you need a ~/.crowdin-freecad-token file in your
user's folder, that contains the API access token that gives access to the
crowdin FreeCAD project. The API token can also be specified in the
CROWDIN_TOKEN environment variable.

The CROWDIN_PROJECT_ID environment variable can be used to use this script
in other projects.

Usage:

    updatecrowdin.py <command> [<arguments>]

Available commands:

    gather:              update all ts files found in the source code
                         (runs updatets.py)
    status:              prints a status of the translations
    update / upload:     uploads Qt and Windows installer source strings to Crowdin
    build:               builds a new downloadable package on crowdin with all
                         translated strings
    build-status:        shows the status of the current builds available on
                         crowdin
    download [build_id]: downloads build specified by 'build_id' or latest if
                         build_id is left blank
    apply / install:     applies downloaded Qt and approved Windows installer translations

Example:

    ./updatecrowdin.py update

Setting the project name adhoc:

    CROWDIN_PROJECT_ID=some_project ./updatecrowdin.py update
"""

# See crowdin API docs at https://crowdin.com/page/api

import concurrent.futures
import glob
import json
import os
import sys
import subprocess
import tempfile
import zipfile
import re
from collections import Counter, namedtuple
from collections.abc import Callable
from functools import lru_cache
from os.path import basename, splitext
from pathlib import Path
from urllib.parse import quote_plus
from urllib.request import Request
from urllib.request import urlopen
from urllib.request import urlretrieve
from xml.etree import ElementTree as ET

from PySide6 import QtCore

TsFile = namedtuple("TsFile", ["filename", "src_path"])

LEGACY_NAMING_MAP = {"Draft.ts": "draft.ts"}

# Map Crowdin language codes to standard ISO 639-1 codes for filenames.
# Crowdin uses "sv-SE" for Swedish but per ISO 639-1, "sv" is the correct
# generic code (covers sv-SE, sv-FI, sv-AX).
# See: https://github.com/FreeCAD/FreeCAD-translations/issues/359
LANGUAGE_CODE_MAP = {
    "sv-SE": "sv",
}

# Locations that require QM file generation (predominantly Python workbenches)
GENERATE_QM = {
    "AddonManager",
    "Arch",
    "Cloud",
    "Draft",
    "Inspection",
    "OpenSCAD",
    "Tux",
    "Help",
}

# locations list contains Module name, relative path to translation folder and relative path to qrc file

locations = [
    ["App", "../App/Resources/translations", "../App/Resources/App.qrc"],
    ["Arch", "../Mod/BIM/Resources/translations", "../Mod/BIM/Resources/Arch.qrc"],
    ["App", "../App/Resources/translations", "../App/Resources/App.qrc"],
    ["Arch", "../Mod/BIM/Resources/translations", "../Mod/BIM/Resources/Arch.qrc"],
    [
        "Assembly",
        "../Mod/Assembly/Gui/Resources/translations",
        "../Mod/Assembly/Gui/Resources/Assembly.qrc",
    ],
    [
        "draft",
        "../Mod/Draft/Resources/translations",
        "../Mod/Draft/Resources/Draft.qrc",
    ],
    ["Base", "../Base/Resources/translations", "../Base/Resources/Base.qrc"],
    [
        "Fem",
        "../Mod/Fem/Gui/Resources/translations",
        "../Mod/Fem/Gui/Resources/Fem.qrc",
    ],
    ["FreeCAD", "../Gui/Language", "../Gui/Language/translation.qrc"],
    ["Help", "../Mod/Help/Resources/translations", "../Mod/Help/Resources/Help.qrc"],
    [
        "Inspection",
        "../Mod/Inspection/Gui/Resources/translations",
        "../Mod/Inspection/Gui/Resources/Inspection.qrc",
    ],
    [
        "Material",
        "../Mod/Material/Gui/Resources/translations",
        "../Mod/Material/Gui/Resources/Material.qrc",
    ],
    [
        "Measure",
        "../Mod/Measure/Gui/Resources/translations",
        "../Mod/Measure/Gui/Resources/Measure.qrc",
    ],
    [
        "Mesh",
        "../Mod/Mesh/Gui/Resources/translations",
        "../Mod/Mesh/Gui/Resources/Mesh.qrc",
    ],
    [
        "MeshPart",
        "../Mod/MeshPart/Gui/Resources/translations",
        "../Mod/MeshPart/Gui/Resources/MeshPart.qrc",
    ],
    [
        "OpenSCAD",
        "../Mod/OpenSCAD/Resources/translations",
        "../Mod/OpenSCAD/Resources/OpenSCAD.qrc",
    ],
    [
        "Part",
        "../Mod/Part/Gui/Resources/translations",
        "../Mod/Part/Gui/Resources/Part.qrc",
    ],
    [
        "PartDesign",
        "../Mod/PartDesign/Gui/Resources/translations",
        "../Mod/PartDesign/Gui/Resources/PartDesign.qrc",
    ],
    [
        "CAM",
        "../Mod/CAM/Gui/Resources/translations",
        "../Mod/CAM/Gui/Resources/CAM.qrc",
    ],
    [
        "Points",
        "../Mod/Points/Gui/Resources/translations",
        "../Mod/Points/Gui/Resources/Points.qrc",
    ],
    [
        "ReverseEngineering",
        "../Mod/ReverseEngineering/Gui/Resources/translations",
        "../Mod/ReverseEngineering/Gui/Resources/ReverseEngineering.qrc",
    ],
    [
        "Robot",
        "../Mod/Robot/Gui/Resources/translations",
        "../Mod/Robot/Gui/Resources/Robot.qrc",
    ],
    [
        "Sketcher",
        "../Mod/Sketcher/Gui/Resources/translations",
        "../Mod/Sketcher/Gui/Resources/Sketcher.qrc",
    ],
    [
        "Spreadsheet",
        "../Mod/Spreadsheet/Gui/Resources/translations",
        "../Mod/Spreadsheet/Gui/Resources/Spreadsheet.qrc",
    ],
    [
        "StartPage",
        "../Mod/Start/Gui/Resources/translations",
        "../Mod/Start/Gui/Resources/Start.qrc",
    ],
    [
        "Surface",
        "../Mod/Surface/Gui/Resources/translations",
        "../Mod/Surface/Gui/Resources/Surface.qrc",
    ],
    [
        "Test",
        "../Mod/Test/Gui/Resources/translations",
        "../Mod/Test/Gui/Resources/Test.qrc",
    ],
    [
        "TechDraw",
        "../Mod/TechDraw/Gui/Resources/translations",
        "../Mod/TechDraw/Gui/Resources/TechDraw.qrc",
    ],
    ["Tux", "../Mod/Tux/Resources/translations", "../Mod/Tux/Resources/Tux.qrc"],
]

THRESHOLD = 25  # how many % must be translated for the translation to be included in FreeCAD


class CrowdinUpdater:

    BASE_URL = "https://api.crowdin.com/api/v2"

    def __init__(self, token, project_identifier, multithread=True):
        self.token = token
        self.project_identifier = project_identifier
        self.multithread = multithread

    @lru_cache()
    def _get_project_id(self):
        url = f"{self.BASE_URL}/projects/"
        response = self._make_api_req(url)

        for project in [p["data"] for p in response]:
            if project["identifier"] == project_identifier:
                return project["id"]

        raise Exception("No project identifier found!")

    def _make_project_api_req(self, project_path, *args, **kwargs):
        url = f"{self.BASE_URL}/projects/{self._get_project_id()}{project_path}"
        return self._make_api_req(url=url, *args, **kwargs)

    def _make_api_req(self, url, extra_headers={}, method="GET", data=None):
        headers = {"Authorization": "Bearer " + load_token(), **extra_headers}

        if type(data) is dict:
            headers["Content-Type"] = "application/json"
            data = json.dumps(data).encode("utf-8")

        request = Request(url, headers=headers, method=method, data=data)
        with urlopen(request) as response:
            if response.status == 204:
                return None
            return json.load(response)["data"]

    def _get_files_info(self):
        files = self._make_project_api_req("/files?limit=250")
        return {f["data"]["path"].strip("/"): f["data"]["id"] for f in files}

    def _add_storage(self, filename, fp):
        response = self._make_api_req(
            f"{self.BASE_URL}/storages",
            data=fp,
            method="POST",
            extra_headers={
                "Crowdin-API-FileName": filename,
                "Content-Type": "application/octet-stream",
            },
        )
        return response["id"]

    def _upload_file(self, name, content, file_id, update_option):
        storage_id = self._add_storage(name, content)
        if file_id is None:
            created = self._make_project_api_req(
                "/files", method="POST", data={"storageId": storage_id, "name": name}
            )
            print(f"{name} uploaded")
            return created["id"]

        self._make_project_api_req(
            f"/files/{file_id}",
            method="PUT",
            data={"storageId": storage_id, "updateOption": update_option},
        )
        print(f"{name} updated")
        return file_id

    def _update_file(self, ts_file, files_info):
        name = quote_plus(ts_file.filename)
        with open(ts_file.src_path, "rb") as fp:
            self._upload_file(name, fp, files_info.get(name), "keep_translations_and_approvals")

    def put_catalog(self, name, strings):
        file_id = self._get_files_info().get(name)
        payload = json.dumps(strings, ensure_ascii=False, indent=2) + "\n"
        # Keep suggestions, but require fresh approval when English changes.
        return self._upload_file(name, payload.encode("utf-8"), file_id, "keep_translations")

    def get_catalog(self, name):
        file_id = self._get_files_info().get(name)
        if file_id is None:
            return None, None

        source = self._make_project_api_req(f"/files/{file_id}/download")
        with urlopen(source["url"], timeout=60) as response:
            return file_id, json.load(response)

    def export_catalog(self, file_id, language_id):
        result = self._make_project_api_req(
            "/translations/exports",
            method="POST",
            data={
                "fileIds": [file_id],
                "targetLanguageId": language_id,
                "skipUntranslatedStrings": True,
                "exportApprovedOnly": True,
            },
        )
        if result is None:
            return {}

        with urlopen(result["url"], timeout=60) as response:
            return json.load(response)

    def status(self):
        response = self._make_project_api_req("/languages/progress?limit=100")
        return [item["data"] for item in response]

    def download(self, build_id):
        filename = f"{self.project_identifier}.zip"
        response = self._make_project_api_req(f"/translations/builds/{build_id}/download")
        urlretrieve(response["url"], filename)
        print("download of " + filename + " complete")

    def build(self):
        self._make_project_api_req("/translations/builds", data={}, method="POST")

    def build_status(self):
        response = self._make_project_api_req("/translations/builds")
        return [item["data"] for item in response]

    def update(self, ts_files):
        files_info = self._get_files_info()
        futures = []

        with concurrent.futures.ThreadPoolExecutor(max_workers=8) as executor:
            for ts_file in ts_files:
                if self.multithread:
                    futures.append(executor.submit(self._update_file, ts_file, files_info))
                else:
                    self._update_file(ts_file, files_info)

        # This blocks until all futures are complete and will also throw any exception
        for future in futures:
            print(f"{future.result()} done.")
            future.result()


def load_token():
    # try to read token from ~/.crowdin-freecad-token
    config_file = os.path.join(os.path.expanduser("~"), ".crowdin-freecad-token")
    if os.path.exists(config_file):
        with open(config_file, "r") as file:
            token = file.read().strip()
            if token:
                return token
    # if file doesn't exist, read from CROWDIN_TOKEN
    return os.environ.get("CROWDIN_TOKEN")


_INSTALLER_LANG = Path(__file__).resolve().parents[2] / "package" / "WindowsInstaller" / "lang"
_INSTALLER_CATALOG = "WindowsInstaller.json"
_INSTALLER_LOCALES = {
    "arabic": "ar",
    "basque": "eu",
    "catalan": "ca",
    "czech": "cs",
    "danish": "da",
    "dutch": "nl",
    "french": "fr",
    "galician": "gl",
    "german": "de",
    "hungarian": "hu",
    "indonesian": "id",
    "italian": "it",
    "japanese": "ja",
    "norwegian": "no",
    "polish": "pl",
    "portuguese": "pt-PT",
    "portugueseBR": "pt-BR",
    "romanian": "ro",
    "russian": "ru",
    "slovak": "sk",
    "spanish": "es-ES",
    "swedish": "sv-SE",
    "turkish": "tr",
    "ukrainian": "uk",
}
_NSIS_ENTRY = re.compile(r"^\$\{LangFileString\}[ \t]+(\w+)[ \t]+((?:[^\n]*\\\n)*[^\n]*)\n?", re.M)
_NSIS_VAR = re.compile(r"\$(?:\{\w+\}|\(\^?\w+\)|[A-Za-z_]\w*|[0-9])", re.ASCII)
_NSIS_ESCAPES = {r"$\r": "\r", r"$\n": "\n", r"$\t": "\t", "$$": "$"}
_NSIS_ESCAPES.update({"$\\" + char: char for char in "\"'`"})
_NSIS_ESCAPE = re.compile("|".join(re.escape(key) for key in _NSIS_ESCAPES))


def _nsis_text(value):
    value = re.sub(r"\\\n[ \t]*", "", value)
    if value[0] not in "\"'`" or value[-1] != value[0]:
        raise ValueError(f"Not an NSIS string: {value}")
    text = _NSIS_ESCAPE.sub(lambda match: _NSIS_ESCAPES[match[0]], value[1:-1])
    return text.replace("\r\n", "\n")


def _quote_nsis(text):
    # Preserve only the substitutions validated against the source string.
    parts = []
    start = 0
    for match in _NSIS_VAR.finditer(text):
        parts.append(_escape_nsis(text[start : match.start()]))
        parts.append(match[0])
        start = match.end()
    parts.append(_escape_nsis(text[start:]))
    return '"' + "".join(parts) + '"'


def _escape_nsis(text):
    return (
        text.replace("$", "$$").replace('"', r"$\"").replace("\n", r"$\r$\n").replace("\t", r"$\t")
    )


def _merge_installer(path, source, translations):
    updates = {}
    for key, english in source.items():
        text = translations.get(key, "")
        if text == "" or text == english:
            continue
        if Counter(_NSIS_VAR.findall(text)) != Counter(_NSIS_VAR.findall(english)):
            print(
                f"Warning: Skipping {path.name}:{key}: NSIS placeholders do not match English",
                file=sys.stderr,
            )
            continue
        updates[key] = text

    def replace(match):
        key = match[1]
        if key not in source:
            return ""

        text = updates.pop(key, None)
        if text is None:
            return match[0]
        return f"${{LangFileString}} {key} {_quote_nsis(text)}\n"

    old = path.read_text(encoding="utf-8-sig")
    content = _NSIS_ENTRY.sub(replace, old)
    if updates:
        entries = [
            f"${{LangFileString}} {key} {_quote_nsis(text)}" for key, text in updates.items()
        ]
        content = content.rstrip("\n") + "\n\n" + "\n".join(entries) + "\n"
    if content != old:
        path.write_text(content, encoding="utf-8", newline="\n")


def _installer_source(lang):
    english = (lang / "english.nsh").read_text(encoding="utf-8-sig")
    return {key: _nsis_text(value) for key, value in _NSIS_ENTRY.findall(english)}


def _apply_installer(updater, lang, enabled):
    source = _installer_source(lang)
    file_id, published = updater.get_catalog(_INSTALLER_CATALOG)
    if published != source:
        print("Skipping installer translations: upload the current English catalog first")
        return

    for locale, language in _INSTALLER_LOCALES.items():
        if language not in enabled:
            continue
        translations = updater.export_catalog(file_id, language)
        _merge_installer(lang / f"{locale}.nsh", source, translations)


def updateqrc(qrcpath: Path, qmpath: Path) -> None:
    relative = Path(os.path.relpath(qmpath, qrcpath.parent)).as_posix()
    entry = f"<file>{relative}</file>"
    resources = qrcpath.read_text(encoding="utf-8").splitlines(keepends=True)
    if any(line.strip() == entry for line in resources):
        return

    pos = max(
        (i + 1 for i, line in enumerate(resources) if line.rstrip().endswith(".qm</file>")),
        default=None,
    )
    if pos is None:
        pos = max(
            (i for i, line in enumerate(resources) if "</qresource>" in line),
            default=None,
        )
    if pos is None:
        raise ValueError(f"Couldn't add QM entry to {qrcpath}: missing </qresource>")

    resources.insert(pos, f"        {entry}\n")
    qrcpath.write_text("".join(resources), encoding="utf-8")
    print("successfully updated ", qrcpath)


def translatorLabel(code):
    locale = QtCore.QLocale
    name = locale.languageToString(locale(code).language())
    qualifiers = []

    # Qt's language name alone is identical for en and en-GB.
    for part in code.split("-")[1:]:
        script = locale.codeToScript(part)
        territory = locale.codeToTerritory(part)
        if script != locale.AnyScript:
            qualifiers.append(locale.scriptToString(script))
        elif territory != locale.AnyTerritory:
            qualifiers.append(locale.territoryToString(territory))
        else:
            qualifiers.append(part)

    return f"{name} ({', '.join(qualifiers)})" if qualifiers else name


def updateTranslatorCpp(lncode):
    "updates the Translator.cpp file with the given translation entry"

    cppfile = os.path.join(os.path.dirname(__file__), "..", "Gui", "Language", "Translator.cpp")
    with open(cppfile, encoding="utf-8") as f:
        cppcode = f.readlines()

    entry = re.compile(
        r'^\s*d->mapLanguageTopLevelDomain\[QT_TR_NOOP\("([^"]+)"\s*\)\]'
        r'\s*=\s*(?:"([^"]+)"|\w+);'
    )
    names = {}
    pos = None
    for i, line in enumerate(cppcode):
        match = entry.match(line)
        if not match:
            continue

        name, code = match.groups()
        if name in names:
            raise ValueError(f"Duplicate language name {name!r} in Translator.cpp")
        names[name] = code
        pos = i + 1

    if pos is None:
        raise ValueError("No language entries found in Translator.cpp")

    filecode = LANGUAGE_CODE_MAP.get(lncode, lncode)
    if filecode in names.values() or lncode in names.values():
        return

    name = translatorLabel(filecode)
    if name in names:
        raise ValueError(f"Cannot add {filecode}: {name!r} already maps to {names[name]}")

    cppcode.insert(pos, f'    d->mapLanguageTopLevelDomain[QT_TR_NOOP("{name}")] = "{filecode}";\n')
    with open(cppfile, "w", encoding="utf-8") as f:
        f.writelines(cppcode)
    print(f"{name} ({filecode}) added Translator.cpp")


TranslationJob = tuple[Path, Path | None]


def sortElements(
    parent: ET.Element,
    tag: str,
    key: Callable[[ET.Element], str | tuple[str, ...]],
) -> None:
    """
    Put XML elements in deterministic sorted order to avoid large git diffs due to
    unstable ordering from Qt tools
    """
    slots = [i for i, node in enumerate(parent) if node.tag == tag]
    nodes = [parent[i] for i in slots]
    tails = [node.tail for node in nodes]
    for i, node, tail in zip(slots, sorted(nodes, key=key), tails):
        parent[i] = node
        node.tail = tail


def normalizeCatalog(root: ET.Element) -> None:
    """
    Source locations are useful in the original .ts files because `lupdate` uses them
    to match translations when the original wording slightly changes.

    In the output <lang>.ts files, `lrelease` doesn't need them, so they only inflate
    the Git diff and make it harder to read. Remove them from those files only.
    """
    for message in root.iter("message"):
        message[:] = [child for child in message if child.tag != "location"]

    sortElements(root, "context", lambda node: node.findtext("name", ""))
    for parent in [root, *root.findall("context")]:
        sortElements(
            parent,
            "message",
            lambda node: (
                node.findtext("source", ""),
                node.findtext("comment", ""),
                node.get("id", ""),
            ),
        )


def writeTranslations(jobs: dict[Path, TranslationJob]) -> list[str]:
    errors = []
    for target, (source, qrc) in jobs.items():
        try:
            parser = ET.XMLParser(target=ET.TreeBuilder(insert_comments=True, insert_pis=True))
            root = ET.parse(source, parser=parser).getroot()
            normalizeCatalog(root)
            prolog = b'<?xml version="1.0" encoding="utf-8"?>\n<!DOCTYPE TS>\n'
            target.write_bytes(prolog + ET.tostring(root, encoding="utf-8") + b"\n")

            if qrc is not None:
                subprocess.run(["lrelease", target], check=True, stderr=subprocess.PIPE, text=True)
                updateqrc(qrc, target.with_suffix(".qm"))

        except subprocess.CalledProcessError as error:
            errors.append(f"{target}: {error.stderr.strip() or error}")
        except Exception as error:
            errors.append(f"{target}: {type(error).__name__}: {error}")
    return errors


def applyTranslations(languages: list[str]) -> None:
    archive = Path("freecad.zip")
    if not archive.exists():
        raise SystemExit('freecad.zip not found. Run "download" first.')

    with tempfile.TemporaryDirectory() as tempfolder:
        print("extracting freecad.zip...")
        with zipfile.ZipFile(archive) as zfile:
            zfile.extractall(tempfolder)

        legacy_names = {crowdin[:-3]: local[:-3] for local, crowdin in LEGACY_NAMING_MAP.items()}
        jobs: dict[Path, TranslationJob] = {}
        for lncode in languages:
            if lncode == "en":
                continue

            filecode = LANGUAGE_CODE_MAP.get(lncode, lncode)
            for module, targetdir, qrc in locations:
                source = Path(tempfolder) / lncode / f"{module}.ts"
                if not source.exists():
                    continue

                name = legacy_names.get(module, module)
                target = Path(targetdir) / f"{name}_{filecode}.ts"
                qrcpath = Path(qrc) if name in GENERATE_QM else None
                jobs[target] = source, qrcpath

        errors = writeTranslations(jobs)
        if errors:
            raise SystemExit("Translation updates failed:\n" + "\n".join(errors))


if __name__ == "__main__":
    command = None

    args = sys.argv[1:]
    if args:
        command = args[0]

    token = os.environ.get("CROWDIN_TOKEN", load_token())
    if command and not token:
        print("Token not found")
        sys.exit()

    project_identifier = os.environ.get("CROWDIN_PROJECT_ID")
    if not project_identifier:
        # project_identifier = "freecad"
        print("CROWDIN_PROJECT_ID env var must be set")
        sys.exit()

    updater = CrowdinUpdater(token, project_identifier)

    if command == "status":
        status = updater.status()
        status = sorted(status, key=lambda item: item["translationProgress"], reverse=True)
        print(
            len([item for item in status if item["translationProgress"] > THRESHOLD]),
            " languages with status > " + str(THRESHOLD) + "%:",
        )
        print("    ")
        sep = False
        prefix = ""
        suffix = ""
        if os.name == "posix":
            prefix = "\033[;32m"
            suffix = "\033[0m"
        for item in status:
            if item["translationProgress"] > 0:
                if (item["translationProgress"] < THRESHOLD) and (not sep):
                    print("    ")
                    print("Other languages:")
                    print("    ")
                    sep = True
                print(
                    prefix
                    + item["languageId"]
                    + suffix
                    + " "
                    + str(item["translationProgress"])
                    + "% ("
                    + str(item["approvalProgress"])
                    + "% approved)"
                )
                # print(f"  translation progress: {item['translationProgress']}%")
                # print(f"  approval progress:    {item['approvalProgress']}%")

    elif command == "build-status":
        for item in updater.build_status():
            print(f"  id: {item['id']} progress: {item['progress']}% status: {item['status']}")

    elif command == "build":
        updater.build()

    elif command == "download":
        if len(args) == 2:
            updater.download(args[1])
        else:
            stat = updater.build_status()
            if not stat:
                print("no builds found")
            elif len(stat) == 1:
                updater.download(stat[0]["id"])
            else:
                print("available builds:")
                for item in stat:
                    print(
                        f"  id: {item['id']} progress: {item['progress']}% status: {item['status']}"
                    )
                print("please specify a build id")

    elif command in ["update", "upload"]:
        # Find all ts files. However, this contains the lang-specific files too. Let's drop those
        all_ts_files = glob.glob("../**/*.ts", recursive=True)
        # Remove the file extensions
        ts_files_wo_ext = [splitext(f)[0] for f in all_ts_files]
        # Filter out any file that has another file as a substring. E.g. Draft is a substring of Draft_en
        main_ts_files = list(
            filter(
                lambda f: not [a for a in ts_files_wo_ext if a in f and f != a],
                ts_files_wo_ext,
            )
        )
        # Create tuples to map Crowdin name with local path name
        names_and_path = [(f"{basename(f)}.ts", f"{f}.ts") for f in main_ts_files]
        # Accommodate for legacy naming
        ts_files = [
            TsFile(LEGACY_NAMING_MAP[a] if a in LEGACY_NAMING_MAP else a, b)
            for (a, b) in names_and_path
        ]
        updater.update(ts_files)
        updater.put_catalog(_INSTALLER_CATALOG, _installer_source(_INSTALLER_LANG))

    elif command in ["apply", "install"]:
        print("retrieving list of languages...")
        status = updater.status()
        status = sorted(status, key=lambda item: item["translationProgress"], reverse=True)
        languages = [
            item["languageId"] for item in status if item["translationProgress"] > THRESHOLD
        ]
        applyTranslations(languages)
        _apply_installer(updater, _INSTALLER_LANG, {item["languageId"] for item in status})
        print("Updating Translator.cpp...")
        for ln in languages:
            updateTranslatorCpp(ln)

    elif command == "updateTranslator":
        print("retrieving list of languages...")
        status = updater.status()
        status = sorted(status, key=lambda item: item["translationProgress"], reverse=True)
        languages = [
            item["languageId"] for item in status if item["translationProgress"] > THRESHOLD
        ]
        print("Updating Translator.cpp...")
        for ln in languages:
            updateTranslatorCpp(ln)

    elif command == "gather":
        import updatets

        updatets.main()

    else:
        print(__doc__)
