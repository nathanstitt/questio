/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_std_header_
#define _questio_std_header_

//#define _NOTMULTITHREAD //if multi-threading not required

//Data types: 
//#define _UNICODE
//-------------------------------


//STD Includes
#include <ctype.h>
#include <map>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <vector>
#include <stdexcept>
#include <fcntl.h> //file constants, also will include io.
#include <stdio.h> 
#include <iostream>

//misc options
#define LUCENE_STREAM_BUFFER_SIZE 1024
#define LUCENE_WRITER_INDEX_INTERVAL 128
#define LUCENE_SCORE_CACHE_SIZE 32
#define CHAR_RADIX 36
#define USE_INFO_STREAM 0


//Common data types
#define l_byte_t unsigned char
#define int_t long //4 bytes signed
#define float_t float
#define double_t double
#define uint_t unsigned long
#define floatSquareRoot sqrt
#define floatLog log


//windows attributes - avoids having to include windows.h
//todo2: this should be defined on a per platform basis???
#ifdef PATH_MAX
#  define MAX_PATH PATH_MAX
# else
#  define MAX_PATH 256    /* Should be safe for any weird systems that do not define it */
# endif
#ifndef FILE_ATTRIBUTE_DIRECTORY
#define FILE_ATTRIBUTE_DIRECTORY	16
#endif

//error catching
#define _TRY try
#define _FINALLY(x) catch(...){ x; throw; } x //note, doesn't code in x if a normal return occurs

# define _THROWC(y) throw THROW_TYPE(y)

//Multi-tread support
#ifndef _NOTMULTITHREAD
    struct mutex{
    	int locked;
    	mutex(){
    		locked=0;
    	}
    };
    #define DEFINE_MUTEX mutex
    #define LOCK_MUTEX(x) while ( x.locked != 0 );x.locked = 1 //wait till unlocked, then lock
    #ifdef _DEBUG
    	#define UNLOCK_MUTEX(x) if ( x.locked == 1 ) x.locked = 0; else _THROWC( "Mutex wasn't locked")
    #else
    	#define UNLOCK_MUTEX(x) x.locked = 0
    #endif
#else
    #define DEFINE_MUTEX(x)
    #define LOCK_MUTEX(x)
    #define UNLOCK_MUTEX(x)
#endif

///////////////////////////////////////////////////////////////////
//
// begin WIN32 specific defines.  WIN32 platform includes VC++ and
// Mingw. Mingw does relies on MS runtime, and calls the underlying
// API the same way a program written in VC++ would.
//
//

#ifdef _WIN32

# define THROW_TYPE exception
# define processSleep _sleep
# define ulong_t unsigned __int64
# define PATH_DELIMITER _T("\\")
# define long_t __int64 //8 bytes signed
# define Struct_Stat _stat
# define getTime _ftime
# define Struct_timeb _timeb

# ifdef _EXPORT_SYMBOLS
#  define EXPORT_LUCENE __declspec(dllexport) 
# else
#  define EXPORT_LUCENE 
# endif

# ifdef _UNICODE
#  define stringToIntegerBase _wcstoi64
#  define Cmd_Stat _wstat
#  define openFile _wopen
#  define makeDirectory _wmkdir
#  define stringDuplicate _wcsdup
#  define stringUpper _wcsupr
#  define stringLower _wcslwr
#  define unlinkFile _wunlink
# else
#  define stringToIntegerBase _strtoi64
#  define Cmd_Stat _stat
#  define stringICompare _stricmp 
#  define openFile _open
#  define makeDirectory _mkdir
#  define stringDuplicate _strdup
#  define stringUpper _strupr
#  define stringLower _strlwr
#  define unlinkFile _unlink
# endif


//	typedef int intptr_t; //todo2: cygwin already has this defined
//	- brings up a warning... do other OS's do this
// end WIN32 specific defines. 
//
//
///////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////
//
// now we know we are NOT on a WIN32 system. Check if we are using
// gcc.
//
#elif defined(__GNUC__)
# include "config.h"

ypedef unsigned long long ulong_t;
typedef long long long_t;

typedef int INT;
typedef char CHAR;
typedef CHAR *LPSTR;
typedef wchar_t WCHAR;
typedef wchar_t* PWCHAR;
typedef WCHAR *LPWSTR;
typedef long long  LONGLONG;
typedef unsigned long long ULONGLONG;

