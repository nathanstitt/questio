## store directory

h_sources = lock.h file_lock.h ram_directory.h fs_directory.h

cc_sources = lock.cc file_lock.cc ram_directory.cc fs_directory.cc

#Install the headers in a versioned directory - e.g. examplelib-1.0:
library_includedir=$(includedir)/$(GENERIC_LIBRARY_NAME)/store
library_include_HEADERS = $(h_sources)

INCLUDES = -I$(top_srcdir)

noinst_LTLIBRARIES=libstore.la

libstore_la_SOURCES= $(h_sources) $(cc_sources)