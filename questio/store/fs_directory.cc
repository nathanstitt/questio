/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */


#include "questio/store/fs_directory.h"
#include "questio/util/hash_map.h"
#include "questio/store/file_lock.h"
#include <fstream>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

class dir_holder;
typedef gnu::hash_map< std::string,dir_holder*> directories_t;
static directories_t directories;

class dir_holder : public gc_cleanup, public std::fstream {
public:
	dir_holder( const std::string &loc ):
		name( loc )
	{
		struct stat buf;
		if ( ( stat( loc.c_str(), &buf) != 0 ) && ENOENT == errno ) {
			//close();
			FILE *f = fopen( loc.c_str(),"a");
			if ( f == 0 ){
				std::string msg( "Failed to create file: " );
				msg += loc + ": ";
				msg += strerror( errno );
				throw std::runtime_error( msg );
			}
			fclose( f );
		}
		std::fstream::open( loc.c_str(),  std::ios::out | std::ios::in | std::ios::ate | std::ios::binary );
		if ( ! this->good() || ! this->is_open() ) {
			std::string msg( "Failed to open for input/output: " );
			msg += loc + ": ";
			msg += strerror( errno );
			throw std::runtime_error( msg );
		}
		directories.insert( directories_t::value_type( name, this ) );
		
	}
	std::string name;
	virtual ~dir_holder(){
		directories.erase( name );
	}
};


using namespace questio::store;

//******************************************************************************
//
//  fs_directory implementation
//
//******************************************************************************

/** Returns an array of strings, one for each file in the directory. */
void
fs_directory::list( fs_directory::files_insert_iterator &ii ) {
	DIR* dir = opendir( dir_name.c_str() );
	struct stat buf;
	struct dirent *fl;
	while ( ( fl = readdir( dir ) ) != NULL ) {
		if ( ( stat( full_path( fl->d_name ).c_str(), &buf) == 0 ) && ( S_ISREG( buf.st_mode ) ) ){
			++ii = fl->d_name;
		}
	}
}

fs_directory::fs_directory( const std::string &location, bool create ) throw ( std::invalid_argument ) :
	dir_name( location )
{
	struct stat buf;
	if ( ( stat( location.c_str(), &buf) != 0 ) && 
	     ( create ) &&
	     ( mkdir( location.c_str(), 0777 ) == 0 ) ){
		std::string msg ( "bad directory path: " );
		msg += strerror( errno );
		throw std::invalid_argument(msg );
	}
}

fs_directory::~fs_directory()
{ }

/** Returns true if the named file exists in this directory. */
bool fs_directory::file_exists(const std::string &name) const {
	struct stat buf;
	if ( ( stat( full_path( name ).c_str(), &buf ) == 0 ) &&
	     S_ISREG( buf.st_mode ) ){
		return true;
	} else {
		return false;
	}
}


questio::long_t
fs_directory::file_modified(const std::string &name) const {
	struct stat buf;
	if ( stat( full_path( name ).c_str(), &buf ) == 0 ){
		return buf.st_mtime;
	} else {
		return 0;
	}
}

/** Returns the length in bytes of a file in the directory. */
questio::ulong_t
fs_directory::file_length(const std::string &name) const{
	struct stat buf;
	if ( stat(  full_path(name).c_str(), &buf ) == 0 ){
		return buf.st_size;
	} else {
		return 0;
	}
}

/** Removes an existing file in the directory. */
bool
fs_directory::delete_file(const std::string &name ) {
	std::string fp;
	if ( name[0] == '/' ){
		fp = name;
	} else {
		fp = full_path( name );
	}
	if ( unlink( fp.c_str() ) == 0 ){
		directories.erase( fp );
		return true;
	} else {
		return false;
	}
}

/** Removes an existing file in the directory. */
bool
fs_directory::rename_file(const std::string &from, const std::string &to) {
	std::string old_name( full_path(from) );
	std::string old_len( old_name + ".len" );
	std::string new_name( full_path(to) );
	std::string new_len( new_name + ".len" );

	// it doesn't hurt to attempt to delete a non existant file
	delete_file( new_name );

	if ( rename( old_name.c_str(), new_name.c_str() ) !=0 ) {
		return false;
	}
	directories_t::iterator it = directories.find( old_name );
	if ( directories.end() != it ){
		dir_holder *dh = it->second;
		dh->name = new_name;
		directories.insert( directories_t::value_type( new_name, dh ) );
		directories.erase( old_name );
	}
	delete_file( new_len );
	// no error checking, as it may legitimatly fail if the file we
	// are moveing has no length info attached
	rename( old_len.c_str(), new_len.c_str() ); 
	return true;
}

std::iostream*
fs_directory::open_file(const std::string &name) throw (std::runtime_error) {
	std::string fp ( full_path(name) );
	directories_t::iterator it = directories.find( fp );
	if ( directories.end() == it ){
		return new dir_holder( fp );
	} else {
		return it->second;
	}
}

bool
fs_directory::close(){
	return true;
}

bool
fs_directory::clean_out(){
	files_container files;
	files_insert_iterator ii(files,files.begin());
	list( ii );
	bool ret = true;
	for ( files_container::const_iterator file=files.begin(); files.end() != file; ++file ){
		if ( ! delete_file( *file ) ){
			ret = false;
		}
	}
	return true;
}

/** Construct a {@link lock}.
 * @param name the name of the lock file
 */
lock*
fs_directory::make_lock( const std::string &name ) {
	return new file_lock(name,this);
}
		


const std::string
fs_directory::full_path( const std::string &name ) const {
	return dir_name + "/" + name;
}





