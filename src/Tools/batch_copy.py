#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

"""Batch copy or symlink build-tree resource and script files from a manifest."""

import argparse
import os
import shutil
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser(description="Batch copy or symlink files from a manifest.")
    parser.add_argument("--mode", choices=("copy", "symlink"), required=True)
    parser.add_argument(
        "manifest", help="Path to manifest with alternating source/destination lines"
    )
    args = parser.parse_args()

    lines = Path(args.manifest).read_text(encoding="utf-8").splitlines()
    if len(lines) % 2 != 0:
        raise ValueError(f"Manifest {args.manifest} has odd line count ({len(lines)})")

    prefer_symlinks = args.mode == "symlink"
    created_dirs: set[str] = set()

    for infile, outfile in zip(lines[0::2], lines[1::2]):
        outdir = os.path.dirname(outfile)
        if outdir and outdir not in created_dirs:
            os.makedirs(outdir, exist_ok=True)
            created_dirs.add(outdir)

        if prefer_symlinks:
            if os.path.islink(outfile) or os.path.isfile(outfile):
                os.unlink(outfile)
            elif os.path.isdir(outfile):
                shutil.rmtree(outfile)
            os.symlink(infile, outfile, target_is_directory=os.path.isdir(infile))
        elif os.path.isdir(infile):
            if os.path.islink(outfile):
                os.unlink(outfile)
            shutil.copytree(infile, outfile, dirs_exist_ok=True)
            os.utime(outfile, None)
        else:
            if os.path.islink(outfile):
                os.unlink(outfile)
            shutil.copyfile(infile, outfile)


if __name__ == "__main__":
    main()
