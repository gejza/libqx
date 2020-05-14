QT += gui qml

include(../libqx.pri)

TEMPLATE = lib
TARGET = qx

android {
    CONFIG += staticlib
}
else {
    DEFINES += LIBQX_LIBRARY
    QMAKE_LFLAGS += -rdynamic
}

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/..
}
#message ( PROJECT_TOP_BUILDDIR: '$$PROJECT_TOP_BUILDDIR' )

unix:DESTDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

include(src/src.pri)

with-db {
LIBS += -ldb
}

# Default rules for deployment.
unix {
    target.path = $${INSTALL_PREFIX}/lib
}
!isEmpty(target.path): INSTALLS += target

