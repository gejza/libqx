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








