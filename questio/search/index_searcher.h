/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_IndexSearcher_
#define _questio_search_IndexSearcher_

#include "questio/search_header.h"
#include "questio/directory.h"
#include "questio/document.h"
#include "questio/index_reader.h"
#include "questio/term.h"
#include "questio/bit_set.h"
#include "questio/hit_queue.h"

using namespace questio::index;
using namespace questio::util;
using namespace questio::document;

namespace questio{ namespace search {
	class SimpleTopDocsCollector:public HitCollector{ 
	private:
		float_t minScore;
		const BitSet* bits;
		HitQueue& hq;
		const int_t nDocs;
		int_t* totalHits;
		const float_t ms;
	public:
		SimpleTopDocsCollector(const BitSet* bs, HitQueue& hitQueue, int_t* totalhits,const int_t ndocs, const float_t minScore);

		void collect(const int_t doc, const float_t score);
	};

	class SimpleFilteredCollector:	public HitCollector{
	private:
		BitSet* bits;
		HitCollector& results;
	public:
		SimpleFilteredCollector(BitSet* bs, HitCollector& collector);
	protected:
		void collect(const int_t doc, const float_t score);
	};

	// Implements search over a single IndexReader. 
	class IndexSearcher:public Searcher{
	private:
		IndexReader& reader;
		bool readerOwner;

	public:
		// Creates a searcher searching the index in the named directory.
		IndexSearcher(const char_t* path);

		// Creates a searcher searching the provided index. 
		IndexSearcher(IndexReader& r);

		~IndexSearcher();
		    
		// Frees resources associated with this Searcher. 
		void close();

		int_t docFreq(const Term& term) const;

		// For use by {@link HitCollector} implementations. 
		Document& doc(const int_t i);

		int_t maxDoc() const;

		TopDocs& Search(Query& query, const Filter* filter, const int_t nDocs);

		// Lower-level search API.
		//
		// <p>{@link HitCollector#collect(int_t,float_t)} is called for every non-zero
		// scoring document.
		//
		// <p>Applications should only use this if they need <i>all</i> of the
		// matching documents.  The high-level search API ({@link
		// Searcher#search(Query)}) is usually more efficient, as it skips
		// non-high-scoring hits.
		//
		// @param query to match documents
		// @param filter if non-NULL, a bitset used to eliminate some documents
		// @param results to receive hits
		void Search(Query& query, const Filter* filter, HitCollector& results);
	};
}}
#endif
