/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_HitQueue_
#define _questio_search_HitQueue_

#include "questio/priority_queue.h"
#include "questio/score_doc.h"

namespace questio{ namespace search {
	class HitQueue: public questio::util::PriorityQueue<ScoreDoc*> {
	public:
		HitQueue(const int_t size);
		~HitQueue();

	protected:
		bool lessThan(ScoreDoc* hitA, ScoreDoc* hitB);
	};
}}
#endif
