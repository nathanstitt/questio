/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _TEST_STORE_DIR_H_
#define _TEST_STORE_DIR_H_


#include "questio/store/ram_directory.h"
#include "questio/store/ram_file.h"

#include "test/test.h"
#include <cppunit/extensions/HelperMacros.h>

#include <list>
using namespace questio::store;
typedef std::list<directory*> dirs_t;

class dir_test : public CppUnit::TestFixture {
	CPPUNIT_TEST_SUITE( dir_test );
	CPPUNIT_TEST( list );
	CPPUNIT_TEST_SUITE_END();
private:
	dirs_t dirs;
	std::list<directory*>::iterator it;
	directory* get_dir(){
		directory *d=*it;
		if ( ++it == dirs.end() ){
			d = 0;
		}
		return d;
	}
public:
	void list();
	void setUp(){
		dirs.clear();
		dirs.push_back( new ram_directory );

		it = dirs.begin();
	}
};


// 	struct fixture : public CppUnit::TestFixture  {
// 		void setUp();
// 		void list();
// 	};

// 	#if (__GNUC__)
// 	__attribute__ ((unused))
// 	#endif
// 	static CppUnit::Test *suite(){
// 		CppUnit::TestSuite *suite = new CppUnit::TestSuite( "Store Tests" );

// 		suite->addTest( new CppUnit::TestCaller<fixture>( "list()",
// 								  &fixture::list ) );

// 	return suite;
// 	}







#endif
