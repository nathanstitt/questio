/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/segment_merger.h"

using namespace questio::util;
using namespace questio::index;


SegmentMerger::SegmentMerger( store::Directory& dir, const char_t* name):
	directory(dir),
	segment(name),
	fieldInfos(NULL),

	queue(NULL),
	freqOutput(NULL),
	proxOutput(NULL),
	termInfosWriter(NULL)
{
	readers.dv = true;
}

SegmentMerger::~SegmentMerger(){
	readers.clear();
	delete fieldInfos;
	//delete queue;
}

void SegmentMerger::add(SegmentReader& reader) {
	readers.push_back(&reader);
}

SegmentReader& SegmentMerger::segmentReader(const int_t i) {
	return *(SegmentReader*)readers.at(i);
}

void SegmentMerger::merge() {
	_TRY {
		mergeFields();
		mergeTerms();
		mergeNorms();
	      
	} _FINALLY ( 
		    for (uint_t i = 0; i < readers.size(); i++) {  // close readers
			    SegmentReader* reader = (SegmentReader*)readers.at(i);
			    reader->close();
		    } 
		    );
}



const char_t* SegmentMerger::segmentname(const char_t* ext, const int_t x){
	char_t* buf = new char_t[MAX_PATH];
	if ( x==-1 )
		stringPrintF(buf,_T("%s%s"), segment,ext );
	else
		stringPrintF(buf,_T("%s%s%li"), segment,ext,x );
	return buf;
}

void SegmentMerger::mergeFields() {
	fieldInfos = new FieldInfos();		  // merge field names
	for (unsigned int_t i = 0; i < readers.size(); i++) {
		SegmentReader* reader = (SegmentReader*)readers.at(i);
		fieldInfos->add(*reader->fieldInfos);
	}
	const char_t* buf = segmentname(_T(".fnm"));
	fieldInfos->write(directory, buf );
	delete buf;
	    
	FieldsWriter* fieldsWriter =			  // merge field values
		new FieldsWriter(directory, segment, *fieldInfos);
	_TRY {
		for (unsigned int_t i = 0; i < readers.size(); i++) {
			SegmentReader* reader = (SegmentReader*)readers.at(i);
			questio::util::BitVector* deletedDocs = reader->deletedDocs;
			int_t maxDoc = reader->MaxDoc();
			for (int_t j = 0; j < maxDoc; j++)
				if (deletedDocs == NULL || !deletedDocs->get(j)){ // skip deleted docs
					questio::document::Document& doc = reader->document(j);
					fieldsWriter->addDocument( doc );
					delete &doc;
				}
		}
	} _FINALLY(
		   fieldsWriter->close();
		   delete fieldsWriter;
		   );
}

void SegmentMerger::mergeTerms() {
	_TRY {
		const char_t* buf = segmentname(_T(".frq"));
		freqOutput = &directory.createFile( buf );
		delete buf;
			
		buf = segmentname(_T(".prx"));
		proxOutput = &directory.createFile( buf );
		delete buf;
			
		termInfosWriter = new TermInfosWriter(directory, segment, *fieldInfos);  
		mergeTermInfos();
	      
	} _FINALLY(
		   if (freqOutput != NULL) 		{ freqOutput->close(); delete freqOutput; }
		   if (proxOutput != NULL) 		{ proxOutput->close(); delete proxOutput; }
		   if (termInfosWriter != NULL) 	{ termInfosWriter->close(); delete termInfosWriter; }
		   if (queue != NULL)		        { queue->close(); delete queue; queue=NULL;}
		   );
		
}

