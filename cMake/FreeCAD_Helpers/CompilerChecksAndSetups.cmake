# Some resources
# https://github.com/dev-cafe/cmake-cookbook
# https://cmake.org/cmake/help/v3.8/manual/cmake-compile-features.7.html

macro(CompilerChecksAndSetups)
    if (${CMAKE_CXX_COMPILER_ID} MATCHES "Clang")
        set(CMAKE_COMPILER_IS_CLANGXX TRUE)
    endif (${CMAKE_CXX_COMPILER_ID} MATCHES "Clang")

    # ================================================================================

    # Use a heuristic of 1 GiB of RAM needed per compiler job and limit to
    # a single link job. Modern linkers are multithreaded and running them concurrently
    # can exhaust resources.
    cmake_host_system_information(RESULT avail_mem_MiB QUERY TOTAL_PHYSICAL_MEMORY)
    math(EXPR max_compile_procs "${avail_mem_MiB} / 1024")
    set_property(GLOBAL PROPERTY JOB_POOLS compile_jobs=${max_compile_procs} link_jobs=1)

    # Allow developers to use Boost < 1.74
    if (NOT BOOST_MIN_VERSION)
        set(BOOST_MIN_VERSION 1.74)
    endif()

    # For older cmake versions the variable 'CMAKE_CXX_COMPILER_VERSION' is missing
    if(CMAKE_COMPILER_IS_GNUCXX AND NOT CMAKE_CXX_COMPILER_VERSION)
        execute_process(COMMAND ${CMAKE_C_COMPILER} -dumpversion
                        OUTPUT_VARIABLE CMAKE_CXX_COMPILER_VERSION)
    endif(CMAKE_COMPILER_IS_GNUCXX AND NOT CMAKE_CXX_COMPILER_VERSION)

    # Enabled C++23 for Freecad 26.3 and later
    add_definitions(-DMINIMUM_CPLUSPLUS_VERSION=202302L)

    if (CMAKE_COMPILER_IS_GNUCXX AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 13.3)
        message(FATAL_ERROR "FreeCAD 26.3 and later requires C++23.  G++ must be 13.3 or later, the used version is ${CMAKE_CXX_COMPILER_VERSION}")
    elseif(CMAKE_COMPILER_IS_CLANGXX AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 18.0)
        message(FATAL_ERROR "FreeCAD 26.3 and later requires C++23.  Clang must be 18.0 or later, the used version is ${CMAKE_CXX_COMPILER_VERSION}")
    endif()

    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)

    # Log the compiler and version
    message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}, version: ${CMAKE_CXX_COMPILER_VERSION}")

    if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_COMPILER_IS_CLANGXX)
        if(NOT MSVC)
            include(${CMAKE_SOURCE_DIR}/cMake/ConfigureChecks.cmake)
            configure_file(${CMAKE_SOURCE_DIR}/src/config.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config.h)
            add_definitions(-DHAVE_CONFIG_H)
        endif()

        set(CMAKE_CXX_FLAGS "-fdiagnostics-color ${CMAKE_CXX_FLAGS}")

        # Store FreeCAD's warning flags separately so bundled 3rdParty targets keep their own defaults.
        # For now only set pedantic option for clang
        if(CMAKE_COMPILER_IS_CLANGXX)
            if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
                # In clang-cl, -Wall maps to /Wall (-Weverything); /W4 maps to -Wall -Wextra.
                set(FREECAD_CXX_WARNING_FLAGS "/W4 -Wpedantic -Wno-write-strings")
            else()
                set(FREECAD_CXX_WARNING_FLAGS "-Wall -Wextra -Wpedantic -Wno-write-strings")
            endif()
        else()
            set(FREECAD_CXX_WARNING_FLAGS "-Wall -Wextra -Wno-write-strings")
        endif()
        include_directories(${CMAKE_CURRENT_BINARY_DIR})

        # get linker errors as soon as possible and not at runtime e.g. for modules
        if(BUILD_DYNAMIC_LINK_PYTHON)
            if(${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
                set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,-undefined,error")
            elseif(UNIX)
                set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--no-undefined")
            endif()
        else(BUILD_DYNAMIC_LINK_PYTHON)
            if(CMAKE_COMPILER_IS_CLANGXX)
                if(APPLE)
                    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,-undefined,dynamic_lookup")
                elseif(UNIX)
                    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--undefined,dynamic_lookup")
                endif()
            endif()
        endif(BUILD_DYNAMIC_LINK_PYTHON)

        if(BUILD_USE_LIBCXX)
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -stdlib=libc++")
        endif()

        if(BUILD_ENABLE_TIME_TRACE)
            set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ftime-trace")
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ftime-trace")
        endif()
    endif(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_COMPILER_IS_CLANGXX)

    if(CMAKE_COMPILER_IS_CLANGXX)
        # Disable warning about potentially uninstantiated static members
        # because it leads to a lot of false-positives.
        #
        # https://en.wikipedia.org/wiki/Xcode#Latest_versions
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-undefined-var-template")
        if (APPLE)
            add_definitions(-DGL_SILENCE_DEPRECATION)
        endif()

        # boost.preprocessor 1.74 and earlier turns off variadics for clang regardless of version, even though they
        # work in all versions of clang that we support. Manually force variadic macro support until our oldest
        # supported version of boost is 1.75 or higher.
        add_definitions(-DBOOST_PP_VARIADICS=1)
        message(STATUS "Force BOOST_PP_VARIADICS=1 for clang")

        if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
            # Instantiate PCH templates once.
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpch-instantiate-templates")
            # /Zc:dllexportInlines- avoids exporting inline methods of dllexport classes,
            # but /EHa (enabled by default in Release via FREECAD_RELEASE_SEH) causes clang-cl
            # to emit SEH cleanup funclets for inlined Qt 6.12 move constructors referencing
            # unexported Q(E)SDP destructors. Keep the flag consistent across bundled Coin and FreeCAD.
            if(NOT (CMAKE_BUILD_TYPE MATCHES "Release" AND (NOT DEFINED FREECAD_RELEASE_SEH OR FREECAD_RELEASE_SEH)))
                set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /Zc:dllexportInlines-")
            endif()
        endif()

        if(CCACHE_PROGRAM)
            # Avoid embedding timestamps in PCH files so ccache can cache them deterministically.
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Xclang -fno-pch-timestamp")
        endif()
    endif()

    if(MSVC)
        if(CCACHE_PROGRAM)
            # /Zi writes to a shared PDB which is incompatible with ccache; use embedded /Z7 instead.
            # Apply early so bundled 3rdParty targets (e.g., Coin, Clipper2) also use /Z7.
            if(POLICY CMP0141)
                cmake_policy(GET CMP0141 _cmp0141_status)
                if(_cmp0141_status STREQUAL "NEW")
                    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
                        "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>$<$<AND:$<CONFIG:Release>,$<BOOL:${FREECAD_RELEASE_PDB}>>:Embedded>")
                endif()
            endif()
            foreach(_cfg DEBUG RELWITHDEBINFO RELEASE)
                string(REGEX REPLACE "/Z[iI]" "/Z7" CMAKE_C_FLAGS_${_cfg} "${CMAKE_C_FLAGS_${_cfg}}")
                string(REGEX REPLACE "/Z[iI]" "/Z7" CMAKE_CXX_FLAGS_${_cfg} "${CMAKE_CXX_FLAGS_${_cfg}}")
            endforeach()

            if(WIN32 AND CMAKE_GENERATOR MATCHES "^Ninja")
                foreach(_lang IN ITEMS C CXX)
                    if(CMAKE_${_lang}_COMPILER_ID STREQUAL "Clang" AND
                       CMAKE_${_lang}_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" AND
                       CMAKE_DEPFILE_FLAGS_${_lang} MATCHES "(^| )-clang:-MD( |$)")
                        # CMake 4.3+ passes -clang:-MD/-MF for clang-cl, which ccache does not
                        # recognize (silently disabling depend_mode and breaking PCH caching).
                        # Restore /showIncludes so both ccache and Ninja share the include list.
                        # https://github.com/ccache/ccache/pull/1780 will fix this behaviour.
                        set(CMAKE_DEPFILE_FLAGS_${_lang} "/showIncludes")
                        set(CMAKE_${_lang}_DEPFILE_FORMAT msvc)
                    endif()
                endforeach()
            endif()
        endif()

        if(CMAKE_CXX_COMPILER_LINKER_ID STREQUAL "LLD" OR CMAKE_LINKER MATCHES "lld-link")
            set(FREECAD_USING_LLD_LINK TRUE)
            if(CMAKE_C_COMPILER_ID MATCHES "Clang")
                set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -gcodeview-ghash")
            endif()
            if(CMAKE_COMPILER_IS_CLANGXX)
                set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -gcodeview-ghash")
            endif()
            foreach(_type EXE SHARED MODULE)
                foreach(_cfg DEBUG RELWITHDEBINFO)
                    string(REGEX REPLACE "/[dD][eE][bB][uU][gG](:([fF][uU][lL][lL]|[fF][aA][sS][tT][lL][iI][nN][kK]))?( |$)" "/DEBUG:GHASH\\3"
                           CMAKE_${_type}_LINKER_FLAGS_${_cfg} "${CMAKE_${_type}_LINKER_FLAGS_${_cfg}}")
                endforeach()
            endforeach()
            include(CheckLinkerFlag)
            check_linker_flag(CXX "LINKER:/prefetch-inputs" FREECAD_LLD_HAS_PREFETCH_INPUTS)
            if(FREECAD_LLD_HAS_PREFETCH_INPUTS)
                foreach(_type EXE SHARED MODULE)
                    set(CMAKE_${_type}_LINKER_FLAGS "${CMAKE_${_type}_LINKER_FLAGS} /prefetch-inputs")
                endforeach()
            endif()
        endif()
    endif()

    set (COMPILE_DEFINITIONS ${COMPILE_DEFINITIONS} BOOST_NO_CXX98_FUNCTION_BASE)

endmacro(CompilerChecksAndSetups)
