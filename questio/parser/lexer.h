/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_lexer_
#define _questio_parser_lexer_

#include "questio/parser_constants.h"

#include "questio/fast_char_stream.h"
#include "questio/reader.h"
#include "questio/string_buffer.h"
#include "questio/token.h"
#include "questio/token_list.h"

using namespace questio::util;
namespace questio{ namespace parser{
	// A simple lexer that is used by parser.
	class lexer
	{
	private:
		TokenList tokens;
		FastCharStream& reader;
		bool delSR;

    public:
		// Initializes a new instance of the lexer class with the specified
		// query to lex.
		lexer(const char_t* query);

		// Initializes a new instance of the lexer class with the specified
		// TextReader to lex.
		lexer(Reader& source);

		// <summary>
		// Breaks the input stream onto the tokens list and returns it.
		// </summary>
		// <returns>The tokens list.</returns>
		TokenList& Lex();
		
		~lexer();

	private:
		QueryToken* GetNextToken();

		// Reads an integer number
		const char_t* ReadIntegerNumber(const char_t ch);

		// Reads an inclusive range like [some words]
		QueryToken* ReadInclusiveRange(const char_t prev);

		// Reads an exclusive range like {some words}
		QueryToken* ReadExclusiveRange(const char_t prev);

		// Reads quoted string like "something else"
		QueryToken* ReadQuoted(const char_t prev);

		QueryToken* ReadTerm(const char_t prev);


		const char_t* ReadEscape(const char_t prev);
	};
}}
#endif
