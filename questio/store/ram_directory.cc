/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */


#include "questio/store/ram_output_stream.h"
#include "questio/store/file_lock.h"
#include "questio/store/ram_directory.h"
#include "questio/util/functions.h"
using namespace questio::store;

//******************************************************************************
//
//  ram_directory implementation
//
//******************************************************************************

class strstring_holder : public gc_cleanup, public ::std::stringstream {
public:	virtual ~strstring_holder(){}
};

/** Returns an array of strings, one for each file in the directory. */
void
ram_directory::list( ram_directory::files_insert_iterator &ii ) {
	for ( files_t::const_iterator it=files.begin(); it != files.end(); ++it ){
		++ii=it->first;
	}
}

ram_directory::ram_directory()
{ }

ram_directory::~ram_directory()
{ }

/** Returns true if the named file exists in this directory. */
bool ram_directory::file_exists(const std::string &name) const {
	return files.count(name);
}

/** Returns the time the named file was last modified. */
questio::long_t
ram_directory::file_modified(const std::string &name) const {
	if ( file_exists( name ) ){
		// here we just punt, as there is no way
		// to efficiently determine the last modified time
		return util::millisec_cur_time();
	} else {
		return 0;
	}
}

/** Returns the length in bytes of a file in the directory. */
questio::ulong_t
ram_directory::file_length(const std::string &name) const{
	files_t::const_iterator it = files.find( name );
	if ( files.end() == it ){
		return 0;
	} else {
		return it->second->str().size();
	}
}

/** Removes an existing file in the directory. */
bool
ram_directory::delete_file(const std::string &name) {
	files_t::iterator it = files.find( name );
	if ( files.end() == it ){
		return false;
	} else {
		files.erase( it );
		return true;
	}
}

/** Removes an existing file in the directory. */
bool
ram_directory::rename_file(const std::string &from, const std::string &to) {
	files_t::iterator it = files.find( from );
	if ( files.end() == it ){
		return false;
	}
	files.erase( it );
	files.insert( files_t::value_type( to,it->second ) );
	return true;
}

std::iostream*
ram_directory::open_file(const std::string &name) throw (std::runtime_error) {
	files_t::iterator it = files.find( name );
	if ( files.end() == it ){
		strstring_holder *sh = new strstring_holder;
		files.insert( files_t::value_type( name, sh ) );
		return sh;
	} else {
		return it->second;
	}
}

bool
ram_directory::close(){
	files.clear();
	return true;
}


/** Construct a {@link Lock}.
 * @param name the name of the lock file
 */
lock*
ram_directory::make_lock( const std::string &name ) {
	return new file_lock(name,this);
}
		

