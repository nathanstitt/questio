/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/parser_base.h"

#include "questio/boolean_clause.h"
#include "questio/void_list.h"
#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/term.h"
#include "questio/term_query.h"
#include "questio/phrase_query.h"
#include "questio/range_query.h"

using namespace questio::search;
using namespace questio::util;
using namespace questio::analysis;
using namespace questio::index;
namespace questio{ namespace parser{
    parserBase::parserBase():
    	PhraseSlop(0)
    {
    }
    
    parserBase::~parserBase(){
    }
    
    
    // Adds the next parsed clause.
    void parserBase::AddClause(VoidList<BooleanClause*>& clauses, int_t conj, int_t mods, Query* q) 
    {
    	bool required;
    	bool prohibited;
    
    	// If this term is introduced by AND, make the preceding term required,
    	// unless it's already prohibited
    	if (conj == CONJ_AND) 
    	{
    		BooleanClause* c = clauses[clauses.size()-1];
    		if (!c->prohibited)
    			c->required = true;
    	}
    
    	// We might have been passed a NULL query; the term might have been
    	// filtered away by the analyzer. 
    	if (q == NULL)
    		return;
    
    	// We set REQUIRED if we're introduced by AND or +; PROHIBITED if
    	// introduced by NOT or -; make sure not to set both.
    	prohibited = (mods == MOD_NOT);
    	required = (mods == MOD_REQ);
    	if (conj == CONJ_AND && !prohibited)
    		required = true;
    		
    	clauses.push_back(new BooleanClause(*q,true, required, prohibited));
    }

	void parserBase::throwParserException(const char_t* message, char_t ch, int_t col, int_t line )
	{
		char_t msg[1024];
		stringPrintF(msg,message,ch,col,line);	
		_THROWX ( msg );
	}
    
    // Returns a query for the specified field.
    Query* parserBase::GetFieldQuery(const char_t* field, Analyzer& analyzer, const char_t* queryText) 
    {
    	// Use the analyzer to get all the tokens, and then build a TermQuery,
    	// PhraseQuery, or nothing based on the term count
    
    	StringReader reader(queryText);
    	TokenStream& source = analyzer.tokenStream(field, &reader);
    	StringArrayConst v;
    	v.dv = true;
    	
    	Token* t = NULL;
    	while (true) 
    	{
    		try 
    		{
    			t = source.next();
    		}
    		catch(...) 
    		{
    			t = NULL;
    		}
    		
    		if (t == NULL)
    			break;
    		
    		v.push_back( stringDuplicate(t->TermText()));
    		delete t;
    	}
    	if (v.size() == 0){
    		delete &source;
    		return NULL;
    	}else if (v.size() == 1){
    		Term* t = new Term(field, v[0]);
    		Query* ret = new TermQuery( *t );
    		
    
    		delete &source;
    		return ret;
    	}else 
    	{
    		PhraseQuery* q = new PhraseQuery;
    		q->setSlop(PhraseSlop);
    		
    		StringArrayConstIterator itr = v.begin();
    		while ( itr != v.end() )
    		{
    			const char_t* data = *itr;
				Term* t = new Term(field, data);
    			q->add(t);
			
    			itr++;
    		}
    		delete &source;
    		return q;
    	}
    }
    
    // Returns a range query.
    Query* parserBase::GetRangeQuery(const char_t* field, Analyzer& analyzer, const char_t* queryText, bool inclusive)
    {
    	// Use the analyzer to get all the tokens.  There should be 1 or 2.
		Reader* reader = new StringReader(queryText);
    	TokenStream& source = analyzer.tokenStream(field, reader);
    	
    	Term* terms[2];
    	Token* t;
    
    	for (int_t i = 0; i < 2; i++)
    	{
    		try
    		{
    			t = source.next();
    		}
    		catch (...)
    		{
    			t = NULL;
    		}
    		if (t != NULL)
    		{
    			const char_t* text = t->TermText();
    			//if ( text.ToUpper() != "NULL")
    			//{
    				terms[i] = new Term(field, text);
    			//}
				delete t;
    		}
    	}
    	Query* ret = new RangeQuery(terms[0], terms[1], inclusive);
	 
		delete &source;
		delete reader;

		return ret;
    }
}}
