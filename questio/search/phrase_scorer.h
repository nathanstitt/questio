/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_PhraseScorer_
#define _questio_search_PhraseScorer_

#include "questio/phrase_queue.h"
#include "questio/phrase_positions.h"
#include "questio/hit_collector.h"
#include "questio/scorer.h"
#include "questio/similarity.h"

namespace questio{
	namespace search{
		class PhraseScorer: public Scorer {
		protected:
			l_byte_t* norms;
			float_t weight;

			PhraseQueue& pq;
			PhrasePositions* first;
			PhrasePositions* last;

		public:
			PhraseScorer( index::TermPositions** tps, const int_t tpsLength, l_byte_t* n, float_t w);

			void score(HitCollector& results, const int_t end);

		protected:
			virtual float_t phraseFreq() =0;

			void pqToList();

			void firstToLast();
		};
	}
}
#endif
