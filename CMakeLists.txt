cmake_minimum_required(VERSION 3.24)

project(qx VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

option(ENABLE_PROPERTYBROWSER "Property browser enabled" OFF)
option(ENABLE_UNIXWATCHER "Enable unix watcher" OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Qml)
qt_standard_project_setup()

set(QX_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(QX_TRANSLATIONS_DIR ${QX_SOURCE_DIR}/translations)

if (ENABLE_UNIXWATCHER)
    add_compile_definitions(UNIXWATCHER_ENABLED=1)
endif()

qx_check_git_info(QX WORKING_DIRECTORY ${QX_SOURCE_DIR})

add_subdirectory(libqx)
add_subdirectory(libqxwidgets)
if(UNIX)
    add_subdirectory(libqxdb)
endif()
add_subdirectory(libqxext)
add_subdirectory(libqxeditor)
add_subdirectory(tests)
add_subdirectory(tools)

#set(QX_QM_FILES ${QX_QM_FILES} ${QXWIDGETS_QM_FILES} PARENT_SCOPE)
