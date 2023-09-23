
qt6_add_library(qxwidgets SHARED)
qx_add_sources(qxwidgets PRIVATE src/*)
qx_generate_headers(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/qx
                    SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src
                    HEADER_MATCH src/ui/*.h src/dialog/*.h src/model/*.h)

target_compile_definitions(qxwidgets PRIVATE LIBQXWIDGETS_LIBRARY=1)
target_link_libraries(qxwidgets PUBLIC qx Qt6::Core Qt6::Widgets Qt6::Qml)
target_include_directories(qxwidgets INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
#${CMAKE_CURRENT_SOURCE_DIR}/src/qtpropertybrowse)



if(ENABLE_PROPERTYBROWSER)
add_library(qxpropertybrowser SHARED
    src/libqxwidgets_global.h
    src/objectpropertybrowser.cpp
    src/objectpropertybrowser.h
    src/qtpropertybrowser/qtbuttonpropertybrowser.cpp
    src/qtpropertybrowser/qtbuttonpropertybrowser.h
    src/qtpropertybrowser/qteditorfactory.cpp
    src/qtpropertybrowser/qteditorfactory.h
    src/qtpropertybrowser/qtgroupboxpropertybrowser.cpp
    src/qtpropertybrowser/qtgroupboxpropertybrowser.h
    src/qtpropertybrowser/qtpropertybrowser.cpp
    src/qtpropertybrowser/qtpropertybrowser.h
    src/qtpropertybrowser/qtpropertybrowser.pri
    src/qtpropertybrowser/qtpropertybrowser.qrc
    src/qtpropertybrowser/qtpropertybrowserutils.cpp
    src/qtpropertybrowser/qtpropertybrowserutils_p.h
    src/qtpropertybrowser/qtpropertymanager.cpp
    src/qtpropertybrowser/qtpropertymanager.h
    src/qtpropertybrowser/qttreepropertybrowser.cpp
    src/qtpropertybrowser/qttreepropertybrowser.h
    src/qtpropertybrowser/qtvariantproperty.cpp
    src/qtpropertybrowser/qtvariantproperty.h
)

if(WIN32)
	target_compile_options(qxpropertybrowser PRIVATE -Wa,-mbig-obj)
endif()

target_compile_definitions(qxpropertybrowser PRIVATE LIBQXWIDGETS_LIBRARY=1)
target_link_libraries(qxpropertybrowser PUBLIC qx Qt6::Core Qt6::Widgets Qt6::Qml)
target_include_directories(qxpropertybrowser INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/qtpropertybrowse)

endif()

qt_add_translations(qxwidgets TS_FILES "${QX_TRANSLATIONS_DIR}/qxwidgets_cs.ts")

