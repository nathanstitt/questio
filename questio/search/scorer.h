/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_Scorer_
#define _questio_search_Scorer_

#include "questio/hit_collector.h"
namespace questio{
	namespace search {
		class Scorer : public gc {
		public:
			virtual ~Scorer(){
			}
			virtual void score(HitCollector& hc, const int_t maxDoc) = 0;
		};
	} // namespace search
} // namespace questio
#endif
