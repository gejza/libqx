HEADERS += \
    $$PWD/console.h \
    $$PWD/libqx_global.h \
    $$PWD/log.h \
    $$PWD/objref.h \
    $$PWD/plugin.h \
    $$PWD/pluginmanager.h \
    $$PWD/scriptengine.h \
    $$PWD/scriptmodule.h \
    $$PWD/utils.h \
    $$PWD/vm.h

SOURCES += \
    $$PWD/console.cpp \
    $$PWD/log.cpp \
    $$PWD/objref.cpp \
    $$PWD/plugin.cpp \
    $$PWD/pluginmanager.cpp \
    $$PWD/scriptengine.cpp \
    $$PWD/scriptmodule.cpp \
    $$PWD/utils.cpp \
    $$PWD/vm.cpp

include(ui/ui.pri)
with-db {
include(db/db.pri)
}
