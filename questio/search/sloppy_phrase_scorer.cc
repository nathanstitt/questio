/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/sloppy_phrase_scorer.h"

#include "questio/phrase_scorer.h"
#include "questio/terms.h"

using namespace questio::index;
namespace questio{ namespace search{

	SloppyPhraseScorer::SloppyPhraseScorer(TermPositions** tps, int_t tpsLength, int_t s, l_byte_t* n, float_t w):
		PhraseScorer(tps,tpsLength,n,w),
		slop(s)
	{
	}

	float_t SloppyPhraseScorer::phraseFreq() {
		pq.clear();
		int_t end = 0;
		for (PhrasePositions* pp = first; pp != NULL; pp = pp->next) {
			pp->firstPosition();
			if (pp->position > end)
				end = pp->position;
			pq.put(pp);				  // build pq from list
		}

		float_t freq = 0.0f;
		bool done = false;
		do {
			PhrasePositions* pp = pq.pop();
			int_t start = pp->position;
			int_t next = pq.top()->position;
			for (int_t pos = start; pos <= next; pos = pp->position) {
				start = pos;				  // advance pp to min window
				if (!pp->nextPosition()) {
					done = true;				  // ran out of a term -- done
					break;
				}
			}

			int_t matchLength = end - start;
			if (matchLength <= slop)
				freq += 1.0 / (matchLength + 1);	  // penalize longer matches

			if (pp->position > end)
				end = pp->position;
			pq.put(pp);				  // restore pq
		} while (!done);

		return freq;
	}
}}

