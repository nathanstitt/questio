/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/phrase_positions.h"

#include "questio/terms.h"


using namespace questio::search;

PhrasePositions::PhrasePositions(index::TermPositions& t, const int_t o):
	position(0),
	count(0),
	offset(o),
	tp(t)
{
	Next();
}

void PhrasePositions::Next()  {	  // increments to next doc
	if (!tp.next()) {
		tp.close();				  // close stream
		doc = INT_MAX;			  // sentinel value
		return;
	}
	doc = tp.Doc();
	position = 0;
}

void PhrasePositions::firstPosition() {
	count = tp.Freq();				  // read first pos
	nextPosition();
}

bool PhrasePositions::nextPosition() {
	if (count-- > 0) {				  // read subsequent pos's
		position = tp.nextPosition() - offset;
		return true;
	} else
		return false;
}

