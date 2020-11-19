QT -= gui
CONFIG -= app_bundle

INCLUDEPATH += $$TOP_SRCDIR/libqxdb/include
DEPENDPATH += $$TOP_SRCDIR/libqxdb
LIBS += -lqxdb

include(../tests.pri)
SOURCES +=  tst_testqxdb.cpp


