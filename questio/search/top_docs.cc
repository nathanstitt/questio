/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/top_docs.h"
#include "questio/score_doc.h"

using namespace questio::search;

	
TopDocs::TopDocs(const int_t th, ScoreDoc **sds, const int_t sdLength):
	totalHits (th),
	scoreDocs (sds),
	scoreDocsLength( sdLength)
{
}
TopDocs::~TopDocs(){
	for ( int_t i=0;i<scoreDocsLength;i++ )
		delete scoreDocs[i];
	delete[] scoreDocs;
}

