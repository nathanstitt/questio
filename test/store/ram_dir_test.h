/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _TEST_STORE_RAM_DIR_H_
#define _TEST_STORE_RAM_DIR_H_


#include "test/test.h"

namespace ram_dir_test {

	struct fixture : public CppUnit::TestFixture  {
		void list();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Store Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "list()",
								  &fixture::list ) );

	return suite;
	}

}

#endif // _TEST_STORE_RAM_DIR_H_
