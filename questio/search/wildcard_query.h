/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_WildcardQuery_
#define _questio_search_WildcardQuery_

#include "questio/index_reader.h"
#include "questio/term.h"
#include "questio/multi_term_query.h"
#include "questio/wildcard_term_enum.h"

using namespace questio::index;
namespace questio{
	namespace search {
		/** Implements the wildcard search query */
		class WildcardQuery: public MultiTermQuery {
		private: Term* wildcardTerm;
    
		public:
			WildcardQuery(Term* term);
			~WildcardQuery();

			const char_t* getQueryName() const;
   
			void prepare(IndexReader& reader) ;

			const char_t* toString(const char_t* field);
		};
	} // namespace searc
} // namespace questio
#endif
