/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _QUESTIO_STORE_DIRECTORY_H_
#define _QUESTIO_STORE_DIRECTORY_H_



#include "questio/questio.h"

#include <vector>
#include <iostream>



namespace questio {
	namespace store {

		//forward declarations
		class output_stream;
		class input_stream;
		class lock;

		// Java's filesystem API is not used directly, but rather through these
		// classes.  This permits:
		//	. implementation of RAM-based indices, useful for summarization, etc.;
		//	. implementation of an index as a single file.
		//
		//
		// A Directory is a flat list of files.  Files may be written once,
		// when they are created.  Once a file is created it may only be opened for
		// read, or deleted.  Random access is permitted when reading and writing.
		//
		//	@author Doug Cutting
		class directory : public gc {
		public:
			typedef std::vector<std::string> files_container;
			typedef std::insert_iterator<files_container> files_insert_iterator;

			virtual ~directory(){ };

			//! Returns an array of strings, one for each file in the directory. 
			virtual void list( files_insert_iterator &ii ) = 0;

			//! Returns true if a file with the given name exists. 
			virtual bool file_exists(const std::string &name) const = 0;

			//! Returns the time with millisecond precision the named file was last modified. 
			virtual long_t file_modified(const std::string &name) const = 0;

			//! Removes an existing file in the directory. Returns true on successful deletion
			//! false on failure
			virtual bool delete_file( const std::string &name ) = 0;

			//! Renames an existing file in the directory.
			//!	If a file already exists with the new name, then it is replaced.
			//!	This replacement should be atomic, but is not.
			//! returns true on success, false on failure
			virtual bool rename_file( const std::string &from, const std::string &to ) = 0;

			//! Returns the length of a file in the directory. 
			virtual ulong_t file_length(const std::string &name) const = 0;

			// Returns a stream reading/writing an existing file. If file does not exist
			// it will be created
			virtual std::iostream* open_file(const std::string &name) throw ( std::runtime_error ) = 0;

			//! Construct a {@link lock}.
			// @param name the name of the lock file
			virtual lock* make_lock( const std::string &name ) = 0;

			//! Closes the store. 
			virtual bool close() = 0;

		};
	} // namespace store
} // namespace questio

#endif // _QUESTIO_STORE_DIRECTORY_H_


