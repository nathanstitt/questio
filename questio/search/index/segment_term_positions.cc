/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_header.h"
#include "questio/terms.h"

using namespace questio::util;
namespace questio{ namespace index{
	SegmentTermPositions::SegmentTermPositions(void* Parent):
		SegmentTermDocs(Parent),
		proxStream( &((SegmentReader*)parent)->proxStream->clone() ),
		proxCount(0),
		position(0)
	{
	}

	SegmentTermPositions::~SegmentTermPositions(){
	}

	void SegmentTermPositions::seek(TermInfo* ti) {
		SegmentTermDocs::seek(ti);
		if (ti != NULL)
			proxStream->seek(ti->proxPointer);
		else
			proxCount = 0;
	}

	void SegmentTermPositions::close() {
		SegmentTermDocs::close();
		proxStream->close();
		_DELETE( proxStream );
	}

	int_t SegmentTermPositions::nextPosition() {
		proxCount--;
		return position += proxStream->readVInt();
	}

	bool SegmentTermPositions::next() {
		for (int_t f = proxCount; f > 0; f--)		  // skip unread positions
			proxStream->readVInt();

		if (SegmentTermDocs::next()) {				  // run super
			proxCount = freq;				  // note frequency
			position = 0;				  // reset position
			return true;
		}
		return false;
	}

	int_t SegmentTermPositions::read(const int_t docs[], const int_t freqs[]) {
		_THROWC( "Runtime WException");
	}

	void SegmentTermPositions::seek(Term* term){
		//todo: hack!!! 
		//supposed to call base class which calls seek(terminfo) of this class
		//but base class is not calling this class (calls it's own implementation) - grrr!!!
		//SegmentTermDocs::seek(term); (used to be just this line)

		TermInfo* ti = ((SegmentReader*)parent)->tis->get(*term);
		seek(ti);
		delete ti;
	};
	int_t SegmentTermPositions::Doc() const{
		return SegmentTermDocs::Doc();
	};
	int_t SegmentTermPositions::Freq() const{
		return SegmentTermDocs::Freq();
	};

	int_t SegmentTermPositions::read(int_t docs[], int_t freqs[]){
		return SegmentTermDocs::read(docs,freqs);
	};
	bool SegmentTermPositions::skipTo(const int_t target){
		return SegmentTermDocs::skipTo(target);
	};

	void SegmentTermPositions::skippingDoc() {
		for (int_t f = freq; f > 0; f--)		  // skip all positions
			proxStream->readVInt();
	}
}}
