/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/string_buffer.h"

//#ifdef HAVE_GCVT
# define _gcvt gcvt
//#endif

using namespace questio::util;

void
StringBuffer::growBuffer(){
	char_t* tmp = new char_t[bufferLength+LUCENE_STREAM_BUFFER_SIZE];
	stringNCopy(tmp,buffer,len);
	delete buffer;
	buffer = tmp;
	bufferLength = bufferLength+LUCENE_STREAM_BUFFER_SIZE;
}

StringBuffer::StringBuffer(const char_t* value):
	buffer (stringDuplicate(value)),
	bufferLength(stringLength(value)),
	len(stringLength(value))
{
}
StringBuffer::StringBuffer(int_t initSize):
	buffer (new char_t[initSize]),
	bufferLength (initSize),
	len(0)
{
}
StringBuffer::StringBuffer():
	buffer (new char_t[LUCENE_STREAM_BUFFER_SIZE]),
	bufferLength (LUCENE_STREAM_BUFFER_SIZE),
	len(0)
{
}
StringBuffer::~StringBuffer(){
	delete buffer;
}

void
StringBuffer::append(const char_t character){
	if ( len + 1 > bufferLength )
		growBuffer();
	buffer[len] = character;
	len++;
}
void
StringBuffer::append( const char_t* value ){
	int_t sl = stringLength(value);
	if ( len+sl+1 > bufferLength )
		growBuffer ( );

	for ( int_t i=0;i<sl;i++ ){
		buffer[len+i] = value[i];
	}
	len += sl;
}

void
StringBuffer::append(const int_t value ){
	char_t buf[30];
	integerToString(value,buf,10);
	append(buf);
}

void
StringBuffer::prepend( const char_t* value ){
	int_t sl = stringLength(value);
	if ( len+sl+1 > bufferLength )
		growBuffer ( );
		
	//move buffer up
	for ( int_t i=0;i<len;i++ )
		buffer[i+sl] = buffer[i];
	len += sl;

	for ( int_t i=0;i<sl;i++ )
		buffer[i] = value[i];
}
void
StringBuffer::append ( const double value, const int_t digits ){
	//todo2: what's a wide char double to string equiv
	char buf[30];
	_gcvt(value,digits,buf);
		
#ifdef _UNICODE
	//convert char to wide char
	char_t wbuf[30];
	mbstowcs( wbuf,buf,strlen(buf) );
	wbuf[strlen(buf)] = 0;
    
	append(wbuf);
	if ( buf[strlen(buf)-1] == '.' )
		append(_T("0"));
#else
	append( buf );
	if ( buf[stringLength(buf)-1] == '.' )
		append("0");
#endif
}

int_t
StringBuffer::length(){
	return len;
}
char_t*
StringBuffer::ToString(){
	char_t* ret = new char_t[len+1];
	stringNCopy(ret,buffer,len);
	ret[len]=0;
	return ret;
}
char_t*
StringBuffer::getBuffer(){
	if ( len==bufferLength )
		growBuffer( ); //space for NULL terminator
	buffer[len] = 0;
	return buffer;
}
void
StringBuffer::clear(){
	delete buffer;
	buffer = new char_t[LUCENE_STREAM_BUFFER_SIZE];
}


