QT += gui qml

qtHaveModule(script) {
    QT += script
}
else {
    message("Qt Script disabled")
}
qtHaveModule(scripttools): QT += scripttools

include(../libqx.pri)

TEMPLATE = lib
TARGET = qx
CONFIG += c++17

#CONFIG += object_parallel_to_source

android {
    CONFIG += staticlib
}
else {
    DEFINES += LIBQX_LIBRARY
unix {
    QMAKE_LFLAGS += -rdynamic
}
}

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/..
}
#message ( PROJECT_TOP_BUILDDIR: '$$PROJECT_TOP_BUILDDIR' )

#QMAKE_CXXFLAGS += -Werror

unix:DESTDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

include(src/src.pri)

# Default rules for deployment.
unix {
    target.path = $${INSTALL_PREFIX}/lib
}
!isEmpty(target.path): INSTALLS += target

isEmpty(target.path):message("No install path")

