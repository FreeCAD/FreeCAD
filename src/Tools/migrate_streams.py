"""Run from the repository root before removing the Base file streams."""

import re
import subprocess
from pathlib import Path


STREAM = r"Base::([io]fstream)"
CONSTRUCTOR = re.compile(
    STREAM + r"( +\w+)?\((Base::FileInfo\(\w+\)|\w+)([^)]*)\)"
)
DEFERRED = re.compile(
    r"^( +)" + STREAM + r" (\w+);\n\1\3\.open *\((fi[^)]*)\);", re.M
)


def construct(match):
    stream, name, path, mode = match.groups()
    default = "in" if stream == "ifstream" else "out"
    mode = re.sub(rf"^, (?:std::)?(?:ios|ifstream)::{default}(?= |$)", "", mode)
    mode = re.sub(r"^ \| ", ", ", mode)
    return f"std::{stream}{name or ''}({path}.path(){mode})"


def includes(text):
    header = re.search(r'^#include [<"](?:Base/)?Stream\.h[>"]\n', text, re.M)
    if not header:
        return text

    replacement = ""
    if "<fstream>" not in text:
        replacement += "#include <fstream>\n"
    if "FileInfo.h" not in text and "FileInfo" in text:
        replacement += header.group().replace("Stream.h", "FileInfo.h")
    if re.search(r"Base::\w*Stream", text):
        replacement += header.group()
    return text[:header.start()] + replacement + text[header.end():]


def migrate(path):
    data = path.read_bytes()
    newline = "\r\n" if b"\r\n" in data else "\n"
    text = data.decode().replace(newline, "\n")

    # Sheet constructs the FileInfo between declaration and open.
    if path.name == "Sheet.cpp":
        text = text.replace("    Base::ofstream file;\n", "")
        text = text.replace("file.open(fi,", "Base::ofstream file(fi,")
    text = DEFERRED.sub(r"\1Base::\2 \3(\4);", text)
    text = CONSTRUCTOR.sub(construct, text)

    # ZipFixer must finish rewriting the archive before opening it.
    if path.name == "MeshIO.cpp":
        text = text.replace("Base::ifstream", "std::ifstream")
        text = text.replace(
            "str.open(tmp, std::ios::in | std::ios::binary)",
            "str.open(tmp.path(), std::ios::binary)",
        )
    if path.name == "ConsoleObserver.h":
        text = text.replace("Base::ofstream cFileStream;", "std::ofstream cFileStream;")
    if path.name == "ConsoleObserver.cpp":
        text = text.replace(
            "cFileStream(Base::FileInfo(sFileName))  // can be in UTF8",
            "cFileStream(Base::FileInfo(sFileName).path())",
        )
        text = text.replace(
            '#include "ConsoleObserver.h"',
            '#include "ConsoleObserver.h"\n#include "FileInfo.h"',
        )

    if re.search(STREAM, text):
        raise ValueError(f"Unhandled stream in {path}")
    return includes(text).replace("\n", newline).encode()


files = subprocess.check_output(
    ["git", "grep", "-lE", "Base::[io]fstream", "--", "*.cpp", "*.h"], text=True
).splitlines()
if len(files) != 46:
    raise ValueError("Expected 46 files with Base file streams")
files.append("src/Base/ConsoleObserver.cpp")
changes = {Path(name): migrate(Path(name)) for name in files}
if sum(data.count(b".path()") - path.read_bytes().count(b".path()")
       for path, data in changes.items()) != 103:
    raise ValueError("Expected 103 native paths")
for path, data in changes.items():
    path.write_bytes(data)
