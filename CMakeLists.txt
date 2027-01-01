# As of February 2025 we require CMake 3.22.0
cmake_minimum_required(VERSION 3.22.0 FATAL_ERROR)


# As of cMake 3.27, find_package() will look for both case-sensitive and all-uppercase versions
# of the package. This seems to affect FLANN as included by Pixi
if(POLICY CMP0144)
    cmake_policy(SET CMP0144 NEW)
endif()

# The exec_program command was deprecated in cMake 3.0, and policy CMP0153 was added in cMake
# 3.28 to control whether this gives a warning (the OLD behavior) or a fatal error (NEW)
if(POLICY CMP0153)
    cmake_policy(SET CMP0153 NEW)
endif()

# Suppress 'FindBoost module is removed' warning. Will use BoostConfig.cmake instead
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

# As of cMake 3.31 add_custom_command() rejects invalid arguments
if(POLICY CMP0175)
    cmake_policy(SET CMP0175 NEW)
endif()

# Added in cMake 3.31, enforce normalization of all DESTINATION paths given to install()
if(POLICY CMP0177)
    cmake_policy(SET CMP0177 NEW)
endif()

# Make CMake output a bit more focused
set(CMAKE_REQUIRED_QUIET TRUE)


option(FREECAD_USE_CCACHE "Auto detect and use ccache during compilation" ON)

# FreeCAD does not use C++20 modules. Keep CMake 3.28+ from enabling module
# dependency scanning on C++20 targets, especially with toolchains that do not
# provide a scanner such as clang-scan-deps.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

