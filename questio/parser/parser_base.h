/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_parserBase_
#define _questio_parser_parserBase_

#include "questio/boolean_clause.h"
#include "questio/void_list.h"
#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/term.h"
#include "questio/term_query.h"
#include "questio/phrase_query.h"
#include "questio/range_query.h"

using namespace questio::search;
using namespace questio::util;
using namespace questio::analysis;
using namespace questio::index;
namespace questio{ 
	namespace parser{
		// <summary>
		// Contains routines that used bu parser.
		// </summary>
		class parserBase : public gc 
		{
		protected:
			static const int_t CONJ_NONE   = 0;
			static const int_t CONJ_AND    = 1;
			static const int_t CONJ_OR     = 2;

			static const int_t MOD_NONE    = 0;
			static const int_t MOD_NOT     = 10;
			static const int_t MOD_REQ     = 11;

		public:
			int_t PhraseSlop; //0


			parserBase();
			~parserBase();

		
			static void throwParserException(const char_t* message, char_t ch, int_t col, int_t line );

		protected:
			// Adds the next parsed clause.
			void AddClause(VoidList<BooleanClause*>& clauses, int_t conj, int_t mods, Query* q);

			// Returns a query for the specified field.
			Query* GetFieldQuery(const char_t* field, Analyzer& analyzer, const char_t* queryText);

			// Returns a range query.
			Query* GetRangeQuery(const char_t* field, Analyzer& analyzer, const char_t* queryText, bool inclusive);
		};
	}
}
#endif
