/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_infos.h"

#include "questio/directory.h"
#include "questio/segment_info.h"

using namespace questio::index;

SegmentInfos::SegmentInfos()
	:questio::util::VoidList<SegmentInfo*>(true)
{
	counter = 0;
}
	  
SegmentInfo& SegmentInfos::info(int_t i) {
	return *at(i);
}


void
SegmentInfos::read( store::Directory& directory){

	if ( ! directory.fileExists( "segments") ){
		this->write( directory );
	}
	store::InputStream &input = directory.openFile(_T("segments"));

	_TRY {
		counter = input.readInt();		       // read counter
		for (int_t i = input.readInt(); i > 0; i--) { // read segmentInfos
			char_t* name = input.readString();
			SegmentInfo* si = new SegmentInfo(name, input.readInt(),
							  directory);
			delete name;
			push_back(si);
		}
	} _FINALLY(
		   input.close();
		   delete &input;
		   );
}

void
SegmentInfos::write( store::Directory& directory){
	store::OutputStream& output = directory.createFile(_T("segments.new"));
	_TRY {
		output.writeInt(counter);			  // write counter
		output.writeInt(size());			  // write infos
		for (uint_t i = 0; i < size(); i++) {
			SegmentInfo& si = info(i);
			output.writeString(si.name);
			output.writeInt(si.docCount);
		}
	} _FINALLY(
		   output.close();
		   delete &output;
		   );

	// install new segment info
	directory.renameFile(_T("segments.new"), _T("segments"));
}


