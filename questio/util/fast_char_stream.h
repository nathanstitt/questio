/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_util_FastCharStream_
#define _questio_util_FastCharStream_

#include "questio/arrays.h"
#include "questio/reader.h"

namespace questio{
	namespace util {

	//Ported implementation of the FastCharStream class LUCENE_EXPORT.
		class FastCharStream : public gc
		{
			int_t col;
			int_t line;
	
		public:
			Reader& input;

			//Initializes a new instance of the FastCharStream class LUCENE_EXPORT.
			FastCharStream(Reader& reader);
		
			//Returns the next char_t from the stream.
			char_t GetNext();

			void UnGet();
		
			//Returns the current top char_t from the input stream without removing it.
			char_t Peek();
		
		
			//Returns <b>True</b> if the end of stream was reached.
			bool Eos()	;

			// Gets the current column.
			int_t Column();

			// Gets the current line.
			int_t Line();
		};
	} // namespace util
} // namespace questio
#endif
