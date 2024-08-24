add_library(qxeditor
    src/libqxeditor_global.h
    src/abstracttool.cpp
    src/abstracttool.h
    src/toolmanager.cpp
    src/toolmanager.h
	src/documentmanager.h src/documentmanager.cpp
	src/document.h src/document.cpp
	src/editor.h src/editor.cpp
	src/editorwidgets.h src/editorwidgets.cpp
)

target_compile_definitions(qxeditor PRIVATE LIBQXEDITOR_LIBRARY=1)
target_link_libraries(qxeditor PUBLIC qxwidgets Qt6::Core Qt6::Widgets)
target_include_directories(qxeditor INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

