/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_TermInfosWriter_
#define _questio_index_TermInfosWriter_

#include "questio/directory.h"
#include "questio/field_infos.h"
#include "questio/term_info.h"
#include "questio/term.h"

namespace questio{
	namespace index {
	
		// This stores a monotonically increasing set of <Term, TermInfo> pairs in a
		// Directory.  A TermInfos can be written once, in order.  
		class TermInfosWriter : public gc {
		private:
			FieldInfos& fieldInfos;
			store::OutputStream* output;
			Term* lastTerm;
			TermInfo& lastTi;
			int_t size;
			long_t lastIndexPointer;
			bool isIndex;
			TermInfosWriter* other;
	
			const static char_t* segmentname( const char_t* segment, const char_t* ext );

			//inititalize
			TermInfosWriter( store::Directory& directory, const char_t* segment, FieldInfos& fis, bool isIndex);
		public:
			//TODO2: how do you call another constructor... constructor here is initialising same variables as
			//the private constructor. (This happens in a few other places as well).
			TermInfosWriter( store::Directory& directory, const char_t* segment, FieldInfos& fis);


			// Adds a new <Term, TermInfo> pair to the set.
			//	Term must be lexicographically greater than all previous Terms added.
			//	TermInfo pointers must be positive and greater than all previous.
			void add(Term& term, const TermInfo& ti);

			// Called to complete TermInfos creation. 
			void close();

		private:

			void writeTerm(Term& term);
			static int_t stringDifference(const char_t* s1, const char_t* s2);
		};
	}
}
#endif
