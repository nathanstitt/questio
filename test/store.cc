/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "store.h"

using namespace questio::store;
using namespace questio::util;
using namespace std;


static void StoreTest(int_t count, bool ram){
	srand(1251971);
	int_t i;

	long_t veryStart = questio::util::Misc::currentTimeMillis();
	long_t start = questio::util::Misc::currentTimeMillis();

	Directory& store = (ram?(Directory&)*new RAMDirectory(): (Directory&)FSDirectory::getDirectory(_T("test.store"), true) );
	int_t LENGTH_MASK = 0xFFF;
	char_t name[260];

	for (i = 0; i < count; i++) {
		stringPrintF(name,_T("%li.dat"),i);

		int_t length = rand() & LENGTH_MASK;
		l_byte_t b = (l_byte_t)(rand() & 0x7F);

		OutputStream& file = store.createFile(name);

		for (int_t j = 0; j < length; j++)
			file.writeByte(b);

		file.close();
		delete &file;
	}
	_cout << (questio::util::Misc::currentTimeMillis() - start) << _T(" total milliseconds to create") << endl;

	if (!ram){
		//store.close();
		store = (Directory&)FSDirectory::getDirectory(_T("test.store"), false);
	}
	srand(1251971);
	start = questio::util::Misc::currentTimeMillis();

	for (i = 0; i < count; i++) {
		stringPrintF(name,_T("%li.dat"),i);
		int_t length = rand() & LENGTH_MASK;
		l_byte_t b = (l_byte_t)(rand() & 0x7F);
		InputStream& file = store.openFile(name);
		
		CPPUNIT_ASSERT_MESSAGE("length incorrect",file.Length() == length);

		for (int_t j = 0; j < length; j++){
			CPPUNIT_ASSERT_EQUAL_MESSAGE("contents incorrect",file.readByte(), b );
		}
		file.close();
		delete &file;
	}


	_cout << (questio::util::Misc::currentTimeMillis() - start) <<  _T(" total milliseconds to read") << endl;

	srand(1251971);
	start = questio::util::Misc::currentTimeMillis();

	for (i = 0; i < count; i++) {
		stringPrintF(name,_T("%li.dat"),i);
		store.deleteFile(name);
	}

	_cout << (questio::util::Misc::currentTimeMillis() - start) << _T(" total milliseconds to delete") << endl;
	_cout << (questio::util::Misc::currentTimeMillis() - veryStart) << _T(" total milliseconds") << endl;

	store.close();
	if ( ram )
		delete &store;
}


void
store_test::fixture::ram(){
 	StoreTest(600, true);
}

void
store_test::fixture::dir(){
 	StoreTest(600, false);
}
