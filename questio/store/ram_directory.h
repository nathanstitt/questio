/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */


#ifndef _QUESTIO_STORE_RAM_DIRECTORY_H_
#define _QUESTIO_STORE_RAM_DIRECTORY_H_

#include "questio/questio.h"
#include "questio/store/directory.h"

#include "questio/util/hash_map.h"
#include <sstream>

namespace questio{
	namespace store{

		class file;
		class lock;

		class ram_directory: public directory {
		public:
			//! populates a std::vector using the insert iterator ii
			void list( files_insert_iterator &ii );

			ram_directory();

			~ram_directory();
		       
			// Returns true iff the named file exists in this directory. 
			bool file_exists(const std::string &name) const;

			// Returns the time the named file was last modified. 
			long_t file_modified(const std::string &name) const;

			// Returns the length in bytes of a file in the directory. 
			ulong_t file_length(const std::string &name) const;

			// Removes an existing file in the directory. 
			bool delete_file(const std::string &name);

			// Removes an existing file in the directory. 
			bool rename_file( const std::string &from, const std::string &to );

			// Returns a stream reading an existing file. If file does not exist
			// it will be created
			std::iostream* open_file(const std::string &name) throw ( std::runtime_error );

			bool close();

			// Construct a {@link lock}.
			// @param name the name of the lock file
			lock* make_lock( const std::string &name );
		private:
			typedef gnu::hash_map<std::string,std::stringstream*> files_t;
			files_t files;

		};
	} // namespace store
} // namespace questio


#endif // _QUESTIO_STORE_RAM_DIRECTORY_H_
