/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/wildcard_query.h"


using namespace questio::search;

WildcardQuery::WildcardQuery(Term* term):
        MultiTermQuery( term )
{
        wildcardTerm = term;
}
WildcardQuery::~WildcardQuery(){

}

const char_t* WildcardQuery::getQueryName() const{
	return _T("WildcardQuery");
}

void WildcardQuery::prepare(IndexReader& reader) {
        try {
		FilteredTermEnum* w = new WildcardTermEnum(reader, wildcardTerm);
		MultiTermQuery::setEnum( w );
        } catch (...) {
		printf( "Prepare error\n" );
	}
}

const char_t* WildcardQuery::toString(const char_t* field){
	questio::util::StringBuffer buffer;
	if ( stringCompare(wildcardTerm->Field(),field)!= 0 ) {
		buffer.append(wildcardTerm->Field());
		buffer.append(_T(":"));
	}
	buffer.append(wildcardTerm->Text());
	if (boost != 1.0f) {
		buffer.append(_T("^"));
		buffer.append( boost,10 );
	}
	return buffer.ToString();
}

