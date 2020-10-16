QT += gui qml

include(../libqx.pri)

TEMPLATE = lib
TARGET = qxdb

android {
    CONFIG += staticlib
}
else {
    DEFINES += LIBQXDB_LIBRARY
    QMAKE_LFLAGS += -rdynamic
}

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/..
}
#message ( PROJECT_TOP_BUILDDIR: '$$PROJECT_TOP_BUILDDIR' )

unix:DESTDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

INCLUDEPATH += $$PWD/../libqx/include
DEPENDPATH += $$PWD/../libqx

include(src/src.pri)

LIBS += -L$$DESTDIR -lqx -ldb

# Default rules for deployment.
unix {
    target.path = $${INSTALL_PREFIX}/lib
    LIBS += -Wl,-rpath,\'\$\$ORIGIN/.\'
}
!isEmpty(target.path): INSTALLS += target

