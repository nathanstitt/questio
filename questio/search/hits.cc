/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/search_header.h"

#include "questio/std_header.h"
#include "questio/document.h"
#include "questio/index_reader.h"
#include "questio/filter.h"
#include "questio/score_doc.h"
#include "questio/top_docs.h"
#include "questio/search_header.h"

using namespace questio::document;
using namespace questio::util;
using namespace questio::index;

namespace questio{ namespace search {

	HitDoc::HitDoc(const float_t s, const int_t i):
		score(s),
		id(i),
		doc(NULL),
		next(NULL),
		prev(NULL)

	{
	}
	HitDoc::~HitDoc(){
		delete doc;
	}





	Hits::Hits(Searcher& s, Query& q, const Filter* f):
		query(q),
		searcher(s),
		filter(f),
		length(0),
		first(NULL),
		last(NULL),
		numDocs(0),
		maxDocs(200)
    {
		hitDocs.dv = true;
		getMoreDocs(50);				  // retrieve 100 initially
    }

	Hits::~Hits(){
		
	}
    int_t Hits::Length() const {
		return length;
    }

    Document& Hits::doc(const int_t n){
		HitDoc& hitDoc = getHitDoc(n);

		// Update LRU cache of documents
		remove(hitDoc);				  // remove from list, if there
		addToFront(hitDoc);				  // add to front of list
		if (numDocs > maxDocs) {			  // if cache is full
			HitDoc* oldLast = last;
			remove(*last);				  // flush last

			delete oldLast->doc;
			oldLast->doc = NULL;
		}

		if (hitDoc.doc == NULL)
			hitDoc.doc = &searcher.doc(hitDoc.id);	  // cache miss: read document
	        
		return *hitDoc.doc;
    }
    
    int_t Hits::id (const int_t n){
		return getHitDoc(n).id;
    }

    float_t Hits::score(const int_t n){
		return getHitDoc(n).score;
    }

    void Hits::getMoreDocs(const int_t Min){
		int_t min = Min;
		if (hitDocs.size() > min)
			min = hitDocs.size();

		int_t n = min * 2;				  // double # retrieved
		TopDocs& topDocs = searcher.Search(query, filter, n);
		length = topDocs.totalHits;
		ScoreDoc** scoreDocs = topDocs.scoreDocs;
		int_t scoreDocsLength = topDocs.scoreDocsLength;

		float_t scoreNorm = 1.0f;
		if (length > 0 && scoreDocs[0]->score > 1.0f)
			scoreNorm = 1.0f / scoreDocs[0]->score;

		int_t end = scoreDocsLength < length ? scoreDocsLength : length;
		for (int_t i = hitDocs.size(); i < end; i++)
			hitDocs.push_back(new HitDoc(scoreDocs[i]->score*scoreNorm, scoreDocs[i]->doc));
		
		delete &topDocs;
	}

	HitDoc& Hits::getHitDoc(const int_t n){
		if (n >= length){
		    char_t buf[100];
		    stringPrintF(buf, _T("Not a valid hit number: %li"),n);
			_THROWX( buf );
		}
		if (n >= hitDocs.size())
			getMoreDocs(n);

		return *((HitDoc*)(hitDocs.at(n)));
    }

    void Hits::addToFront(HitDoc& hitDoc) {  // insert at front of cache
		if (first == NULL)
			last = &hitDoc;
		else
			first->prev = &hitDoc;
	    
		hitDoc.next = first;
		first = &hitDoc;
		hitDoc.prev = NULL;

		numDocs++;
    }

    void Hits::remove(HitDoc& hitDoc) {	  // remove from cache
		if (hitDoc.doc == NULL)			  // it's not in the list
			return;					  // abort

		if (hitDoc.next == NULL)
			last = hitDoc.prev;
		else
			hitDoc.next->prev = hitDoc.prev;
	    
		if (hitDoc.prev == NULL)
			first = hitDoc.next;
		else
			hitDoc.prev->next = hitDoc.next;

		numDocs--;
    }  
}}
