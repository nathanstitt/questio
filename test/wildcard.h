/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#ifndef _TEST_WILDCARD_H_
#define _TEST_WILDCARD_H_


#include "questio/questio.h"
#include "questio/ram_directory.h"
#include "questio/wildcard_query.h"



#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace wildcard_test {

	struct fixture : public CppUnit::TestFixture  {
		void asterisk();
		void question_mark();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Wildcard Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "asterisk()",
								  &fixture::asterisk ) );
	return suite;
	}

}

#endif // _TEST_WILDCARD_H_
