/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/query_parser.h"
#include "questio/parser_constants.h"
#include "questio/analysis_header.h"
#include "questio/reader.h"
#include "questio/search_header.h"
#include "questio/term.h"
#include "questio/wildcard_query.h"
#include "questio/fuzzy_query.h"
#include "questio/prefix_query.h"

#include "questio/token_list.h"
#include "questio/token.h"
#include "questio/parser_base.h"
#include "questio/lexer.h"

using namespace questio::parser;

QueryParser::~QueryParser(){
	delete field;
}
    
QueryParser::QueryParser(const char_t* _field, Analyzer& _analyzer) :
	analyzer(_analyzer),
	field( stringDuplicate( _field) ),
	tokens(NULL)
{
}
    
// <summary>
// Returns a new instance of the parser class with a specified query, field and
// analyzer values.
// </summary>
// <param name="query">The query to parse.</param>
// <param name="field">The default field for query terms.</param>
// <param name="analyzer">Used to find terms in the query text.</param>
// <returns></returns>
//static 
Query& QueryParser::Parse(const char_t* query, const char_t* field, Analyzer& analyzer)
{
	QueryParser parser(field, analyzer);
	return parser.Parse(query);
}
    
// <summary>
// Returns a parsed Query instance.
// </summary>
// <param name="query">The query value to be parsed.</param>
// <returns>A parsed Query instance.</returns>
Query&
QueryParser::Parse(const char_t* query)
{
	Reader* r = new StringReader(query);
	Query* ret = NULL;
	_TRY{
		ret = &Parse( *r );
	}_FINALLY (
		   delete r;
		   );
    
	return *ret;
}
    
// <summary>
// Returns a parsed Query instance.
// </summary>
// <param name="reader">The TextReader value to be parsed.</param>
// <returns>A parsed Query instance.</returns>
Query&
QueryParser::Parse(Reader& reader)
{
	lexer lexer(reader);
	tokens = &lexer.Lex();
    
	if ( tokens->Peek().Type== questio::parser::EOF_ )
		_THROWC( "No query given.");
	Query *q=MatchQuery(field);

	return *q;
}
    
    
// matches for CONJUNCTION
// CONJUNCTION ::= <AND> | <OR>
int_t
QueryParser::MatchConjunction()
{
	switch(tokens->Peek().Type)
		{
		case questio::parser::AND_:
			delete &tokens->Extract();
			return CONJ_AND;
		case questio::parser::OR:
			delete &tokens->Extract();
			return CONJ_OR;
		default:
			return CONJ_NONE;
		}
}
    
// matches for MODIFIER
// MODIFIER ::= <PLUS> | <MINUS> | <NOT>
int_t
QueryParser::MatchModifier()
{
	switch(tokens->Peek().Type)
		{
		case questio::parser::PLUS:
			delete &tokens->Extract();
			return MOD_REQ;
		case questio::parser::MINUS:
		case questio::parser::NOT:
			delete &tokens->Extract();
			return MOD_NOT;
		default:
			return MOD_NONE;
		}
}
    
    
// matches for QUERY
// QUERY ::= [MODIFIER] QueryParser::CLAUSE (<CONJUNCTION> [MODIFIER] CLAUSE)*
Query*
QueryParser::MatchQuery(const char_t* field)
{
	VoidList<BooleanClause*> clauses;

	Query* q = NULL;
	Query* firstQuery = NULL;
	int_t mods = MOD_NONE;
	int_t conj = CONJ_NONE;
    
	mods = MatchModifier();
    
	// match for CLAUSE
	q = MatchClause(field);

	AddClause(clauses, CONJ_NONE, mods, q);
	if(mods == MOD_NONE)
		firstQuery = q;
    
	// match for CLAUSE*
	while(true)
		{
			if(tokens->Peek().Type == questio::parser::EOF_)
				{
					delete MatchQueryToken(questio::parser::EOF_);
					break;
				}
    
			if(tokens->Peek().Type == questio::parser::RPAREN)
				{
					//MatchQueryToken(questio::parser::RPAREN);
					break;
				}

			conj = MatchConjunction();
    
			mods = MatchModifier();
			q = MatchClause(field);
			AddClause(clauses, conj, mods, q);
		}
    
	// finalize query
	if(clauses.size() == 1 && firstQuery != NULL)
		{
			BooleanClause* c = clauses[0];
			c->deleteQuery=false;
			clauses.clear();
			delete c;
			return firstQuery;
		} 
	else 
		{
			BooleanQuery* query = new BooleanQuery();
			for ( uint_t i=0;i<clauses.size();i++ )
				query->add(*clauses[i]);
			return query;
		}
}
    
// matches for CLAUSE
// CLAUSE ::= [TERM <COLONparser::>] ( TERM | (<LPAREN> QUERY <RPAREN>))
Query*
QueryParser::MatchClause(const char_t* field)
{
	Query* q = NULL;
	const char_t* sfield = field;
	bool delField = false;
    	
	// match for [TERM <COLON>]
	QueryToken* term = &tokens->Extract();
	if(term->Type == questio::parser::TERM && 
	   tokens->Peek().Type == questio::parser::COLON)
		{
			delete MatchQueryToken(questio::parser::COLON);
			sfield = stringDuplicate(term->Value);
			delField= true;
			delete term;
		} 
	else
		{
			tokens->Push(term);
		}
    
	// match for
	// TERM | (<LPAREN> QUERY <RPAREN>)
	if(tokens->Peek().Type == questio::parser::LPAREN)
		{
			delete MatchQueryToken(questio::parser::LPAREN);
			q = MatchQuery(sfield);
			delete MatchQueryToken(questio::parser::RPAREN);
		} 
	else 
		{
			q = MatchTerm(sfield);
		}
    
	if ( delField )
		delete sfield;
	return q;
}

