/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentMergeInfo_
#define _questio_index_SegmentMergeInfo_

#include "questio/bit_vector.h"
#include "questio/segment_term_enum.h"
#include "questio/segment_header.h"

namespace questio{ 
	namespace index {

		class SegmentMergeInfo : public gc {
		public:
			SegmentTermEnum& termEnum;
			int_t base;
			int_t* docMap;				  // maps around deleted docs
			SegmentReader& reader;
			SegmentTermPositions& postings;
			Term* term;
			
			SegmentMergeInfo(const int_t b, SegmentTermEnum& te, SegmentReader& r);
			~SegmentMergeInfo();

			bool next();

			void close();
 
		};
	}
}
#endif

