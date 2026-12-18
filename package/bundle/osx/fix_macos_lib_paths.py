import argparse
import os
import re
import subprocess
from pathlib import Path

DESCRIPTION = """Make the load commands of every Mach-O file in a macOS bundle relocatable.

Absolute LC_RPATH entries outside the system library locations are build-machine paths that do
not exist on a user's machine. Gatekeeper rejects apps that disable library validation and contain
such dangling paths, so each one is either rewritten to the equivalent @loader_path-relative
location inside the bundle or, when the file already has that relative entry (or the path has no
equivalent in the bundle), deleted. Duplicate LC_RPATH entries are deleted, and absolute
LC_REEXPORT_DYLIB names are changed to @rpath names.

Modified files are ad-hoc signed so that they keep running before the real signing step.
"""

MACHO_MAGIC_NUMBERS = {
    bytes.fromhex("feedface"),
    bytes.fromhex("cefaedfe"),
    bytes.fromhex("feedfacf"),
    bytes.fromhex("cffaedfe"),
}
UNIVERSAL_MAGIC_NUMBER = bytes.fromhex("cafebabe")
# Java class files share the universal magic number but store their version (45 or more) where a
# universal binary stores its architecture count
MAXIMUM_UNIVERSAL_ARCHITECTURES = 20

# Present on every Mac and protected by System Integrity Protection, so never dangling
SYSTEM_LOCATIONS = [Path("/usr/lib"), Path("/System")]

RPATH_PATTERN = re.compile(r"cmd LC_RPATH\n\s+cmdsize \d+\n\s+path (.+?) \(offset \d+\)")
REEXPORT_PATTERN = re.compile(
    r"cmd LC_REEXPORT_DYLIB\n\s+cmdsize \d+\n\s+name (.+?) \(offset \d+\)"
)


def is_macho(path: Path) -> bool:
    with path.open("rb") as f:
        header = f.read(8)
    if header[:4] in MACHO_MAGIC_NUMBERS:
        return True
    if header[:4] == UNIVERSAL_MAGIC_NUMBER and len(header) == 8:
        return int.from_bytes(header[4:], "big") < MAXIMUM_UNIVERSAL_ARCHITECTURES
    return False


def find_files(scan_path: Path, recursive: bool):
    candidates = scan_path.rglob("*") if recursive else scan_path.iterdir()
    for path in candidates:
        if path.is_file() and not path.is_symlink() and is_macho(path):
            yield path


def read_load_commands(path: Path) -> tuple[list[str], list[str]]:
    output = subprocess.run(
        ["otool", "-l", str(path)], capture_output=True, text=True, check=True
    ).stdout
    return RPATH_PATTERN.findall(output), REEXPORT_PATTERN.findall(output)


def without_trailing_slash(rpath: str) -> str:
    return rpath.rstrip("/") or rpath


def bundle_equivalent(rpath: str, file_path: Path, origins: list[Path], bundle_root: Path):
    """The @loader_path form of an absolute rpath that points into the bundle or build prefix."""
    target = Path(os.path.normpath(rpath))
    for origin in origins:
        if target.is_relative_to(origin):
            location_in_bundle = bundle_root / target.relative_to(origin)
            relative = os.path.relpath(location_in_bundle, file_path.parent)
            return "@loader_path" if relative == "." else f"@loader_path/{relative}"
    return None


def is_portable(rpath: str) -> bool:
    if not os.path.isabs(rpath):
        return True
    target = Path(os.path.normpath(rpath))
    return any(target.is_relative_to(location) for location in SYSTEM_LOCATIONS)


def plan_changes(file_path: Path, rpaths: list[str], reexports: list[str], origins, bundle_root):
    """A list of (description, install_name_tool arguments) pairs."""
    relative_rpaths = {without_trailing_slash(r) for r in rpaths if not os.path.isabs(r)}
    changes = []
    seen = set()
    for rpath in rpaths:
        key = without_trailing_slash(rpath)
        if key in seen:
            changes.append((f"delete duplicate rpath {rpath}", ["-delete_rpath", rpath]))
            continue
        seen.add(key)
        if is_portable(rpath):
            continue
        replacement = bundle_equivalent(rpath, file_path, origins, bundle_root)
        if replacement is None or replacement in relative_rpaths:
            changes.append((f"delete rpath {rpath}", ["-delete_rpath", rpath]))
        else:
            changes.append(
                (f"change rpath {rpath} -> {replacement}", ["-rpath", rpath, replacement])
            )
            relative_rpaths.add(replacement)
    for reexport in reexports:
        if os.path.isabs(reexport):
            replacement = "@rpath/" + os.path.basename(reexport)
            changes.append(
                (f"change reexport {reexport} -> {replacement}", ["-change", reexport, replacement])
            )
    return changes


def main():
    parser = argparse.ArgumentParser(
        description=DESCRIPTION, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("scan_path", help="the bundle directory whose contents ship to users")
    parser.add_argument("-r", action="store_true", help="scan the directory recursively")
    parser.add_argument("-s", action="store_true", help="only report, do not modify any file")
    parser.add_argument(
        "--build-prefix",
        help="the environment the bundle was copied from: absolute rpaths into it are rewritten "
        "to the matching location inside the bundle",
    )
    arguments = parser.parse_args()

    bundle_root = Path(os.path.abspath(os.path.expanduser(arguments.scan_path)))
    origins = [bundle_root]
    if arguments.build_prefix:
        origins.append(Path(os.path.abspath(os.path.expanduser(arguments.build_prefix))))

    changed_files = 0
    for file_path in find_files(bundle_root, arguments.r):
        rpaths, reexports = read_load_commands(file_path)
        changes = plan_changes(file_path, rpaths, reexports, origins, bundle_root)
        if not changes:
            continue
        changed_files += 1
        print(f"{file_path.relative_to(bundle_root)}:")
        for description, _ in changes:
            print(f"    {description}")
        if arguments.s:
            continue
        tool_arguments = [argument for _, change in changes for argument in change]
        subprocess.run(["install_name_tool", *tool_arguments, str(file_path)], check=True)
        subprocess.run(["codesign", "--force", "--sign", "-", str(file_path)], check=True)

    verb = "need" if arguments.s else "had"
    print(f"Done: {changed_files} files {verb} load command changes")


if __name__ == "__main__":
    main()
