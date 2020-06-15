CONFIG += ordered

TEMPLATE = subdirs

SUBDIRS += \
    libqx \
	libqxwidgets \
	libqxext \

!android {
SUBDIRS += \
    libqxdb \
	tests \
	tools


}










