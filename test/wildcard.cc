/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "wildcard.h"

using namespace questio::store;
using namespace questio::search;


void
wildcard_test::fixture::asterisk(){
	RAMDirectory indexStore;
	IndexWriter& writer = *new IndexWriter(indexStore, *new SimpleAnalyzer(), true);
	Document doc1;
	Document doc2;
	doc1.add(Field::Text(_T("body"), _T("metal")));
	doc2.add(Field::Text(_T("body"), _T("metals")));
	        
	writer.addDocument(doc1);
	writer.addDocument(doc2);
	writer.optimize();
		    
	IndexReader& reader = IndexReader::open(indexStore);
	IndexSearcher& searcher = *new IndexSearcher(reader);
	Query* query1 = new TermQuery(*new Term(_T("body"), _T("metal")));
	Query* query2 = new WildcardQuery(new Term(_T("body"), _T("metal*")));
	Query* query3 = new WildcardQuery(new Term(_T("body"), _T("m*tal")));
	Query* query4 = new WildcardQuery(new Term(_T("body"), _T("m*tal*")));

	Hits* result = NULL;
	    
	result = &searcher.search(*query1);
	CPPUNIT_ASSERT(1 == result->Length());
	    
	result = &searcher.search(*query2);
	CPPUNIT_ASSERT(2 == result->Length());
	    
	result = &searcher.search(*query3);
	CPPUNIT_ASSERT(1 == result->Length());
	    
	result = &searcher.search(*query4);
	CPPUNIT_ASSERT(2 == result->Length());
	    
	writer.close();
}

void
question_mark(){
	RAMDirectory indexStore;
	IndexWriter& writer = *new IndexWriter(indexStore, *new SimpleAnalyzer(), true);
	Document doc1;
	Document doc2;
	Document doc3;
	Document doc4;
	doc1.add(Field::Text(_T("body"), _T("metal")));
	doc2.add(Field::Text(_T("body"), _T("metals")));
	doc3.add(Field::Text(_T("body"), _T("mXtals")));
	doc4.add(Field::Text(_T("body"), _T("mXtXls")));
	writer.addDocument(doc1);
	writer.addDocument(doc2);
	writer.addDocument(doc3);
	writer.addDocument(doc4);
	writer.optimize();
    		
	IndexReader& reader = IndexReader::open(indexStore);
	IndexSearcher& searcher = *new IndexSearcher(reader);
	Query* query1 = new WildcardQuery(new Term(_T("body"), _T("m?tal"))); 
	Query* query2 = new WildcardQuery(new Term(_T("body"), _T("metal?")));
	Query* query3 = new WildcardQuery(new Term(_T("body"), _T("metals?")));
	Query* query4 = new WildcardQuery(new Term(_T("body"), _T("m?t?ls")));

	Hits* result = NULL;
	    
	result = &searcher.search(*query1);
	CPPUNIT_ASSERT(1 == result->Length());
	    
	result = &searcher.search(*query2);
	CPPUNIT_ASSERT(2 == result->Length());
	    
	result = &searcher.search(*query3);
	CPPUNIT_ASSERT(1 == result->Length());
	    
	result = &searcher.search(*query4);
	CPPUNIT_ASSERT(3== result->Length());
	    
	writer.close();
}
