
dnl --------------------------------
dnl Initialization macros.
dnl --------------------------------

AC_INIT(questio/questio.h)
AM_CONFIG_HEADER(config.h)

dnl -----------------------------------------------
dnl Package name and version number (user defined)
dnl -----------------------------------------------

GENERIC_LIBRARY_NAME=questio

#release versioning
GENERIC_MAJOR_VERSION=0
GENERIC_MINOR_VERSION=3
GENERIC_MICRO_VERSION=0

#API version (often = GENERIC_MAJOR_VERSION.GENERIC_MINOR_VERSION)
GENERIC_API_VERSION=1.0
AC_SUBST(GENERIC_API_VERSION)

#shared library versioning
GENERIC_LIBRARY_VERSION=1:2:0
#                       | | |
#                +------+ | +---+
#                |        |     |
#             current:revision:age
#                |        |     |
#                |        |     +- increment if interfaces have been added
#                |        |        set to zero if interfaces have been removed
#                                  or changed
#                |        +- increment if source code has changed
#                |           set to zero if current is incremented
#                +- increment if interfaces have been added, removed or changed


dnl --------------------------------
dnl Package name and version number
dnl --------------------------------

AC_SUBST(GENERIC_LIBRARY_VERSION)

PACKAGE=$GENERIC_LIBRARY_NAME
AC_SUBST(GENERIC_LIBRARY_NAME)

GENERIC_VERSION=$GENERIC_MAJOR_VERSION.$GENERIC_MINOR_VERSION.$GENERIC_MICRO_VERSION
GENERIC_RELEASE=$GENERIC_MAJOR_VERSION.$GENERIC_MINOR_VERSION
AC_SUBST(GENERIC_RELEASE)
AC_SUBST(GENERIC_VERSION)

VERSION=$GENERIC_VERSION

AM_INIT_AUTOMAKE($PACKAGE, $VERSION, no-define)

CXXFLAGS="$CXXFLAGS -Wall"

dnl -----------------------------------------------
dnl Checks for programs.
dnl -----------------------------------------------
AM_PROG_LIBTOOL
AM_SANITY_CHECK
AC_C_CONST
AC_C_INLINE
AC_FUNC_MALLOC
AC_FUNC_REALLOC
AC_PROG_AWK
AC_STRUCT_TM
AC_TYPE_SIZE_T

AC_PROG_CC
AC_PROG_CXX
AM_PROG_LIBTOOL
AM_SANITY_CHECK

AC_LANG_CPLUSPLUS

dnl -----------------------------------------------
dnl Checks for header files
dnl -----------------------------------------------
AC_HEADER_DIRENT
AC_HEADER_STDC
AC_CHECK_HEADERS([argz.h fcntl.h limits.h malloc.h memory.h stddef.h stdlib.h string.h strings.h sys/timeb.h unistd.h])

dnl -----------------------------------------------
dnl Check for functions
dnl -----------------------------------------------
AC_CHECK_FUNCS([gcvt memmove memset sqrt strchr strdup strrchr])

dnl -----------------------------------------------
dnl enable debug argument to configure
dnl -----------------------------------------------
AH_TEMPLATE([DEBUG],[ enable building with -g ] )

AC_ARG_ENABLE(debug,
     [  --enable-debug          Turn on debugging],
     [debug=true],[debug=false])

if test x$debug = xtrue; then
	AC_DEFINE_UNQUOTED(DEBUG, 1)
	CXXFLAGS="$CXXFLAGS -g"
fi

dnl -----------------------------------------------
dnl enable garbage collection debug argument to configure
dnl GC_DEBUG
dnl -----------------------------------------------
AH_TEMPLATE([GC_DEBUG],[ enable garbage collection debug ] )

AC_ARG_ENABLE(gc_debug,
     [  --enable-gc_debug          Turn on garbage collection debugging],
     [gc_debug=true],[gc_debug=false])

if test x$gc_debug = xtrue; then
	AC_DEFINE_UNQUOTED(GC_DEBUG, 1)
fi
dnl -----------------------------------------------
dnl enable test suite
dnl -----------------------------------------------

AC_ARG_ENABLE(tests,
     [  --enable-tests        Make test program],
     [tests=true],[tests=false])

AM_CONDITIONAL(MAKE_TESTS, test x$tests = xtrue)
AC_SUBST(MAKE_TESTS)
if test x$tests = xtrue; then
	AM_PATH_CPPUNIT( 1.9.0,tests=true,tests=false )
	AM_CONDITIONAL(HAVE_CPPUNIT, test "$CPPUNIT_LIBS")
	MAYBE_TESTS=test
else
	MAYBE_TESTS=
fi
AC_SUBST(MAYBE_TESTS)

dnl -----------------------------------------------
dnl enable creating docs
dnl -----------------------------------------------

AC_ARG_ENABLE(docs,
     [  --enable-docs        Make test program],
     [docs=true],[docs=false])

AM_CONDITIONAL(MAKE_DOCS, test x$docs = xtrue)
AC_SUBST(MAKE_DOCS)

if test x$docs = xdocs; then
	MAYBE_DOCS=docs
else
	MAYBE_DOCS=
fi
AC_SUBST(MAYBE_DOCS)

AC_LANG_CPLUSPLUS

dnl -----------------------------------------------
dnl Generates Makefile's, configuration files and scripts
dnl -----------------------------------------------

AC_OUTPUT(Makefile \
        questio.pc \
        questio/Makefile \
	questio/store/Makefile \
	questio/util/Makefile \
	test/Makefile \
	test/store/Makefile
	
)


dnl	test/Makefile \
dnl	docs/doxygen.conf \
dnl	docs/Makefile

