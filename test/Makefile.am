

bin_PROGRAMS = test

h_sources  = test_dir.h
cc_sources = test.cc test_dir.cc

test_SOURCES =  $(h_sources) $(cc_sources)

INCLUDES = -I$(top_srcdir)

EXTRA_DIST =

LDADD = \
store/libstoretest.la \
../$(GENERIC_LIBRARY_NAME)/.libs/libquestio.a \
-lcppunit -ldl -lgc \