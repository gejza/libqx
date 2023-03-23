set(ENABLE_UNIXWATCHER OFF)
if (ENABLE_UNIXWATCHER)
    add_compile_definitions(-DUNIXWATCHER_ENABLED=1)
endif()

add_subdirectory(libqx)
add_subdirectory(libqxwidgets)
add_subdirectory(tests)
add_subdirectory(tools)
