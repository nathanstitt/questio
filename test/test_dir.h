/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _TEST_STORE_DIR_H_
#define _TEST_STORE_DIR_H_


#include "test/test.h"


#include <list>

template<typename T>
class dir_test : public CppUnit::TestFixture {
	CPPUNIT_TEST_SUITE( dir_test<T> );
 	CPPUNIT_TEST( list );
	CPPUNIT_TEST( exists );
	CPPUNIT_TEST( modified );
	CPPUNIT_TEST( delete_file );
	CPPUNIT_TEST( rename );
	CPPUNIT_TEST( length );
	CPPUNIT_TEST( create );
	CPPUNIT_TEST( open_file );
	CPPUNIT_TEST( close );
	CPPUNIT_TEST_SUITE_END();
private:
	T *get_dir();
public:
	void exists();
	void list();
	void modified();
	void delete_file();
	void rename();
	void length();
	void create();
	void open_file();
	void close();
};


#endif
