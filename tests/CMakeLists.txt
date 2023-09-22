
find_package(Qt6 REQUIRED COMPONENTS Test)

enable_testing(true)

qt_add_executable(qxtest_common tst_common.cpp)
add_test(NAME qxtest_common COMMAND qxtest_common)
target_link_libraries(qxtest_common PRIVATE qx Qt::Test)

qt_add_executable(qxtest_utils tst_utils.cpp)
add_test(NAME qxtest_utils COMMAND qxtest_utils)
target_link_libraries(qxtest_utils PRIVATE qx Qt::Test)

qt_add_executable(qxtest_string tst_string.cpp)
target_link_libraries(qxtest_string PRIVATE qx Qt::Test)
add_test(NAME qx-string COMMAND qxtest_string)

qt_add_executable(qxtest_lineblock core/lineblock/tst_lineblock.cpp)
add_test(NAME qxtest_lineblock COMMAND qxtest_lineblock)
target_link_libraries(qxtest_lineblock PRIVATE qx Qt::Test)

qt_add_executable(qxtest_testqx qxtest/tst_testqx.cpp)
add_test(NAME qxtest_testqx COMMAND qxtest_testqx)
target_link_libraries(qxtest_testqx PRIVATE qx Qt::Test)

qt_add_executable(qxtest_db qxdbtest/tst_testqxdb.cpp)
add_test(NAME qxtest_db COMMAND qxtest_db)
target_link_libraries(qxtest_db PRIVATE qx qxdb db Qt::Test)

if(ENABLE_SCRIPT)
add_executable(qxtest qxtest/tst_testqx.cpp)
add_test(NAME qxtest COMMAND qxtest)
target_link_libraries(qxtest PRIVATE Qt::Test qx)
endif()

