/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_parserConstants_
#define _questio_parser_parserConstants_

namespace questio{
	namespace parser{

		enum QueryTokenTypes
			{
				AND_,
				OR,
				NOT,
				PLUS,
				MINUS,
				LPAREN,
				RPAREN,
				COLON,
				CARAT,
				QUOTED,
				TERM,
				FUZZY,
				SLOP,
				PREFIXTERM,
				WILDTERM,
				RANGEIN,
				RANGEEX,
				NUMBER,
				EOF_
			};

	}}

#endif
