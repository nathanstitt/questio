/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_BooleanQuery_
#define _questio_search_BooleanQuery_

#include "questio/index_reader.h"
#include "questio/string_buffer.h"
#include "questio/search_header.h"
#include "questio/boolean_clause.h"
#include "questio/boolean_scorer.h"
#include "questio/scorer.h"


namespace questio{ 
	namespace search {

		// A Query that matches documents matching boolean combinations of other
		// queries, typically {@link TermQuery}s or {@link PhraseQuery}s.
		class BooleanQuery:public Query {
		private:
			questio::util::VoidList<BooleanClause*>clauses;
    
		public:
			// Constructs an empty boolean query. 
			BooleanQuery();
        
			~BooleanQuery();
        
			const char_t* getQueryName() const;
        
			// Adds a clause to a boolean query.  Clauses may be:
			//<ul>
			//<li><code>required</code> which means that documents which <i>do not</i>
			//match this sub-query will <i>not</i> match the boolean query;
			//<li><code>prohibited</code> which means that documents which <i>do</i>
			//match this sub-query will <i>not</i> match the boolean query; or
			//<li>neither, in which case matched documents are neither prohibited from
			//nor required to match the sub-query.
			//</ul>
			//It is an error to specify a clause as both <code>required</code> and
			//<code>prohibited</code>.
			void add(Query& query, const bool deleteQuery, const bool required, const bool prohibited);
	    
			// Adds a clause to a boolean query. 
			void add(BooleanClause& clause);
	    
			void prepare( index::IndexReader& reader);
	      
			//added by search highlighter
			BooleanClause** getClauses()
				;
	    
			float_t sumOfSquaredWeights(Searcher& searcher);
	    
			void normalize(const float_t norm);
	    
			Scorer* scorer( index::IndexReader& reader);
	    
			// Prints a user-readable version of this query. 
			const char_t* toString(const char_t* field);    
		};
	} // namespace search
} // namespace questio
#endif
