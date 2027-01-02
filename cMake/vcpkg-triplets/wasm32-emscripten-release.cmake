include("${VCPKG_ROOT_DIR}/triplets/community/wasm32-emscripten.cmake")
set(VCPKG_BUILD_TYPE release)

# CPython requires thread-safe OpenSSL. Its Emscripten port enables threads
# only when -pthread is present; keep all target libraries on the same ABI.
set(VCPKG_C_FLAGS "-pthread")
set(VCPKG_CXX_FLAGS "-pthread -fexceptions")
set(VCPKG_LINKER_FLAGS "-pthread -fexceptions")

