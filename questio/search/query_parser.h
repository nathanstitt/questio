/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_parser_parser_
#define _questio_parser_parser_

#include "questio/parser_constants.h"
#include "questio/analysis_header.h"
#include "questio/reader.h"
#include "questio/search_header.h"
#include "questio/term.h"


#include "questio/token.h"
#include "questio/parser_base.h"
#include "questio/lexer.h"


namespace questio{
	namespace parser{
		// <summary>
		// <p>It's a query parser.
		// The only method that clients should need to call is Parse().
		// The syntax for query const char_t*s is as follows:
		// A Query is a series of clauses. A clause may be prefixed by:</p>
		// <ul>
		//	<li>a plus (+) or a minus (-) sign, indicating that the 
		//	clause is required or prohibited respectively; or</li>
		//	<li>a term followed by a colon, indicating the field to be searched.
		//	This enables one to construct queries which search multiple fields.</li>
		//	</ul>
		//	<p>
		//	A clause may be either:</p>
		//	<ul>
		//	<li>a term, indicating all the documents that contain this term; or</li>
		//	<li>a nested query, enclosed in parentheses. Note that this may be 
		//	used with a +/- prefix to require any of a set of terms.</li>
		//	</ul>
		//	<p>
		// Thus, in BNF, the query grammar is:</p>
		//	<code>
		//	Query  ::= ( Clause )*
		//	Clause ::= ["+", "-"] [&lt;TERM&gt; ":"] ( &lt;TERM&gt; | "(" Query ")" )
		//	</code>
		//	<p>
		//	Examples of appropriately formatted queries can be found in the test cases.
		//	</p>
		// </summary>
		class QueryParser : public parserBase
		{
		private:
			Analyzer& analyzer;
			const char_t* field;
			TokenList* tokens;
	
		public:
			// Initializes a new instance of the parser class with a specified field and
			// analyzer values.
			QueryParser(const char_t* _field, Analyzer& _analyzer);
			~QueryParser();

			// <summary>
			// Returns a new instance of the parser class with a specified query, field and
			// analyzer values.
			// </summary>
			// <param name="query">The query to parse.</param>
			// <param name="field">The default field for query terms.</param>
			// <param name="analyzer">Used to find terms in the query text.</param>
			// <returns></returns>
			static Query& Parse(const char_t* query, const char_t* field, Analyzer& analyzer);

			// <summary>
			// Returns a parsed Query instance.
			// </summary>
			// <param name="query">The query value to be parsed.</param>
			// <returns>A parsed Query instance.</returns>
			Query& Parse(const char_t* query);

			// <summary>
			// Returns a parsed Query instance.
			// </summary>
			// <param name="reader">The TextReader value to be parsed.</param>
			// <returns>A parsed Query instance.</returns>
			Query& Parse(Reader& reader);


		private:
			// matches for CONJUNCTION
			// CONJUNCTION ::= <AND> | <OR>
			int_t MatchConjunction();

			// matches for MODIFIER
			// MODIFIER ::= <PLUS> | <MINUS> | <NOT>
			int_t MatchModifier();


			// matches for QUERY
			// QUERY ::= [MODIFIER] CLAUSE (<CONJUNCTION> [MODIFIER] CLAUSE)*
			Query* MatchQuery(const char_t* field);

			// matches for CLAUSE
			// CLAUSE ::= [TERM <COLON>] ( TERM | (<LPAREN> QUERY <RPAREN>))
			Query* MatchClause(const char_t* field);

			// matches for TERM
			// TERM ::= TERM | PREFIXTERM | WILDTERM | NUMBER
			//			[ <FUZZY> ] [ <CARAT> <NUMBER> [<FUZZY>]]
			//
			//			| (<RANGEIN> | <RANGEEX>) [<CARAT> <NUMBER>]
			//			| <QUOTED> [SLOP] [<CARAT> <NUMBER>]
			Query* MatchTerm(const char_t* field);

			// matches for QueryToken of the specified type and returns it
			// otherwise Exception throws
			QueryToken* MatchQueryToken(QueryTokenTypes expectedType);
		};
	} // namespace parser
} // namespace questio
#endif
