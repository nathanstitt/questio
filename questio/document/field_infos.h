/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_FieldInfos_
#define _questio_index_FieldInfos_

#include "questio/directory.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/void_map.h"
#include "questio/void_list.h"
#include "questio/field_info.h"

namespace questio{
	namespace index {
		class FieldInfos : public gc {
		private:
			questio::util::VoidList<FieldInfo*> byNumber;
			questio::util::VoidMap<const char_t*,FieldInfo*> byName;
		public:
			FieldInfos();
			~FieldInfos();

			FieldInfos( store::Directory& d, const char_t* name);
		public:
			// Adds field info for a Document. 
			void add( document::Document& doc);

			// Merges in information from another FieldInfos. 
			void add(FieldInfos& other);

			void add( char_t* name, const bool isIndexed);

			int_t fieldNumber(const char_t* fieldName)const;


			FieldInfo& fieldInfo(const char_t* fieldName) const;
			const char_t* fieldName(const int_t fieldNumber)const;

			FieldInfo& fieldInfo(const int_t fieldNumber) const;

			int_t size()const;

			void write( store::Directory& d, const char_t* name);

			void write( store::OutputStream& output);
		private:
			void read( store::InputStream& input);
			void addInternal( char_t* name, const bool dupName,const bool isIndexed);

		};
	}
}
#endif
