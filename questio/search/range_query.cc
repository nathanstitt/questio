/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/range_query.h"

#include "questio/search_header.h"
#include "questio/scorer.h"
#include "questio/boolean_query.h"
#include "questio/term_query.h"

#include "questio/term.h"
#include "questio/terms.h"
#include "questio/index_reader.h"
#include "questio/string_buffer.h"


using namespace questio::search;
 
RangeQuery::RangeQuery(Term* LowerTerm, Term* UpperTerm, const bool Inclusive):
 	lowerTerm(LowerTerm),
 	upperTerm(UpperTerm),
	inclusive(Inclusive),
	reader(NULL),
	query (NULL)
{
        if (LowerTerm == NULL && UpperTerm == NULL)
		{
			//todo - finalize after construct error
			_THROWC( "At least one term must be non-NULL");
		}
	if (LowerTerm != NULL && UpperTerm != NULL && stringCompare(lowerTerm->Field(), upperTerm->Field()) != 0 )
		{
			_THROWC( "Both terms must be for the same field" );
		}
}

RangeQuery::~RangeQuery(){

}

const char_t*
RangeQuery::getQueryName() const{
	return _T("RangeQuery");
}
    
void
RangeQuery::prepare(IndexReader& reader)
{
        this->query = NULL;
        this->reader = &reader;
}
    
float_t
RangeQuery::sumOfSquaredWeights(Searcher& searcher)
{
        return getQuery()->sumOfSquaredWeights(searcher);
}
    
void
RangeQuery::normalize(const float_t norm)
{
        //try
	// {
	getQuery()->normalize(norm);
	// } 
	// catch (IOException e)
	// {
	//     throw new RuntimeException(e.toString());
	// }
}
    
Scorer*
RangeQuery::scorer(IndexReader& reader)
{
        return getQuery()->scorer(reader);
}
    
BooleanQuery*
RangeQuery::getQuery()
{
        if (query == NULL)
		{
			BooleanQuery* q = new BooleanQuery();
			// if we have a lowerTerm, start there. otherwise, start at beginning
			if (lowerTerm == NULL) 
				lowerTerm = new Term(getField(), _T(""));
			TermEnum& _enum = reader->getTerms(lowerTerm);
			_TRY
				{
					const char_t* lowerText = NULL;
					//char_t* field;
					bool checkLower = false;
                
					if (!inclusive) // make adjustments to set to exclusive
						{
							if (lowerTerm != NULL)
								{
									lowerText = lowerTerm->Text();
									checkLower = true;
								}
							if (upperTerm != NULL)
								{
									// set upperTerm to an actual term in the index
									TermEnum& uppEnum = reader->getTerms(upperTerm);
									upperTerm = uppEnum.getTerm();
								}
						}
					const char_t* testField = getField();
					do
						{
							Term* term = _enum.getTerm();
							if (term != NULL && stringCompare(term->Field(), testField)==0 )
								{
									if (!checkLower || stringCompare(term->Text(),lowerText) > 0) 
										{
											checkLower = false;
											if (upperTerm != NULL)
												{
													int_t compare = upperTerm->compareTo( *term );
													/* if beyond the upper term, or is exclusive and
													 * this is equal to the upper term, break out */
													if ((compare < 0) || (!inclusive && compare == 0)) break;
												}
											TermQuery& tq = *new TermQuery(*term);	  // found a match
											tq.setBoost(boost);               // set the boost
											q->add(tq,true, false, false);		  // add to q
										}
								} 
							else
								{
									break;
								}
						}
					while (_enum.next());
				}_FINALLY (
					   _enum.close();
					   delete &_enum;
					   );

			query = q;
		}
        return query;
}
    
    
/** Prints a user-readable version of this query. */
const char_t*
RangeQuery::toString(const char_t* field){
	util::StringBuffer buffer;
        if ( stringCompare(getField(),field)!=0 )
		{
			buffer.append( getField() );
			buffer.append( _T(":"));
		}
        buffer.append(inclusive ? _T("[") : _T("{"));
        buffer.append(lowerTerm != NULL ? lowerTerm->Text() : _T("NULL"));
        buffer.append(_T("-"));
        buffer.append(upperTerm != NULL ? upperTerm->Text() : _T("NULL"));
        buffer.append(inclusive ? _T("]") : _T("}"));
        if (boost != 1.0f)
		{
			buffer.append( _T("^"));
			buffer.append( boost,4 );
		}
        return buffer.ToString();
}
    
    
const char_t*
RangeQuery::getField()
{
        return (lowerTerm != NULL ? lowerTerm->Field() : upperTerm->Field());
}


