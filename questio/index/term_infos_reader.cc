/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/term_infos_reader.h"

#include "questio/term.h"

#include "questio/segment_term_enum.h"
#include "questio/directory.h"
#include "questio/field_infos.h"
#include "questio/term_info.h"
#include "questio/term_infos_writer.h"
#include "questio/arrays.h"

using namespace questio::index;


const char_t* TermInfosReader::segmentname( const char_t* ext ){
	char_t* buf = new char_t[MAX_PATH];
	stringPrintF(buf,_T("%s%s"), segment,ext );
	return buf;
}

TermInfosReader::TermInfosReader( store::Directory& dir, const char_t* seg, FieldInfos& fis):
	directory (dir),
	segment (seg),
	fieldInfos (fis),
	indexTerms(NULL)
{

	const char_t* n = segmentname(_T(".tis"));
	_enum = new SegmentTermEnum( directory.openFile( n ), fieldInfos, false);
	delete n;

	size = ( _enum->size );
	readIndex();
}
	
void TermInfosReader::close() {
	if (_enum != NULL){
    		_enum->close();
    		_enum->input.close();
    		delete &_enum->input;
		_DELETE(_enum);
	}

	for ( int_t i=0;i<indexTermsLength;i++ ){
		
		delete indexInfos[i];
	}
	_DELETE( indexTerms );
	_DELETE( indexPointers );
	_DELETE( indexInfos );
}
int_t TermInfosReader::Size() {
	return size;
}

Term* TermInfosReader::get(const int_t position) {
	if (size == 0) return NULL;

	if ( _enum != NULL && _enum->getTerm() != NULL && position >= _enum->position &&
	     position < (_enum->position + LUCENE_WRITER_INDEX_INTERVAL )){
		Term* ret = scanEnum(position);
		    
		return ret;		  // can avoid seek
	}

	seekEnum(position / LUCENE_WRITER_INDEX_INTERVAL); // must seek
	Term* ret = scanEnum(position);
		
	return ret;
}


TermInfo* TermInfosReader::get(const Term& term){
	if (size == 0) return NULL;

        
	// optimize sequential access: first try scanning cached _enum w/o seeking
	if ( _enum->getTerm(false) != NULL			  // term is at or past current
	     && ((_enum->prev != NULL && term.compareTo(*_enum->prev) > 0)
		 || term.compareTo(*_enum->getTerm(false)) >= 0)) { 
		int_t _enumOffset = (_enum->position/LUCENE_WRITER_INDEX_INTERVAL)+1;
		if (indexTermsLength == _enumOffset	  // but before end of block
		    || term.compareTo(*indexTerms[_enumOffset]) < 0){
				
			TermInfo* ret = scanEnum(term);			  // no need to seek
				

			return ret;
		}
	}

	// random-access: must seek
	seekEnum(getIndexOffset(term));
	TermInfo* ret = scanEnum(term);
		

	return ret;
}
	

int_t TermInfosReader::getPosition(const Term& term) {
	if (size == 0) return -1;
		


	int_t indexOffset = getIndexOffset(term);
	seekEnum(indexOffset);

	while(term.compareTo(*_enum->getTerm(false)) > 0 && _enum->next()) {}

	if (term.compareTo(*_enum->getTerm(false)) == 0)
		return _enum->position;
	else
		return -1;
}

SegmentTermEnum& TermInfosReader::getTerms(){
	if (_enum->position != -1)			  // if not at start
		seekEnum(0);				  // reset to start
		
	//TODO2: check this code

	SegmentTermEnum* cln = _enum->clone();

	return *cln;
}

SegmentTermEnum& TermInfosReader::getTerms(const Term& term) {

	get(term);					  // seek _enum to term

	SegmentTermEnum* cln = _enum->clone();
		

	return *cln;
}

void TermInfosReader::readIndex() {
	const char_t* buf = segmentname(_T(".tii"));
	store::InputStream& is = directory.openFile( buf );
	delete buf;
	SegmentTermEnum& indexEnum = *new SegmentTermEnum( is, fieldInfos, true);

	_TRY {
		indexTermsLength = indexEnum.size;

		indexTerms = new Term*[indexTermsLength];
		indexInfos = new TermInfo*[indexTermsLength];
		indexPointers = new long_t[indexTermsLength];

		for (int_t i = 0; indexEnum.next(); i++) {
			indexTerms[i] = indexEnum.getTerm();
			indexInfos[i] = indexEnum.getTermInfo();
			indexPointers[i] = indexEnum.indexPointer;
		}
	} _FINALLY( indexEnum.close(); delete &indexEnum; is.close();  delete &is; );
}

	
int_t TermInfosReader::getIndexOffset(const Term& term)  {
	int_t lo = 0;					  // binary search indexTerms[]
	int_t hi = indexTermsLength - 1;

	while (hi >= lo) {
		int_t mid = (lo + hi) >> 1;
		int_t delta = term.compareTo(*indexTerms[mid]);
		if (delta < 0)
			hi = mid - 1;
		else if (delta > 0)
			lo = mid + 1;
		else
			return mid;
	}
	return hi;
}

void TermInfosReader::seekEnum(const int_t indexOffset) {
	_enum->seek( indexPointers[indexOffset],
		     (indexOffset * LUCENE_WRITER_INDEX_INTERVAL) - 1,
		     *indexTerms[indexOffset], *indexInfos[indexOffset]);
}  


TermInfo* TermInfosReader::scanEnum(const Term& term) {
	while ( term.compareTo(*_enum->getTerm(false) ) > 0 && _enum->next()) {}

	if (_enum->getTerm(false) != NULL && term.compareTo(*_enum->getTerm(false)) == 0)
		return _enum->getTermInfo();
	else
		return NULL;
}


Term* TermInfosReader::scanEnum(const int_t position) {
	while(_enum->position < position)
		if (!_enum->next())
			return NULL;

	return _enum->getTerm();
}

