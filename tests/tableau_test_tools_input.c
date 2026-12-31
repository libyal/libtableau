/*
 * Tools input functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_libcerror.h"
#include "tableau_test_macros.h"
#include "tableau_test_unused.h"

#include "../tableautools/tableautools_input.h"

/* Writes a temporary input file and redirects stdin to it
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_input_redirect_stdin(
     const char *filename,
     const char *data,
     size_t data_size )
{
	FILE *file_stream = NULL;
	FILE *reopened    = NULL;
	size_t write_size = 0;
	int result        = 0;

	file_stream = fopen(
	               filename,
	               "wb" );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	if( data_size > 0 )
	{
		write_size = fwrite(
		              data,
		              1,
		              data_size,
		              file_stream );

		TABLEAU_TEST_ASSERT_EQUAL_SIZE(
		 "write_size",
		 write_size,
		 data_size );
	}
	result = fclose(
	          file_stream );

	file_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	reopened = freopen(
	            filename,
	            "rb",
	            stdin );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "reopened",
	 reopened );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	return( 0 );
}

/* Tests the tableautools_input_determine_yes_no function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_input_determine_yes_no(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t yes_no_value     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "yes" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "yes_no_value",
	 yes_no_value,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "no" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "yes_no_value",
	 yes_no_value,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "ab" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "abc" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "maybe" ),
	          &yes_no_value,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = tableautools_input_determine_yes_no(
	          NULL,
	          &yes_no_value,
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

	result = tableautools_input_determine_yes_no(
	          _SYSTEM_STRING( "yes" ),
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the tableautools_input_get_fixed_string_variable function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_input_get_fixed_string_variable(
     void )
{
	system_character_t input_buffer[ 64 ];

	FILE *output_stream                       = NULL;
	libcerror_error_t *error                  = NULL;
	system_character_t *fixed_string_variable = NULL;
	int result                                = 0;

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "tableau_test_tools_input.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test error cases
	 */
	result = tableautools_input_get_fixed_string_variable(
	          NULL,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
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

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          NULL,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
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

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          0,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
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

#if SIZEOF_SIZE_T > SIZEOF_INT
	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          (size_t) INT_MAX + 1,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );
#else
	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );
#endif
	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          NULL,
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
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

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          NULL,
	          2,
	          0,
	          &fixed_string_variable,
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

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          2,
	          &fixed_string_variable,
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

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          NULL,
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

	/* Test reading valid selection ("yes\n")
	 */
	result = tableau_test_tools_input_redirect_stdin(
	          "tableau_test_tools_input.in",
	          "yes\n",
	          4 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "fixed_string_variable",
	 fixed_string_variable );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          fixed_string_variable,
	          _SYSTEM_STRING( "yes" ),
	          3 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading empty line (selects default)
	 */
	result = tableau_test_tools_input_redirect_stdin(
	          "tableau_test_tools_input.in",
	          "\n",
	          1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          1,
	          &fixed_string_variable,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "fixed_string_variable",
	 fixed_string_variable );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          fixed_string_variable,
	          _SYSTEM_STRING( "no" ),
	          2 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading invalid option followed by valid option
	 */
	result = tableau_test_tools_input_redirect_stdin(
	          "tableau_test_tools_input.in",
	          "invalid\nno\n",
	          11 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "fixed_string_variable",
	 fixed_string_variable );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          fixed_string_variable,
	          _SYSTEM_STRING( "no" ),
	          2 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading input larger than buffer size
	 */
	result = tableau_test_tools_input_redirect_stdin(
	          "tableau_test_tools_input.in",
	          "this_input_exceeds_buffer_size\n",
	          31 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          8,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading EOF
	 */
	result = tableau_test_tools_input_redirect_stdin(
	          "tableau_test_tools_input.in",
	          "",
	          0 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = tableautools_input_get_fixed_string_variable(
	          output_stream,
	          input_buffer,
	          64,
	          _SYSTEM_STRING( "Confirm" ),
	          tableautools_input_yes_no,
	          2,
	          0,
	          &fixed_string_variable,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "tableau_test_tools_input.in" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "tableau_test_tools_input.in" );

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
	 "tableautools_input_determine_yes_no",
	 tableau_test_tools_input_determine_yes_no );

	TABLEAU_TEST_RUN(
	 "tableautools_input_get_fixed_string_variable",
	 tableau_test_tools_input_get_fixed_string_variable );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
