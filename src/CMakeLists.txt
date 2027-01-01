# SPDX-License-Identifier: LGPL-2.1-or-later

# Build everything in a single static executable for WebAssembly builds
function(freecad_add_app_library target)
    if(EMSCRIPTEN)
        add_library(${target} STATIC ${ARGN})
    else()
        add_library(${target} SHARED ${ARGN})
    endif()
endfunction()

add_subdirectory(Build)
add_subdirectory(3rdParty)

if(FREECAD_CXX_WARNING_FLAGS)
    set(CMAKE_CXX_FLAGS "${FREECAD_CXX_WARNING_FLAGS} ${CMAKE_CXX_FLAGS}")
endif()

add_subdirectory(Base)
add_subdirectory(App)
add_subdirectory(Main)
add_subdirectory(Mod)
add_subdirectory(Ext)
add_subdirectory(Doc)

if(BUILD_GUI)
    add_subdirectory(Gui)
    if(UNIX AND NOT APPLE)
        add_subdirectory(XDGData)
    endif()
endif(BUILD_GUI)

if(BUILD_TEMPLATE)
    add_subdirectory(Tools/_TEMPLATE_)
endif(BUILD_TEMPLATE)

# "if" clause moved into local CMakeLists.txt file to support Conda and Homebrew builds
add_subdirectory(MacAppBundle)

