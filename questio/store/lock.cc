/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/questio.h"
#include "questio/store/lock.h"


#include <unistd.h>

using namespace questio::store;

static const int_t sleep_interval = 1000;
static const int_t max_sleeps = 10;

	
//Calls {@link #do_body} while <i>lock</i> is obtained.  Blocks if lock
//cannot be obtained immediately.  Retries to obtain lock once per second
//until it is obtained, or until it has tried ten times.
void*
lock::with::run() 
	throw( std::runtime_error ) 
{
	bool locked = false;
	void* ret = NULL;
	try {
		locked = l->obtain();
		int_t count = 0;
		while (!locked) {
            		if (++count == max_sleeps) {
            			throw std::runtime_error("Timed out waiting for lock.");
			}
			sleep(sleep_interval);
            		locked = l->obtain();
		}
		ret = this->do_body();
	}

	catch ( ... ) {
		if (locked) l->release();
		throw;
	}

	return ret;
}

