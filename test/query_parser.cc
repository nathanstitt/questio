/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "query_parser.h"
#include "questio/query_parser.h"
#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/standard_analyzer.h"
#include "questio/segment_header.h"
#include "questio/segments_reader.h"
#include <iostream>
#include <sstream>
using namespace questio::parser;
using namespace questio::analysis;
using namespace questio::analysis::standard;



class QPTestFilter: public TokenFilter {
public:

	bool inPhrase;
	int_t savedStart, savedEnd;

	/**
	 * Filter which discards the token 'stop' and which expands the
	 * token 'phrase' into 'phrase1 phrase2'
	 */
	QPTestFilter(TokenStream* in):
		TokenFilter(in,true),
		inPhrase(false),
		savedStart(0),
		savedEnd(0)
	{
	}

	Token* next() {
		if (inPhrase) {
			inPhrase = false;
			return new Token( _T("phrase2"), savedStart, savedEnd);
		}
		else
			for (Token* token = input->next(); token != NULL; token = input->next())
				if ( stringCompare(token->TermText(), _T("phrase")) == 0 ) {
					inPhrase = true;
					savedStart = token->StartOffset();
					savedEnd = token->EndOffset();
					return new Token( _T("phrase1"), savedStart, savedEnd);
				}
				else if ( stringCompare(token->TermText(), _T("stop") ) !=0 )
					return token;
		return NULL;
	}
};

class QPTestAnalyzer: public Analyzer {
public:
	QPTestAnalyzer() {
	}

	/** Filters LowerCaseTokenizer with StopFilter. */
	TokenStream& tokenStream(const char_t* fieldName, Reader* reader) {
		return *new QPTestFilter(new LowerCaseTokenizer(reader));
	}
};




Query* 
getQuery(const char_t* query, Analyzer* a) {
		bool del = (a==NULL);
		if (a == NULL)
			a = new SimpleAnalyzer();

		QueryParser qp(_T("field"), *a);
		static questio::store::RAMDirectory *rd=new questio::store::RAMDirectory;
		Query* ret = &qp.Parse(query);
		questio::index::IndexReader &sr = questio::index::SegmentsReader::open( *rd, false );
		std::cout<<  ret->getQueryName() << std::endl;
		ret->prepare( sr );
		if ( del )
			delete a;
		return ret;

}

std::string
test_eq(const char_t* query, Analyzer* a, const char_t* result )  {
	std::stringstream err;

	Query* q = getQuery(query, a);
	if ( q == NULL ) {
		err << "faild to get a valid query from getQuery";
		return err.str();
	}
	const char_t* s = q->toString(_T("field"));
	if ( stringCompare(s,result) != 0 ) {
		err << q->getQueryName() << " "
		    << query << "/ yielded /" << s 
		    << "/, expecting /" << result << "/";
	}

	delete s;
	delete q;
	return err.str();
}

void assertTrue(const char_t* query, Analyzer* a, const char_t* inst, const char_t* msg){
	Query* q = getQuery(query,a);
	bool success = q->instanceOf(inst);
	delete q;
	if ( !success )
		_cout << _T("Assert FAILED: ") << msg << endl;
}


void
query_parser_test::fixture::simple() {
	std::string err;
	err=test_eq("term term term", NULL, "term term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a AND b", NULL, "+a +b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("(a AND b)", NULL, "+a +b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("c OR (a AND b)", NULL, "c (+a +b)");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a AND NOT b", NULL, "+a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a AND -b", NULL, "+a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a AND !b", NULL, "+a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a && b", NULL, "+a +b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a && ! b", NULL, "+a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a OR b", NULL, "a b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a || b", NULL, "a b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a OR !b", NULL, "a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a OR ! b", NULL, "a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a OR -b", NULL, "a -b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("+term -term term", NULL, "+term -term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("foo:term AND field:anotherTerm", NULL,"+foo:term +anotherterm");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term AND \"phrase phrase\"", NULL, "+term +\"phrase phrase\"" );
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"hello there\"", NULL, "\"hello there\"" );
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );

// 	assertTrue( "a AND b", NULL,"BooleanQuery","a AND b") );
// 	assertTrue( "hello", NULL,"TermQuery", "hello") );
// 	assertTrue( "\"hello there\"", NULL,"PhraseQuery", "\"hello there\"") );

