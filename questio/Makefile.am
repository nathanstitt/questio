## Source directory

SUBDIRS = store util

h_sources = questio.h

cc_sources = do_nothing.cc

library_includedir=$(includedir)/$(GENERIC_LIBRARY_NAME)
library_include_HEADERS = $(h_sources)

INCLUDES = -I$(top_srcdir)

INCLUDES = -I$(top_srcdir)

lib_LTLIBRARIES = libquestio.la

libquestio_la_LIBADD= -lgc \
	store/libstore.la \
	util/libutil.la

libquestio_la_SOURCES= $(h_sources) $(cc_sources)

libquestio_la_LDFLAGS= -version-info $(GENERIC_LIBRARY_VERSION) -release $(GENERIC_RELEASE)


