/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_analysis_Analyzers_
#define _questio_analysis_Analyzers_

#include "questio/void_map.h"
#include "questio/reader.h"
#include "questio/analysis_header.h"

using namespace questio::util;
namespace questio{
	namespace analysis {
		class CharTokenizer:public Tokenizer {
		private:
			int_t offset, bufferIndex, dataLen;
			const static int_t MAX_WORD_LEN = 255;
			const static int_t IO_BUFFER_SIZE = 1024;
			char_t buffer[MAX_WORD_LEN+1];
			char_t ioBuffer[IO_BUFFER_SIZE+1];
			//Reader* input; input is in tokenizer base class (bug fix thanks to Andy Osipienko)
		protected:
			// Returns true iff a character should be included in a token.  This
			// tokenizer generates as tokens adjacent sequences of characters which
			// satisfy this predicate.  Characters for which this is false are used to
			// define token boundaries and are not included in tokens.
			virtual bool isTokenChar(const char_t c) = 0;

			// Called on each token character to normalize it before it is added to the
			// token.  The default implementation does nothing.  Subclasses may use this
			// to, e.g., lowercase tokens. 
			virtual char_t normalize(const char_t c) { return c; }
	
		public:
			CharTokenizer(Reader* in):
				//input(in), ; input is in tokenizer base class (bug fix thanks to Andy Osipienko)
				offset(0),
				bufferIndex(0),
				dataLen(0)
			{
				input = in; //; input is in tokenizer base class (bug fix thanks to Andy Osipienko)
			}
			
			// Returns the next token in the stream, or null at EOS. 
			// *** This is not a pointer. Use of it must freed.
			Token* next() {
				int_t length = 0;
				int_t start = offset;
				while (true) {
					char_t c;

					offset++;
					if (bufferIndex >= dataLen) {
						dataLen = input->read(ioBuffer,0,IO_BUFFER_SIZE);
						bufferIndex = 0;
					};
					if (dataLen <= 0 ) {
						if (length > 0)
							break;
						else
							return NULL;
					}
					else
						c = ioBuffer[bufferIndex++];
			      
					if (isTokenChar(c)) {                       // if it's a token char_t

						if (length == 0)			  // start of token
							start = offset-1;

						buffer[length++] = normalize(c);          // buffer it, normalized

						if (length == MAX_WORD_LEN)		  // buffer overflow!
							break;

					} else if (length > 0)			  // at non-Letter w/ chars
						break;					  // return 'em

				}
				buffer[length]=0;
				return new Token( buffer, start, start+length);
			}
		};
	
	
	
	
		class LetterTokenizer:public CharTokenizer {
		public:
			// Construct a new LetterTokenizer. 
			LetterTokenizer(Reader* in):
				CharTokenizer(in)
			{
			}
	
		protected:
			// Collects only characters which satisfy
			// {@link Character#isLetter(char_t)}.
			bool isTokenChar(const char_t c) {
				return Misc::isLetter(c)!=0;
			}
		};
	
	
	
	
	
		// LowerCaseTokenizer performs the function of LetterTokenizer
		// and LowerCaseFilter together.  It divides text at non-letters and converts
		// them to lower case.  While it is functionally equivalent to the combination
		// of LetterTokenizer and LowerCaseFilter, there is a performance advantage
		// to doing the two tasks at once, hence this (redundant) implementation.
		// <P>
		// Note: this does a decent job for most European languages, but does a terrible
		// job for some Asian languages, where words are not separated by spaces.
		class LowerCaseTokenizer:public LetterTokenizer {
		public:
			// Construct a new LowerCaseTokenizer. 
			LowerCaseTokenizer(Reader* in):
				LetterTokenizer(in)
			{
			}
	
			void close(){}

		protected:
			// Collects only characters which satisfy
			// {@link Character#isLetter(char_t)}.
			char_t normalize(const char_t chr) {
				return tolower(chr);
			}
		};
	
	

		class WhitespaceTokenizer: public CharTokenizer {
		public:
			// Construct a new WhitespaceTokenizer. 
			WhitespaceTokenizer(Reader* in):CharTokenizer(in) {
			}

