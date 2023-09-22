add_library(qxwidgets SHARED
    src/dialog/resourceselectdialog.cpp
    src/dialog/resourceselectdialog.h
    src/dialog/resourceselectdialog.ui
    src/dialog/selectitemdialog.cpp
    src/dialog/selectitemdialog.h
    src/dialog/settingsdialog.cpp
    src/dialog/settingsdialog.h
    src/dialog/aboutpluginsdialog.cpp
    src/dialog/aboutpluginsdialog.h
    src/libqxwidgets_global.h
    src/mainwindow.cpp
    src/mainwindow.h
    src/tableview.cpp
    src/tableview.h
    src/ui/imageview.cpp
    src/ui/imageview.h
    src/ui/infobar.cpp
    src/ui/infobar.h
    src/ui/settingspanel.cpp
    src/ui/settingspanel.h
    src/ui/widget2.cpp
    src/ui/widget2.h
    src/model/tablewidget.h
    src/model/tablewidget.cpp
    src/model/styleddelegate.h
    src/model/styleddelegate.cpp
    src/model/modelcolumnsmenu.h
    src/model/modelcolumnsmenu.cpp
    src/ui/filepatheditorwidget.h
    src/ui/filepatheditorwidget.cpp
    src/dialog/assertmessagedialog.h
    src/dialog/assertmessagedialog.cpp
    src/ui/collapsiblewidget.h
    src/ui/collapsiblewidget.cpp
    src/ui/consolewidget.cpp
    src/ui/consolewidget.h
)

target_compile_definitions(qxwidgets PRIVATE LIBQXWIDGETS_LIBRARY=1)
target_link_libraries(qxwidgets PUBLIC qx Qt6::Core Qt6::Widgets Qt6::Qml)
target_include_directories(qxwidgets INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/qtpropertybrowse)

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
