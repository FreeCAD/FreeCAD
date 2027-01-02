"""Export the configured builtin-module dependencies for static embedding."""

import pathlib
import runpy
import shlex
import shutil
import sys

config_file, build_dir, package_dir, configuration, dependency_dir = sys.argv[1:]
config = runpy.run_path(config_file)["build_time_vars"]
build = pathlib.Path(build_dir)
package = pathlib.Path(package_dir)
debug = configuration == "debug"
lib_prefix = "debug/lib" if debug else "lib"
libraries = []
options = []

for flag in shlex.split(
    " ".join(config.get(key, "") for key in ("MODLIBS", "LIBS", "LIBM"))
):
    if flag.startswith("-L"):
        continue  # Replace build-machine search paths with relocatable artifacts.
    if flag.endswith(".a"):
        source = build / flag
        destination = package / lib_prefix / "manual-link/python3" / source.name
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, destination)
        flag = "${CMAKE_CURRENT_LIST_DIR}/../../" + destination.relative_to(package).as_posix()
    elif flag.startswith("-l"):
        # Port libraries live beside libpython. System libraries (m, dl, pthread)
        # are left for the Emscripten driver to resolve.
        archive = pathlib.Path(dependency_dir) / lib_prefix / ("lib" + flag[2:] + ".a")
        if archive.is_file():
            flag = "${CMAKE_CURRENT_LIST_DIR}/../../" + lib_prefix + "/" + archive.name
    elif flag.startswith("-"):
        if flag not in options:
            options.append(flag)
        continue
    if flag not in libraries:
        libraries.append(flag)

output = package / "share/python3/emscripten-embed.cmake"
output.parent.mkdir(parents=True, exist_ok=True)
with output.open("a", encoding="utf-8") as stream:
    for variable, values in (
        ("_PythonFinder_EmbedLibraries", libraries),
        ("_PythonFinder_EmbedOptions", options),
    ):
        for value in values:
            if configuration != "release-only":
                condition = "$<CONFIG:Debug>" if debug else "$<NOT:$<CONFIG:Debug>>"
                value = f"$<{condition}:{value}>"
            stream.write(f'list(APPEND {variable} "{value}")\n')
