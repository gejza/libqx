CONFIG += ordered

TEMPLATE = subdirs

SUBDIRS += \
    libqx \
	libqxwidgets \
	libqxext \

unix2 {
SUBDIRS += \
    libqxdb \

}

!notests {
SUBDIRS += \
#	tests \
#	tools

}


docs.depends = $(SOURCES)
docs.commands = doxygen
QMAKE_EXTRA_TARGETS += docs







