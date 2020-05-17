HEADERS += \
    $$PWD/console.h \
    $$PWD/libqx_global.h \
    $$PWD/log.h \
    $$PWD/plugin.h \
    $$PWD/pluginmanager.h \
    $$PWD/scriptengine.h \
    $$PWD/scriptmodule.h \
    $$PWD/utils.h

SOURCES += \
    $$PWD/console.cpp \
    $$PWD/log.cpp \
    $$PWD/plugin.cpp \
    $$PWD/pluginmanager.cpp \
    $$PWD/scriptengine.cpp \
    $$PWD/scriptmodule.cpp \
    $$PWD/utils.cpp

include(ui/ui.pri)
with-db {
include(db/db.pri)
}
