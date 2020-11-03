QT += core gui widgets

qtHaveModule(script) {
    QT += script
}
else {
    message("Qt Script disabled")
}

CONFIG += c++1z console
#CONFIG -= app_bundle

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

isEmpty(PROJECT_TOP_BUILDDIR) {
    PROJECT_TOP_BUILDDIR=$$shadowed($$PWD)/../..
}

QMAKE_RPATHDIR += ../lib

INCLUDEPATH += $$PWD/../../libqx/include
DEPENDPATH += $$PWD/../../libqx

INCLUDEPATH += $$PWD/../../libqxwidgets/include
DEPENDPATH += $$PWD/../../libqxwidgets

DESTDIR = $$PROJECT_TOP_BUILDDIR/bin

unix:LIBDIR = $$PROJECT_TOP_BUILDDIR/lib
win32:LIBDIR = $$DESTDIR

LIBS += -L$$LIBDIR/ -lqxwidgets -lqx

include(../../m4/m4.pri)

include(src/src.pri)



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

#mytarget.target = .buildfile
#mytarget.commands = touch $$mytarget.target
#mytarget.depends = mytarget2

#mytarget2.commands = @echo Building $$mytarget.target
#QMAKE_EXTRA_TARGETS += mytarget mytarget2

#PRE_TARGETDEPS += .buildfile

#M4_OPT = -s

new_moc.output  = mc_${QMAKE_FILE_BASE}.cpp
new_moc.commands = m4 ${M$_OPT} cpp.m4 ${QMAKE_FILE_NAME} > ${QMAKE_FILE_OUT}
#new_moc.depend_command = g++ -E -M ${QMAKE_FILE_NAME} | sed "s,^.*: ,,"
new_moc.input = MC_SOURCES
new_moc.depends = cpp.m4
new_moc.variable_out = GENERATED_SOURCES
new_moc.dependency_type = TYPE_C
new_moc.CONFIG += no_link
QMAKE_EXTRA_COMPILERS += new_moc

DISTFILES += \
    cpp.m4

