
if(NOT USE_STD_STACKTRACE)
find_package(Backtrace)
find_package(LibBfd)
find_package(linunwind)
endif()
if (USE_STD_STACKTRACE)
	add_compile_definitions(STD_STACKTRACE_ENABLED=1)
else()
	add_compile_definitions(STD_STACKTRACE_ENABLED=0)
endif()

qt6_add_library(qx SHARED include/3rd/boolinq.h src/config.h.in ${CMAKE_BINARY_DIR}/include/qx/config.h)
set_target_properties(qx PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR})

set(QX_VERSION ${qx_VERSION})
configure_file(src/config.h.in ${CMAKE_BINARY_DIR}/include/qx/config.h @ONLY)
set_source_files_properties(${CMAKE_BINARY_DIR}/include/qx/config.h PROPERTIES GENERATED 1)

qx_add_sources(qx PRIVATE src/*)

qx_generate_headers(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/qx SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src
        HEADER_MATCH src/string/*.h src/system/*.h src/console/*.h src/vm/*.h src/tree/*.h src/db/*.h src/utils/*.h)

target_compile_definitions(qx PRIVATE LIBQX_LIBRARY=1)
target_link_libraries(qx PUBLIC Qt6::Core Qt6::Widgets Qt6::Network Qt6::Qml Qt6::UiTools) # backtrace unwind)
#target_include_directories(qx INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include PUBLIC ${CMAKE_BINARY_DIR}/includes)
target_include_directories(qx
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<INSTALL_INTERFACE:${INCLUDE_INSTALL_DIR}>
)
target_include_directories(qx
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>
	$<INSTALL_INTERFACE:${INCLUDE_INSTALL_DIR}>
)

qt_add_translations(qx TS_FILES "${QX_TRANSLATIONS_DIR}/qx_cs.ts")
#qt_deploy_translations(LOCALES cs)


install(TARGETS qx
	EXPORT qxTargets
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	INCLUDES DESTINATION include/qx
  )

#qx_install_headers(SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/src DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/qx")

install(
	FILES "${QX_PUBLIC_INCLUDE_DIR}/../qx.h"
	DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/qx"
  )



