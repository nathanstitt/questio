/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_index_TermInfo
#define _questio_index_TermInfo
#include "questio/std_header.h"

namespace questio{
	namespace index {

		// A TermInfo is the record of information stored for a term.
		class TermInfo : public gc {
		public:
			// The number of documents which contain the term. 
			long_t freqPointer;
			long_t proxPointer;
			int_t docFreq;

			TermInfo();
			~TermInfo();

			TermInfo(const int_t df, const long_t fp, const long_t pp);

			TermInfo(const TermInfo& ti);

			void set(const int_t df, const long_t fp, const long_t pp);

			void set(const TermInfo& ti);
		};
	} // namespace index
} // namespace questio
#endif
