/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/token.h"

#include "questio/parser_constants.h"

namespace questio{ namespace parser{
    QueryToken::QueryToken(const char_t* value, const int_t start, const int_t end, const QueryTokenTypes type):
    	Value( stringDuplicate(value) ),
    	Start(start),
    	End(end),
    	Type(type)
    {
    }
    
    QueryToken::~QueryToken(){
    	delete Value;
    }
    
    // <summary>
    // Initializes a new instance of the Token class LUCENE_EXPORT.
    // </summary>
    QueryToken::QueryToken(const char_t* value, const QueryTokenTypes type):
    	Value(stringDuplicate(value)),
    	Start(0),
    	End(0),
    	Type(type)
    {
    	// use this
    }
    
    // <summary>
    // Initializes a new instance of the Token class LUCENE_EXPORT.
    // </summary>
    QueryToken::QueryToken(const QueryTokenTypes type):
    	Value(NULL),
    	Start(0),
    	End(0),
    	Type(type)
    {
    	// use this
    }
    
    // <summary>
    // Returns a string representation of the Token.
    // </summary>
    //QueryToken::ToString()
    //{
    //	return "<" + Type + "> " + Value;	
    //}
}}
