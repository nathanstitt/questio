/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/phrase_query.h"

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"

#include "questio/term.h"
#include "questio/index_reader.h"

#include "questio/string_buffer.h"
#include "questio/void_list.h"

#include "questio/exact_phrase_scorer.h"
#include "questio/sloppy_phrase_scorer.h"

using namespace questio::search;

PhraseQuery::PhraseQuery():
	idf(0.0f),
	weight(0.0f),
	slop(0)
{
}

PhraseQuery::~PhraseQuery(){

}

const char_t*
PhraseQuery::getQueryName() const{
	return _T("PhraseQuery");
}

void
PhraseQuery::add(Term* term) {
	if (terms.size() == 0)
		field = term->Field();
	else if ( stringCompare(term->Field(), field) != 0){
		char_t buf[180];
		stringPrintF(_T("All phrase terms must be in the same field: %s"),term->Field());
		_THROWX(buf);
	}
	terms.push_back(term);
}

float_t
PhraseQuery::sumOfSquaredWeights(Searcher& searcher) {
	for (uint_t i = 0; i < terms.size(); i++)	  // sum term IDFs
		idf += Similarity::idf(*terms.at(i), searcher);

	weight = idf * boost;
	return weight * weight;			  // square term weights
}

void
PhraseQuery::normalize(const float_t norm) {
	weight *= norm;				  // normalize for query
	weight *= idf;				  // factor from document
}

Scorer*
PhraseQuery::scorer(IndexReader& reader)  {
	if (terms.size() == 0)			  // optimize zero-term case
		return NULL;
	if (terms.size() == 1) {			  // optimize one-term case
		Term* term = terms.at(0);
		TermDocs* docs = &reader.termDocs(term);
		if (docs == NULL)
			return NULL;
		return new TermScorer(*docs, reader.getNorms(term->Field()), weight);
	}

	int_t tpsLength = terms.size();
	TermPositions** tps = new TermPositions*[tpsLength];
	for (uint_t i = 0; i < terms.size(); i++) {
		TermPositions* p = &reader.termPositions(terms.at(i));
		if (p == NULL)
			return NULL;
		tps[i] = p;
	}

	if (slop == 0)				  // optimize exact case
		return new ExactPhraseScorer(tps, tpsLength,reader.getNorms(field), weight);
	else
		return new SloppyPhraseScorer(tps,tpsLength, slop, reader.getNorms(field), weight);

}

//added by search highlighter
void
PhraseQuery::getTerms(Term**& ret, int_t& size)
{
	size = terms.size();
	ret = new Term*[size];
	for ( int_t i=0;i<size;i++ )
		ret[i] = terms[i];
}

const char_t*
PhraseQuery::toString(const char_t* f) {
	util::StringBuffer buffer;
	if ( stringCompare(field,f)!= 0) {
		buffer.append(field);
		buffer.append( _T(":"));
	}

	buffer.append( _T("\"") );
	for (uint_t i = 0; i < terms.size(); i++) {
		buffer.append( terms.at(i)->Text() );
		if (i != terms.size()-1)
			buffer.append(_T(" "));
	}
	buffer.append( _T("\"") );

	if (slop != 0) {
		buffer.append(_T("~"));
		buffer.append(slop);
	}

	if (boost != 1.0f) {
		buffer.append(_T("^"));
		buffer.append( boost,10 );
	}

	return buffer.ToString();
}


