/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#include "questio/term.h"

namespace questio{ namespace index{
	
	Term::Term(const char_t* fld, const char_t* txt ):
	    field (stringDuplicate(fld)),
	    text ( stringDuplicate(txt)),
	    intrn(false)
	{
	    
	}

	Term::Term(char_t* fld, char_t* txt,const bool intrn,const bool canDelete):
		field(fld),
		text(txt),
		intrn(intrn)
	{
		//questio::util::IGCollectable<Term>::_canDelete = canDelete;
	}

	
	Term::~Term(){
		if ( !intrn ){
			delete field;
			delete text;
		}
	}

	const char_t* Term::Field() const { return field; }

	const char_t* Term::Text() const { return text; }

	bool Term::equals(const Term* o) const {
		if (o == NULL)
			return false;
		//Term* o = (Term*)v;
		return stringCompare(field,o->field) == stringCompare(text,o->text) == 0;
	}

	void Term::set(char_t* fld, char_t* txt,const bool intern)
	{
		if ( !intrn ){
			delete field;
			delete text;
		}
		field = fld;
		text = txt;
		intrn = intern;
	}

	int_t Term::compareTo(const Term& other) const {
		int_t ret = stringCompare(field,other.field);
		
		if ( ret == 0)
			return stringCompare(text,other.text);
		else
			return ret;
	}

	char_t* Term::toString()  const{
		return questio::util::Misc::join( _T("Term<"), field, _T(":"), text, _T(">"));
	}
		
}}
