# -*- cmake -*-

# - Find BerkeleyDB
# Find the BerkeleyDB includes and library
# This module defines
#  BerkeleyDB_INCLUDE_DIR, where to find db.h, etc.
#  BerkeleyDB_LIBRARIES, the libraries needed to use BerkeleyDB.
#  BerkeleyDB_FOUND, If false, do not try to use BerkeleyDB.
# also defined, but not for general use are
#  BerkeleyDB_LIBRARY, where to find the BerkeleyDB library.

if(BerkeleyDB_FIND_COMPONENTS AND NOT BerkeleyDB_FIND_QUIETLY)
  message(AUTHOR_WARNING
    "BerkeleyDB does not provide any COMPONENTS.  Calling\n"
    "  find_package(BerkeleyDB COMPONENTS ...)\n"
    "will always fail."
    )
endif()

set(BerkeleyDB_DIR "${BerkeleyDB_ROOT}"
        CACHE
        PATH
        "Root directory to look in")

set(_BerkeleyDB_SEARCHES)

# Search ZLIB_ROOT first if it is set.
if(BerkeleyDB_DIR)
  set(_BerkeleyDB_SEARCH_ROOT PATHS ${BerkeleyDB_DIR} NO_DEFAULT_PATH)
  list(APPEND _BerkeleyDB_SEARCHES _BerkeleyDB_SEARCH_ROOT)
endif()

set(_BerkeleyDB_SEARCH_NORMAL
	PATHS "/usr")
list(APPEND _BerkeleyDB_SEARCHES _BerkeleyDB_SEARCH_NORMAL)

message(CHECK_START "Finding BerkeleyDB")

foreach(search ${_BerkeleyDB_SEARCHES})
    find_path(BerkeleyDB_INCLUDE_DIR NAMES db.h ${${search}} PATH_SUFFIXES include)
endforeach()

#message(INFO "Include dir ${BerkeleyDB_INCLUDE_DIR}/db.h")

foreach(search ${_BerkeleyDB_SEARCHES})
    find_library(BerkeleyDB_LIBRARY NAMES db ${${search}} PATH_SUFFIXES lib)
endforeach()

mark_as_advanced(BerkeleyDB_INCLUDE_DIR)

if(BerkeleyDB_INCLUDE_DIR AND EXISTS "${BerkeleyDB_INCLUDE_DIR}/db.h")
	message(STATUS "Parse ${BerkeleyDB_INCLUDE_DIR}/db.h")
  #file(STRINGS "${BerkeleyDB_INCLUDE_DIR}/db.h" BerkeleyDB_H REGEX "^#define DB_VERSION \"[^\"]*\"$")
  file(STRINGS "${BerkeleyDB_INCLUDE_DIR}/db.h" BerkeleyDB_H REGEX ".*DB_VERSION.*")
  if(BerkeleyDB_H MATCHES "DB_VERSION_MAJOR.*([0-9]+)")
    set(BerkeleyDB_VERSION_MAJOR "${CMAKE_MATCH_1}")
  else()
    set(BerkeleyDB_VERSION_MAJOR "")
  endif()
  if(BerkeleyDB_H MATCHES "DB_VERSION_MINOR[ \t]+([0-9]+)")
    set(BerkeleyDB_VERSION_MINOR "${CMAKE_MATCH_1}")
  else()
    set(BerkeleyDB_VERSION_MINOR "")
  endif()
  if(BerkeleyDB_H MATCHES "DB_VERSION_PATCH.*([0-9]+)")
    set(BerkeleyDB_VERSION_PATCH "${CMAKE_MATCH_1}")
  else()
    set(BerkeleyDB_VERSION_PATCH "")
  endif()
  if(BerkeleyDB_H MATCHES "DB_VERSION_STRING.*\"([^\"]*)\"")
    set(BerkeleyDB_VERSION_STRING "${CMAKE_MATCH_1}")
  else()
    set(BerkeleyDB_VERSION_STRING "")
  endif()
  set(BerkeleyDB_MAJOR_VERSION "${BerkeleyDB_VERSION_MAJOR}")
  set(BerkeleyDB_MINOR_VERSION "${BerkeleyDB_VERSION_MINOR}")
  set(BerkeleyDB_PATCH_VERSION "${BerkeleyDB_VERSION_PATCH}")
  set(BerkeleyDB_VERSION "${BerkeleyDB_VERSION_STRING}")
endif()

include(FindPackageHandleStandardArgs)


find_package_handle_standard_args(BerkeleyDB REQUIRED_VARS BerkeleyDB_LIBRARY BerkeleyDB_INCLUDE_DIR
                            VERSION_VAR BerkeleyDB_VERSION HANDLE_COMPONENTS)

if(BerkeleyDB_FOUND)
    set(BerkeleyDB_INCLUDE_DIRS ${BerkeleyDB_INCLUDE_DIR})
    if(NOT BerkeleyDB_LIBRARIES)
      set(BerkeleyDB_LIBRARIES ${BerkeleyDB_LIBRARY})
    endif()

    if(NOT TARGET BerkeleyDB::db)
          add_library(BerkeleyDB::db UNKNOWN IMPORTED)
          set_target_properties(BerkeleyDB::db PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${BerkeleyDB_INCLUDE_DIRS}")
           set_property(TARGET BerkeleyDB::db APPEND PROPERTY
              IMPORTED_LOCATION "${BerkeleyDB_LIBRARY}")
    endif()
endif()


if (BerkeleyDB_FOUND)
   message(CHECK_PASS "Found BerkeleyDB: ${BerkeleyDB_INCLUDE_DIRS} ${BerkeleyDB_LIBRARIES}")
else (BerkeleyDB_FOUND)
   message(CHACK_FAIL "Could not find BerkeleyDB library")
endif ()

if(BerkeleyDB_FOUND)
        mark_as_advanced(BerkeleyDB_DIR)
endif()

