# SPDX-License-Identifier: LGPL-2.1-or-later

if(NOT EMSCRIPTEN OR BUILD_GUI OR NOT BUILD_PART_DESIGN OR NOT BUILD_MATERIAL)
    message(FATAL_ERROR "The web demo requires Emscripten, BUILD_GUI=OFF, Part Design and Material")
endif()

set(demo_dir "${CMAKE_BINARY_DIR}/web-demo")
set(python_version "${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}")
set(python_zip "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools/python3/python${python_version}.zip")
if(NOT EXISTS "${python_zip}")
    message(FATAL_ERROR "The demo requires the vcpkg Python WASM standard library: ${python_zip}")
endif()

qt_add_executable(FreeCADWebDemo Demo.cpp)
set_target_properties(FreeCADWebDemo PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${demo_dir}"
    QT_WASM_EXPORT_NAME createFreeCAD
    QT_WASM_INITIAL_MEMORY 268435456
    QT_WASM_EXTRA_EXPORTED_METHODS ENV
    NO_WASM_DEFAULT_FILES TRUE
)
target_include_directories(FreeCADWebDemo PRIVATE "${CMAKE_SOURCE_DIR}/src" "${CMAKE_BINARY_DIR}/src")
target_link_libraries(FreeCADWebDemo PRIVATE PartDesign Sketcher Part Materials nlohmann_json::nlohmann_json)
target_link_options(FreeCADWebDemo PRIVATE
    --bind -fexceptions
    "SHELL:-s FORCE_FILESYSTEM=1"
    "SHELL:-s EXIT_RUNTIME=0"
    "SHELL:-s PTHREAD_POOL_SIZE=8"
    "SHELL:--preload-file \"${python_zip}@/lib/python${Python3_VERSION_MAJOR}${Python3_VERSION_MINOR}.zip\""
    "SHELL:--preload-file \"${CMAKE_BINARY_DIR}/Ext/freecad@/freecad/Ext/freecad\""
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/src/Mod/PartDesign/__init__.py@/freecad/Mod/PartDesign/__init__.py\""
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/src/3rdParty/lazy_loader@/freecad/Ext/lazy_loader\""
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/src/Mod/Material/Resources@/freecad/share/Mod/Material/Resources\""
)

foreach(asset IN ITEMS index.html app.js worker.js)
    configure_file("${asset}" "${demo_dir}/${asset}" COPYONLY)
endforeach()

configure_file(serve.py "${demo_dir}/serve.py" COPYONLY)
configure_file(README.md "${demo_dir}/README.md" COPYONLY)
configure_file("${CMAKE_SOURCE_DIR}/LICENSE" "${demo_dir}/FreeCAD-LICENSE.txt" COPYONLY)

include(GNUInstallDirs)
set(demo_install_dir "${CMAKE_INSTALL_DATADIR}/FreeCAD/web-demo")
install(FILES
    "$<TARGET_FILE:FreeCADWebDemo>"
    "${demo_dir}/FreeCADWebDemo.wasm"
    "${demo_dir}/FreeCADWebDemo.data"
    "${demo_dir}/index.html"
    "${demo_dir}/app.js"
    "${demo_dir}/worker.js"
    "${demo_dir}/serve.py"
    "${demo_dir}/README.md"
    "${demo_dir}/FreeCAD-LICENSE.txt"
    DESTINATION "${demo_install_dir}" COMPONENT WebDemo)
