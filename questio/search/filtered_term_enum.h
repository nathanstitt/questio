/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_FilteredTermEnum_
#define _questio_search_FilteredTermEnum_

#include "questio/index_reader.h"
#include "questio/term.h"
#include "questio/terms.h"


namespace questio{ 
	namespace search {
		/** Abstract class for enumerating a subset of all terms. 
    
		<p>Term enumerations are always ordered by term->compareTo().  Each term in
		the enumeration is greater than all that precede it.  */
		class FilteredTermEnum: public index::TermEnum {
		private:
			index::Term* currentTerm;
			TermEnum* actualEnum;
		protected:
			/** Equality compare on the term */
			virtual bool termCompare(index::Term* term) = 0;
			
			/** Indiciates the end of the enumeration has been reached */
			virtual bool EndEnum() = 0;
        
			void setEnum(TermEnum* actualEnum) ;
    
		public:
			FilteredTermEnum(index::IndexReader& reader, index::Term* term);
			~FilteredTermEnum();
        
			/** Equality measure on the term */
			virtual float_t difference() = 0;

			/** 
			 * Returns the docFreq of the current Term in the enumeration.
			 * Initially invalid, valid after next() called for the first time. 
			 */
			int_t DocFreq() const ;
        
			/** Increments the enumeration to the next element.  True if one exists. */
			bool next() ;
        
			/** Returns the current Term in the enumeration.
			 * Initially invalid, valid after next() called for the first time. */
			index::Term* getTerm(const bool pointer=true) ;
        
			/** Closes the enumeration to further activity, freeing resources.  */
			void close();
		};
	} // namespace search
} // namespace questio
#endif
