/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_function_hooks.h"
#include "tableau_test_libcerror.h"
#include "tableau_test_macros.h"
#include "tableau_test_unused.h"

#include "../tableautools/tableautools_output.h"

/* Tests the tableautools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = tableautools_output_initialize(
	          _IOFBF,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_output_initialize(
	          _IOLBF,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_output_initialize(
	          _IONBF,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = tableautools_output_initialize(
	          -1,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( TABLEAU_TEST_FUNCTION_HOOKS )

	/* Test error cases with setvbuf failing on stdout
	 */
	tableau_test_setvbuf_attempts_before_fail = 0;

	result = tableautools_output_initialize(
	          _IONBF,
	          &error );

	if( tableau_test_setvbuf_attempts_before_fail != -1 )
	{
		tableau_test_setvbuf_attempts_before_fail = -1;
	}
	else
	{
		TABLEAU_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		TABLEAU_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test error cases with setvbuf failing on stderr
	 */
	tableau_test_setvbuf_attempts_before_fail = 1;

	result = tableautools_output_initialize(
	          _IONBF,
	          &error );

	if( tableau_test_setvbuf_attempts_before_fail != -1 )
	{
		tableau_test_setvbuf_attempts_before_fail = -1;
	}
	else
	{
		TABLEAU_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		TABLEAU_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( TABLEAU_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the tableautools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	tableautools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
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

/* Tests the tableautools_output_version_fprint and tableautools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	tableautools_output_version_fprint(
	 NULL,
	 "tableautest" );

	tableautools_output_version_fprint(
	 stdout,
	 NULL );

	tableautools_output_version_detailed_fprint(
	 NULL,
	 "tableautest" );

	tableautools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_output_version_fprint(
	 file_stream,
	 "tableautest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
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
	          "tableautest",
	          11 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	tableautools_output_version_detailed_fprint(
	 file_stream,
	 "tableautest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "tableau_test_tools_output.log" ),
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
	          "tableautest",
	          11 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	TABLEAU_TEST_RUN(
	 "tableautools_output_initialize",
	 tableau_test_tools_output_initialize );

	TABLEAU_TEST_RUN(
	 "tableautools_output_copyright_fprint",
	 tableau_test_tools_output_copyright_fprint );

	TABLEAU_TEST_RUN(
	 "tableautools_output_version_fprint",
	 tableau_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
