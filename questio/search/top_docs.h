/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_TopDocs_
#define _questio_search_TopDocs_

#include "questio/score_doc.h"
namespace questio{
	namespace search {
		class TopDocs : public gc {
		public:
			const int_t totalHits;
			ScoreDoc** scoreDocs;
			const int_t scoreDocsLength;
			
			//TopDocs takes ownership of the ScoreDoc array
			TopDocs(const int_t th, ScoreDoc **sds, const int_t sdLength);
			~TopDocs();
		};
	}
}
#endif

