/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/reader.h"

using namespace questio::util;

FileReader::FileReader(const char_t* fname):
	stream( *new store::FSInputStream(fname) )
{
}
FileReader::~FileReader(){
}

void
FileReader::close(){
	stream.close();
	delete &stream;
}

int_t
FileReader::read(char_t* buf, const int_t start, const int_t length){
	int_t av = available();
	if ( av > 0 ){
		for ( int_t i=0;i<length;i++ )
			buf[i+start] = stream.readByte();
		//FSInputStream::readBytes((char_t*)buf,start,length);
			
		if ( av < length )
			return av;
		else
			return length;
	}else
		return 0;
}

int_t
FileReader::read(char_t* buf){
	return read(buf,0,stringLength(buf));
}
int_t
FileReader::available(){
	return stream.Length() - stream.getFilePointer();
}
char_t
FileReader::readChar(){
	return (char_t)stream.readByte();
}
char_t
FileReader::peek(){
	if ( available() == 0 )
		return 0;
	char_t ret = readChar();
	stream.seek(stream.getFilePointer()-1);
	return ret;
}
int_t
FileReader::position(){
	return stream.getFilePointer();
}
void
FileReader::seek(int_t position){
	stream.seek(position);
}




StringReader::StringReader ( const char_t* value ):
	data(value),
	delVal(false)
{
	pt = 0;
	len = stringLength(value);
		
}
StringReader::StringReader ( const char_t* value, const int length, const bool deletevalue ):
	data(value),
	len(length),
	delVal(deletevalue)
{
	pt = 0;
}

StringReader::~StringReader(){
	close();
}

int_t
StringReader::available(){
	return len-pt;
}
int_t
StringReader::read ( char_t* buf ){
	return read(buf,0,stringLength(buf));
}
int_t
StringReader::read ( char_t* buf, const int_t start, const int_t length ){
	if ( pt >= len )
		return -1;
	int_t rd = 0;
	while ( pt < len && rd < length ){
		buf[start+rd] = data[pt];
		rd ++;
		pt ++;
	}
	return rd;
}
char_t
StringReader::readChar(){
	if ( pt>=len )
		throw "String reader EOF";

	char_t ret = data[pt];
	pt++;
	return ret;
}
char_t
StringReader::peek(){
	if ( pt>=len ) //todo: check this, used to be pt+1>...
		throw "String reader EOF";
	return data[pt]; //todo: check this, used to be data[pt+1]
}
void
StringReader::close(){
	if ( delVal )
		delete data;
}
int_t
StringReader::position(){
	return pt;
}
void
StringReader::seek(int_t position){
	pt=position;
}
