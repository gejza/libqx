QT += gui widgets

TEMPLATE = lib
TARGET = qxwidgets

CONFIG += c++1z
CONFIG += hide_symbols

android {
    CONFIG += staticlib
}
else {
    DEFINES += LIBQXWIDGETS_LIBRARY
    QMAKE_LFLAGS += -rdynamic
}

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/..
}
#message ( PROJECT_TOP_BUILDDIR: '$$PROJECT_TOP_BUILDDIR' )

unix:DESTDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

include(src/src.pri)

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

