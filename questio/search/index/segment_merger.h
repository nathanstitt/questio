/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentMerger_
#define _questio_index_SegmentMerger_

#include "questio/directory.h"
#include "questio/document.h"
#include "questio/bit_vector.h"
#include "questio/void_list.h"
#include "questio/segment_merge_info.h"
#include "questio/segment_merge_queue.h"
#include "questio/field_infos.h"
#include "questio/fields_writer.h"
#include "questio/term_infos_writer.h"

namespace questio{
	namespace index {
		class SegmentMerger : public gc {
		private:
			store::Directory& directory;
			const char_t* segment;
			FieldInfos* fieldInfos;

			SegmentMergeQueue* queue;
			questio::store::OutputStream* freqOutput;
			questio::store::OutputStream* proxOutput;
			TermInfosWriter* termInfosWriter;
			TermInfo termInfo; //(new) minimize consing

			questio::util::VoidList<SegmentReader*> readers;
		public:		  
			SegmentMerger( store::Directory& dir, const char_t* name);
			~SegmentMerger();

			void add(SegmentReader& reader);

			SegmentReader& segmentReader(const int_t i);

			void merge();

		private:
			const char_t* segmentname(const char_t* ext, const int_t x=-1);

			void mergeFields();

			void mergeTerms();

			void mergeTermInfos();

			void mergeTermInfo( SegmentMergeInfo** smis, const int_t n);
		       
			int_t appendPostings(SegmentMergeInfo** smis, const int_t n);

			void mergeNorms();
		};
	} // namespace index
} // namespace questio
#endif
