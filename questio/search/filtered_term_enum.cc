/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/filtered_term_enum.h"


using namespace questio::search;

void
FilteredTermEnum::setEnum(TermEnum* actualEnum) {
        this->actualEnum = actualEnum;

        // Find the first term that matches
        index::Term* term = actualEnum->getTerm();
std::cout << __PRETTY_FUNCTION__ << " : " << hex << term << std::endl;
        if ( termCompare(term) ){ 
		//		currentTerm->finalize();
		currentTerm = term;
        }
        else next();
}

FilteredTermEnum::FilteredTermEnum( index::IndexReader& reader, index::Term* term){
        currentTerm = NULL;
        actualEnum = NULL;
}
FilteredTermEnum::~FilteredTermEnum(){
}

/** 
 * Returns the docFreq of the current Term in the enumeration.
 * Initially invalid, valid after next() called for the first time. 
 */
int_t
FilteredTermEnum::DocFreq() const {
        if (actualEnum == NULL) return -1;
        
        return actualEnum->DocFreq();
}
    
/** Increments the enumeration to the next element.  True if one exists. */
bool
FilteredTermEnum::next() {
        if (actualEnum == NULL) return false; // the actual enumerator is not initialized!
        

        currentTerm = NULL;
        
        while (currentTerm == NULL) {
		if (EndEnum()) return false;
		if (actualEnum->next()) {
			index::Term* term = actualEnum->getTerm();
			if (termCompare(term)) {
				
				currentTerm = term;
				return true;
			}
		}
		else return false;
        }

        currentTerm = NULL;
        
        return false;
}
    
/** Returns the current Term in the enumeration.
 * Initially invalid, valid after next() called for the first time. */
questio::index::Term*
FilteredTermEnum::getTerm(const bool pointer) {
	return currentTerm;
}
    
/** Closes the enumeration to further activity, freeing resources.  */
void
FilteredTermEnum::close(){
        actualEnum->close();

        
        currentTerm = NULL;
        actualEnum = NULL;
}

