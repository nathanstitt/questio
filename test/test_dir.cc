/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include <cppunit/extensions/HelperMacros.h>
#include "questio/store/fs_directory.h"
#include "questio/store/ram_directory.h"
#include "questio/questio.h"
#include "test_dir.h"
#include <iostream>
#include <unistd.h>

CPPUNIT_TEST_SUITE_REGISTRATION( dir_test<questio::store::ram_directory> );
CPPUNIT_TEST_SUITE_REGISTRATION( dir_test<questio::store::fs_directory> );

template <class T>
T*
dir_test<T>::get_dir(){
	return new T;
}


questio::store::fs_directory*
dir_test<questio::store::fs_directory>::get_dir(){
	questio::store::fs_directory *ret = new questio::store::fs_directory( "/tmp/questio-test",true );
	ret->clean_out();
	return ret;
}


template <class T>
void
dir_test<T>::list(){
	questio::store::directory *d = get_dir();

	d->open_file( "foo-1" );
	d->open_file( "foo-2" );
	d->open_file( "foo-3" );

	questio::store::directory::files_container fc;
	questio::store::directory::files_insert_iterator ii( fc,fc.begin() );
	d->list( ii );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get proper number of elements inserted", fc.size() == 3 );
		
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-1") != fc.end() );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-2") != fc.end() );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-3") != fc.end() );
		
	d->delete_file( "foo-2" );
	fc.clear();
	questio::store::directory::files_insert_iterator ii2( fc,fc.begin() );
	d->list( ii2 );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get proper number of elements inserted", fc.size() == 2 );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-1") != fc.end() );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-3") != fc.end() );
	d->rename_file( "foo-1","foo-4" );
	fc.clear();
	questio::store::directory::files_insert_iterator ii3( fc,fc.begin() );
	d->list( ii3 );
		
	CPPUNIT_ASSERT_MESSAGE("conainer did not get proper number of elements inserted", fc.size() == 2 );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-3") != fc.end() );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get contain element", std::find(fc.begin(), fc.end(), "foo-4") != fc.end() );
	
}

template <class T>
void
dir_test<T>::exists(){
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("file exists when it should not", ! d->file_exists("foo-1" ) );
	d->open_file( "foo-1" );

	CPPUNIT_ASSERT_MESSAGE("file does not exist when it should", d->file_exists("foo-1" ) );
}


template <class T>
void
dir_test<T>::modified(){
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("file has a modification time when it doesn't exist",  d->file_modified("foo-1" ) == 0 );
	d->open_file( "foo-1" );
	sleep(1);
	CPPUNIT_ASSERT_MESSAGE("file has 0 modification time -- either it was not created properly or not using millisecond precision.", d->file_modified("foo-1" ) > 0 );
}

template <class T>
void
dir_test<T>::delete_file(){
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("allowed file deletion of a non esistant file",  ! d->delete_file("foo-1" ) );
	d->open_file( "foo-1" );
	CPPUNIT_ASSERT_MESSAGE("did not delete file",  d->delete_file("foo-1" ) );
}
template <class T>
void
dir_test<T>::rename(){
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("allowed file rename of a non esistant file",  ! d->rename_file("foo-1","heheh" ) );
	d->open_file( "foo-1" );
	CPPUNIT_ASSERT_MESSAGE("did not rename file",  d->rename_file("foo-1","foo-2" ) );
	questio::store::directory::files_container fc;
	questio::store::directory::files_insert_iterator ii( fc,fc.begin() );
	d->list( ii );
	CPPUNIT_ASSERT_MESSAGE("conainer did not get proper number of elements inserted", fc.size() == 1 );
	CPPUNIT_ASSERT_MESSAGE("conainer contains file renamed under old name", std::find(fc.begin(), fc.end(), "foo-1") == fc.end() );
	CPPUNIT_ASSERT_MESSAGE("conainer contains file renamed under old name", std::find(fc.begin(), fc.end(), "foo-2") != fc.end() );
}

template <class T>
void
dir_test<T>::length(){
	// we don't stress out the stream functions excessivly here, as that is covered by the stream tests
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("non existant file has non 0 length",  d->file_length("foo-1") == 0 );
	std::iostream *s = d->open_file( "foo-1" );
	s->put( 'a' );
 	s->flush();
	CPPUNIT_ASSERT_MESSAGE("file length not recording writing any data (is a serious error)", d->file_length("foo-1") > 0 );

	CPPUNIT_ASSERT_MESSAGE("file length reported incorrectly (may not be a serious error)", d->file_length("foo-1") == 1 );
}


template <class T>
void
dir_test<T>::create(){
	questio::store::directory *d = get_dir();

	CPPUNIT_ASSERT_MESSAGE("file exists when it should not", ! d->file_exists("foo-1" ) );
	d->open_file( "foo-1" );
	CPPUNIT_ASSERT_MESSAGE("file was not created", d->file_exists("foo-1" ) );

	questio::store::directory::files_container fc;
	questio::store::directory::files_insert_iterator ii( fc,fc.begin() );
	d->list( ii );
	CPPUNIT_ASSERT_MESSAGE("newly created file doesn't show up.", fc.size() == 1 );
	CPPUNIT_ASSERT_MESSAGE("conainer does not contain newly created file", std::find(fc.begin(), fc.end(), "foo-1") != fc.end() );
}

template <class T>
void
dir_test<T>::open_file(){
	// we don't stress out the stream functions excessivly here, as that is covered by the stream tests
	questio::store::directory *d = get_dir();
	CPPUNIT_ASSERT_MESSAGE("non existant file has non 0 length",  d->file_length("foo-1") == 0 );
	std::iostream *s  = d->open_file( "foo-1" );
	s->put( 'a' );
	s->flush();
	std::iostream *s2 = d->open_file( "foo-1" );
	s2->seekg( 0,std::ios::beg );
	CPPUNIT_ASSERT_MESSAGE("open_file does not contain value that was written earlier", s2->peek() == 'a' );
}

template <class T>
void
dir_test<T>::close(){
	questio::store::directory *d = get_dir();

	d->open_file( "foo-1" );
	questio::store::directory::files_container fc;
	questio::store::directory::files_insert_iterator ii( fc,fc.begin() );
	d->list( ii );
	CPPUNIT_ASSERT_MESSAGE("conainer does not contain newly created file", ! fc.empty() );



}
