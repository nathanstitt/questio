/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_FuzzyQuery_
#define _questio_search_FuzzyQuery_

#include "questio/index_reader.h"
#include "questio/term.h"
#include "questio/multi_term_query.h"

namespace questio{
	namespace search{
		static const double FUZZY_THRESHOLD = 0.5;
		static const double SCALE_FACTOR = 1.0f / (1.0f - FUZZY_THRESHOLD);

		/** Subclass of FilteredTermEnum for enumerating all terms that are similiar to the specified filter term.

		<p>Term enumerations are always ordered by Term.compareTo().  Each term in
		the enumeration is greater than all that precede it.  */
		class FuzzyTermEnum: public FilteredTermEnum {
		private:
			double distance;
			bool fieldMatch;
			bool endEnum;

			Term* searchTerm;
			const char_t* field;
			char_t* text;
			int_t textlen;

		public:
			FuzzyTermEnum(IndexReader& reader, Term* term);

			bool EndEnum();

			void close();

		protected:
			/**
			   The termCompare method in FuzzyTermEnum uses Levenshtein distance to 
			   calculate the distance between the given term and the comparing term. 
			*/
			bool termCompare(Term* term) ;

			float difference();



			/******************************
			 * Compute Levenshtein distance
			 ******************************/
	    
		private:
			/**
			   Finds and returns the smallest of three integers 
			*/
			static int_t Min(const int_t a, const int_t b, const int_t c);
	    
			/**
			 * This static array saves us from the time required to create a new array
			 * everytime editDistance is called.
			 */
			int_t* e;
			int_t eWidth;
			int_t eHeight;
	    
			/**
			   Levenshtein distance also known as edit distance is a measure of similiarity
			   between two strings where the distance is measured as the number of character 
			   deletions, insertions or substitutions required to transform one string to 
			   the other string. 
			   <p>This method takes in four parameters; two strings and their respective 
			   lengths to compute the Levenshtein distance between the two strings.
			   The result is returned as an integer.
			*/ 
			int_t editDistance(char_t* s, char_t* t, int_t n, int_t m) ;

		};

		/** Implements the fuzzy search query */
		class FuzzyQuery: public MultiTermQuery {
		private:
			Term* fuzzyTerm;
        
		public:
			FuzzyQuery(Term* term);
        
			void prepare(IndexReader& reader);
        
			const char_t* toString(const char_t* field);

			const char_t* getQueryName() const;
		};
	} // namespace  search
} // namespace questio
#endif
