/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_PrefixQuery
#define _questio_search_PrefixQuery

#include "questio/term.h"
#include "questio/terms.h"
#include "questio/index_reader.h"
#include "questio/search_header.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"
#include "questio/string_buffer.h"


namespace questio{
	namespace search{ 
		/** A Query that matches documents containing terms with a specified prefix. */
		class PrefixQuery: public Query {
		private:
			Term* prefix;
			BooleanQuery* query;
			IndexReader* reader;
		public:

			/** Constructs a query for terms starting with <code>prefix</code>. */
			PrefixQuery(Term* Prefix);
			~PrefixQuery();
			const char_t* getQueryName()const;

			void prepare(IndexReader& reader) ;

			float_t sumOfSquaredWeights(Searcher& searcher);

			void normalize(const float_t norm) ;

			Scorer* scorer(IndexReader& reader) ;

			BooleanQuery* getQuery() ;

			/** Prints a user-readable version of this query. */
			const char_t* toString(const char_t* field) ;
		};
	} // namespace search
} // namespace questio
#endif
