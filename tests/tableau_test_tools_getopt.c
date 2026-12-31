/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_macros.h"
#include "tableau_test_unused.h"

#include "../tableautools/tableautools_getopt.h"

/* The test options used by the tests
 */
static const tableautools_option_t tableau_test_tools_getopt_options1[ 4 ] = {
	{ 'a', "alpha", "The alpha option" },
	{ 'b', NULL, "The beta option" },
	{ 'c', "charlie", NULL },
	{ 0, "source", "The source device" }
};

static const tableautools_option_t tableau_test_tools_getopt_options2[ 9 ] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "shows this help" },
	{ 'v', NULL, "verbose output to stderr" },
	{ 'V', NULL, "print version" },
	{ 0, "source", "the source device" }
};

#if !defined( HAVE_GETOPT )

/* Tests the tableautools_getopt function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_getopt(
     void )
{
	system_character_t *argv_regular[ 5 ] = {
		_SYSTEM_STRING( "test" ),
		_SYSTEM_STRING( "-hv" ),
		_SYSTEM_STRING( "-a" ),
		_SYSTEM_STRING( "val" ),
		_SYSTEM_STRING( "source" )
	};
	system_character_t *argv_attached[ 4 ] = {
		_SYSTEM_STRING( "test" ),
		_SYSTEM_STRING( "-aval" ),
		_SYSTEM_STRING( "--" ),
		_SYSTEM_STRING( "source" )
	};
	system_character_t *argv_missing[ 2 ] = {
		_SYSTEM_STRING( "test" ),
		_SYSTEM_STRING( "-a" )
	};
	system_character_t *argv_unknown[ 3 ] = {
		_SYSTEM_STRING( "test" ),
		_SYSTEM_STRING( "-Z" ),
		_SYSTEM_STRING( "" )
	};

	system_integer_t option = 0;

	optind = 1;
	optarg = NULL;
	optopt = 0;

	option = tableautools_getopt(
	          5,
	          argv_regular,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'h' );

	option = tableautools_getopt(
	          5,
	          argv_regular,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'v' );

	option = tableautools_getopt(
	          5,
	          argv_regular,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'a' );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	option = tableautools_getopt(
	          5,
	          argv_regular,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	optind = 1;

	option = tableautools_getopt(
	          4,
	          argv_attached,
	          _SYSTEM_STRING( "a:" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) 'a' );

	option = tableautools_getopt(
	          4,
	          argv_attached,
	          _SYSTEM_STRING( "a:" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	optind = 1;

	option = tableautools_getopt(
	          2,
	          argv_missing,
	          _SYSTEM_STRING( "a:" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) ':' );

	optind = 1;

	option = tableautools_getopt(
	          3,
	          argv_unknown,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 (int) '?' );

	option = tableautools_getopt(
	          3,
	          argv_unknown,
	          _SYSTEM_STRING( "a:hv" ) );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "option",
	 (int) option,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

/* Tests the tableautools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          options_string,
	          16 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	TABLEAU_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "a:b" ),
	          3 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          0,
	          options_string,
	          16 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = tableautools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          NULL,
	          16 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          options_string,
	          0 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          options_string,
	          1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          options_string,
	          2 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = tableautools_getopt_get_options_string(
	          tableau_test_tools_getopt_options1,
	          4,
	          options_string,
	          3 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the tableautools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	tableautools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	tableautools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	tableautools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	tableautools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	tableautools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	tableautools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	TABLEAU_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "The quick brown fox",
	          19 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation and embedded newline
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox\njumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	TABLEAU_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the tableautools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	tableautools_getopt_usage_fprint(
	 NULL,
	 "tableautest",
	 "Test description",
	 tableau_test_tools_getopt_options1,
	 4 );

	tableautools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 tableau_test_tools_getopt_options1,
	 4 );

	tableautools_getopt_usage_fprint(
	 stdout,
	 "tableautest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage with short options list and NULL description
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_getopt_usage_fprint(
	 file_stream,
	 "tableautest",
	 NULL,
	 tableau_test_tools_getopt_options1,
	 4 );

	tableautools_getopt_usage_fprint(
	 file_stream,
	 "tableautest",
	 "Test description",
	 tableau_test_tools_getopt_options1,
	 0 );

	tableautools_getopt_usage_fprint(
	 file_stream,
	 "tableautest",
	 "Test description",
	 tableau_test_tools_getopt_options2,
	 9 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	TABLEAU_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc TABLEAU_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] TABLEAU_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc TABLEAU_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] TABLEAU_TEST_ATTRIBUTE_UNUSED )
#endif
{
	TABLEAU_TEST_UNREFERENCED_PARAMETER( argc )
	TABLEAU_TEST_UNREFERENCED_PARAMETER( argv )

#if !defined( HAVE_GETOPT )

	TABLEAU_TEST_RUN(
	 "tableautools_getopt",
	 tableau_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	TABLEAU_TEST_RUN(
	 "tableautools_getopt_get_options_string",
	 tableau_test_tools_getopt_get_options_string );

	TABLEAU_TEST_RUN(
	 "tableautools_getopt_wrapped_fprint",
	 tableau_test_tools_getopt_wrapped_fprint );

	TABLEAU_TEST_RUN(
	 "tableautools_getopt_usage_fprint",
	 tableau_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
