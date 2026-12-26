# SPDX-License-Identifier: LGPL-2.1-or-later

add_executable(Spreadsheet_tests_run
            FormatNumber.cpp
            PropertySheet.cpp
            RenameProperty.cpp
)

target_include_directories(Spreadsheet_tests_run PUBLIC
            ${CMAKE_BINARY_DIR}
)
