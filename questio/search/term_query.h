/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_TermQuery_
#define _questio_search_TermQuery_

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/term.h"
#include "questio/term_scorer.h"
#include "questio/index_reader.h"
#include "questio/string_buffer.h"
#include "questio/terms.h"


namespace questio{
	namespace search {

		// A Query that matches documents containing a term.
		//  this may be combined with other terms with a {@link BooleanQuery}.
		class TermQuery: public Query {
		private:
			Term* term;
			float_t idf;
			float_t weight;
		public:
			// Constructs a query for the term <code>t</code>. 
			TermQuery(Term& t);
			~TermQuery();

			const char_t* getQueryName() const;
	    
			float_t sumOfSquaredWeights(Searcher& searcher);
	    
			void normalize(const float_t norm);
	      
			//added by search highlighter
			Term* getTerm()
				;
	    
			Scorer* scorer(IndexReader& reader);
	    
			// Prints a user-readable version of this query. 
			const char_t* toString(const char_t* field);

			void prepare(IndexReader& reader){}
		};
	} // namespace search
} // namespace questio
#endif

