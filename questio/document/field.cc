/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/reader.h"
#include "questio/field.h"

namespace questio{ namespace document{ 

	Field::Field(char_t* Name, const char_t* String, bool store, bool index, bool token):
			name(stringDuplicate(Name)),
			stringValue( stringDuplicate(String) ),
			readerValue(NULL)
	{
		//TODO:
		/*if (Name == NULL)
			_THROWC("name cannot be null");
		if (String == NULL)
			_THROWC("value cannot be null");
        */
        
		isStored = store;
		isIndexed = index;
		isTokenized = token;
	}

	Field::Field(char_t* Name, questio::util::Reader* reader):
		name( stringDuplicate(Name) ),
		stringValue( NULL),
		readerValue(reader)
	{
		//TODO:
		/*if (name == NULL)
			_THROWC("name cannot be null");
		if (reader == NULL)
			_THROWC("value cannot be null");
        */
        
		isStored = false;
		isIndexed = true;
		isTokenized = true;
	}

	Field::Field(char_t* Name, questio::util::Reader* reader, bool store, bool index, bool token):
		name( stringDuplicate(Name) ),
		stringValue( NULL),
		readerValue( reader )
	{
		//TODO:
		/*if (name == NULL)
			_THROWC("name cannot be null");
		if (reader == NULL)
			_THROWC("value cannot be null");
        */
        
		isStored = store;
		isIndexed = index;
		isTokenized = token;
	}
// 	Field::~Field(){
// 		delete name;
// 		if ( stringValue != NULL )
// 			delete stringValue;
// 		if ( readerValue != NULL )
// 			delete readerValue;
// 	}

	/*static*/
	Field& Field::Keyword(char_t* Name, const char_t* Value) {
		return *new Field(Name, Value, true, true, false);
	}

	/*static*/
	Field& Field::UnIndexed(char_t* Name, const char_t* Value) {
		return *new Field(Name, Value, true, false, false);
	}

	/*static*/
	Field& Field::Text(char_t* Name, const char_t* Value) {
		return *new Field(Name, Value, true, true, true);
	}

	/*static*/
	Field& Field::UnStored(char_t* Name, const char_t* Value) {
		return *new Field(Name, Value, false, true, true);
	}

	/*static*/
	Field& Field::Text(char_t* Name, questio::util::Reader* Value) {
		return *new Field(Name, Value);
	}



	/*===============FIELDS=======================*/
	char_t* Field::Name() 		{ return name; }
	const char_t* Field::StringValue()		{ return stringValue; }
	questio::util::Reader* Field::ReaderValue()	{ return readerValue; }

	bool	Field::IsStored() 	{ return isStored; }
	bool 	Field::IsIndexed() 	{ return isIndexed; }
	bool 	Field::IsTokenized() 	{ return isTokenized; }

	char_t* Field::toString() {
		if (isStored && isIndexed && !isTokenized)
			return questio::util::Misc::join(_T("Keyword{"), name, _T(":"), (stringValue==NULL?_T("Reader"):stringValue), _T("}"));
		else if (isStored && !isIndexed && !isTokenized)
			return questio::util::Misc::join(_T("Unindexed{"), name, _T(":"), (stringValue==NULL?_T("Reader"):stringValue), _T("}"));
		else if (isStored && isIndexed && isTokenized )
			return questio::util::Misc::join(_T("Text{"), name, _T(":"), (stringValue==NULL?_T("Reader"):stringValue), _T("}"));
		else
			return questio::util::Misc::join(_T("Field Object ("), name, _T(")") );
	}

}}
