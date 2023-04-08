add_library(qxext
    src/libqxext_global.h
    src/rpc/server.h
    src/rpc/client.h
    src/rpc/client.cpp
    src/rpc/server.cpp
)

target_compile_definitions(qxext PRIVATE LIBQXEXT_LIBRARY=1)
target_link_libraries(qxext PUBLIC qx Qt6::Core Qt6::WebSockets)
target_include_directories(qxext INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
