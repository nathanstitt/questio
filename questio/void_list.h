/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _questio_util_VoidList_
#define _questio_util_VoidList_

#include "questio/std_header.h"
#include <vector>

namespace questio{
	namespace util{

		template<typename _kt=void*>
		class VoidList : public gc {
		private:
			std::vector<_kt> keys;
		public:
			bool dv;

			VoidList():
				dv(false)
			{
			}
			virtual ~VoidList(){
				clear();
			}
			VoidList ( const bool deleteValue ):
				dv(deleteValue)
			{
			}

			void put( _kt k ){		
				keys.push_back(k);
			}
			uint_t size() const{
				return keys.size();
			}
			_kt at(int_t i){
				return keys[i];
			}
			_kt at(int_t i) const{
				return keys[i];
			}
			_kt operator[](int_t i){
				return keys[i];
			}
			_kt operator[](int_t i) const{
				return keys[i];
			}

			typename std::vector<_kt>::const_iterator begin() const{
				return keys.begin();
			}

			typename std::vector<_kt>::const_iterator end() const{
				return keys.end();
			}
			typename std::vector<_kt>::iterator begin(){
				return keys.begin();
			}
			typename std::vector<_kt>::iterator end(){
				return keys.end();
			}

			void pop_back(){
				if ( dv )
					delete keys[keys.size()-1];
				keys.pop_back();
			}
			void push_back( _kt k ){
				keys.push_back( k );
			}
			void push_front(_kt k){
				keys.insert(keys.begin(),k);
			}

			void clear(){
				if ( dv ){
					for ( uint_t i=0;i<keys.size();i++ ){
						delete at(i); //free ( (void*)at(i) );
					}
				}
				keys.clear();
			}

			void remove(int_t i){
				if ( dv )
					delete at(i);
				keys.erase( keys.begin()+i );
			}
		};
	} // namespace util
} // namespace questio
#endif
