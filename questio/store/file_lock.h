/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#ifndef _QUESTIO_STORE_FILE_LOCK_H_
#define _QUESTIO_STORE_FILE_LOCK_H_

#include "questio/questio.h"
#include "questio/store/lock.h"

namespace questio{

	namespace store{
		class directory;

		class file_lock: public lock {
		private:
			directory* dir;
			const string_t fname;
		public:
			file_lock( const string_t &name, directory* dir );
			bool obtain();
			void release();
		};
	}
}

#endif // _QUESTIO_STORE_FILE_LOCK_H_
