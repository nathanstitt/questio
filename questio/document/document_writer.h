/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_DocumentWriter_
#define _questio_index_DocumentWriter_

#include "questio/analysis_header.h"
#include "questio/document.h"
#include "questio/directory.h"
#include "questio/field_infos.h"
#include "questio/void_map.h"
#include "questio/field.h"
#include "questio/term_info.h"
#include "questio/similarity.h"
#include "questio/term_infos_writer.h"
#include "questio/fields_writer.h"
#include <functional>

namespace questio{ 
	namespace index {

		class Posting : public gc {				  // info about a Term in a doc
		public:
			int_t *positions;				  // positions it occurs at
			int_t positionsLength;
			Term& term;					  // the Term
			int_t freq;					  // its frequency in doc
		
			int_t getPositionsLength();
			Posting(Term& t, const int_t position);
			~Posting();
		};


		class TermCompare:public std::binary_function<void*,void*,bool>
		{
		public:
			bool operator()( void* val1, void* val2 ) const{
				Term* t1 = (Term*)val1;
				Term* t2 = (Term*)val2;

				int_t ret = stringCompare(t1->Field(),t2->Field());
				if( ret == 0 )
					return ( stringCompare(t1->Text(),t2->Text()) < 0 );
				else
					return ( ret < 0 );
			}
		};

		class DocumentWriter : public gc {
		private:
			questio::analysis::Analyzer& analyzer;
			questio::store::Directory& directory;
			FieldInfos* fieldInfos; //array
			const int_t maxFieldLength;

			// Keys are Terms, values are Postings.
			// Used to buffer a document before it is written to the index.
			questio::util::VoidMap<Term*,Posting*,TermCompare> postingTable;
			int_t *fieldLengths; //array
			Term& termBuffer;

			const static char_t* segmentname(const char_t* segment, const char_t* ext );
		  
		public:
			DocumentWriter(questio::store::Directory& d, questio::analysis::Analyzer& a, const int_t mfl);
			~DocumentWriter();

			void addDocument(const char_t* segment, questio::document::Document& doc);


		private:
			// Tokenizes the fields of a document into Postings.
			void invertDocument(questio::document::Document& doc);

			void addPosition(const char_t* field, const char_t* text, const int_t position);

			void sortPostingTable(Posting**& array, int_t& arraySize);

			static void quickSort(Posting**& postings, const int_t lo, const int_t hi);

			void writePostings(Posting** postings, const int_t postingsLength, const char_t* segment);

			void writeNorms(questio::document::Document& doc, const char_t* segment);

			void clearPostingTable();

			DocumentWriter& operator=( const DocumentWriter& str )
			{
				throw "CAN'T ASSIGN THIS OBJECT";
			}
		};


	}
}
#endif
