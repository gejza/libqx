
qt6_add_library(qx SHARED include/3rd/boolinq.h src/config.h.in ${CMAKE_BINARY_DIR}/includes/qx/config.h)

set(QX_VERSION ${qx_VERSION})
configure_file(src/config.h.in ${CMAKE_BINARY_DIR}/includes/qx/config.h @ONLY)
set_source_files_properties(${CMAKE_BINARY_DIR}/includes/qx/config.h PROPERTIES GENERATED 1)

qx_add_sources(qx PRIVATE src/*)

qx_generate_headers(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/qx SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src
    HEADER_MATCH src/string/*.h src/system/*.h src/console/*.h src/vm/*.h)

target_compile_definitions(qx PRIVATE LIBQX_LIBRARY=1)
target_link_libraries(qx PUBLIC Qt6::Core Qt6::Widgets Qt6::Network Qt6::Qml)
target_include_directories(qx PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_BINARY_DIR}/includes)

install(TARGETS qx DESTINATION lib)

qt_add_translations(qx TS_FILES "${QX_TRANSLATIONS_DIR}/qx_cs.ts")

