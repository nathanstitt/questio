/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */


#ifndef _SEARHER_DIRECTORY_H_
#define _SEARHER_DIRECTORY_H_

#include "questio/ram_directory.h"
#include "questio/fs_directory.h"

#include <cppunit/TestFixture.h>
#include <cppunit/TestAssert.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>


namespace searcher_test {

	struct fixture : public CppUnit::TestFixture  {
		void search();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Search Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "search()",
								  &fixture::search ) );
	return suite;
	}

}

#endif // _SEARHER_DIRECTORY_H_
