/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */



#include "questio/util/functions.h"

#include <sys/timeb.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>


questio::ulong_t
questio::util::millisec_cur_time(){
	struct timeb t;
	ftime( &t );
	ulong_t tm = t.time;
	return (tm * 1000) + t.millitm;
}


questio::ulong_t file_length(int_t filehandle) {
	struct stat info;
	fstat(filehandle, &info);
	return info.st_size;
}
