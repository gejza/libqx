cmake_minimum_required(VERSION 3.16)

project(libqx VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Qml)
qt_standard_project_setup()

set(ENABLE_UNIXWATCHER OFF)
if (ENABLE_UNIXWATCHER)
    add_compile_definitions(-DUNIXWATCHER_ENABLED=1)
endif()

add_subdirectory(libqx)
add_subdirectory(libqxwidgets)
if(UNIX)
    add_subdirectory(libqxdb)
endif()
add_subdirectory(libqxext)
add_subdirectory(libqxeditor)
add_subdirectory(tests)
add_subdirectory(tools)
