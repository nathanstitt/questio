/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/lexer.h"

#include "questio/parser_constants.h"
#include "questio/fast_char_stream.h"
#include "questio/reader.h"
#include "questio/string_buffer.h"
#include "questio/token_list.h"
#include "questio/token.h"
#include "questio/parser_base.h"

using namespace questio::util;

namespace questio{ namespace parser{
    lexer::lexer(const char_t* query):
    	reader ( *new FastCharStream( *new StringReader(query) ) ),
    	delSR(true)
    {
    	// use this
    }
    
    // Initializes a new instance of the lexer class with the specified
    // TextReader to lex.
    lexer::lexer(Reader& source):
    	reader ( *new FastCharStream(source) ),
    	delSR(false)
    {
    }
    
    lexer::~lexer(){
    	if ( delSR )
    		delete &reader.input;
    	delete &reader;
    }
    
    // <summary>
    // Breaks the input stream onto the tokens list and returns it.
    // </summary>
    // <returns>The tokens list.</returns>
    TokenList& lexer::Lex()
    {
    	QueryToken* token = GetNextToken();
    	while(true)
    	{
    		if(token != NULL)
    			tokens.Add(token);
    		else
    		{
    			tokens.Add(new QueryToken( questio::parser::EOF_));
    			return tokens;
    		}
    
    		token = GetNextToken();
    	}
    }
    
    QueryToken* lexer::GetNextToken()
    {
    	while(!reader.Eos())
    	{
    		char_t ch = reader.GetNext();
    
    		// skipping whitespaces
    		if( isspace(ch)!=0 )
    		{
    			continue;
    		}
    		char_t buf[250] = {ch,'\0'};
    		switch(ch)
    		{
    			case '+':
    				return new QueryToken(buf , questio::parser::PLUS);
    			case '-':
    				return new QueryToken(buf, questio::parser::MINUS);
    			case '(':
    				return new QueryToken(buf, questio::parser::LPAREN);
    			case ')':
    				return new QueryToken(buf, questio::parser::RPAREN);
    			case ':':
    				return new QueryToken(buf, questio::parser::COLON);
    			case '!':
    				return new QueryToken(buf, questio::parser::NOT);
    			case '^':
    				return new QueryToken(buf, questio::parser::CARAT);
    			case '~':
    				if( isNumber( reader.Peek())!=0 )
    				{
    					const char_t* number = ReadIntegerNumber(ch);
    					QueryToken* ret = new QueryToken(number, questio::parser::SLOP);
						delete number;
						return ret;
    				}
    				else
    				{
    					return new QueryToken(buf, questio::parser::FUZZY);
    				}
    			case '"':
    				return ReadQuoted(ch);
    			case '[':
    				return ReadInclusiveRange(ch);
    			case '{':
    				return ReadExclusiveRange(ch);
    			case ']':
    			case '}':
    			case '*':
    				parserBase::throwParserException( _T("Unrecognized char_t %d at %d::%d."), ch, reader.Column(), reader.Line() );
    			default:
    				return ReadTerm(ch);
    				
    		} // end of swith
    
    	}
    	return NULL;
    }
    
    // Reads an integer number
    const char_t* lexer::ReadIntegerNumber(const char_t ch)
    {
    	StringBuffer number;
    	number.append(ch); //TODO: check this
    	while(!reader.Eos() && isNumber(reader.Peek())!=0 )
    	{
    		number.append(reader.GetNext());
    	}
    	return number.ToString();
    }
    
    // Reads an inclusive range like [some words]
    QueryToken* lexer::ReadInclusiveRange(const char_t prev)
    {
    	char_t ch = prev;
    	StringBuffer range;
    	range.append(ch);
    
    	while(!reader.Eos())
    	{
    		ch = reader.GetNext();
    		range.append(ch);
    
    		if(ch == ']')
    			return new QueryToken(range.getBuffer(), questio::parser::RANGEIN);
    	}
		parserBase::throwParserException(_T("Unterminated inclusive range! %s %d::%d"),' ',reader.Column(),reader.Column());
		return NULL;
    }
    
