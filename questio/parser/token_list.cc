/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/token_list.h"

#include "questio/void_list.h"
#include "questio/token.h"

using namespace questio::parser;


TokenList::TokenList()
{
}
TokenList::~TokenList(){
    	tokens.dv = true;
    	tokens.clear();
}
    
void TokenList::Add(QueryToken* token)
{
    	tokens.push_front(token);
}
    
void TokenList::Push(QueryToken* token)
{
    	tokens.push_back(token);
}
    
QueryToken& TokenList::Peek()
{
    	return *tokens[tokens.size()-1];
}
    
QueryToken& TokenList::Extract()
{
    	QueryToken& token = Peek();
    	tokens.pop_back();
    	return token;
}
    
int_t TokenList::Count()
{
    	return tokens.size();
}

