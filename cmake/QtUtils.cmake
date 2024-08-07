
include(CMakePrintHelpers)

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
            #set_source_files_properties(${target_header} PROPERTIES GENERATED)
        endif()
    endforeach()

endfunction()

function(qx_install_headers)
	cmake_parse_arguments(QX_ARG "" "SOURCE;DESTINATION" "" ${ARGV})  # Argumenty předané funkci
	if (${QX_ARG_SOURCE} STREQUAL "")
		message(FATAL_ERROR "unexpected: missing SOURCE")
	endif()
	message("Install header: ${src_headers} ${QX_ARG_SOURCE}")
	file(GLOB_RECURSE src_headers ${QX_ARG_SOURCE}/*.h)

	foreach(src_header ${src_headers})
		cmake_path(RELATIVE_PATH src_header BASE_DIRECTORY ${QX_ARG_SOURCE} OUTPUT_VARIABLE base_header)
		#cmake_path(APPEND target_header ${QX_ARG_DESTINATION} ${base_header})
		cmake_path(GET base_header PARENT_PATH base_header_dir)
		message("Install header: ${src_header} ${base_header_dir}")
		install(FILE ${src_header} DESTINATION ${QX_ARG_DESTINATION}/${target_header_dir})
	endforeach()
endfunction()

function(qx_check_git_info PREFIX)
    cmake_parse_arguments(PARSE_ARGV 1 _QX_GIT "" "WORKING_DIRECTORY" "")
    #block(SCOPE_FOR VARIABLES)
        execute_process(
                    COMMAND git log -1 --format=%h
                    WORKING_DIRECTORY ${_QX_GIT_WORKING_DIRECTORY}
                    OUTPUT_VARIABLE git_hash
                    OUTPUT_STRIP_TRAILING_WHITESPACE
                    )
        message("Check git hash for directory ${_QX_GIT_WORKING_DIRECTORY} ${${PREFIX}_GIT_HASH}")
        set(${PREFIX}_GIT_HASH ${git_hash} PARENT_SCOPE)
        return(PROPAGATE ${${PREFIX}_GIT_HASH})
    #endblock()
endfunction()

function(print_properties)
    get_cmake_property(_variableNames VARIABLES)
    foreach (_variableName ${_variableNames})
        message(STATUS "${_variableName}=${${_variableName}}")
    endforeach()
    #cmake_print_variables(${_variableNames})
endfunction()

function(print_target_properties target)
    if(NOT TARGET ${target})
      message(STATUS "There is no target named '${target}'")
      return()
    endif()

    foreach(property ${CMAKE_PROPERTY_LIST})
        string(REPLACE "<CONFIG>" "${CMAKE_BUILD_TYPE}" property ${property})

        # Fix https://stackoverflow.com/questions/32197663/how-can-i-remove-the-the-location-property-may-not-be-read-from-target-error-i
        if(property STREQUAL "LOCATION" OR property MATCHES "^LOCATION_" OR property MATCHES "_LOCATION$")
            continue()
        endif()

        get_property(was_set TARGET ${target} PROPERTY ${property} SET)
        if(was_set)
            get_target_property(value ${target} ${property})
            message("${target} ${property} = ${value}")
        endif()
    endforeach()
endfunction()