// matches for TERM
// TERM ::= TERM | PREFIXTERM | WILDTERM | NUMBER
//			[ <FUZZY> ] [ <CARAT> <NUMBER> [<FUZZY>]]
//
//			parser::| (<RANGEIN> | <RANGEEX>) [<CARAT> <NUMBER>]
//			| <QUOTED> [SLOP] [<CARAT> <NUMBER>]
Query*
QueryParser::MatchTerm(const char_t* field)
{
	QueryToken* term = NULL;
	QueryToken* slop = NULL;
	QueryToken* boost = NULL;
	bool prefix = false;
	bool wildcard = false;
	bool fuzzy = false;
	bool rangein = false;
	Query* q = NULL;
    
	term = &tokens->Extract();
	switch(term->Type)
		{
		case questio::parser::TERM:
		case questio::parser::NUMBER:
		case questio::parser::PREFIXTERM:
		case questio::parser::WILDTERM:
			if(term->Type == questio::parser::PREFIXTERM)
				prefix = true;
			else if(term->Type == questio::parser::WILDTERM)
				wildcard = true;
    
			if(tokens->Peek().Type == questio::parser::FUZZY)
				{
					delete MatchQueryToken(questio::parser::FUZZY);
					fuzzy = true;
				}
			if(tokens->Peek().Type == questio::parser::CARAT)
				{
					delete MatchQueryToken(questio::parser::CARAT);
					boost = MatchQueryToken(questio::parser::NUMBER);
    
					if(tokens->Peek().Type == questio::parser::FUZZY)
						{
							delete MatchQueryToken(questio::parser::FUZZY);
							fuzzy = true;
						}
				}
			//TODO::: ON!
			// compile production
			if(wildcard){
				Term* t = new Term(field, term->Value);
				q = new WildcardQuery(t);
			}else if(prefix){
				char_t* buf = stringDuplicate(term->Value);
				buf[stringLength(buf)-1] = 0;
				Term* t = new Term(field, buf);
				q = new PrefixQuery(t);
				delete buf; 
			}
			else if(fuzzy){
				Term* t = new Term(field, term->Value);
				q = new FuzzyQuery(t);
			}
			else
				q = GetFieldQuery(field, analyzer, term->Value);
    			
			break;
    
		case questio::parser::RANGEIN:
		case questio::parser::RANGEEX:
			{
				if(term->Type == questio::parser::RANGEIN)
					rangein = true;
	
				if(tokens->Peek().Type == questio::parser::CARAT) {
					delete MatchQueryToken(questio::parser::CARAT);
					boost = MatchQueryToken(questio::parser::NUMBER);
				}
	
				char_t* tmp = stringDuplicate ( term->Value +1);
				tmp[stringLength(tmp)-1] = 0;
				q = GetRangeQuery(field, analyzer,	tmp, rangein);
				delete tmp;
			}
		break;
    
		case questio::parser::QUOTED:
			if(tokens->Peek().Type == questio::parser::SLOP)
				{
					slop = MatchQueryToken(questio::parser::SLOP);
				}
			if(tokens->Peek().Type == questio::parser::CARAT)
				{
					delete MatchQueryToken(questio::parser::CARAT);
					boost = MatchQueryToken(questio::parser::NUMBER);
				}
    
			//todo: check term->Value+1
			q = GetFieldQuery(field, analyzer, term->Value+1);
			if(slop != NULL && q->instanceOf(_T("PhraseQuery")) )
				{
					try
						{
							int_t s = stringToInteger(slop->Value+1);
							((PhraseQuery*)q)->setSlop( s );
						}
					catch(...)
						{
							// ignored
						}
				}
			break;
		} // end of switch
	delete term;
    
	if(boost != NULL)
		{
			float_t f = 1.0F;
			try
				{
					//TODO: check this
					char_t* tmp;
					f = stringToFloat(boost->Value, &tmp);
					//f = Single.Parse(boost->Value, NumberFormatInfo.InvariantInfo);
				}
			catch(...)
				{
					// ignored
				}
			delete boost;
			q->setBoost( f);
		}
    
	return q;
}
    
// matches for QueryToken of the specified type and returns it
// otherwise Exception throws
QueryToken*
QueryParser::MatchQueryToken(QueryTokenTypes expectedType)
{
	if(tokens->Count() == 0)
		{
			parserBase::throwParserException(_T("Error: UnExpected End of Program"),' ',0,0);
		}
    
	QueryToken* t = &tokens->Extract();
	if (expectedType != t->Type)
		{
			char_t buf[200];
			stringPrintF(buf,_T("Error: Unexpected QueryToken: %d, expected: %d"),t->Type,expectedType);
			delete t;
			parserBase::throwParserException(buf,' ',0,0);
		}
	return t;
}

