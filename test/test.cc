/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include <iostream>

#include <cppunit/extensions/TestFactoryRegistry.h>
#include <cppunit/ui/text/TestRunner.h>
#include <cppunit/TestResult.h> 
#include <cppunit/TestResultCollector.h>

// #include "directory.h"
// #include "searcher.h"
// #include "store.h"
// #include "date_filter.h"
// #include "wildcard.h"
// #include "query_parser.h"


int
main (int argc, char **argv) 
{


	std::cout << "--------------------------------------------------------------------------------\n";
	std::cout << "  During these test we will occasionally intentionally cause errors to occur,\n"
		  << "  and then deal with them. In order to test erorr handling, you have to\n"
		  << "  actually cause errors :) However at times the low level interface to sql\n"
		  << "  library may spew notices about the errors.\n\n"
		  << "  Please do not worry about them, and only pay attention to the results\n"
		  << "  printed at the end of the run.\n\n"
		  << "  Thanks, we will now start the tests.....\n" 
		  << std::endl;
	std::cout << "--------------------------------------------------------------------------------\n";

	CppUnit::TextUi::TestRunner runner;
	CppUnit::TestFactoryRegistry &registry = CppUnit::TestFactoryRegistry::getRegistry();
	runner.addTest( registry.makeTest() );
	//	runner.addTest( ram_dir_test::suite() );

// 	runner.addTest( store_test::suite() );
// 	runner.addTest( date_filter_test::suite() );
// 	runner.addTest( wildcard_test::suite() );
//	runner.addTest( query_parser_test::suite() );

	runner.run();
	std::cout << "--------------------------------------------------------------------------------\n";
	CppUnit::TestResultCollector &result = runner.result();
	if ( result.testFailuresTotal() ){
		std::cout << "Ooops, we have errors\nPlease fix 'em!" << std::endl;
	} else {
		std::cout << "  A clean run. Congratulations....\n"
			  << "  You may now go forth and add those cool new features." << std::endl;
	}
	std::cout << "--------------------------------------------------------------------------------\n";
	return 0;
}	
