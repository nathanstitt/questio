/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include <cppunit/extensions/HelperMacros.h>

#include "questio/store/ram_directory.h"
#include "questio/store/ram_file.h"

#include "test_dir.h"


CPPUNIT_TEST_SUITE_REGISTRATION( dir_test );

void
dir_test::list(){
	while ( directory *d = get_dir() ){
		d->create_file( "foo-1" );
		d->create_file( "foo-2" );
		d->create_file( "foo-3" );

	// 	directory::files_container fc;
// 		directory::files_insert_iterator it( fc,fc.begin() );
// 		CPPUNIT_ASSERT_MESSAGE("conainer not empty", fc.empty() );
// 		d->files( fc );
// 		CPPUNIT_ASSERT_MESSAGE("conainer did not get proper number of elements inserted", fc.size() == 3 );
	}

}
