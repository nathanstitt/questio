/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_PhrasePositions_
#define _questio_search_PhrasePositions_

#include "questio/terms.h"


namespace questio{
	namespace search{

		class PhrasePositions : public gc {
		public:
			int_t doc;					  // current doc
			int_t position;					  // position in doc
			int_t count;					  // remaining pos in this doc
			int_t offset;					  // position in phrase
			index::TermPositions& tp;				  // stream of positions
			PhrasePositions* next;				  // used to make lists

			PhrasePositions( index::TermPositions& t, const int_t o);

			void Next();

			void firstPosition();

			bool nextPosition();
		};
	}
}
#endif
