/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_QueryToken_
#define _questio_parser_QueryToken_

#include "questio/parser_constants.h"

namespace questio{
	namespace parser{

		// Token class that used by parser.
		class QueryToken : public gc {
		public:
			// <summary> Internal constant. </summary>
			const char_t* Value;
			// <summary> Internal constant. </summary>
			const int_t Start;
			// <summary> Internal constant. </summary>
			const int_t End;
			// <summary> Internal constant. </summary>
			const QueryTokenTypes Type;

			// <summary>
			// Initializes a new instance of the Token class LUCENE_EXPORT.
			// </summary>
			QueryToken(const char_t* value, const int_t start, const int_t end, const QueryTokenTypes type);

			~QueryToken();

			// <summary>
			// Initializes a new instance of the Token class LUCENE_EXPORT.
			// </summary>
			QueryToken(const char_t* value, const QueryTokenTypes type);

			// <summary>
			// Initializes a new instance of the Token class LUCENE_EXPORT.
			// </summary>
			QueryToken(const QueryTokenTypes type);

			// <summary>
			// Returns a string representation of the Token.
			// </summary>
			//public override string ToString();
		};
	}
}
#endif