void SegmentMerger::mergeTermInfos() {
	queue = new SegmentMergeQueue(readers.size());
	int_t base = 0;
	for (unsigned int_t i = 0; i < readers.size(); i++) {
		SegmentReader* reader = (SegmentReader*)readers.at(i);
		SegmentTermEnum& termEnum = (SegmentTermEnum&)reader->getTerms();
		SegmentMergeInfo& smi = *new SegmentMergeInfo(base, termEnum, *reader);
		base += reader->NumDocs();
		if (smi.next())
			queue->put( &smi);				  // initialize queue
		else{
			smi.close();
			delete &smi.termEnum;
			delete &smi;
		}
	}

	int_t matchLength = readers.size();
	SegmentMergeInfo** match = new SegmentMergeInfo*[matchLength];
	//		for (int_t i=0;i<matchLength;i++)
	//			match[i] = NULL;

	while (queue->Size() > 0) {
		int_t matchSize = 0;			  // pop matching terms

		match[matchSize++] = queue->pop();
		const Term* term = match[0]->term;
		SegmentMergeInfo* top = queue->top();
		      
		while (top != NULL && term->compareTo(*top->term) == 0) {
			match[matchSize++] = queue->pop();
			top = queue->top();
		}

		mergeTermInfo(match, matchSize);		  // add new TermInfo
		      
		while (matchSize > 0) {
			SegmentMergeInfo* smi = match[--matchSize];
			if (smi->next())
				queue->put(smi);			  // restore queue
			else{
				smi->close();				  // done with a segment
				delete &smi->termEnum; //add:
				delete smi;
			}
		}
	}
	delete match;
}

void SegmentMerger::mergeTermInfo( SegmentMergeInfo** smis, const int_t n){
	long_t freqPointer = freqOutput->getFilePointer();
	long_t proxPointer = proxOutput->getFilePointer();

	int_t df = appendPostings(smis, n);		  // append posting data

	if (df > 0) {
		// add an entry to the dictionary with pointers to prox and freq files
		termInfo.set(df, freqPointer, proxPointer);
		termInfosWriter->add(*smis[0]->term, termInfo);
	}
}
	       
int_t SegmentMerger::appendPostings(SegmentMergeInfo** smis, const int_t n) {
	int_t lastDoc = 0;
	int_t df = 0;					  // number of docs w/ term
	for (int_t i = 0; i < n; i++) {
		SegmentMergeInfo* smi = smis[i];
		SegmentTermPositions& postings = smi->postings;
		int_t base = smi->base;
		int_t* docMap = smi->docMap;
		smi->termEnum.getTermInfo(termInfo);
		postings.seek(&termInfo);
		while (postings.next()) {
			int_t doc;
			if (docMap == NULL)
				doc = base + postings.doc;		  // no deletions
			else
				doc = base + docMap[postings.doc];	  // re-map around deletions

			if (doc < lastDoc)
				_THROWC(  "docs out of order");

			int_t docCode = (doc - lastDoc) << 1;	  // use low bit to flag freq=1
			lastDoc = doc;

			int_t freq = postings.freq;
			if (freq == 1) {
				freqOutput->writeVInt(docCode | 1);	  // write doc & freq=1
			} else {
				freqOutput->writeVInt(docCode);	  // write doc
				freqOutput->writeVInt(freq);		  // write frequency in doc
			}
				  
			int_t lastPosition = 0;			  // write position deltas
			for (int_t j = 0; j < freq; j++) {
				int_t position = postings.nextPosition();
				proxOutput->writeVInt(position - lastPosition);
				lastPosition = position;
			}

			df++;
		}
	}
	return df;
}

void SegmentMerger::mergeNorms() {
	for (int_t i = 0; i < fieldInfos->size(); i++) {
		FieldInfo& fi = fieldInfos->fieldInfo(i);
		if (fi.isIndexed) {
			const char_t* buf = segmentname(_T(".f"), i);
			store::OutputStream& output = directory.createFile( buf );
			delete buf;
			_TRY {
				for (unsigned int_t j = 0; j < readers.size(); j++) {
					SegmentReader* reader = (SegmentReader*)readers.at(j);
					questio::util::BitVector* deletedDocs = reader->deletedDocs;
					store::InputStream* input = reader->normStream(fi.name);
					int_t maxDoc = reader->MaxDoc();
					_TRY {
						for (int_t k = 0; k < maxDoc; k++) {
							l_byte_t norm = input != NULL ? input->readByte() : (l_byte_t)0;
							if (deletedDocs == NULL || !deletedDocs->get(k))
								output.writeByte(norm);
						}
					} _FINALLY(
						   if (input != NULL){
							   input->close();
							   delete input;
						   }
						   );
				}
			} _FINALLY(
				   output.close();
				   delete &output;
				   );
		}
	}
}

