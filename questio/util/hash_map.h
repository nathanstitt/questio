/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef __HASH_MAP_H__
#define __HASH_MAP_H__


#ifdef __GNUC__
#if __GNUC__ < 3
#include <hash_map.h>
namespace gnu { using ::hash_map; }; // inherit globals
#else
#include <ext/hash_map>
#if __GNUC_MINOR__ == 0
namespace gnu = std;               // GCC 3.0
namespace std {
  template<> struct hash< std::string > {
    size_t operator()( const std::string& x ) const {
      return hash< const char* >()( x.c_str() );
    } }; 
}
#else
namespace gnu = ::__gnu_cxx;       // GCC 3.1 and later
namespace __gnu_cxx {
  template<> struct hash< std::string > {
    size_t operator()( const std::string& x ) const {
      return hash< const char* >()( x.c_str() );
    } }; 
}
#endif
#endif
#else      // ...  there are other compilers, right?
namespace gnu = std;
namespace std {
  template<> struct hash< std::string > {
    size_t operator()( const std::string& x ) const {
      return hash< const char* >()( x.c_str() );
    } }; 
}
#endif



#endif //  __HASH_MAP_H__
