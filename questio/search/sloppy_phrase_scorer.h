/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_SloppyPhraseScorer_
#define _questio_search_SloppyPhraseScorer_

#include "questio/phrase_scorer.h"
#include "questio/terms.h"

using namespace questio::index;

namespace questio{ namespace search{
	class SloppyPhraseScorer: public PhraseScorer {
	private:
		int_t slop;

	public:
		SloppyPhraseScorer(TermPositions** tps, int_t tpsLength, int_t s, l_byte_t* n, float_t w);

	protected:
		float_t phraseFreq();
	};
}}
#endif

