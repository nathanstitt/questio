/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_util_BitSet_
#define _questio_util_BitSet_


namespace questio{
	namespace util {
		class BitSet : public gc {
			int_t size;
			bool *bits;
		public:
			BitSet ( int_t _size ):
				size(_size),
				bits( new bool[_size] )
			{	
				for ( int i=0;i<size;i++ )
					bits[i] = false;
			}
			~BitSet(){
				delete bits;
			}

			bool get(const int_t bit) const{
				if ( bit < 0 || bit > size-1 )
					_THROWC( "bit out of range" );
				return bits[bit];
			}
			void set(const int_t bit){
				if ( bit < 0 || bit > size-1 )
					_THROWC( "bit out of range" );
				bits[bit] = true;
			}
		};
	} // namespace util
} // namespace questio
#endif
