if(ENABLE_SCRIPT)
add_executable(qxconsole qxconsole/src/main.cpp qxconsole/src/mainwindow.cpp qxconsole/src/mainwindow.h)
target_link_libraries(qxconsole PRIVATE qx qxwidgets)
endif()

add_executable(qxdemo qxdemo/src/main.cpp qxdemo/src/mainwindow.cpp qxdemo/src/mainwindow.h)
target_link_libraries(qxdemo PRIVATE qx qxwidgets)

add_executable(qxdemo2 qxdemo/main.cpp qxdemo/mainwindow.cpp qxdemo/mainwindow.h qxdemo/mainwindow.ui)
target_link_libraries(qxdemo2 PRIVATE qx qxwidgets)
