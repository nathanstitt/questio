/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/fields_writer.h"

#include "questio/void_map.h"
#include "questio/reader.h"
#include "questio/directory.h"
#include "questio/output_stream.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/field_infos.h"


using namespace questio::index;
	
//static 
const char_t* FieldsWriter::segmentname( const char_t* segment, const char_t* ext ){
	char_t* buf = new char_t[MAX_PATH];
	stringPrintF(buf,_T("%s%s"), segment,ext );
	return buf;
}

FieldsWriter::FieldsWriter( store::Directory& d, const char_t* segment, FieldInfos& fn):
	fieldInfos(fn)
{
	const char_t* buf = segmentname(segment,_T(".fdt"));
	fieldsStream = &d.createFile ( buf );
	delete buf;
	    
	buf = segmentname(segment,_T(".fdx"));
	indexStream = &d.createFile( buf );
	delete buf;
}


void FieldsWriter::close() {
	fieldsStream->close();
	indexStream->close();

	_DELETE( fieldsStream );
	_DELETE( indexStream );
}

void FieldsWriter::addDocument(questio::document::Document& doc) {
	indexStream->writeLong(fieldsStream->getFilePointer());
	int_t storedCount = 0;


	questio::document::DocumentFieldEnumeration& fields = doc.fields();
	while (fields.hasMoreElements()) {
		questio::document::Field* field = fields.nextElement();
		if (field->IsStored())
			storedCount++;
	}

	fieldsStream->writeVInt(storedCount);

	fields = doc.fields();
	while (fields.hasMoreElements()) {
		questio::document::Field* field = fields.nextElement();
		if (field->IsStored()) {
			fieldsStream->writeVInt(fieldInfos.fieldNumber(field->Name()));

			l_byte_t bits = 0;
			if (field->IsTokenized())
				bits |= 1;
			//FEATURE: can this data be compressed? A bit could be set to compress or not compress???
			fieldsStream->writeByte(bits);

			//FEATURE: this problem in Java Lucene too, if using Reader, data is not stored.
			if ( field->StringValue() == NULL ){
				questio::util::Reader* r = field->ReaderValue();
				int_t rp = r->position();
				r->seek(0);
				int_t rl = r->available();

				char_t* rv = new char_t[rl];
				r->read(rv,0,rl);
				r->seek(rp); //reset position

				//simulate writeString
				fieldsStream->writeVInt(rl);
				fieldsStream->writeChars(rv,0,rl);
				delete rv;
			}else
				fieldsStream->writeString(field->StringValue());
		}
	}


}


