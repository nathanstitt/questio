/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _TESTS_DIRECTORY_H_
#define _TESTS_DIRECTORY_H_

#include "questio/ram_directory.h"
#include "questio/fs_directory.h"

#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace directory_test {

	struct fixture : public CppUnit::TestFixture  {
		void create();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Directory Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "create()",
								  &fixture::create ) );
	return suite;
	}

}

#endif // _TESTS_DIRECTORY_H_
