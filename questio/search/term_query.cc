/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/term_query.h"

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/term.h"
#include "questio/term_scorer.h"
#include "questio/index_reader.h"
#include "questio/string_buffer.h"
#include "questio/terms.h"

using namespace questio::search;


/** Constructs a query for the term <code>t</code>. */
TermQuery::TermQuery(Term& t):
	term( &t ),
	idf ( 0.0f ),
	weight ( 0.0f )
{
}
TermQuery::~TermQuery(){

}

const char_t*
TermQuery::getQueryName() const{
	return _T("TermQuery");
}
    
float_t
TermQuery::sumOfSquaredWeights(Searcher& searcher){
	idf = Similarity::idf(*term, searcher);
	weight = idf * boost;
	return weight * weight;			  // square term weights
}
    
void
TermQuery::normalize(const float_t norm) {
	weight *= norm;				  // normalize for query
	weight *= idf;				  // factor from document
}
      
//added by search highlighter
Term*
TermQuery::getTerm()
{
	return term;
}
    
Scorer*
TermQuery::scorer(IndexReader& reader){
	TermDocs* termDocs = &reader.termDocs(term);
	if (termDocs == NULL)
		return NULL;
        
	//Termscorer will delete termDocs when finished
	return new TermScorer(*termDocs, reader.getNorms(term->Field()), weight);
}
    
/** Prints a user-readable version of this query. */
const char_t*
TermQuery::toString(const char_t* field) {
	util::StringBuffer buffer;
	if ( stringCompare(term->Field(),field)!= 0 ) {
		buffer.append(term->Field());
		buffer.append(_T(":"));
	}
	buffer.append(term->Text());
	if (boost != 1.0f) {
		buffer.append(_T("^"));
		buffer.append( boost,2 );
	}
	return buffer.ToString();
}


