/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_MultiTermQuery_
#define _questio_search_MultiTermQuery_

#include "questio/string_buffer.h"
#include "questio/index_reader.h"
#include "questio/term.h"
#include "questio/terms.h"
#include "questio/filtered_term_enum.h"
#include "questio/search_header.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"

namespace questio{
	namespace search{
		/**
		 * A {@link Query} that matches documents containing a subset of terms provided
		 * by a {@link FilteredTermEnum} enumeration.
		 * <P>
		 * <code>MultiTermQuery</code> is not designed to be used by itself.
		 * <BR>
		 * The reason being that it is not intialized with a {@link FilteredTermEnum}
		 * enumeration. A {@link FilteredTermEnum} enumeration needs to be provided.
		 * <P>
		 * For example, {@link WildcardQuery} and {@link FuzzyQuery} extend
		 * <code>MultiTermQuery</code> to provide {@link WildcardTermEnum} and
		 * {@link FuzzyTermEnum}, respectively.
		 */
		class MultiTermQuery: public Query {
		private:
			const Term* term;
			FilteredTermEnum* _enum;
			//const IndexReader& reader;
			BooleanQuery* query;
        
			/** Enable or disable questio style toString(field) format */
			const static bool LUCENE_STYLE_TOSTRING = false;
        
		protected:
			/** Set the TermEnum to be used */
			void setEnum(FilteredTermEnum* _enum) ;
		public:
			/** Constructs a query for terms matching <code>term</code>. */
			MultiTermQuery(Term* t);
			~MultiTermQuery();
        
        
			float_t sumOfSquaredWeights(Searcher& searcher);
        
			void normalize(const float_t norm) ;
        
			Scorer* scorer(IndexReader& reader) ;
        
			//marked public by search highlighter
			BooleanQuery* getQuery() ;
        
			/** Prints a user-readable version of this query. */
			const char_t* toString(const char_t* field);
		};
	} // namespace search
} // namespace questio
#endif
