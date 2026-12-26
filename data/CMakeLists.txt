add_subdirectory(examples)

set(Font_Files
    fonts/osifont-lgpl3fe.ttf
    fonts/osifont-italic.ttf
    fonts/osifont-LICENSE
    fonts/Y14.5-2018.ttf
    fonts/Y14.5-FreeCAD.ttf
    fonts/Y14.5-LICENSE
    fonts/URWGothic-Demi.ttf
    fonts/URWGothic-LICENSE
)

add_custom_target(Font_data ALL SOURCES ${Font_Files})
if(NOT "${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    fc_copy_sources(Font_data "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_DATADIR}" ${Font_Files})
endif()
if(TARGET FreeCADGui)
    add_dependencies(FreeCADGui Font_data)
endif()

install(FILES ${Font_Files} DESTINATION "${CMAKE_INSTALL_DATADIR}/fonts")
