/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _QUESTIO_UTIL_FUNCTIONS_H_
#define _QUESTIO_UTIL_FUNCTIONS_H_

#include "questio/questio.h"

namespace questio {

	namespace util {

		extern ulong_t millisec_cur_time();
		extern ulong_t file_length( int_t filehandle );

		template <class Source,class Destination >
		class key_insert_iterator {
		protected:
			Destination *dest;
			typename Destination::iterator iter;
		public:

			key_insert_iterator( Destination& __x, typename Destination::iterator __i )
				: dest(&__x), iter(__i) {}

			key_insert_iterator<Source,Destination>&
			operator=( const typename Source::value_type& __value ) {
				iter = dest->insert(iter, __value.first );
				++iter;
				return *this;
			}
			key_insert_iterator<Source,Destination>& operator*() { return *this; }
			key_insert_iterator<Source,Destination>& operator++() { return *this; }
			key_insert_iterator<Source,Destination>& operator++(int) { return *this; }
		};
	}
}

#endif // _QUESTIO_UTIL_FUNCTIONS_H_
