/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_util_StringBuffer_
#define _questio_util_StringBuffer_


namespace questio{
	namespace util {
		class StringBuffer : public gc {
		private:
			char_t* buffer;
			int_t bufferLength;

			void growBuffer();
		public:
			int_t len;
			StringBuffer();
			StringBuffer(const char_t* value);
			StringBuffer(int_t initSize);
			~StringBuffer();

			void append(const char_t chr);
			void append( const char_t* value );
			void append( const int_t value );
			void append ( const double value, const int_t digits );

			void prepend( const char_t* value );

			int_t length();
			char_t* ToString();
			char_t* getBuffer();
			void clear();
		};
	}
}
#endif
