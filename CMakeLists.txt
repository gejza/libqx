cmake_minimum_required(VERSION 3.22)

project(qx VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(QtUtils)

option(ENABLE_PROPERTYBROWSER "Property browser enabled" OFF)
option(ENABLE_UNIXWATCHER "Enable unix watcher" OFF)
option(QX_BUILD_TESTS "Build QX's unit tests" ON)
option(QX_BUILD_TOOLS "Build QX's tools" ON)
option(QX_INSTALL "Install QX's header and library" ON)

add_compile_options(-fvisibility=hidden)

include(GNUInstallDirs)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Qml LinguistTools UiTools OPTIONAL_COMPONENTS WebSockets)
find_package(BerkeleyDB)
qt_standard_project_setup()

set(QX_PUBLIC_INCLUDE_DIR "include/qx")
set(QX_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(QX_TRANSLATIONS_DIR ${QX_SOURCE_DIR}/translations)

if (ENABLE_UNIXWATCHER)
    add_compile_definitions(UNIXWATCHER_ENABLED=1)
else()
    add_compile_definitions(UNIXWATCHER_ENABLED=0)
endif()

qx_check_git_info(QX WORKING_DIRECTORY ${QX_SOURCE_DIR})

add_subdirectory(libqx)
add_subdirectory(libqxwidgets)
if(BerkeleyDB_FOUND)
    add_subdirectory(libqxdb)
endif()
#set(QX_COMPONENT_DB ${DB_FOUND} PARENT_SCOPE)
add_subdirectory(libqxext)
add_subdirectory(libqxeditor)
if(QX_BUILD_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()
if(QX_BUILD_TOOLS)
	add_subdirectory(tools)
endif()

SET(INCLUDE_INSTALL_DIR include/qx)
SET(SYSCONFIG_INSTALL_DIR sysconfig)

include(CMakePackageConfigHelpers)
configure_package_config_file(
  "cmake/${PROJECT_NAME}Config.cmake.in"
  "${PROJECT_BINARY_DIR}/cmake/${PROJECT_NAME}Config.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)
write_basic_package_version_file(
  "${PROJECT_BINARY_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake"
  COMPATIBILITY SameMajorVersion
)
install(
  EXPORT qxTargets
  NAMESPACE qx::
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)
install(
  FILES
    "${PROJECT_BINARY_DIR}/cmake/${PROJECT_NAME}Config.cmake"
	"${PROJECT_BINARY_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)

print_target_properties(qx)

#set(QX_QM_FILES ${QX_QM_FILES} ${QXWIDGETS_QM_FILES} PARENT_SCOPE)

print_properties()