    // Reads an exclusive range like {some words}
    QueryToken* lexer::ReadExclusiveRange(const char_t prev)
    {
    	char_t ch = prev;
    	StringBuffer range;
    	range.append(ch);
    
    	while(!reader.Eos())
    	{
    		ch = reader.GetNext();
    		range.append(ch);
    
    		if(ch == '}')
    			return new QueryToken(range.getBuffer(), questio::parser::RANGEEX);
    	}
    	parserBase::throwParserException(_T("Unterminated exclusive range! %s %d::%d"),' ',reader.Column(),reader.Column() );
		return NULL;
    }
    
    // Reads quoted string like "something else"
    QueryToken* lexer::ReadQuoted(const char_t prev)
    {
    	char_t ch = prev;
    	StringBuffer quoted;
    	quoted.append(ch);
    
    	while(!reader.Eos())
    	{
    		ch = reader.GetNext();
    		quoted.append(ch);
    
    		if(ch == '"')
    			return new QueryToken(quoted.getBuffer(), questio::parser::QUOTED);
    	}
    	parserBase::throwParserException(_T("Unterminated string! %s %d::%d"),' ',reader.Column(),reader.Column());
		return NULL;
    }
    
    QueryToken* lexer::ReadTerm(const char_t prev)
    {
    	char_t ch = prev;
    	bool completed = false;
    	int_t asteriskCount = 0;
    	bool hasQuestion = false;
    
    	StringBuffer val;
    
    	while(true)
    	{
    		switch(ch)
    		{
				case '\\':
					{
						const char_t* re = ReadEscape(ch);
    					val.append( re );
						delete re;
					}
    				break;
    			case '*':
    				asteriskCount++;
    				val.append(ch);
    				break;
    			case '?':
    				hasQuestion = true;
    				val.append(ch);
    				break;
    			case '\n':
    			case '\t':
    			case ' ':
    			case '+':
    			case '-':
    			case '!':
    			case '(':
    			case ')':
    			case ':':
    			case '^':
    			case '[':
    			case ']':
    			case '{':
    			case '}':
    			case '"':
    			case '~':
    				// create new QueryToken
    				reader.UnGet();
    				completed = true;
    				break;
    			default:
    				val.append(ch);
    				break;
    		} // end of switch
    
    		if(completed || reader.Eos())
    			break;
    		else
    			ch = reader.GetNext();
    	}
    
    	// create new QueryToken
    	if(hasQuestion)
    		return new QueryToken(val.getBuffer(), questio::parser::WILDTERM);
    
    	else if(asteriskCount == 1 && val.getBuffer()[val.length() - 1] == '*')
    		return new QueryToken(val.getBuffer(), questio::parser::PREFIXTERM);
    
    	else if(asteriskCount > 0)
    		return new QueryToken(val.getBuffer(), questio::parser::WILDTERM);
    
    	else if( stringICompare(val.getBuffer(), _T("AND"))==0 || stringCompare(val.getBuffer(), _T("&&"))==0 )
    		return new QueryToken(val.getBuffer(), questio::parser::AND_);
    
    	else if( stringICompare(val.getBuffer(), _T("OR"))==0 || stringCompare(val.getBuffer(), _T("||"))==0)
    		return new QueryToken(val.getBuffer(), questio::parser::OR);
    
    	else if( stringICompare(val.getBuffer(), _T("NOT"))==0 )
    		return new QueryToken(val.getBuffer(), questio::parser::NOT);
    
    	else{
    
    		char_t* lwr = stringLower( val.ToString() );
    		char_t* upr = stringUpper( val.ToString() );
    		bool n = (stringCompare(lwr,upr) == 0);
    		delete lwr; delete upr;
    		
    		if ( n )
    			return new QueryToken(val.getBuffer(), questio::parser::NUMBER);
    		else
    			return new QueryToken(val.getBuffer(), questio::parser::TERM);
    	}
    }
    
    
    const char_t* lexer::ReadEscape(const char_t prev)
    {
    	char_t ch = prev;
    	StringBuffer val;
    	val.append(ch);
    
    	ch = reader.GetNext();
    	int_t idx = stringCSpn( val.getBuffer(), _T("\\+-!():^[]{}\"~*") ); 
    	if(idx == 0)
    	{
    		val.append( ch );
    		return val.ToString();
    	}
    	parserBase::throwParserException(_T("Unrecognized escape sequence at %s %d::%d"), ' ',reader.Column(),reader.Line());
		return 0;
    }
}}
