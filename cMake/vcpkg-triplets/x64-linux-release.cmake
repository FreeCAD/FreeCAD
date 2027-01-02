include("${VCPKG_ROOT_DIR}/triplets/x64-linux.cmake")
set(VCPKG_BUILD_TYPE release)

# The outer Emscripten configure restricts pkg-config to its target sysroot.
# Native host tools must instead discover the host's system packages.
unset(ENV{PKG_CONFIG_LIBDIR})
