/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_TokenList_
#define _questio_parser_TokenList_

#include "questio/void_list.h"
#include "questio/token.h"
namespace questio{
	namespace parser {

		// Represents a list of the tokens.
		class TokenList : public gc {
		private:
			questio::util::VoidList<QueryToken*> tokens;

		public:
			TokenList();
			~TokenList();

			void Add(QueryToken* token);

			void Push(QueryToken* token);

			QueryToken& Peek();

			QueryToken& Extract();

			int_t Count();
		};
	}
}
#endif
