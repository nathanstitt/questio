/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_PhraseQuery_
#define _questio_search_PhraseQuery_

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"

#include "questio/term.h"
#include "questio/terms.h"
#include "questio/index_reader.h"

#include "questio/string_buffer.h"
#include "questio/void_list.h"

#include "questio/exact_phrase_scorer.h"
#include "questio/sloppy_phrase_scorer.h"


namespace questio{
	namespace search{
		// A Query that matches documents containing a particular sequence of terms.
		// This may be combined with other terms with a {@link BooleanQuery}.
		class PhraseQuery: public Query {
		private:
			const char_t* field;
			util::VoidList<Term*> terms;
			float_t idf;
			float_t weight;

			int_t slop;

		public:
			// Constructs an empty phrase query. 
			PhraseQuery();
			~PhraseQuery();

			const char_t* getQueryName() const;
        
			//Sets the number of other words permitted between words in query phrase.
			//If zero, then this is an exact phrase search.  For larger values this works
			//like a <code>WITHIN</code> or <code>NEAR</code> operator.
			//
			//<p>The slop is in fact an edit-distance, where the units correspond to
			//moves of terms in the query phrase out of position.  For example, to switch
			//the order of two words requires two moves (the first move places the words
			//atop one another), so to permit re-orderings of phrases, the slop must be
			//at least two.
			//
			//<p>More exact matches are scored higher than sloppier matches, thus search
			//results are sorted by exactness.
			//
			//<p>The slop is zero by default, requiring exact matches.
			void setSlop(const int_t s) { slop = s; }
        
			// Returns the slop.  See setSlop(). 
			int_t getSlop() { return slop; }
        
			// Adds a term to the end of the query phrase. 
			void add(Term* term);
        
			float_t sumOfSquaredWeights(Searcher& searcher);
        
			void normalize(const float_t norm);
        
			Scorer* scorer(IndexReader& reader);
        
			//added by search highlighter
			void getTerms(Term**& ret, int_t& size);
        
			// Prints a user-readable version of this query. 
			const char_t* toString(const char_t* f);

			void prepare(IndexReader& reader){}
		};
	} // namespace search
} // namespace questio
#endif
