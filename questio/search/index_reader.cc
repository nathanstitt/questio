/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/index_reader.h"

#include "questio/directory.h"
#include "questio/fs_directory.h"
#include "questio/lock.h"
#include "questio/document.h"
#include "questio/segment_infos.h"
#include "questio/segments_reader.h"
#include "questio/terms.h"


#include <sys/stat.h>

using namespace questio::util;
using namespace questio::index;


IndexReader::IndexReader(store::Directory& dir):directory(dir) {
	writeLock = NULL;
}
	
IndexReader::~IndexReader() {
	if (writeLock != NULL) {
		writeLock->release();  // release write lock
		writeLock = NULL;
	}
}

//static 
IndexReader&
IndexReader::open(const char_t* path, const bool closeDir){
	return open(store::FSDirectory::getDirectory(path,false), closeDir);
}

//static 
IndexReader&
IndexReader::open( store::Directory& directory, const bool closeDir){
	store::LuceneLock* lock = directory.makeLock(_T("commit.lock"));
	IndexReaderLockWith with ( lock,&directory,closeDir );

	void* ret = with.run();

	delete lock;

	return *(IndexReader*)ret;
}
	
void*
IndexReaderLockWith::doBody() {
	SegmentInfos infos;
	infos.read(*directory);
	if (infos.size() == 1){		  // index is optimized
		IndexReader* ret = new SegmentReader(infos.info(0), closeDir);
		return ret;
	}
	SegmentReader** readers = new SegmentReader*[infos.size()];
	for (uint_t i = 0; i < infos.size(); i++)
		readers[i] = new SegmentReader(infos.info(i), i==infos.size()-1);
		
	return new SegmentsReader(*directory, readers, infos.size());
}


//static 
long_t
IndexReader::lastModified(const char_t* directory) {
	struct Struct_Stat buf;
	Cmd_Stat(directory, &buf);
	return buf.st_mtime;
}

/* Returns the time the index in the named directory was last modified. 
//static 
long_t IndexReader::lastModified(File directory) {
return FSDirectory.fileModified(directory, "segments");
}*/

//static 
long_t
IndexReader::lastModified(const store::Directory& directory) {
	return directory.fileModified(_T("segments"));
}

//static 
bool
IndexReader::indexExists(const char_t* directory) {
	char_t f[MAX_PATH];
	stringCopy(f,directory);
	stringCat(f, _T("/segments"));
	return questio::util::Misc::dir_Exists(f);
}

/**
 * Returns <code>true</code> if an index exists at the specified directory.
 * If the directory does not exist or if there is no index in it.
 * @param  directory the directory to check for an index
 * @return <code>true</code> if an index exists; <code>false</code> otherwise
 //static 
 boolean IndexReader::indexExists(File directory) {
 return (new File(directory, "segments")).exists();
 }*/

//static
bool
IndexReader::indexExists(const store::Directory& directory) {
	return directory.fileExists(_T("segments"));
}

TermDocs&
IndexReader::termDocs(Term* term) const {
	TermDocs& _termDocs = termDocs();
	_termDocs.seek(term);
	return _termDocs;
}

TermPositions&
IndexReader::termPositions( Term* term) {
	TermPositions& _termPositions = termPositions();
	_termPositions.seek(term);
	return _termPositions;
}

void
IndexReader::Delete(const int_t docNum) {
	LOCK_MUTEX(Delete_LOCK);
	if (writeLock == NULL) {
		questio::store::LuceneLock* wl = directory.makeLock(_T("write.lock"));
		if (!wl->obtain()){			  // obtain write lock
			delete wl;
			_THROWC("Index locked for write or no write access.");
		}
		writeLock = wl;
	}
	doDelete(docNum);
	UNLOCK_MUTEX(Delete_LOCK);
}


int_t
IndexReader::Delete(Term* term) {
	TermDocs* docs = &termDocs(term);
	if ( docs == NULL ) 
		return 0;
	int_t n = 0;
	_TRY {
		while (docs->next()) {
			Delete(docs->Doc());
			n++;
		}
	} _FINALLY (
		    docs->close();
		    );

	return n;
}

void
IndexReader::close() {
	LOCK_MUTEX(close_LOCK);
	doClose();
	if (writeLock != NULL) {
		writeLock->release();  // release write lock
		writeLock = NULL;
	}
	UNLOCK_MUTEX(close_LOCK);
}


//static 
bool
IndexReader::isLocked(const store::Directory& directory) {
	return directory.fileExists(_T("write.lock"));
}

//static
bool
IndexReader::isLocked(const char_t* directory) {
	char_t f[MAX_PATH];
	stringCopy( f, directory );
	stringCat ( f,_T("/write.lock") );
	return questio::util::Misc::dir_Exists(f);
}

//static 
void
IndexReader::unlock( store::Directory& directory){
	try{
		directory.deleteFile(_T("write.lock"));
	}catch(...){}
	try{
		directory.deleteFile(_T("commit.lock"));
	}catch(...){}
}


