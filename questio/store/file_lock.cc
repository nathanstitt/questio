/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/store/file_lock.h"
#include "questio/store/ram_directory.h"
#include "questio/store/output_stream.h"

using namespace questio::store;

//******************************************************************************
//
//  file_lock implementation
//
//******************************************************************************


file_lock::file_lock(const string_t &name, directory* d ):
	dir(d),
	fname ( name )
{ }

bool
file_lock::obtain(){
	if ( ! dir->file_exists( fname ) ) {
		dir->open_file(fname);
		return true;
	}
	return false;
}
	
void file_lock::release(){
	dir->delete_file( fname );
}
