/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_index_SegmentTermEnum_
#define _questio_index_SegmentTermEnum_
#include "questio/std_header.h"

#include "questio/terms.h"
#include "questio/field_infos.h"
#include "questio/term_info.h"

namespace questio{
	namespace index {
		class SegmentTermEnum : public TermEnum {
		private:
			FieldInfos& fieldInfos;

			Term* term;
			TermInfo* termInfo;

			bool isIndex;

			char_t* buffer;
			bool isClone;
			int_t bufferLength;

		public:
			store::InputStream& input;
			int_t size;
			int_t position;
			long_t indexPointer;
			Term* prev;

			SegmentTermEnum( store::InputStream& i, FieldInfos& fis, const bool isi );
			SegmentTermEnum( SegmentTermEnum& );
			~SegmentTermEnum();


			// Increments the enumeration to the next element.  True if one exists.
			bool next();
		
			// Returns the current Term in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			Term* getTerm(const bool pointer = true);

			// Closes the enumeration to further activity, freeing resources. 
			void close();

			// Returns the docFreq from the current TermInfo in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			int_t DocFreq() const;
		private:
			Term& readTerm();

			void growBuffer(const int_t length);

		public:
			void seek(const long_t pointer, const int_t p, Term& t, TermInfo& ti);
		
			// Returns the current TermInfo in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			TermInfo* getTermInfo()const;

			// Sets the argument to the current TermInfo in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			void getTermInfo(TermInfo& ti)const;

			// Returns the freqPointer from the current TermInfo in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			long_t freqPointer()const;

			// Returns the proxPointer from the current TermInfo in the enumeration.
			//	Initially invalid, valid after next() called for the first time.
			long_t proxPointer()const;
		
			SegmentTermEnum* clone();
		};
	} // namespace index
} // namespace questio

#endif
