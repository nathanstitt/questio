/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_term_enum.h"

#include "questio/terms.h"
#include "questio/field_infos.h"
#include "questio/term_info.h"
#include "questio/arrays.h"

using namespace questio::index;


SegmentTermEnum::SegmentTermEnum(store::InputStream& i, FieldInfos& fis, const bool isi):
	fieldInfos(fis),
	term( new Term( _T(""),_T("") ,true) ),
	termInfo ( new TermInfo() ),
	isIndex(isi),
	buffer(new char_t[0]),
	isClone(false),
	bufferLength(0),
	input(i),
	size( input.readInt() ),
	position(-1),
	indexPointer ( 0 ),
	prev(NULL)
{
		
}

SegmentTermEnum::SegmentTermEnum(SegmentTermEnum& clone):
	fieldInfos( clone.fieldInfos),
	term( clone.term==NULL?NULL:clone.term ),
	termInfo ( new TermInfo(*clone.termInfo) ),
	isIndex( clone.isIndex ),
	buffer( new char_t[clone.bufferLength] ),
	isClone(true),
	bufferLength(clone.bufferLength),
	input( clone.input.clone() ),
	size( clone.size ),
	position(clone.position),
	indexPointer ( clone.indexPointer  ),
	prev( clone.prev==NULL?NULL:clone.prev )
{
	questio::util::Arrays::arraycopy(clone.buffer,0,buffer,0,bufferLength);
}

SegmentTermEnum::~SegmentTermEnum(){

	delete buffer;
	delete termInfo;

	if ( isClone ){
		input.close();
		delete &input;
	}
}

bool
SegmentTermEnum::next() {
	if (position++ >= size-1) {
		term = NULL;
		return false;
	}


	prev = term;
	term = &readTerm();

	termInfo->docFreq = input.readVInt();	  // read doc freq
	termInfo->freqPointer += input.readVLong();	  // read freq pointer
	termInfo->proxPointer += input.readVLong();	  // read prox pointer
	    
	if (isIndex)
		indexPointer += input.readVLong();	  // read index pointer

	return true;
}
	
	
Term*
SegmentTermEnum::getTerm(const bool pointer) {
	return term;
}
	
void
SegmentTermEnum::close() {
	input.close();
}

int_t
SegmentTermEnum::DocFreq() const {
	return termInfo->docFreq;
}

Term&
SegmentTermEnum::readTerm() {
	int_t start = input.readVInt();
	int_t length = input.readVInt();
	uint_t totalLength = start + length;

	//TODO: check this, not copying buffer every time.
	if ( bufferLength < totalLength+1)
		growBuffer(totalLength);
	    
	input.readChars(buffer, start, length);
	buffer[totalLength] = 0;
		
	return *new Term( fieldInfos.fieldName(input.readVInt()), buffer );
}

void
SegmentTermEnum::growBuffer(const int_t length) {
	delete buffer;
	buffer = new char_t[length+1];
	bufferLength = length+1;
	stringCopy(buffer,term->Text());
}


void
SegmentTermEnum::seek(const long_t pointer, const int_t p, Term& t, TermInfo& ti) {
	input.seek(pointer);
	position = p;
		

	term = &t;


	prev = NULL;
		
	termInfo->set(ti);
	growBuffer( stringLength(term->Text()) );		  // copy term text into buffer
}
	
TermInfo*
SegmentTermEnum::getTermInfo()const {
	return new TermInfo(*termInfo); //clone
}

void
SegmentTermEnum::getTermInfo(TermInfo& ti)const {
	ti.set(*termInfo);
}
	
long_t
SegmentTermEnum::freqPointer()const {
	return termInfo->freqPointer;
}

long_t
SegmentTermEnum::proxPointer()const {
	return termInfo->proxPointer;
}
	
SegmentTermEnum*
SegmentTermEnum::clone() {
	//TODO: check this
	return new SegmentTermEnum(*this);
}


