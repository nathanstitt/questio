/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#ifndef _TEST_STORE_H_
#define _TEST_STORE_H_

#include "questio/ram_directory.h"
#include "questio/fs_directory.h"

#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace store_test {

	struct fixture : public CppUnit::TestFixture  {
		void ram();
		void dir();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Store Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "ram()",
								  &fixture::ram ) );

		suite->addTest( new CppUnit::TestCaller<fixture>( "search()",
								  &fixture::dir ) );

	return suite;
	}

}

#endif // _TEST_STORE_H_
