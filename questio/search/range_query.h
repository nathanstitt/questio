/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_RangeQuery_
#define _questio_search_RangeQuery_

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"

#include "questio/term.h"
#include "questio/terms.h"
#include "questio/index_reader.h"

#include "questio/string_buffer.h"


namespace questio{
	namespace search{
		// A Query that matches documents within an exclusive range. 
		class RangeQuery: public Query
		{
		private: 
			Term* lowerTerm;
			Term* upperTerm;
			bool inclusive;
			IndexReader* reader;
			BooleanQuery* query;
        
		public:
			// Constructs a query selecting all terms greater than 
			// <code>lowerTerm</code> but less than <code>upperTerm</code>.
			// There must be at least one term and either term may be NULL--
			// in which case there is no bound on that side, but if there are 
			// two term, both terms <b>must</b> be for the same field.
			RangeQuery(Term* LowerTerm, Term* UpperTerm, const bool Inclusive);
			~RangeQuery();

			const char_t* getQueryName() const;
        
			void prepare(IndexReader& reader);
        
			float_t sumOfSquaredWeights(Searcher& searcher);
        
			void normalize(const float_t norm);
        
			Scorer* scorer(IndexReader& reader);
        
			BooleanQuery* getQuery();
        
        
			// Prints a user-readable version of this query. 
			const char_t* toString(const char_t* field);
        
        
		private:
			const char_t* getField();
		};
	} // namespace search
} // namespace questio
#endif
