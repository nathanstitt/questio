/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/misc.h"
#include "questio/string_buffer.h"
#include "questio/void_list.h"

#include <sys/types.h>
#include <time.h>

#include <sys/timeb.h>

#include <stddef.h> //file constants
#include <sys/stat.h>
#include <sys/timeb.h>

using namespace std;

using namespace questio::util;

		
//static 
#ifdef _UNICODE
char* Misc::wideToChar(const wchar_t* s){
	int len = wcslen(s);
	char* msg=new char[len+1];
	wideToChar( s,msg,len+1 );
	return msg;
}
char_t* Misc::charToWide(const char* s){
	int len = strlen(s);
	char_t* msg = new char_t[len+1];
	charToWide(s,msg,len+1);
	return msg;
}
	
void Misc::wideToChar(const wchar_t* s, char* d, size_t len){
	for ( int i=0;i<len&&i<stringLength(s)+1;i++ )
	        d[i] = ((int)s[i]>127||(int)s[i]<0?'?':(char)s[i]);
}
void Misc::charToWide(const char* s, wchar_t* d, size_t len){
	for ( int i=0;i<len&&i<strlen(s)+1;i++ )
		d[i] = (char_t)s[i];
}
#endif

//static
bool Misc::isLetter(int_t c){
	int_t ranges[8][2] = {
		{65,90},
		{97,122},
		{170,0},
		{181,0},
		{186,0},
		{192,214},
		{216,246},
		{248,255}
	};

	for ( int_t i=0;i<8;i++ ){
		if ( ranges[i][1]== 0 && ranges[i][0] == c )
			return true;
		else if ( c >= ranges[i][0] && c <= ranges[i][1] )
			return true;
	}
	return false;
}


//static 
questio::long_t
Misc::currentTimeMillis(){
	struct Struct_timeb tstruct;
	getTime( &tstruct );

	ulong_t tm = tstruct.time;
	return (tm * 1000) + tstruct.millitm;
}

//static 
const char_t* Misc::replace_all( const char_t* val, const char_t* srch, const char_t* repl )
{
	int_t cnt = 0;
	int_t repLen = stringLength(repl);
	int_t srchLen = stringLength(srch);
	int_t srcLen = stringLength(val);

	const char_t* pos = val;
	while( (pos = stringFind(pos+1, srch)) != NULL ) {
		++cnt;
	}

	int_t lenNew = (srcLen - (srchLen * cnt)) + (repLen * cnt);
	char_t* ret = new char_t[lenNew+1];
	ret[lenNew] = 0;
	if ( cnt == 0 ){
		stringCopy(ret,val);
		return ret;
	}

	char_t* cur = ret; //position of return buffer
	const char_t* lst = val; //position of value buffer
	pos = val; //searched position of value buffer
	while( (pos = stringFind(pos+1,srch)) != NULL ) {
		stringNCopy(cur,lst,pos-lst); //copy till current
		cur += (pos-lst);
		lst = pos; //move val position

		stringCopy( cur,repl); //copy replace
		cur += repLen; //move return buffer position
		lst += srchLen; //move last value buffer position
	}
	stringCopy(cur, lst ); //copy rest of buffer

	return ret;
}
	
//static 
bool Misc::dir_Exists(const char_t* path){
	struct Struct_Stat buf;
	int_t ret = Cmd_Stat(path,&buf);
	return ( ret == 0);
}

//static
char_t* Misc::join ( const char_t* a, const char_t* b, const char_t* c, const char_t* d,const char_t* e,const char_t* f, const int_t maxLen ) {
	char_t *buf = new char_t[maxLen];
	stringPrintF(buf,_T("%s%s%s%s%s%s"), a==NULL?_T(""):a, b==NULL?_T(""):b, c==NULL?_T(""):c, d==NULL?_T(""):d, e==NULL?_T(""):e, f==NULL?_T(""):f );
	return buf;
}
	
//static
bool Misc::priv_isDotDir( const char_t* name )
{
	if( name[0] == '\0' ) {
		return (false);
	}
	if( name[0] == '.' && name[1] == '\0' ) {
		return (true);
	}
	if( name[1] == '\0' ) {
		return (false);
	}
	if( name[0] == '.' && name[1] == '.' && name[2] == '\0' ) {
		return (true);
	}

	return (false);
}