if(FREECAD_USE_CCACHE)
    find_program(CCACHE_PROGRAM ccache)  #This check should occur before project()
    if(CCACHE_PROGRAM)
        message(STATUS "Using ccache found at: " ${CCACHE_PROGRAM})
        set(CMAKE_C_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
        if(WIN32)
            set(_ccache_cli_set_sloppiness FALSE)
            set(_ccache_cli_set_depend_mode FALSE)
            execute_process(
                COMMAND "${CCACHE_PROGRAM}" -p
                OUTPUT_VARIABLE _ccache_config_output
                RESULT_VARIABLE _ccache_config_result
                ERROR_QUIET
            )
            execute_process(
                COMMAND "${CCACHE_PROGRAM}" --version
                OUTPUT_VARIABLE _ccache_version_output
                RESULT_VARIABLE _ccache_version_result
                ERROR_QUIET
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )
            if(_ccache_config_result EQUAL 0
               AND _ccache_version_result EQUAL 0
               AND _ccache_version_output MATCHES "ccache version ([0-9]+\\.[0-9]+(\\.[0-9]+)?)"
               AND CMAKE_MATCH_1 VERSION_GREATER_EQUAL "4.8")
                # Since ccache 4.8, configuration options can be passed inline as KEY=VALUE.
                # MSVC/clang-cl PCH caching requires depend_mode and PCH sloppiness;
                # query `ccache -p` so we respect settings from both ccache.conf and environment.
                if(_ccache_config_output MATCHES "\\(default\\) sloppiness =")
                    list(APPEND CMAKE_CXX_COMPILER_LAUNCHER
                        "sloppiness=pch_defines,time_macros,include_file_mtime,include_file_ctime"
                    )
                    set(_ccache_cli_set_sloppiness TRUE)
                endif()
                if(_ccache_config_output MATCHES "\\(default\\) depend_mode = false"
                   AND _ccache_config_output MATCHES "direct_mode = true")
                    list(APPEND CMAKE_C_COMPILER_LAUNCHER "depend_mode=true")
                    list(APPEND CMAKE_CXX_COMPILER_LAUNCHER "depend_mode=true")
                    set(_ccache_cli_set_depend_mode TRUE)
                endif()
            endif()
        endif()
    endif()
endif()

# Version and Package Name are set in the version.json file and propagate to all other
# files with version information in them either via CMake or via the sync_version.py
# script (in src/Tools/)
file(READ "${CMAKE_SOURCE_DIR}/version.json" VERSION_JSON)
string(JSON _PROJECT_NAME GET ${VERSION_JSON} "name")
string(JSON PACKAGE_VERSION_MAJOR GET ${VERSION_JSON} "version_major")
string(JSON PACKAGE_VERSION_MINOR GET ${VERSION_JSON} "version_minor")
string(JSON PACKAGE_VERSION_PATCH GET ${VERSION_JSON} "version_patch")
string(JSON PACKAGE_VERSION_SUFFIX GET ${VERSION_JSON} "version_suffix")
string(JSON PACKAGE_BUILD_VERSION GET ${VERSION_JSON} "build_version")

project(${_PROJECT_NAME})
string(TIMESTAMP PACKAGE_COPYRIGHT_YEAR "%Y")

set(PACKAGE_VERSION "${PACKAGE_VERSION_MAJOR}.${PACKAGE_VERSION_MINOR}.${PACKAGE_VERSION_PATCH}")
set(PACKAGE_STRING "${PROJECT_NAME} ${PACKAGE_VERSION}")

# include local modules
include(CheckCXXCompilerFlag)
include(AddFileDependencies)
include(cMake/FreeCadMacros.cmake)
# include helper functions/macros
add_subdirectory(cMake/FreeCAD_Helpers)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cMake")

CompilerChecksAndSetups()
ConfigureCMakeVariables()
InitializeFreeCADBuildOptions()
CheckInterModuleDependencies()
FreeCADLibpackChecks()
SetupDoxygen()
find_package(nlohmann_json REQUIRED)
SetupKDTree()
SetupSanitizers()
SetupYamlCpp()
SetupZipIos()
SetupClipper2()
SetupCoverage()

find_package(Qt6 REQUIRED COMPONENTS Core)
set(FREECAD_QT_MAJOR_VERSION 6)

find_package(ICU REQUIRED COMPONENTS uc i18n)
find_package(cpptrace QUIET)
if(NOT FREECAD_LIBPACK_USE OR FREECAD_LIBPACK_CHECKFILE_CLBUNDLER OR FREECAD_LIBPACK_CHECKFILE_VERSION)
    SetupPython()
    SetupPCL()
    SetupPybind11()
    SetupXercesC()
    find_package(ZLIB REQUIRED)
    find_package(PyCXX REQUIRED)
    SetupOpenCasCade()
    if(BUILD_GUI)
        # Do this before the check for SMESH because it depends on vtk
        # that may have its own OpenGL check but possibly fails and leaves
        # OPENGL_gl_LIBRARY empty that results into linker errors
        SetupOpenGL()
    endif(BUILD_GUI)
    SetupSalomeSMESH()
    if (BUILD_FEM_NETGEN)
        set(NETGEN_DEFINITIONS -DNO_PARALLEL_THREADS -DOCCGEOMETRY)
        if (NOT FREECAD_USE_EXTERNAL_SMESH)
            find_package(NETGEN REQUIRED)
        endif()
    endif()
    SetupSwig()
    SetupEigen()
    # This file is included directly due to some cMake macros that are defined within.
    # If these macro definitions are embedded within another macro, it causes problems.
    include(cMake/FreeCAD_Helpers/SetupQt.cmake)
    SetupFreetype()

    if(BUILD_GUI)
        SetupCoinPivy()
        SetupSpaceball()
        SetupShibokenAndPyside()
        SetupMatplotlib()
    endif(BUILD_GUI)

    # SetupCoinPivy can overwrite find_package(Boost) output so keep this after.
    SetupBoost()

    if(BUILD_BIM)
        SetupLark()
        find_python_runtime_dep(ifcopenshell ifcopenshell ifcopenshell_VERSION "IFC files support disabled.")
        find_python_runtime_dep(pyshp shapefile pyshp_VERSION "SHP files support disabled.")
    endif()
    if(BUILD_ASSEMBLY)
        find_python_runtime_dep(av av av_VERSION "Assembly simulation video export will not work properly.")
        find_python_runtime_dep(pillow PIL pillow_VERSION "Assembly simulation video export will not work properly.")
    endif()

    # HDF5 might have been imported by any of the above dependencies (SMESH, VTK, ...)
    # and added _FORTIFY_SOURCE defines to the build. Clean them at the end of import chains
    # to make sure nothing will reinstate them.
    hdf5_clean_fortify_source()
endif()

SetLibraryVersions()
SetGlobalCompilerAndLinkerSettings()

add_subdirectory(src)
if(EMSCRIPTEN)
    option(FREECAD_BUILD_WEB_DEMO "Build the experimental headless Three.js demonstrator" ON)
    if(FREECAD_BUILD_WEB_DEMO)
        add_subdirectory(contrib/wasm-demo)
    endif()
endif()
add_subdirectory(data)

BuildAndInstallDesignerPlugin()

CreatePackagingTargets()

if(MSVC AND FREECAD_LIBPACK_USE AND LIBPACK_FOUND)
    CopyLibpackDirectories()
endif()

if (ENABLE_DEVELOPER_TESTS)
    include(CTest)
    enable_testing()
    find_package(GTest REQUIRED)
    add_subdirectory(tests)
endif()

PrintFinalReport()

message("\n=================================================\n"
        "Now run 'cmake --build ${CMAKE_BINARY_DIR}' to build ${PROJECT_NAME}\n"
        "=================================================\n")
