/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

//Includes some standard headers for searching and indexing.
#ifndef _QUESTIO_QUESTIO_H_
#define _QUESTIO_QUESTIO_H_
#include "config.h"
#include <string>
#include <iostream>
#include <stdexcept>

//Use the boehm garbage collector
#include "gc_cpp.h"

namespace questio {

//misc options
#define QUESTIO_STREAM_BUFFER_SIZE 1024
#define FILE_CREATION_MODE 0666
#define QUESTIO_WRITER_INDEX_INTERVAL 128
#define QUESTIO_SCORE_CACHE_SIZE 32
#define CHAR_RADIX 36
#define USE_INFO_STREAM 0

//Common data types
#define l_byte_t unsigned char
#define int_t long //4 bytes signed
#define float_t float
#define double_t double
#define uint_t unsigned long

typedef long long long_t;
typedef unsigned long long ulong_t;

#ifdef UNICODE

#define _UNICODE

#define char_t wchar_t
typedef std::wcout cout;
typedef std::wcin cin;
typedef std::wstring string_t;
typedef std::wostream ostream_t;
typedef std::wistream istream_t;

#else // UNICODE not defined

#define char_t char
#define qcout std::cout;
#define qcin std::cin;
	typedef std::istream in_stream;
	typedef std::ostream out_stream;
	typedef std::string string_t;
	typedef std::ostream ostream_t;
	typedef std::istream istream_t;

#endif // UNICODE



} // namespace questio




#endif // _QUESTIO_QUESTIO_H_
