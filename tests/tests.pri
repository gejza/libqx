QT += testlib

CONFIG += qt console warn_on depend_includepath testcase
TEMPLATE = app

CONFIG += c++17

isEmpty(TOP_BUILDDIR) {
    TOP_BUILDDIR=$$shadowed($$PWD)/..
}
isEmpty(QX_SRCDIR) {
    QX_SRCDIR=$$PWD/..
}

coverage {
    QMAKE_CXXFLAGS += -fprofile-arcs -ftest-coverage
	QMAKE_LDFLAGS += -fprofile-arcs -ftest-coverage
	LIBS += -lgcov
}

#QMAKE_CXXFLAGS += --coverage
#QMAKE_LFLAGS += --coverage
QMAKE_RPATHDIR += ../lib

INCLUDEPATH += $$QX_SRCDIR/libqx/include
DEPENDPATH += $$QX_SRCDIR/libqx

DESTDIR = $$TOP_BUILDDIR/tests

unix:LIBDIR = $$TOP_BUILDDIR/lib
win32:LIBDIR = $$DESTDIR

LIBS += -L$$LIBDIR/ -lqx

