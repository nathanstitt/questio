/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/term_info.h"


using namespace questio::index;

TermInfo::TermInfo():
	freqPointer(0),
	proxPointer(0),
	docFreq(0)
{
}

TermInfo::~TermInfo(){
}

TermInfo::TermInfo(const int_t df, const long_t fp, const long_t pp):
	freqPointer(fp),
	proxPointer(pp),
	docFreq(df)
{
}


TermInfo::TermInfo(const TermInfo& ti) {
	docFreq = ti.docFreq;
	freqPointer = ti.freqPointer;
	proxPointer = ti.proxPointer;
}

void TermInfo::set(const int_t df, const long_t fp, const long_t pp) {
	docFreq = df;
	freqPointer = fp;
	proxPointer = pp;
}

void TermInfo::set(const TermInfo& ti) {
	docFreq = ti.docFreq;
	freqPointer = ti.freqPointer;
	proxPointer = ti.proxPointer;
}



