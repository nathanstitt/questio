/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_SegmentHeader_
#define _questio_index_SegmentHeader_

#include "questio/segment_info.h"
#include "questio/bit_vector.h"
#include "questio/void_map.h"
#include "questio/term.h"
#include "questio/field_infos.h"
#include "questio/fields_reader.h"
#include "questio/index_reader.h"
#include "questio/term_infos_reader.h"

namespace questio{
	namespace index{

		class SegmentTermDocs: public TermDocs {
		protected:
			// SegmentReader parent
			const void* parent; 
	
		private:
			store:: InputStream* freqStream;
			int_t freqCount;
			questio::util::BitVector* deletedDocs;
		public:
			int_t doc;
			int_t freq;

			//Parent is a segment reader
			SegmentTermDocs( void* Parent);
			virtual ~SegmentTermDocs();
		
			void seek(Term* term);
			void seek(const TermInfo* ti);
			void close();
			int_t Doc()const;
			int_t Freq()const;

			bool next();

			// Optimized implementation. 
			int_t read(int_t docs[], int_t freqs[]);

			// As yet unoptimized implementation. 
			bool skipTo(const int_t target);

		protected:
			void skippingDoc();
		};


		class SegmentTermPositions: public SegmentTermDocs,public virtual TermPositions {
		private:
			store::InputStream* proxStream;
			int_t proxCount;
			int_t position;

		public:
			//parent is a segment reader
			SegmentTermPositions(void* Parent);
			~SegmentTermPositions();
		
			void seek(TermInfo* ti);

			void close();
			int_t nextPosition();
			bool next();
			int_t read(const int_t docs[], const int_t freqs[]);

			//TODO: The virtual members required in TermPositions are defined in the subclass SegmentTermDocs,
			//but why is there a compiler error because of this.
			void seek(Term* term);
			int_t Doc() const;
			int_t Freq() const;
			int_t read(int_t docs[], int_t freqs[]);
			bool skipTo(const int_t target);

		protected:
			void skippingDoc();

		};





		class Norm : public gc {
		public:
			store::InputStream& in;
			l_byte_t* bytes;

			Norm(store::InputStream& instrm);
		};




		class SegmentReader: public IndexReader {
		private:
			bool closeDirectory;
			const char_t* segment;

			bool deletedDocsDirty;
		
		
			DEFINE_MUTEX(norms_mutex);
			questio::util::VoidMap<const char_t*,Norm*> norms;
		public:

			FieldsReader* fieldsReader;
			questio::util::BitVector* deletedDocs;
			store::InputStream* freqStream;
			TermInfosReader* tis;
			store::InputStream* proxStream;
			FieldInfos* fieldInfos;

			SegmentReader(SegmentInfo& si, const bool closeDir=false);
			virtual ~SegmentReader();

			DEFINE_MUTEX(doClose_LOCK);
			//syncronized
			void doClose();

			static bool hasDeletions(const SegmentInfo& si);
		
			DEFINE_MUTEX(doDelete_LOCK);
			//syncronized
			void doDelete(const int_t docNum);

			StringArrayConst& files();
			TermEnum& getTerms() const;
			TermEnum& getTerms( Term* t) const;
		
			DEFINE_MUTEX(document_LOCK);
			//syncronized
			//todo: make const func
			questio::document::Document& document(const int_t n);
		
			DEFINE_MUTEX(isDeleted_LOCK);
			//syncronized
			//todo: make const func
			bool isDeleted(const int_t n);
		
			TermDocs& termDocs() const;
			TermPositions& termPositions() const;

			int_t docFreq(const Term& t) const;
			int_t NumDocs();
			int_t MaxDoc() const;
			l_byte_t* getNorms(const char_t* field);
			void getNorms(const char_t* field, l_byte_t* bytes, const int_t offset);
			store::InputStream* normStream(const char_t* field);

			const static void segmentname(char_t* buffer, const char_t* segment, const char_t* ext, const int_t x=-1);
			const void segmentname(char_t* buffer,const char_t* ext, const int_t x=-1 );
			//essentially samee as above, but copies return
			char_t* segmentname(const char_t* ext, const int_t x=-1);
		
		private:
			void openNorms();
			void closeNorms();
		};

		class SegmentReaderLockWith:public store::LuceneLockWith{
		public:
			SegmentReader* reader;
			void* doBody();

			SegmentReaderLockWith( store::LuceneLock* lock, SegmentReader* rdr){
				this->lock = lock;
				this->reader = rdr;
			}
		};


	} // namespace index
} // namespace questio

#endif
