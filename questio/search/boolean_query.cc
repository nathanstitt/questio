/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/boolean_query.h"

#include "questio/index_reader.h"
#include "questio/string_buffer.h"
#include "questio/search_header.h"
#include "questio/boolean_clause.h"
#include "questio/boolean_scorer.h"
#include "questio/scorer.h"


using namespace questio::search;

/** Constructs an empty boolean query. */
BooleanQuery::BooleanQuery() {
        clauses.dv = true;
}
    
BooleanQuery::~BooleanQuery(){
}

const
char_t* BooleanQuery::getQueryName() const{
	return _T("BooleanQuery");
}

void
BooleanQuery::add(Query& query, const bool deleteQuery, const bool required, const bool prohibited) {
	clauses.push_back(new BooleanClause(query,deleteQuery,required, prohibited));
}
    
/** Adds a clause to a boolean query. */
void
BooleanQuery::add(BooleanClause& clause) {
	clauses.push_back(&clause);
}
    
void
BooleanQuery::prepare(index::IndexReader& reader) {
	for (uint_t i = 0 ; i < clauses.size(); i++) {
		BooleanClause* c = clauses.at(i);
		c->query.prepare(reader);
	}
}
      
//added by search highlighter
BooleanClause**
BooleanQuery::getClauses()
{
	BooleanClause** ret = new BooleanClause*[clauses.size()];
	for ( uint_t i=0;i<clauses.size();i++ )
		ret[i] = clauses.at(i);
	return ret;
}
    
float_t
BooleanQuery::sumOfSquaredWeights(Searcher& searcher){
	float_t sum = 0.0f;
    
	for (uint_t i = 0 ; i < clauses.size(); i++) {
		BooleanClause* c = clauses.at(i);
		if (!c->prohibited)
			sum += c->query.sumOfSquaredWeights(searcher); // sum sub-query weights
	}
    
	return sum;
}
    
void
BooleanQuery::normalize(const float_t norm) {
	for (uint_t i = 0 ; i < clauses.size(); i++) {
		BooleanClause* c = clauses.at(i);
		if (!c->prohibited)
			c->query.normalize(norm);
	}
}
    
Scorer*
BooleanQuery::scorer( index::IndexReader& reader){
	if (clauses.size() == 1) {			  // optimize 1-term queries
		BooleanClause* c = clauses.at(0);
		if (!c->prohibited)			  // just return term scorer
			return c->query.scorer(reader);
	}
    
	BooleanScorer* result = new BooleanScorer;
	for (uint_t i = 0 ; i < clauses.size(); i++) {
		BooleanClause* c = clauses.at(i);
		Scorer* subScorer = c->query.scorer(reader);
		if (subScorer != NULL)
			result->add(*subScorer, c->required, c->prohibited);
		else if (c->required)
			return NULL;
	}
    
	return result;
}
    
/** Prints a user-readable version of this query. */
const char_t*
BooleanQuery::toString(const char_t* field) {
	util::StringBuffer buffer;
	for (uint_t i = 0 ; i < clauses.size(); i++) {
		BooleanClause* c = clauses.at(i);
		if (c->prohibited)
			buffer.append(_T("-"));
		else if (c->required)
			buffer.append(_T("+"));
	    
		Query& subQuery = c->query;
		if ( subQuery.instanceOf(_T("BooleanQuery")) ) {	  // wrap sub-bools in parens
			//BooleanQuery& bq = (BooleanQuery&)subQuery;
			buffer.append(_T("("));
			buffer.append( c->query.toString(field) );
			buffer.append(_T(")"));
		} else {
			buffer.append( c->query.toString(field) );
		}
		if (i != clauses.size()-1)
			buffer.append(_T(" "));
	}
	return buffer.ToString();
}


