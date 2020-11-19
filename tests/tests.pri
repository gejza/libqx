QT += testlib

CONFIG += qt console warn_on depend_includepath testcase
TEMPLATE = app

CONFIG += c++1z

isEmpty(TOP_BUILDDIR) {
    TOP_BUILDDIR=$$shadowed($$PWD)/../..
}
isEmpty(TOP_SRCDIR) {
    TOP_SRCDIR=$$PWD/../..
}

#QMAKE_CXXFLAGS += --coverage
#QMAKE_LFLAGS += --coverage
QMAKE_RPATHDIR += ../lib

INCLUDEPATH += $$TOP_SRCDIR/libqx/include
DEPENDPATH += $$TOP_SRCDIR/libqx

DESTDIR = $$TOP_BUILDDIR/tests

unix:LIBDIR = $$TOP_BUILDDIR/lib
win32:LIBDIR = $$DESTDIR

LIBS += -L$$LIBDIR/ -lqx

