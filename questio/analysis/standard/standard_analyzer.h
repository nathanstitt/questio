/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_analysis_standard_StandardAnalyzer
#define _questio_analysis_standard_StandardAnalyzer

#include "questio/void_map.h"
#include "questio/reader.h"
#include "questio/analysis_header.h"
#include "questio/analyzers.h"
#include "questio/standard_filter.h"
#include "questio/standard_tokenizer.h"

using namespace questio::util;
using namespace questio::analysis;

namespace questio{
	namespace analysis { 
		namespace standard {
			//An array containing some common English words that are usually not
			//useful for searching.
			const static char_t* STOP_WORDS [] = 
				{
					_T("a"), _T("and"), _T("are"), _T("as"), _T("at"), _T("be"), _T("but"), _T("by"),
					_T("for"), _T("if"), _T("in"), _T("into"), _T("is"), _T("it"),
					_T("no"), _T("not"), _T("of"), _T("on"), _T("or"), _T("s"), _T("such"),
					_T("t"), _T("that"), _T("the"), _T("their"), _T("then"), _T("there"), _T("these"),
					_T("they"), _T("this"), _T("to"), _T("was"), _T("will"), _T("with")
				};
			const static int_t STOP_WORDS_LENGTH = 34;



			//Represents a standard analyzer.
			class StandardAnalyzer : public Analyzer 
			{
			private:
				VoidMap<const char_t*,const char_t*> stopTable;
			public:
				// <summary> Builds an analyzer. </summary>
				StandardAnalyzer();

				//<summary> Builds an analyzer with the given stop words. </summary>
				StandardAnalyzer(const char_t* stopWords[],const int_t stopWordsLength);

				virtual ~StandardAnalyzer();


				// <summary>
				// Constructs a StandardTokenizer filtered by a 
				// StandardFilter, a LowerCaseFilter and a StopFilter.
				// </summary>
				TokenStream& tokenStream(const char_t* fieldName, Reader* reader);
			};

		} // namespace standard
	} // namespace analysis
} // namespace questio
#endif
