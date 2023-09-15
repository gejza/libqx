
find_package(Qt6 REQUIRED COMPONENTS Test)

enable_testing(true)

add_executable(core core/lineblock/tst_lineblock.cpp)
add_test(NAME core COMMAND core)
target_link_libraries(core PRIVATE Qt::Test qx)

if(ENABLE_SCRIPT)
add_executable(qxtest qxtest/tst_testqx.cpp)
add_test(NAME qxtest COMMAND qxtest)
target_link_libraries(qxtest PRIVATE Qt::Test qx)
endif()
