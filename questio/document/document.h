/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_document_Document_
#define _questio_document_Document_

#include "questio/field.h"

using namespace std;
namespace questio{
	namespace document{ 
		// Documents are the unit of indexing and search.
		//
		// A Document is a set of fields.  Each field has a name and a textual value.
		// A field may be stored with the document, in which case it is returned with
		// search hits on the document.  Thus each document should typically contain
		// stored fields which uniquely identify it.
		class DocumentFieldList : public gc {
		public:
			DocumentFieldList(Field* f, DocumentFieldList* n);
			Field* field;
			DocumentFieldList* next;
		};

		class DocumentFieldEnumeration : public gc{
		private:
			const DocumentFieldList* fields;
		public:
			DocumentFieldEnumeration(const DocumentFieldList* fl);
		
			bool hasMoreElements() const;
			Field* nextElement();
		};

		class Document : public gc  {
		private:
			DocumentFieldList* fieldList;
		public:
			// Constructs a new document with no fields. 
			Document();

        
			// Adds a field to a document.  Several fields may be added with
			// the same name.  In this case, if the fields are indexed, their text is
			// treated as though appended for the purposes of search. 
			void add(Field& field);

			// Returns a field with the given name if any exist in this document, or
			//	null.  If multiple fields may exist with this name, this method returns the
			//	last added such added. 
			bool getField(const char_t* name, Field*& retField);

			// Returns the string value of the field with the given name if any exist in
			//	this document, or null.  If multiple fields may exist with this name, this
			//	method returns the last added such added. 
			const char_t* get(const char_t* name);

			// Returns an Enumeration of all the fields in a document. 
			DocumentFieldEnumeration& fields();

			// Prints the fields of a document for human consumption.
			const char_t* toString();
		};
	}
}
#endif
