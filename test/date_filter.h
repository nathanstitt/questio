/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#ifndef _TEST_DATE_FILTER_H_
#define _TEST_DATE_FILTER_H_

#include "questio/questio.h"
#include "questio/ram_directory.h"
#include "questio/fs_directory.h"

#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace date_filter_test {

	struct fixture : public CppUnit::TestFixture  {
		void before();
		void after();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Date Filter Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "before()",
								  &fixture::before ) );
		suite->addTest( new CppUnit::TestCaller<fixture>( "after()",
								  &fixture::after ) );

	return suite;

	}

}

#endif // _TEST_DATE_FILTER_H_
