/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_PriorityQueue_
#define _questio_search_PriorityQueue_

#include "questio/priority_queue.h"
#include "questio/phrase_positions.h"

namespace questio{ namespace search{
	class PhraseQueue: public questio::util::PriorityQueue<PhrasePositions*> {
	public:
		PhraseQueue(const int_t size) {
			initialize(size,false);
		}

	protected:
		bool lessThan(PhrasePositions* pp1, PhrasePositions* pp2) {
			if (pp1->doc == pp2->doc) 
				return pp1->position < pp2->position;
			else
				return pp1->doc < pp2->doc;
		}
	};
}}
#endif