// 	CPPUNIT_NS::Asserter::failIf( ! err=test_eq("germ term^2.0", NULL, "germ term^2.0") , 
// 				      (msg),               
// 				      CPPUNIT_SOURCELINE() );

	err=test_eq("germ term^2.4", NULL, "germ term^2.4");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term^2", NULL, "term^2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term^2.322", NULL, "term^2.3"); // should only keep one signifigant decimal point
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term^2.3", NULL, "term^2.3");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"germ term\"^2.0", NULL, "\"germ term\"^2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"term germ\"^2", NULL, "\"term germ\"^2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("(foo OR bar) AND (baz OR boo)", NULL, "+(foo bar) +(baz boo)");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("((a OR b) AND NOT c) OR d", NULL, "(+(a b) -c) d");


	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("+(apple \"steve jobs\") -(foo bar baz)", NULL, "+(apple \"steve jobs\") -(foo bar baz)");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("+title:(dog OR cat) -author:\"bob dole\"", NULL, "+(title:dog title:cat) -author:\"bob dole\"");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );

#ifdef _UNICODE
	err=test_eq("türm term term", NULL, "türm term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("ümlaut", NULL, "ümlaut");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
#endif // _UNICOD

			                    
}

void
query_parser_test::fixture::punct() {
	Analyzer* a = new WhitespaceAnalyzer();
	std::string err;
	err=test_eq("a&b", a, "a&b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("a&&b", a, "a&&b");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq(".NET", a, ".NET");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
}

void
query_parser_test::fixture::slop() {
	std::string err;
	err=test_eq("\"term germ\"~2", NULL, "\"term germ\"~2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"term germ\"~2 flork", NULL, "\"term germ\"~2 flork");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"term\"~2", NULL, "term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\" \"~2 germ", NULL, "germ");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\"term germ\"~2^2.0", NULL, "\"term germ\"~2^2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
}

void
query_parser_test::fixture::number() {
	std::string err;
	// The numbers go away because SimpleAnalzyer ignores them
	err=test_eq("3", NULL, "");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term 1.0 1 2", NULL, "term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term term1 term2", NULL, "term term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	
	Analyzer* a = new StandardAnalyzer();
	err=test_eq("3", a, "3");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term 1.0 1 2", a, "term 1.0 1 2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term term1 term2", a, "term term1 term2");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
}

void
query_parser_test::fixture::wildcard() {
	std::string err;
// 	err=test_eq("term*", NULL, "term*");
// 	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
// 	err=test_eq("term*^2.11", NULL, "term*^2.1");
// 	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
// 	err=test_eq("term~", NULL, "term~");
// 	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
 	err=test_eq("term~^2", NULL, "term^2.0~");
 	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term^2~", NULL, "term^2.0~");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term*germ", NULL, "term*germ");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term*germ^3", NULL, "term*germ^3.0");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	
// 	assertTrue( _T("term*", NULL,_T("PrefixQuery", _T("term*") );
// 	assertTrue( _T("term*^2", NULL,_T("PrefixQuery", _T("term*^2") );
// 	assertTrue( _T("term~", NULL,_T("FuzzyQuery", _T("term~") );
// 	assertTrue( _T("term*germ", NULL,_T("WildcardQuery", _T("term*germ") );
}

void
query_parser_test::fixture::QPA() {
	QPTestAnalyzer qpAnalyzer;
	std::string err;
	err=test_eq("term term term", &qpAnalyzer, "term term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term +stop term", &qpAnalyzer, "term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term -stop term", &qpAnalyzer, "term term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("drop AND stop AND roll", &qpAnalyzer, "+drop +roll");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term phrase term", &qpAnalyzer, "term \"phrase1 phrase2\" term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("term AND NOT phrase term", &qpAnalyzer, "+term -\"phrase1 phrase2\" term");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("stop", &qpAnalyzer, "");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
// 	assertTrue( "term term term", &qpAnalyzer,_T("BooleanQuery", _T("term term term") );
// 	assertTrue( _T("term +stop", &qpAnalyzer,_T("TermQuery", _T("term +stop") );
}

void
query_parser_test::fixture::range() {
	std::string err;
	err=test_eq("[ a z]", NULL, "[a-z]");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	//	assertTrue( _T("[ a z]", NULL, _T("RangeQuery", _T("[ a z]") );
	err=test_eq("[ a z ]", NULL, "[a-z]");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("{ a z}", NULL, "{a-z}");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("{ a z }", NULL, "{a-z}");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("{ a z }^2.1", NULL, "{a-z}^2.1");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("[ a z] OR bar", NULL, "[a-z] bar");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("[ a z] AND bar", NULL, "+[a-z] +bar");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("( bar blar { a z}) ", NULL, "bar blar {a-z}");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("gack ( bar blar { a z}) ", NULL, "gack (bar blar {a-z})");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
}

void
query_parser_test::fixture::escaped() {
	Analyzer* a = new WhitespaceAnalyzer();
	std::string err;
	err=test_eq("\\[brackets", a, "\\[brackets");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\\[brackets", NULL, "brackets");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\\\\", a, "\\\\");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\\+blah", a, "\\+blah");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
	err=test_eq("\\(blah", a, "\\(blah");
	CPPUNIT_ASSERT_MESSAGE( err, err.empty() );
}
