/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_merge_info.h"

#include "questio/bit_vector.h"
#include "questio/segment_term_enum.h"
#include "questio/segment_header.h"

using namespace questio::index;


SegmentMergeInfo::~SegmentMergeInfo(){
}
SegmentMergeInfo::SegmentMergeInfo(const int_t b, SegmentTermEnum& te, SegmentReader& r):
	termEnum(te),
	base(b),
	docMap(NULL),
	reader(r),
	postings ( *new SegmentTermPositions(&r) )
{
	term = te.getTerm();

	if (reader.deletedDocs != NULL) {
		// build array which maps document numbers around deletions 
		questio::util::BitVector& deletedDocs = *reader.deletedDocs;
		int_t maxDoc = reader.MaxDoc();
		docMap = new int_t[maxDoc];
		int_t j = 0;
		for (int_t i = 0; i < maxDoc; i++) {
			if (deletedDocs.get(i))
				docMap[i] = -1;
			else
				docMap[i] = j++;
		}
	}
}

bool SegmentMergeInfo::next() {
	if (termEnum.next()) {
		//		term->finalize();
		term = termEnum.getTerm();
		return true;
	} else {
		//		term->finalize(); //TODO: test HighFreqTerms errors with this
		term = NULL;
		return false;
	}
}

void SegmentMergeInfo::close() {
	termEnum.close();
	postings.close();
		
	delete &postings;
	//	term->finalize();
	if ( docMap != NULL )
		_DELETE( docMap );
}


