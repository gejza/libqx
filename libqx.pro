CONFIG += ordered

TEMPLATE = subdirs

SUBDIRS += \
    libqx \
	libqxwidgets \
	libqxext \

!android {
SUBDIRS += \
    libqxdb \

}

!notests {
SUBDIRS += \
	tests \
	tools

}


docs.depends = $(SOURCES)
docs.commands = doxygen
QMAKE_EXTRA_TARGETS += docs







