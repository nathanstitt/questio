/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/field_infos.h"

#include "questio/directory.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/void_map.h"
#include "questio/field_info.h"


namespace questio{
	namespace index {

		FieldInfos::FieldInfos() {
			add( _T(""), false);
			byName.dv = true;
			byName.dk = true;
		}
	
		FieldInfos::~FieldInfos(){

		}

		FieldInfos::FieldInfos( store::Directory& d, const char_t* name) {
			store::InputStream& input = d.openFile(name);
			_TRY {
				read(input);
			} _FINALLY (
				    input.close();
				    delete &input;
				    );

			byName.dv = true;
			byName.dk = true;
		}

		void FieldInfos::add(questio::document::Document& doc) {
			questio::document::DocumentFieldEnumeration& fields  = doc.fields();
			while (fields.hasMoreElements()) {
				questio::document::Field* field = fields.nextElement();
				add(field->Name(), field->IsIndexed());
			}
			delete &fields;
		}

		void FieldInfos::add(FieldInfos& other) {
			for (int_t i = 0; i < other.size(); i++) {
				FieldInfo& fi = other.fieldInfo(i);
				add(fi.name, fi.isIndexed);
			}
		}

		void FieldInfos::add( char_t* name, const bool isIndexed) {
			if ( byName.exists(name) ){
				FieldInfo& fi = fieldInfo(name);
				if (fi.isIndexed != isIndexed)
					fi.isIndexed = true;
			}else
				addInternal(name, true,isIndexed);
		}

		int_t FieldInfos::fieldNumber(const char_t* fieldName)const {
			try{
				FieldInfo* fi = &fieldInfo(fieldName);
				return fi->number;
			}catch(...){}
			return -1;
		}


		FieldInfo& FieldInfos::fieldInfo(const char_t* fieldName) const {
			return *byName.get(fieldName);
		}
		const char_t* FieldInfos::fieldName(const int_t fieldNumber)const {
			return fieldInfo(fieldNumber).name;
		}

		FieldInfo& FieldInfos::fieldInfo(const int_t fieldNumber) const {
			return *byNumber.at(fieldNumber);
		}

		int_t FieldInfos::size()const {
			return byNumber.size();
		}

		void FieldInfos::write(questio::store::Directory& d, const char_t* name) {
			store::OutputStream& output = d.createFile(name);
			_TRY {
				write(output);
			} _FINALLY (
				    output.close();
				    delete &output;
				    );
		}

		void FieldInfos::write(questio::store::OutputStream& output) {
			output.writeVInt(size());
			for (int_t i = 0; i < size(); i++) {
				FieldInfo& fi = fieldInfo(i);
				output.writeString(fi.name);
				output.writeByte((l_byte_t)(fi.isIndexed ? 1 : 0));
			}
		}

		void FieldInfos::read(questio::store::InputStream& input) {
			int_t size = input.readVInt();
			for (int_t i = 0; i < size; i++){
				char_t* rs = input.readString(true); //calling convention is right to left ihere
				addInternal(rs, false, input.readByte() != 0);
			}
		}
		void FieldInfos::addInternal( char_t* name, const bool dupName, const bool isIndexed) {
			FieldInfo* fi = new FieldInfo(name, isIndexed, byNumber.size());
			byNumber.push_back(fi);
			const char_t* tmp = name;
			if ( dupName )
				tmp = stringDuplicate(tmp);
			byName.put( tmp, fi);
		}

	} // namespace index
} // namespace questio
