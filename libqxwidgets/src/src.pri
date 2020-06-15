HEADERS += \
    $$PWD/libqxwidgets_global.h \ \
    $$PWD/mainwindow.h \
    $$PWD/tableview.h

include(ui/ui.pri)
include(dialog/dialog.pri)

!android {
HEADERS += \
    $$PWD/objectpropertybrowser.h \

SOURCES += \
    $$PWD/objectpropertybrowser.cpp \

include(qtpropertybrowser/qtpropertybrowser.pri)
}

SOURCES += \
    $$PWD/mainwindow.cpp \
    $$PWD/tableview.cpp
