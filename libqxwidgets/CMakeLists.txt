
qt6_add_library(qxwidgets SHARED
	qxwidgets.qrc)

#set(IGNORE_FILES)
#option(ENABLE_DYNAMIC_UI "Enable dynamic ui" OFF)
#if(NOT ENABLE_DYNAMIC_UI)
#	list(APPEND IGNORE_FILES src/ui/loader.h src/ui/loader.cpp)
#endif()
qx_add_sources(qxwidgets PRIVATE src/* )
# IGNORE_FILES ${IGNORE_FILES}

qx_generate_headers(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/qx
                    SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src
					HEADER_MATCH src/ui/*.h src/dialog/*.h src/model/*.h src/code/*.h src/graphics/*.h)

set_source_files_properties(src/objectpropertybrowser.cpp PROPERTIES LANGUAGE NONE)

target_compile_definitions(qxwidgets PRIVATE LIBQXWIDGETS_LIBRARY=1)
target_link_libraries(qxwidgets PUBLIC qx Qt6::Core Qt6::Widgets Qt6::Qml Qt6::UiTools)
target_include_directories(qxwidgets PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

#${CMAKE_CURRENT_SOURCE_DIR}/src/qtpropertybrowse)


if(ENABLE_PROPERTYBROWSER)
add_library(qxpropertybrowser SHARED)
qx_add_sources(qxpropertybrowser PRIVATE qxpropertybrowser/*)
if(WIN32)
	target_compile_options(qxpropertybrowser PRIVATE -Wa,-mbig-obj)
endif()

target_compile_definitions(qxpropertybrowser PRIVATE LIBQXWIDGETS_LIBRARY=1)
target_link_libraries(qxpropertybrowser PUBLIC qx Qt6::Core Qt6::Widgets Qt6::Qml)
target_include_directories(qxpropertybrowser INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/qtpropertybrowse)

endif()

qt_add_translations(qxwidgets TS_FILES "${QX_TRANSLATIONS_DIR}/qxwidgets_cs.ts")

