
function(addTranslate TARGET SRC_DIR)
    message("Translate: ${TARGET}")
    file(GLOB_RECURSE ALL_SOURCES
      "${SRC_DIR}/*.cpp"
      "${SRC_DIR}/*.h"
      "${SRC_DIR}/*.ui")

    qt_add_lupdate(${TARGET}
        TS_FILES "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET}_en.ts"
        SOURCES ${ALL_SOURCES}
        #INCLUDE_DIRECTORIES "${CMAKE_BINARY_DIR}/src/librssguard"
        OPTIONS "-no-obsolete")
endfunction()

function(qx_add_sources TARGET)
    cmake_parse_arguments(PARSE_ARGV 1 QX_ADD_SOURCES "" "" "PRIVATE;INTERFACE;RESOURCES;IGNORE_FILES")  # Argumenty předané funkci

    #message("PRIVATE: ${QX_ADD_SOURCES_PRIVATE}")
    #message("INTERFACE: ${QX_ADD_SOURCES_INTERFACE}")
    #message("IGNORE_FILES: ${QX_ADD_SOURCES_IGNORE_FILES}")

    #set(SOURCE_FILES)
    foreach(dirname ${QX_ADD_SOURCES_PRIVATE})
        file(GLOB_RECURSE curr_sources RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${dirname})
        #message("V dir: ${dirname} nalezeno ${curr_sources}")
        #foreach(src ${curr_sources})
        #    foreach(ign ${QX_ADD_SOURCES_IGNORE_FILES})
        #        if (${src} PATH_EQUAL ${ign})
        #            message("Ignore ${src} ${ign}")
        #            list(REMOVE_ITEM curr_sources ${src})
        #        endif()
        #    endforeach()
        #endforeach()
        list(REMOVE_ITEM curr_sources ${QX_ADD_SOURCES_IGNORE_FILES})
        #list(APPEND SOURCE_FILES ${curr_sources})
        target_sources(${TARGET} PRIVATE ${curr_sources})
    endforeach()
    foreach(dirname ${QX_ADD_SOURCES_INTERFACE})
        file(GLOB_RECURSE curr_sources RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${dirname})
        list(REMOVE_ITEM curr_sources ${QX_ADD_SOURCES_IGNORE_FILES})
        target_sources(${TARGET} INTERFACE ${curr_sources})
    endforeach()
    target_sources(${TARGET} PRIVATE ${QX_ADD_SOURCES_RESOURCES})
endfunction()

function(qx_generate_headers)
    cmake_parse_arguments(QX_GEN_HEADERS "" "INCLUDE_DIR;SRC_DIR" "HEADERS;HEADER_MATCH" ${ARGV})  # Argumenty předané funkci
    #message("M: ${QX_GEN_HEADERS_HEADER_MATCH}")

    #message("I: ${QX_GEN_HEADERS_INCLUDE_DIR}")
    #message("S: ${QX_GEN_HEADERS_SRC_DIR}")

    foreach(header_dir ${QX_GEN_HEADERS_HEADER_MATCH})
        #message("search: ${header_dir} ${QX_GEN_HEADERS_SRC_DIR}")
        file(GLOB_RECURSE src_headers ${header_dir})
        #message("search: ${src_headers}")
        list(APPEND QX_GEN_HEADERS_HEADERS ${src_headers})
    endforeach()
    #message("H: ${QX_GEN_HEADERS_HEADERS}")

    foreach(src_header ${QX_GEN_HEADERS_HEADERS})
        cmake_path(RELATIVE_PATH src_header BASE_DIRECTORY ${QX_GEN_HEADERS_SRC_DIR} OUTPUT_VARIABLE base_header)
        cmake_path(APPEND target_header ${QX_GEN_HEADERS_INCLUDE_DIR} ${base_header})
        if(NOT EXISTS ${target_header})
            cmake_path(GET target_header PARENT_PATH target_header_dir)
            cmake_path(RELATIVE_PATH src_header BASE_DIRECTORY ${target_header_dir} OUTPUT_VARIABLE PATH_TO_SRC)
            message("Generate header: ${target_header} ${PATH_TO_SRC}")
            configure_file(${CMAKE_CURRENT_FUNCTION_LIST_DIR}/header.h.in ${target_header} @ONLY)
        endif()
    endforeach()

endfunction()
