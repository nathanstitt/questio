/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/questio.h"

#ifndef _QUESTIO_STORE_LOCK_H_
#define _QUESTIO_STORE_LOCK_H_

namespace questio { 
	namespace store{

		class lock : public gc_cleanup {
		public:

			// Utility class for executing code with exclusive access. 
			class with : public gc {
			protected:
				lock* l;

				// Code to execute with exclusive access. 
				virtual void* do_body() = 0;

				// Constructs an executor that will grab the named lock.
			public:
				// Calls {@link #do_body} while <i>lock</i> is obtained.  Blocks if lock
				// cannot be obtained immediately.  Retries to obtain lock once per second
				// until it is obtained, or until it has tried ten times.
				void* run() throw( std::runtime_error );
			};

			// Attempt to obtain exclusive access.
			//
			// @return true if exclusive access is obtained
			virtual bool obtain() = 0;

			// Release exclusive access. 
			virtual void release() = 0;

			virtual ~lock()	{ }
		};

	} // namespace store
} // namespace questio

#endif // _QUESTIO_STORE_LOCK_H_
