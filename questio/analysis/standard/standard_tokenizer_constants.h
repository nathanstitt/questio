/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"

#ifndef _questio_analysis_standard_StandardTokenizerConstants
#define _questio_analysis_standard_StandardTokenizerConstants

namespace questio{
	namespace analysis {
		namespace standard {
			enum TokenTypes
				{
					ALPHANUM,
					APOSTROPHE,
					ACRONYM,
					COMPANY,
					EMAIL,
					HOST,
					NUM,
					_EOF
				};
	
			const static char_t *tokenImage[] = { _T("<EOF>"),
							      _T("<ALPHANUM>"),
							      _T("<APOSTROPHE>"),
							      _T("<ACRONYM>"),
							      _T("<COMPANY>"),
							      _T("<EMAIL>"),
							      _T("<HOST>"),
							      _T("<NUM>"),
							      _T("<P>"),
							      _T("<HAS_DIGIT>"),
							      _T("<ALPHA>"),
							      _T("<LETTER>"),
							      _T("<DIGIT>"),
							      _T("<NOISE>"),};

		}
	}
}
#endif