			void close(){ }
		protected:
			// Collects only characters which do not satisfy
			// {@link Character#isWhitespace(char_t)}.
			bool isTokenChar(const char_t c) {
				return isspace(c)==0; //(return true if NOT a space)
			}
		};
	
	
		// An Analyzer that uses WhitespaceTokenizer. 
		class WhitespaceAnalyzer: public Analyzer {
		public:
			TokenStream& tokenStream(const char_t* fieldName, Reader* reader) {
				return *new WhitespaceTokenizer(reader);
			}
		};
    
    
    
    
    
		class SimpleAnalyzer: public Analyzer {
		public:
			TokenStream& tokenStream(const char_t* fieldName, Reader* reader) {
				return *new LowerCaseTokenizer(reader);
			}
		};


	
	
	
	
		class LowerCaseFilter: public TokenFilter {
		public:
			LowerCaseFilter(TokenStream* in, bool deleteTokenStream):TokenFilter(in,deleteTokenStream) {
			}
    
			Token* next(){
				Token* t = input->next();
				if (t == NULL)
					return NULL;
	        
				stringLower( t->termText );
				return t;
			}
		};
    
    
    
		// Removes stop words from a token stream. 
		class StopFilter: public TokenFilter {
		private:
			VoidMap<const char_t*,const char_t*>& table;
		public:
			// Constructs a filter which removes words from the input
			//	TokenStream that are named in the array of words. 
			StopFilter(TokenStream* in, bool deleteTokenStream, const char_t* stopWords[], const int_t stopWordsLength):
				TokenFilter(in, deleteTokenStream),
				table(*new VoidMap<const char_t*,const char_t*>)
			{
				table.dk = true;
				fillStopTable( table,stopWords,stopWordsLength );
			}


			// Constructs a filter which removes words from the input
			//	TokenStream that are named in the Hashtable.
			StopFilter(TokenStream* in, bool deleteTokenStream, VoidMap<const char_t*,const char_t*>& stopTable):
				TokenFilter(in, deleteTokenStream),
				table(stopTable)
			{
			} 
		  
			// Builds a Hashtable from an array of stop words, appropriate for passing
			//	into the StopFilter constructor.  This permits this table construction to
			//	be cached once when an Analyzer is constructed. 
			static void fillStopTable(VoidMap<const char_t*,const char_t*>& stopTable, const char_t* stopWords[],const int_t length) {
				for (int_t i = 0; i < length; i++)
					stopTable.put(stopWords[i],stopWords[i]);
			}

			// Returns the next input Token whose termText() is not a stop word. 
			Token* next() {
				// return the first non-stop word found
				for (Token* token = input->next(); token != NULL; token = input->next()){
					if (!table.exists(token->termText)){
						return token;
					}else
						delete token;
				}

				// reached EOS -- return null
				return NULL;
			}
		};
	
	
	
	
		//An array containing some common English words that are usually not
		//useful for searching.
		const static char_t* ENGLISH_STOP_WORDS [] = 
			{
				_T("a"), _T("and"), _T("are"), _T("as"), _T("at"), _T("be"), _T("but"), _T("by"),
				_T("for"), _T("if"), _T("in"), _T("into"), _T("is"), _T("it"),
				_T("no"), _T("not"), _T("of"), _T("on"), _T("or"), _T("s"), _T("such"),
				_T("t"), _T("that"), _T("the"), _T("their"), _T("then"), _T("there"), _T("these"),
				_T("they"), _T("this"), _T("to"), _T("was"), _T("will"), _T("with")
			};
		const static int_t ENGLISH_STOP_WORDS_LENGTH = 34;
	
		// Filters LetterTokenizer with LowerCaseFilter and StopFilter. 
		class StopAnalyzer: public Analyzer {
			VoidMap<const char_t*,const char_t*> stopTable;
    
		public:
			virtual ~StopAnalyzer(){}
			// Builds an analyzer which removes words in ENGLISH_STOP_WORDS. 
			StopAnalyzer(){
				StopFilter::fillStopTable(stopTable,ENGLISH_STOP_WORDS,ENGLISH_STOP_WORDS_LENGTH);
			}
        
			// Builds an analyzer which removes words in the provided array. 
			StopAnalyzer(const char_t* stopWords[], const int_t length) {
				StopFilter::fillStopTable(stopTable,stopWords,length);
			}
			// Filters LowerCaseTokenizer with StopFilter. 
			TokenStream& tokenStream(const char_t* fieldName, Reader* reader) {
				return *new StopFilter(new LowerCaseTokenizer(reader),true, stopTable);
			}
		};

	} // namespace analysis
} // namespace questio
#endif
