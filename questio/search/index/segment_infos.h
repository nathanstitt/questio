/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentInfos_
#define _questio_index_SegmentInfos_

#include "questio/void_list.h"
#include "questio/directory.h"
#include "questio/segment_info.h"

namespace questio{ 
	namespace index {
		class SegmentInfos: public questio::util::VoidList<SegmentInfo*> {
		public:

			SegmentInfos();

		
			int_t counter;			  // used to name new segments
		  
			SegmentInfo& info(int_t i);

			void read( store::Directory& directory);

			void write( store::Directory& directory);
		};
	} // namespace index
} // namespace questio
#endif
