/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_merge_queue.h"

#include "questio/segment_merge_info.h"

namespace questio{ namespace index {


	SegmentMergeQueue::SegmentMergeQueue(const int_t size) {
 		initialize(size,false);
	}

	SegmentMergeQueue::~SegmentMergeQueue(){
	}

	void SegmentMergeQueue::close() {
		while (top() != NULL)
			pop()->close();
	}

	bool SegmentMergeQueue::lessThan(SegmentMergeInfo* stiA, SegmentMergeInfo* stiB) {
		//SegmentMergeInfo* stiA = (SegmentMergeInfo*)a;
		//SegmentMergeInfo* stiB = (SegmentMergeInfo*)b;

		int_t comparison = stiA->term->compareTo(*stiB->term);
		if (comparison == 0)
			return stiA->base < stiB->base; 
		else
			return comparison < 0;
	}

}}
