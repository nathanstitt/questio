/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_search_ScoreDoc_
#define _questio_search_ScoreDoc_

namespace questio{ namespace search {
	struct ScoreDoc {
	public:
		float_t score;
		int_t doc;

		ScoreDoc(const int_t d, const float_t s):
			score(s),
			doc(d)
		{
		}
	};
}}
#endif
