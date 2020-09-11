QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

CONFIG += c++1z

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/../..
}

#QMAKE_CXXFLAGS += --coverage
#QMAKE_LFLAGS += --coverage

QMAKE_RPATHDIR += ../lib
INCLUDEPATH += $$PWD/../../libqx/include
DEPENDPATH += $$PWD/../../libqx

SOURCES +=  tst_testscript.cpp

DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

unix:LIBDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:LIBDIR = $$DESTDIR

LIBS += -L$$LIBDIR/ -lqx


