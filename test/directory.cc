/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#include "directory.h"
#include <iostream>

#include <stdlib.h>
#include <time.h>
#include <string.h>


using namespace directory_test;

using namespace questio;

static char *test_str = "the quick brown fox jumped over the lazy dog";

void
test_dir( store::Directory *dir ){

	store::OutputStream &os = dir->createFile("foo");
 	long_t size = strlen(test_str);
	os.writeChars(test_str,0,strlen(test_str) );
	os.close();


// 	std::cout << is.Length() << std::endl;
// 	CPPUNIT_ASSERT( size == os.Length() );


	char **files;
	int_t num_files;
	dir->list( files,*&num_files );
	std::cout << num_files << " files" << std::endl;
	std::cout << "first: " << files[0] << std::endl;
	std::cout << "foo exists: " << dir->fileExists("foo") << std::endl;

	store::InputStream &is = dir->openFile("foo");

	char *buf = new char[size+1];
	unsigned char *buf2 = new unsigned char[size+1];
	is.readBytes( buf2, 0, size);
	is.readChars( buf, 0, size );

	std::cout << "buffer: " << buf << std::endl;
	std::cout << "buffer: " << buf2 << std::endl;
	std::cout << "buffer: " << is.readString() << std::endl;

//  	std::cout << "os buffer: " << (int) os.buffer << " : " << os.buffer << std::endl;

// 	std::cout << "is bytes: " << is.readByte() << is.readByte() << is.readByte() << std::endl;
	is.close();
	//	CPPUNIT_ASSERT( strcmp( test_str, buf ) == 0 );
}

void
fixture::create(){
	store::Directory *dir;
// 	dir = new store::FSDirectory("/tmp/test",true );
// 	test_dir( dir );
	dir = new store::RAMDirectory();
	test_dir( dir );

// 	field f;
// 	CPPUNIT_ASSERT( ! strcmp( f.name(),"field" ) );
}
