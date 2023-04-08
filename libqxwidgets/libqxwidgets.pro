QT += gui widgets qml

TEMPLATE = lib
TARGET = qxwidgets

include(../libqx.pri)

android {
    CONFIG += staticlib
}
else {
    DEFINES += LIBQXWIDGETS_LIBRARY
unix {
    QMAKE_LFLAGS += -rdynamic
}
}
#QMAKE_CFLAGS += -mbig-obj
#QMAKE_CXXFLAGS += -Wa,-mbig-obj

INCLUDEPATH += $$PWD/../libqx/include
DEPENDPATH += $$PWD/../libqx


unix:DESTDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

LIBS += -L$$DESTDIR -lqx

include(src/src.pri)

# Default rules for deployment.
unix {
    target.path = $${INSTALL_PREFIX}/lib
}
!isEmpty(target.path): INSTALLS += target



