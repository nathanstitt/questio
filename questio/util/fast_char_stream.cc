/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/fast_char_stream.h"
#include "questio/arrays.h"
#include "questio/reader.h"

namespace questio{ namespace util {

	//Initializes a new instance of the FastCharStream class LUCENE_EXPORT.
	FastCharStream::FastCharStream(Reader& reader):
		col(1),
		line(1),
		input(reader)
	{
	}
	
	//Returns the next char_t from the stream.
	char_t FastCharStream::GetNext()	{
	    if (Eos()) 
		{
			throw "warning : FileReader.GetNext : Read char_t over eos.";
			return '\0';
		}
		char_t ch = input.readChar();
		col = input.position()+1;
		
		if(ch == '\n') 
		{
			line++;
			col = 1;
		}
		
		return ch;
	}

	void FastCharStream::UnGet(){
		if ( input.position() == 0 )
			_THROWC("error : FileReader.UnGet : ungetted first char_t");

		input.seek(input.position()-1);
	}
	
	//Returns the current top char_t from the input stream without removing it.
	char_t FastCharStream::Peek(){
		try{
			return input.peek();
		}catch(...){}
		return 0;
	}
	
	
	//Returns <b>True</b> if the end of stream was reached.
	bool FastCharStream::Eos()	{
		return input.available()==0;
	}

	// Gets the current column.
	int_t FastCharStream::Column() {
		return col;
	}

	// Gets the current line.
	int_t FastCharStream::Line() {
		return line;
	}
}}
