/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_util_VoidMap_
#define _questio_util_VoidMap_

#include <functional>
#include "questio/hash_map.h"

using namespace std;
namespace questio{
	namespace util{

		class charCompare:public binary_function<const char_t*,const char_t*,bool>
		{
		public:
			bool operator()( const char_t* val1, const char_t* val2 ) const{
				//bool ret = (stringCompare( (char_t*)val1,(char_t*)val2 ) < 0);
				bool ret = (stringCompare( val1,val2 ) < 0);
				return ret;
			}
		};

		template<typename _kt, typename _vt, typename _Compare=charCompare > class VoidMap : public gc {
		private:
			typedef std::map<_kt,_vt,_Compare> keys_t;
			keys_t keys;
			typedef pair <_kt, _vt> pr;
		public:
			bool dk;
			bool dv;
			typedef typename keys_t::iterator iterator;
			typedef typename keys_t::const_iterator const_iterator;
			VoidMap ():
				dk(false),
				dv(false)
			{
			}
			~VoidMap (){
				this->clear();
			}
			VoidMap ( const bool deleteKey, const bool deleteValue ):
				dk(deleteKey),
				dv(deleteValue)
			{
			}

			void put(_kt k,_vt v){
				keys[k] = v;
			}
			int_t size() const{
				return keys.size();
			}
			bool exists(_kt k)const{
				typename keys_t::const_iterator itr = keys.find(k);
				bool ret = itr != keys.end();
				return ret;
			}
			const _vt get(_kt k) const{
				typename keys_t::const_iterator itr = keys.find(k);
				if ( itr == keys.end() )
					return NULL;
				else
					return itr->second;
			}
			_vt get(_kt k){
				typename keys_t::iterator itr = keys.find(k);
				if ( itr == keys.end() )
					return NULL;
				else
					return itr->second;
			}
			const _kt getKey(_kt k) const{
				typename keys_t::const_iterator itr = keys.find(k);
				if ( itr == keys.end() )
					return NULL;
				else
					return itr->first;
			}
			_kt getKey(_kt k){
				typename keys_t::iterator itr = keys.find(k);
				if ( itr == keys.end() )
					return NULL;
				else
					return itr->first;
			}

			typename keys_t::iterator begin(){
				return keys.begin();
			}
			typename keys_t::iterator end(){
				return keys.end();
			}
			void remove(_kt key){
				typename keys_t::iterator itr = keys.find(key);
				if ( itr != keys.end() ){
					//delete key first. This prevents potential loops (deleting object removes itself)
					if ( dk )
						delete itr->first;
					if ( dv )
						delete itr->second;
					keys.erase(itr);
				}
			}
			void clear(){
				if ( dk || dv ){
					typename keys_t::iterator itr = keys.begin();
					while ( itr != keys.end() ){
						if ( dk )
							delete itr->first;
						if ( dv )
							delete itr->second;

						++itr;
					}
				}
				keys.clear();
			}
		};
	} // namespace util
} // namespace questio
#endif

