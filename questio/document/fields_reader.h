/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_FieldsReader_
#define _questio_index_FieldsReader_

#include "questio/void_map.h"
#include "questio/directory.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/field_infos.h"

namespace questio{
	namespace index {
		class FieldsReader : public gc {
		private:
			const FieldInfos& fieldInfos;
			store::InputStream* fieldsStream;
			store::InputStream* indexStream;
			int_t size;
			const static char_t* segmentname(const char_t* segment, const char_t* ext );
		public:
			FieldsReader( store::Directory& d, const char_t* segment, FieldInfos& fn);
			~FieldsReader();
			
			void close();
			
			int_t Size();

			questio::document::Document& doc(int_t n);
		};
	} // namespace index
} // namespace questio
#endif
