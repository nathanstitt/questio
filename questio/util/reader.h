/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_util_Reader_
#define _questio_util_Reader_

#include "questio/fs_directory.h"

namespace questio{
	namespace util{
		class Reader : public gc {
		public:
			virtual void close()=0;
			virtual int_t read(char_t* b, const int_t start, const int_t length)=0;
			virtual int_t read ( char_t buf[] ) = 0;
			virtual int_t available () = 0;
			virtual char_t readChar() = 0;
			virtual char_t peek() = 0;
			virtual int_t position() = 0;
			virtual void seek(int_t position) = 0;
			virtual ~Reader(){
			}
		};

		class StringReader:public Reader{
		private:
			const char_t* data;
			int_t pt;
			int_t len;
			bool delVal;
		public:
			StringReader ( const char_t* value );
			StringReader ( const char_t* value, const int length, const bool deletevalue=false );
			~StringReader();
		
			int_t read ( char_t* buf );
			int_t read ( char_t* buf, const int_t start, const int_t length );
			int_t available ();
			void close();
			char_t readChar();
			char_t peek();
			int_t position();
			void seek(int_t position);
		};

		class FileReader:public Reader{
		private:
			questio::store::FSInputStream& stream;
		public:
		
			FileReader ( const char_t* fname );
			~FileReader();
		
			int_t read ( char_t* buf );
			int_t read ( char_t* buf, const int_t start, const int_t length );
			int_t available ();
			char_t readChar();
			char_t peek();
			void close();
			int_t position();
			void seek(int_t position);
		};
	} // namespace util
} // namespace questio
#endif
