/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * See file COPYING for copyright, use, and distribution permission.
 */

#include "questio/std_header.h"
#ifndef _questio_search_BooleanClause_
#define _questio_search_BooleanClause_

#include "questio/search_header.h"
namespace questio{ 
	namespace search {
		// A clause in a BooleanQuery. 
		class BooleanClause : public gc {
		public:
			bool deleteQuery;

			// The query whose matching documents are combined by the boolean query. 
			Query& query;
	      
			// If true, documents documents which <i>do not</i>
			//	match this sub-query will <i>not</i> match the boolean query. 
			bool required;
	      
			// If true, documents documents which <i>do</i>
			//	match this sub-query will <i>not</i> match the boolean query. 
			bool prohibited;
	      
			// Constructs a BooleanClause with query <code>q</code>, required
			//	<code>r</code> and prohibited <code>p</code>.  
			BooleanClause(Query& q, const bool DeleteQuery,const bool r, const bool p):
				deleteQuery(DeleteQuery),
				query(q),
				required(r),
				prohibited(p)
			{
			}
			~BooleanClause(){
				if ( deleteQuery )
					delete &query;
			}
		};
	}
}
#endif

