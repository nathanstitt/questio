/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */


#ifndef _LUCENE_EXACT_PHRASE_SCORER_H_
#define _LUCENE_EXACT_PHRASE_SCORER_H_

#include "questio/std_header.h"

#include "questio/phrase_scorer.h"
#include "questio/terms.h"

using namespace questio::index;
namespace questio{ namespace search{
	class ExactPhraseScorer: public PhraseScorer {
	public:
		ExactPhraseScorer(TermPositions** tps, int_t tpsLength, l_byte_t* n, float_t w);

	protected:
		float_t phraseFreq();
	};
}}

#endif // _LUCENE_EXACT_PHRASE_SCORER_H_
