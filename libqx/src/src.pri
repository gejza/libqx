HEADERS += \
    $$PWD/abstractmodel.h \
    $$PWD/cache.h \
    $$PWD/cbor.h \
    $$PWD/dobject.h \
    $$PWD/exception.h \
    $$PWD/htmlformater.h \
    $$PWD/libqx_global.h \
    $$PWD/log.h \
    $$PWD/logprivate.h \
    $$PWD/plugin.h \
    $$PWD/pluginmanager.h \
    $$PWD/scriptengine.h \
    $$PWD/scriptmodule.h \
    $$PWD/stats.h \
    $$PWD/unixsignalwatcher.h \
    $$PWD/utils.h \
    $$PWD/vm.h

SOURCES += \
    $$PWD/abstractmodel.cpp \
    $$PWD/cache.cpp \
    $$PWD/cbor.cpp \
    $$PWD/dobject.cpp \
    $$PWD/exception.cpp \
    $$PWD/htmlformater.cpp \
    $$PWD/scriptengine.cpp \
    $$PWD/scriptmodule.cpp \
    $$PWD/stats.cpp \
    $$PWD/utils.cpp \
    $$PWD/vm.cpp

signalwatch {
SOURCES += \
    $$PWD/unixsignalwatcher.cpp \
}

include(ui/ui.pri)
include(io/io.pri)
include(vm/vm.pri)
include(meta/meta.pri)
include(cl/cl.pri)
include(di/di.pri)
include(task/task.pri)

qtHaveModule(script) {
include(script/script.pri)
}

!android {
SOURCES += \
        $$PWD/log.cpp \
	$$PWD/logprivate.cpp \
	$$PWD/plugin.cpp \
	$$PWD/pluginmanager.cpp \


}

