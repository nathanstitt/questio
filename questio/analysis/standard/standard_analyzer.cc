/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/standard_analyzer.h"

#include "questio/void_map.h"
#include "questio/reader.h"
#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/standard_filter.h"
#include "questio/standard_tokenizer.h"

using namespace questio::util;
using namespace questio::analysis;

namespace questio{ namespace analysis { namespace standard {

	// <summary> Builds an analyzer. </summary>
	StandardAnalyzer::StandardAnalyzer()
	{
		StopFilter::fillStopTable( stopTable,STOP_WORDS,STOP_WORDS_LENGTH );
	}

	//<summary> Builds an analyzer with the given stop words. </summary>
	StandardAnalyzer::StandardAnalyzer(const char_t* stopWords[],const int_t stopWordsLength)
	{
		StopFilter::fillStopTable( stopTable,stopWords,stopWordsLength );
	}

	StandardAnalyzer::~StandardAnalyzer(){
	}


	// <summary>
	// Constructs a StandardTokenizer filtered by a 
	// StandardFilter, a LowerCaseFilter and a StopFilter.
	// </summary>
	TokenStream& StandardAnalyzer::tokenStream(const char_t* fieldName, Reader* reader) 
	{
		TokenStream* ret = new StandardTokenizer(*reader);
		ret = new StandardFilter(ret,true);
		ret = new LowerCaseFilter(ret,true);
		ret = new StopFilter(ret,true, stopTable);
		return *ret;
	}
}}}
