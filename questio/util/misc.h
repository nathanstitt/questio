/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _QUESTIO_MISC_H_
#define _QUESTIO_MISC_H_
#include "questio/std_header.h"
#include "questio/void_list.h"
#include <sys/stat.h>

namespace questio{
	namespace util{
			static long_t milli_sec_time();

		class Misc {
		public:
			static long_t currentTimeMillis();
			static const char_t* replace_all( const char_t* val, const char_t* srch, const char_t* repl );
			static bool dir_Exists(const char_t* path);
			static char_t* join ( const char_t* a, const char_t* b, const char_t* c=NULL, const char_t* d=NULL,const char_t* e=NULL,const char_t* f=NULL, const int_t maxLen=256 );
			static bool priv_isDotDir( const char_t* name );
			static bool isLetter(int_t c);
		
#ifdef _UNICODE
			static char* wideToChar(const wchar_t* s);
			static char_t* charToWide(const char* s);
		
			static void charToWide(const char* s, wchar_t* d, size_t len);
			static void wideToChar(const wchar_t* s, char* d, size_t len);
#endif
		};


	}
}
#endif // _QUESTIO_MISC_H_
