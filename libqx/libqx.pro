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

isEmpty(target.path):message("No install path")

# copies the given files to the destination directory
defineTest(copyToDestDir) {
    files = $$1
    dir = $$2
    # replace slashes in destination path for Windows
    win32:dir ~= s,/,\\,g

    for(file, files) {
        # replace slashes in source path for Windows
        win32:file ~= s,/,\\,g

        INSTALL_HDR += $$QMAKE_COPY_DIR $$shell_quote($$file) $$shell_quote($$dir) $$escape_expand(\\n\\t)
    }

    export(INSTALL_HDR)
}
copyToDestDir($$HEADERS, $$INSTALL_PREFIX/hdr/)
message($$INSTALL_HDR)

#header_files.CONFIG += no_default_install

header_files.files = $$HEADERS
header_files.path = $${INSTALL_PREFIX}/include/qx
header_files.extra = $$INSTALL_HDR
INSTALLS += header_files


