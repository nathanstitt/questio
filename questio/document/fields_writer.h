/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_FieldsWriter_
#define _questio_index_FieldsWriter_

#include "questio/void_map.h"
#include "questio/directory.h"
#include "questio/output_stream.h"
#include "questio/document.h"
#include "questio/field.h"
#include "questio/field_infos.h"

namespace questio{
	namespace index {
		class FieldsWriter : public gc {
		private:
			FieldInfos& fieldInfos;
			store::OutputStream* fieldsStream;
			store::OutputStream* indexStream;

			const static char_t* segmentname( const char_t* segment, const char_t* ext );
		public:
			FieldsWriter( store::Directory& d, const char_t* segment, FieldInfos& fn);

			void close();

			void addDocument( document::Document& doc );
		};
	} // namespace index
} // namespace questio
#endif
