/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_analysis_standard_StandardFilter
#define _questio_analysis_standard_StandardFilter

#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/standard_tokenizer_constants.h"
#include "questio/string_buffer.h"

using namespace std;
using namespace questio::analysis;
namespace questio{ namespace analysis { namespace standard {

	// Normalizes tokens extracted with {@link StandardTokenizer}. 
	class StandardFilter: public TokenFilter{
	public:
		// Construct filtering <i>in</i>. 
		StandardFilter(TokenStream* in, bool deleteTokenStream);

		~StandardFilter();

		// Returns the next token in the stream, or NULL at EOS.
		// <p>Removes <tt>'s</tt> from the end of words.
		// <p>Removes dots from acronyms.
		Token* next();
	};
}}}
#endif
