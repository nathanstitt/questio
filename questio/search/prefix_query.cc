/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/prefix_query.h"


using namespace questio::search;

/** Constructs a query for terms starting with <code>prefix</code>. */
PrefixQuery::PrefixQuery(Term* Prefix):
	prefix(Prefix)
{
	//this.reader = reader; //again, why?
}

PrefixQuery::~PrefixQuery(){

}

const char_t*
PrefixQuery::getQueryName()const{
	return _T("PrefixQuery");
}

void
PrefixQuery::prepare(IndexReader& reader) {
	query = NULL;
	this->reader = &reader;
}

float_t
PrefixQuery::sumOfSquaredWeights(Searcher& searcher){
	return getQuery()->sumOfSquaredWeights( searcher );
}

void
PrefixQuery::normalize(const float_t norm) {
	//try {
	getQuery()->normalize(norm);
	//} catch (IOException e) {
	//throw new RuntimeException(e.toString());
	//}
}

Scorer*
PrefixQuery::scorer(IndexReader& reader) {
	return getQuery()->scorer(reader);
}

BooleanQuery*
PrefixQuery::getQuery() {
	if (query == NULL) {
		BooleanQuery* q = new BooleanQuery();
		TermEnum& _enum = reader->getTerms(prefix);
		_TRY {
			const char_t* prefixText = prefix->Text();
			const char_t* prefixField = prefix->Field();
			do {
				Term* term = _enum.getTerm();
				if (term != NULL &&
				    stringFind(term->Text(),prefixText)==term->Text() &&
				    stringCompare(term->Field(), prefixField)==0 ) {
						
					TermQuery* tq = new TermQuery(*term);	  // found a match
					tq->setBoost(boost);			  // set the boost
					q->add(*tq,true, false, false);		  // add to q
				} else {
					break;
				}
			} while (_enum.next());
		}_FINALLY ( _enum.close() );
			
		query = q;
	}
	return query;
}

/** Prints a user-readable version of this query. */
const char_t*
PrefixQuery::toString(const char_t* field) {
	questio::util::StringBuffer buffer;
	if ( stringCompare(prefix->Field(),field) != 0 ) {
		buffer.append(prefix->Field());
		buffer.append(_T(":") );
	}
	buffer.append(prefix->Text());
	buffer.append(_T("*"));
	if (boost != 1.0f) {
		buffer.append(_T("^"));
		buffer.append( boost,2);
	}
	return buffer.ToString();
}


