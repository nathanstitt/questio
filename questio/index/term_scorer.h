/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_TermScorer_
#define _questio_search_TermScorer_

#include "questio/terms.h"
#include "questio/scorer.h"
#include "questio/similarity.h"

using namespace questio::index;
namespace questio{ namespace search {
    
	class TermScorer: public Scorer {
	private:
		TermDocs& termDocs;
		l_byte_t* norms;
		const float_t weight;
		int_t doc;

		int_t docs[128];	  // buffered doc numbers
		int_t freqs[128];	  // buffered term freqs
		int_t pointer;
		int_t pointerMax;

		float_t scoreCache[LUCENE_SCORE_CACHE_SIZE];
	public:

		//TermScorer takes TermDocs and delets it when TermScorer is cleaned up
		TermScorer(TermDocs& td, l_byte_t* _norms, const float_t w);

		~TermScorer();

		void score(HitCollector& c, const int_t end);
    };
}}
#endif
