

add_library(qxdb
    src/db/dbt.h
    src/db/dbtablemodel.cpp
    src/db/dbenv.cpp
    src/db/dbenvprivate.cpp
    src/db/dbenv.h
    src/db/dbenvprivate.h
    src/db/dbt.cpp
    src/db/dbtablemodel.h
    src/libqxdb_global.h
)

target_compile_definitions(qxdb PRIVATE LIBQXDB_LIBRARY=1)
target_link_libraries(qxdb PUBLIC qx Qt6::Core db)#BerkeleyDB::db)
target_include_directories(qxdb INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
