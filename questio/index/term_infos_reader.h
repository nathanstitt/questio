/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_TermInfosReader_
#define _questio_index_TermInfosReader_

#include "questio/terms.h"
#include "questio/segment_term_enum.h"
#include "questio/directory.h"
#include "questio/field_infos.h"
#include "questio/term_info.h"
#include "questio/term_infos_writer.h"

namespace questio{
	namespace index {

		class TermInfosReader : public  gc {
		private:
			questio::store::Directory& directory;
			const char_t* segment;
			FieldInfos& fieldInfos;

			SegmentTermEnum* _enum;
			int_t size;

			Term** indexTerms;
			TermInfo** indexInfos;
			long_t* indexPointers;
			int_t indexTermsLength;

			const char_t* segmentname( const char_t* ext );
		public:
			TermInfosReader( store::Directory& dir, const char_t* seg, FieldInfos& fis);

			void close();
		
			// Returns the number of term/value pairs in the set. 
			int_t Size();

			DEFINE_MUTEX(getInt_LOCK);
			// Returns the nth term in the set. 
			// synchronized
			Term* get(const int_t position);

			DEFINE_MUTEX(getTerm_LOCK);
			// Returns the TermInfo for a Term in the set, or NULL. 
			// synchronized
			TermInfo* get(const Term& term);
		

			DEFINE_MUTEX(getPosition_LOCK);
			// Returns the position of a Term in the set or -1. 
			// synchronized 
			int_t getPosition(const Term& term);

			DEFINE_MUTEX(getTerms_LOCK);
			// Returns an enumeration of all the Terms and TermInfos in the set. 
			// synchronized 
			SegmentTermEnum& getTerms();

			DEFINE_MUTEX(getTermsTerm_LOCK);
			// Returns an enumeration of terms starting at or after the named term. 
			// synchronized 
			SegmentTermEnum& getTerms(const Term& term);
		private:		
			void readIndex();

		

			// Returns the offset of the greatest index entry which is less than term.
			int_t getIndexOffset(const Term& term);

			void seekEnum(const int_t indexOffset);  

			// Scans within block for matching term. 
			TermInfo* scanEnum(const Term& term);

			Term* scanEnum(const int_t position);
		};
	} // namespace index
} // namespace questio
#endif
