/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "ram_dir_test.h"
#include "questio/store/ram_directory.h"
#include "questio/store/ram_file.h"

using namespace questio::store;

test_list( directory *d ){
	


}

void
ram_dir_test::fixture::list(){

	ram_directory *d = new ram_directory;
	bool thrown = false;
	try {
		d->open_file("non_existant_file");
	}
	catch ( std::runtime_error &err ){
		thrown = true;
	}

	CPPUNIT_ASSERT_MESSAGE( "allowed open of non existant file", ! thrown );


}


