/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/term_infos_writer.h"
#include "questio/directory.h"
#include "questio/field_infos.h"
#include "questio/term.h"
#include "questio/term_info.h"

using namespace questio::util;
using namespace questio::index;

	
//static 
const char_t* TermInfosWriter::segmentname( const char_t* segment, const char_t* ext ){
	char_t* buf = new char_t[MAX_PATH];
	stringPrintF(buf,_T("%s%s"), segment,ext );
	return buf;
}
	
TermInfosWriter::TermInfosWriter( store::Directory& directory, const char_t* segment, FieldInfos& fis):
	fieldInfos(fis),
	lastTerm( new Term( _T(""), _T(""),true) ),
	lastTi ( *new TermInfo() ),
	size(0),
	lastIndexPointer(0),
	isIndex(false),
	other( NULL )
{
	const char_t* buf = segmentname(segment, _T(".tis"));
	output = &directory.createFile( buf );
	delete buf;
	    
	output->writeInt(0);// leave space for size
	other = new TermInfosWriter(directory, segment, fis, true);
	other->other = this;
}

	
TermInfosWriter::TermInfosWriter( store::Directory& directory, const char_t* segment, FieldInfos& fis, bool isIndex):
	fieldInfos(fis),
	lastTerm( new Term( _T(""),_T(""),true)),
	lastTi ( *new TermInfo() ),
	size(0),
	lastIndexPointer(0),
	isIndex(isIndex),
	other(NULL)
{
	const char_t* buf = segmentname(segment, (isIndex ? _T(".tii") : _T(".tis")));
	output = &directory.createFile( buf );
	delete buf;
	    
	output->writeInt(0);// leave space for size
}


void
TermInfosWriter::add(Term& term, const TermInfo& ti) {
	if (!isIndex && term.compareTo(*lastTerm) <= 0)
		_THROWC( "term out of order");
	if (ti.freqPointer < lastTi.freqPointer)
		_THROWC( "freqPointer out of order");
	if (ti.proxPointer < lastTi.proxPointer)
		_THROWC( "proxPointer out of order");

	if (!isIndex && size % LUCENE_WRITER_INDEX_INTERVAL == 0)
		other->add(*lastTerm, lastTi);		  // add an index term

	writeTerm(term);				  // write term
	output->writeVInt(ti.docFreq);		  // write doc freq
	output->writeVLong(ti.freqPointer - lastTi.freqPointer); // write pointers
	output->writeVLong(ti.proxPointer - lastTi.proxPointer);

	if (isIndex) {
		output->writeVLong(other->output->getFilePointer() - lastIndexPointer);
		lastIndexPointer = other->output->getFilePointer(); // write pointer
	}

	lastTi.set(ti);
	size++;
}

void
TermInfosWriter::close() {
	output->seek(0);				  // write size at start
	output->writeInt(size);
	output->close();
	    
	_DELETE(output);
	if (!isIndex){
		other->close();
		_DELETE( other );
	}


	delete &lastTi;
}

void
TermInfosWriter::writeTerm(Term& term) {
	int_t start = stringDifference(lastTerm->Text(), term.Text());
	int_t length = stringLength(term.Text()) - start;
	    
	output->writeVInt(start);			  // write shared prefix length
	output->writeVInt(length);			  // write delta length
	output->writeChars(term.Text(), start, length);  // write delta chars

	output->writeVInt(fieldInfos.fieldNumber(term.Field())); // write field num

        //TODO last term has to be cleared out.. but user might be using it.
	/*if ( !lastTermDeleted ){
	  delete lastTerm;
	  lastTerm = NULL;
	  lastTermDeleted = true;
	  }*/

	lastTerm = &term;
}

//static 
int_t
TermInfosWriter::stringDifference(const char_t* s1, const char_t* s2) {
	int_t len1 = stringLength(s1);
	int_t len2 = stringLength(s2);
	int_t len = len1 < len2 ? len1 : len2;
	for (int_t i = 0; i < len; i++)
		if ( s1[i] != s2[i])
			return i;
	return len;
}

