/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#ifndef _TEST_QUERY_PARSER_H_
#define _TEST_QUERY_PARSER_H_

#include "questio/ram_directory.h"
#include "questio/fs_directory.h"

#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace query_parser_test {

	struct fixture : public CppUnit::TestFixture  {
		void simple();
		void punct();
		void slop();
		void number();
		void wildcard();
		void QPA();
		void range();
		void escaped();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Query Parser Tests" );

// 		suite->addTest( new CppUnit::TestCaller<fixture>( "simple()",
// 								  &fixture::simple ) );
// 		suite->addTest( new CppUnit::TestCaller<fixture>( "punct()",
// 								  &fixture::punct ) );
// 		suite->addTest( new CppUnit::TestCaller<fixture>( "slop()",
// 								  &fixture::slop ) );
//  		suite->addTest( new CppUnit::TestCaller<fixture>( "number()",
//  								  &fixture::number ) );
		suite->addTest( new CppUnit::TestCaller<fixture>( "wildcard()",
								  &fixture::wildcard ) );
// 		suite->addTest( new CppUnit::TestCaller<fixture>( "QPA()",
// 								  &fixture::QPA ) );
// 		suite->addTest( new CppUnit::TestCaller<fixture>( "range()",
// 								  &fixture::range ) );
// 		suite->addTest( new CppUnit::TestCaller<fixture>( "escaped()",
// 								  &fixture::escaped ) );


	return suite;
	}

}

#endif // _TEST_QUERY_PARSER_H_
