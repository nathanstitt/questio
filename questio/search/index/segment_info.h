/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentInfo_
#define _questio_index_SegmentInfo_

#include "questio/directory.h"

namespace questio{
	namespace index{
		class SegmentInfo : public gc {
		public:
			const char_t* name;				  // unique name in dir
			const int_t docCount;				  // number of docs in seg
			questio::store::Directory& dir;				  // where segment resides

			SegmentInfo(const char_t* Name, const int_t DocCount, questio::store::Directory& Dir):
				name ( stringDuplicate(Name) ),
				docCount(DocCount),
				dir(Dir)
			{
			}
			~SegmentInfo(){
				//TODO:
				delete name;
			}
		};
	} // namespace index
} // namespace questio
#endif
