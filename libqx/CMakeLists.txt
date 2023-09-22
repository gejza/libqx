

set(SCRIPT_SOURCES
    src/scriptengine.cpp
    src/scriptengine.h
    src/scriptmodule.cpp
    src/scriptmodule.h

    src/io/console.cpp
    src/io/console.h
    src/io/consoletrait.cpp
    src/io/consoletrait.h

    src/dobject.cpp
    src/dobject.h
)

set(VM_SOURCES     src/vm/ast.cpp
    src/vm/ast.h
    src/vm/bindobject.cpp
    src/vm/bindobject.h
    src/vm/command.cpp
    src/vm/command.h
    src/vm/context.cpp
    src/vm/context.h
    src/vm/def.cpp
    src/vm/def.h
    src/vm/env.h
    src/vm/jsref.cpp
    src/vm/jsref.h
    src/vm/nsref.cpp
    src/vm/nsref.h
    src/vm/objref.cpp
    src/vm/objref.h
    src/vm/ref.cpp
    src/vm/ref.h
    src/vm/scanner.cpp
    src/vm/scanner.h
    src/vm/vm_env.cpp
    src/vm.cpp
    src/vm.h
)

# unix
# src/unixsignalwatcher.cpp
# src/unixsignalwatcher.h

qt_add_library(qx SHARED
    #${VM_SOURCES}
    #${SCRIPT_SOURCES}
    include/3rd/boolinq.h
    src/model/abstractmodel.cpp
    src/model/abstractmodel.h
    src/model/objectpropertymodel.h
    src/model/objectpropertymodel.cpp
    src/model/modelcolumn.h
    src/model/modelcolumn.cpp
    src/model/tablemodel.h
    src/model/tablemodel.cpp
    src/model/proxymodel.h
    src/model/proxymodel.cpp
    src/cache.cpp
    src/cache.h
    src/cbor.cpp
    src/cbor.h
    src/cl/argument.cpp
    src/cl/argument.h
    src/cl/cl_command.cpp
    src/cl/cmdargs.cpp
    src/cl/cmdargs.h
    src/cl/cmds.cpp
    src/cl/cmds.h
    src/cl/command.h
    src/cl/option.cpp
    src/cl/option.h
    src/cl/optionsdescription.cpp
    src/cl/optionsdescription.h
    src/cl/parser.cpp
    src/cl/parser.h
    src/di/mixin.cpp
    src/di/mixin.h
    src/di/traits.cpp
    src/di/traits.h
    src/exception.cpp
    src/exception.h
    src/htmlformater.cpp
    src/htmlformater.h

    src/io/inputcontrol.cpp
    src/io/inputcontrol.h
    src/io/iostream.cpp
    src/io/iostream.h
    src/io/lineblock.cpp
    src/io/lineblock.h
    src/io/lineblockrenderer.cpp
    src/io/lineblockrenderer.h
    src/io/printout.cpp
    src/io/printout.h
    src/io/printutils.cpp
    src/io/printutils.h
    src/io/stdstream.cpp
    src/io/stdstream.h
    src/io/terminput.cpp
    src/io/terminput.h
    src/libqx_global.h
    src/log.cpp
    src/log.h
    src/logprivate.cpp
    src/logprivate.h
    src/meta/data.cpp
    src/meta/data.h
    src/meta/object.cpp
    src/meta/object.h
    src/plugin.cpp
    src/plugin.h
    src/pluginmanager.cpp
    src/pluginmanager.h
    src/stats.cpp
    src/stats.h
    src/task/downloadmanager.cpp
    src/task/downloadmanager.h
    src/task/nettask.cpp
    src/task/nettask.h
    src/task/taskcontrol.cpp
    src/task/taskcontrol.h
    src/task/taskinterface.cpp
    src/task/taskinterface.h
    src/task/taskobject.cpp
    src/task/taskobject.h
    src/task/tasktimer.cpp
    src/task/tasktimer.h

    src/utils.cpp
    src/utils.h
    src/assert.h
    src/assert.cpp
)

qx_add_sources(qx PRIVATE src/string/*)

qx_generate_headers(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/qx SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src
    HEADER_MATCH src/string/*.h)


#file(GLOB CPP_INCLUDE src/O*.h)
#install(FILES ${CPP_INCLUDE} DESTINATION include/)
#file(GLOB LIB_INCLUDE src/*.h)
#install(FILES ${LIB_INCLUDE} DESTINATION include/)

target_compile_definitions(qx PRIVATE LIBQX_LIBRARY=1)
target_link_libraries(qx PUBLIC Qt6::Core Qt6::Widgets Qt6::Network Qt6::Qml)
target_include_directories(qx PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

install(TARGETS qx DESTINATION lib)
