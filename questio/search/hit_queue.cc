/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/hit_queue.h"

#include "questio/priority_queue.h"
#include "questio/score_doc.h"

namespace questio{ namespace search {
	

	HitQueue::HitQueue(const int_t size) {
		initialize(size,true);
	}
	HitQueue::~HitQueue(){
	}

	bool HitQueue::lessThan(ScoreDoc* hitA, ScoreDoc* hitB) {
		//ScoreDoc* hitA = (ScoreDoc*)a;
		//ScoreDoc* hitB = (ScoreDoc*)b;
		if (hitA->score == hitB->score)
			return hitA->doc > hitB->doc; 
		else
			return hitA->score < hitB->score;
	}
}}
