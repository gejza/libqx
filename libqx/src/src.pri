HEADERS += \
    $$PWD/abstractmodel.h \
    $$PWD/cbor.h \
    $$PWD/console.h \
    $$PWD/consoletrait.h \
    $$PWD/dobject.h \
    $$PWD/htmlformater.h \
    $$PWD/iostream.h \
    $$PWD/libqx_global.h \
    $$PWD/log.h \
    $$PWD/logprivate.h \
    $$PWD/plugin.h \
    $$PWD/pluginmanager.h \
    $$PWD/scriptengine.h \
    $$PWD/scriptmodule.h \
    $$PWD/stdstream.h \
    $$PWD/utils.h \
    $$PWD/vm.h

SOURCES += \
    $$PWD/abstractmodel.cpp \
    $$PWD/cbor.cpp \
    $$PWD/consoletrait.cpp \
    $$PWD/dobject.cpp \
    $$PWD/htmlformater.cpp \
    $$PWD/iostream.cpp \
    $$PWD/scriptengine.cpp \
    $$PWD/scriptmodule.cpp \
    $$PWD/utils.cpp \
    $$PWD/vm.cpp

include(ui/ui.pri)
include(vm/vm.pri)
include(meta/meta.pri)
include(cl/cl.pri)
include(di/di.pri)
include(script/script.pri)

!android {
SOURCES += \
    $$PWD/console.cpp \
	$$PWD/log.cpp \
	$$PWD/logprivate.cpp \
	$$PWD/plugin.cpp \
	$$PWD/pluginmanager.cpp \
	$$PWD/stdstream.cpp \


}

