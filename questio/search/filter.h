/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_search_Filter_
#define _questio_search_Filter_

#include "questio/index_reader.h"
#include "questio/bit_set.h"

namespace questio{
	namespace search {
		// Abstract base class providing a mechanism to restrict searches to a subset
		// of an index. 
		class Filter : public gc {
		public:
			// Returns a BitSet with true for documents which should be permitted in
			//search results, and false for those that should not. 
			virtual questio::util::BitSet* bits(questio::index::IndexReader& reader) const=0;
		};
	}
}
#endif
