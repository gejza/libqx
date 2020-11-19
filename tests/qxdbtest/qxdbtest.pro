QT -= gui
CONFIG -= app_bundle

TARGET = tst_qxdb

include(../tests.pri)
INCLUDEPATH += $$QX_SRCDIR/libqxdb/include
DEPENDPATH += $$QX_SRCDIR/libqxdb
LIBS += -lqxdb

SOURCES +=  tst_testqxdb.cpp


