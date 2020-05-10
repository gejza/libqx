HEADERS += \
    $$PWD/libqxwidgets_global.h \

include(ui/ui.pri)
include(dialog/dialog.pri)

!android {
HEADERS += \
    $$PWD/objectpropertybrowser.h \

SOURCES += \
    $$PWD/objectpropertybrowser.cpp \

include(qtpropertybrowser/qtpropertybrowser.pri)
}