# define THROW_TYPE ::std::runtime_error
# define processSleep sleep
# define PATH_DELIMITER _T("/")
# define getTime ftime
# define Struct_timeb timeb
# define openFile open
# define makeDirectory(x) mkdir(x, 0777) // must do this or file will be created Read only
# define _S_IREAD  0444
# define _S_IWRITE 0333  // write and execute permissions

# ifdef _UNICODE
#  define Cmd_Stat wstat
#  define Cmd_stat wstat
#  define Struct_Stat wstat
#  define stringToIntegerBase strtoll
#  define stringICompare strcasecmp
#  define stringDuplicate _wcsdup
#  define stringUpper _wcsupr
#  define stringLower _wcslwr
#  define unlinkFile _wunlink
# else
#  define Cmd_Stat stat
#  define Cmd_stat stat
#  define Struct_Stat stat
#  define stringToIntegerBase strtoll
#  define stringDuplicate strdup
#  define stringICompare strcasecmp  // I know this will cause Unicode
	     // issues but for now this will do.
#  define stringUpper strupr
#  define stringLower strlwr
#  define unlinkFile unlink
# endif

void sleep( clock_t wait );
LPSTR strlwr( LPSTR str );
LPSTR strupr( LPSTR str );
char * _i64toa(
	       LONGLONG value, /* [I] Value to be converted */
	       char *str,      /* [O] Destination for the converted value */
	       int radix);      /* [I] Number base for conversion */
LPWSTR _i64tow(
	       LONGLONG value, /* [I] Value to be converted */
	       LPWSTR str,     /* [O] Destination for the converted value */
	       INT radix);      /* [I] Number base for conversion */
        
long_t _filelength(int_t filehandle);

#endif

#ifdef _UNICODE
# define TO_CHAR_T(x) questio::util::Misc::charToWide(x)
# define _cout std::wcout
# define _cin std::wcin
# define Struct_Find _wfinddata_t
# define _THROWX(y) throw THROW_TYPE(Misc::wideToChar(y))
# define char_t wchar_t
# define stringCompare wcscmp
# define stringNCopy wcsncpy
# define stringCopy wcscpy
# define stringICompare _wcsicmp
# define stringPrintF swprintf
# define stringCSpn wcscspn
# define stringLength wcslen
# define stringToFloat wcstod
# define stringToInteger _wtoi
# define stringFind wcsstr
# define stringFindChar wcschr
# define stringAdvance _wcsninc
# define stringCat wcscat
# define isNumber iswdigit
# define integerToString _i64tow
# define CmdFindFirst _wfindfirst
# define CmdFindNext _wfindnext
# define CmdFindClose _findclose
# define fileRename _wrename
# define fileFullName _wfullpath
# define printFormatted wprintf
# define stringToken wcstok
# ifndef _T
#  define _T(x)       L ## x
# endif

#else
# define TO_CHAR_T(x) x
# define _cout std::cout
# define _cin std::cin
# define Struct_Find _finddata_t
# define _THROWX(y) throw THROW_TYPE(y)
# define char_t char
# define stringCompare strcmp
# define stringNCopy strncpy
# define stringCopy strcpy

# ifndef _T
#  define _T(x)       x
# endif
   
# define stringPrintF sprintf
# define stringCSpn strcspn
# define stringLength strlen
# define stringToFloat strtod
# define stringToInteger atoi
# define stringFind strstr
# define stringFindChar strchr
# define stringAdvance strinc
# define stringCat strcat
# define isNumber isdigit
# define integerToString _i64toa
# define CmdFindFirst _findfirst
# define CmdFindNext _findnext
# define CmdFindClose _findclose
# define fileRename rename
# define fileFullName _fullpath
# define printFormatted printf
# define stringToken strtok
#endif


//shortcut defines
#define StringArray questio::util::VoidList<const char_t*>
#define StringArrayConst questio::util::VoidList<const char_t*>
#define StringArrayIterator vector<const char_t*>::const_iterator
#define StringArrayConstIterator vector<const char_t*>::iterator
#define _DELETE(x) delete x; x=NULL;


//Use the boehm garbage collector
#include "gc_cpp.h"


//for pre-compiled header in msvc
#include "questio/util/misc.h"



#include <string>

#endif // _questio_std_header_
