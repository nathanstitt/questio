/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

//#define WIN32_LEAN_AND_MEAN
//#include <windows.h>
//TODO: ????????????????????

/// THIS IS SHITE!  none of the operations here
// are atomic.  If mutex's must be used then the system
// mutex facilities should be utilized

namespace questio {
	namespace util {
		class Mutex
		{
		public:
			Mutex() :locked(false)
			{
				//InitializeCriticalSection(&m_crit);
			}
			~Mutex(){
				//DeleteCriticalSection(&m_crit);
			}

			bool isLocked() const
			{
				return (locked);
			}
			void lock(){
				//EnterCriticalSection(&m_crit);
				locked = true;
			}
			void unlock(){
				//LeaveCriticalSection(&m_crit);
				locked = false;
			}

		private:
			//CRITICAL_SECTION m_crit;
			bool locked;
		};

		class MutexAutoLock
		{
		public:

			MutexAutoLock( Mutex& _mutex ) :mutex(_mutex)
			{
				mutex.lock();
			}

			~MutexAutoLock()
			{
				mutex.unlock();
			}

			Mutex getMutex(){
				return mutex;
			}

		private:
			Mutex& mutex;
		};

	}
}
