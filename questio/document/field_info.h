/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_index_FieldInfo_
#define _questio_index_FieldInfo_

namespace questio{
	namespace index {
		class FieldInfo : public gc {
	public:
		char_t* name;
		bool isIndexed;
		const int_t number;

		FieldInfo(char_t* na, const bool tk, const int_t nu):
			name( stringDuplicate(na) ),
			isIndexed(tk),
			number (nu)
			{ }
	    
	    ~FieldInfo(){
			delete name;
	    }
	};

	} // namespace index
} // namespace questio
#endif
