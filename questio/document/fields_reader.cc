/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/fields_reader.h"

#include "questio/void_map.h"
#include "questio/directory.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/field_infos.h"


using namespace questio::index;

//static 
const char_t* FieldsReader::segmentname(const char_t* segment, const char_t* ext ){
	char_t* buf = new char_t[MAX_PATH];
	stringPrintF(buf,_T("%s%s"), segment,ext );
	return buf;
}

FieldsReader::FieldsReader( store::Directory& d, const char_t* segment, FieldInfos& fn):
	fieldInfos(fn)
{
	const char_t* buf = segmentname(segment,_T(".fdt"));
	fieldsStream = &d.openFile( buf );
	delete buf;

	buf = segmentname(segment,_T(".fdx"));
	indexStream = &d.openFile( buf );
	delete buf;

	size = (int_t)indexStream->Length()/8;
}

FieldsReader::~FieldsReader(){
}
    
void FieldsReader::close() {
	fieldsStream->close();
	indexStream->close();
	_DELETE(fieldsStream);
	_DELETE(indexStream);
}

int_t FieldsReader::Size() {
	return size;
}

questio::document::Document& FieldsReader::doc(int_t n) {
	indexStream->seek(n * 8L);
	long_t position = indexStream->readLong();
	fieldsStream->seek(position);
	    
	questio::document::Document& doc = *new questio::document::Document();
	int_t numFields = fieldsStream->readVInt();
	for (int_t i = 0; i < numFields; i++) {
		int_t fieldNumber = fieldsStream->readVInt();
		FieldInfo& fi = fieldInfos.fieldInfo(fieldNumber);

		l_byte_t bits = fieldsStream->readByte();

		char_t* fvalue = fieldsStream->readString(true);
		questio::document::Field& f = *new questio::document::Field(
									  fi.name,		  // name
									  fvalue, // read value
									  true,			  // stored
									  fi.isIndexed,		  // indexed
									  (bits & 1) != 0 );
		delete fvalue;

		doc.add( f );	  // tokenized
	}

	return doc;
}


