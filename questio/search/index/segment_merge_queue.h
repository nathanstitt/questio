/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentMergeQueue_
#define _questio_index_SegmentMergeQueue_

#include "questio/priority_queue.h"
#include "questio/segment_merge_info.h"

namespace questio{ namespace index {
	class SegmentMergeQueue:public questio::util::PriorityQueue<SegmentMergeInfo*> {
	public:
		SegmentMergeQueue(const int_t size);
		~SegmentMergeQueue();

		void close();
	protected:
		bool lessThan(SegmentMergeInfo* stiA, SegmentMergeInfo* stiB);

	};
}}
#endif
