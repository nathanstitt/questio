/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_DateFilter_
#define _questio_search_DateFilter_

#include "questio/date_field.h"
#include "questio/term.h"
#include "questio/terms.h"
#include "questio/index_reader.h"
#include "questio/bit_set.h"
#include "questio/filter.h"

using namespace questio::index;
using namespace questio::util;
using namespace questio::document;
namespace questio{ namespace search{
	// A Filter that restricts search results to a range of time.
    //For this to work, documents must have been indexed with a {@link
    //DateField}. 
	class DateFilter: public Filter {
	private:
		const char_t* field;

		char_t* start;
		char_t* end;
	public:
		virtual ~DateFilter();

		/** Constructs a filter for field <code>f</code> matching times between
			<code>from</code> and <code>to</code>. */
		DateFilter(const char_t* f, long_t from, long_t to);
		
		/** Constructs a filter for field <code>f</code> matching times before
			<code>time</code>. */
		static DateFilter* Before(const char_t* field, long_t time) ;

		/** Constructs a filter for field <code>f</code> matching times after
			<code>time</code>. */
		static DateFilter* After(const char_t* field, long_t time) ;

		/** Returns a BitSet with true for documents which should be permitted in
			search results, and false for those that should not. */
		BitSet* bits(IndexReader& reader) const ;
	};
}}
#endif
