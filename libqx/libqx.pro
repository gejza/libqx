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
CONFIG += c++11

#CONFIG += object_parallel_to_source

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

# Default rules for deployment.
unix {
    target.path = $${INSTALL_PREFIX}/lib
}
!isEmpty(target.path): INSTALLS += target

header_files.files = $$HEADERS
header_files.path = $${INSTALL_PREFIX}/include/qx
INSTALLS += header_files


