/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/ram_directory.h"

namespace ram_dir_test {

	struct fixture : public CppUnit::TestFixture  {
		void ram();
	};

	#if (__GNUC__)
	__attribute__ ((unused))
	#endif
	static CppUnit::Test *suite(){
		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Store Tests" );

		suite->addTest( new CppUnit::TestCaller<fixture>( "ram()",
								  &fixture::ram ) );

	return suite;
	}

}

#endif // _TEST_STORE_H_
