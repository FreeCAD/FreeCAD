# FreeCAD WebAssembly demo

## Requirements

- Install [Emscripten SDK](https://github.com/emscripten-core/emsdk)
- Install and bootstrap [VCPKG](https://github.com/microsoft/vcpkg)

## Build

From the repository root:

```sh
export VCPKG_ROOT=/path/to/vcpkg
source /path/to/emsdk/emsdk_env.sh
cmake --preset wasm-minimal
cmake --build --preset wasm-minimal --target FreeCADWebDemo
```

## Run from the build tree or a CI artifact

```sh
python3 wasm-demo/serve.py
```

Open **http://localhost:8000/**.
