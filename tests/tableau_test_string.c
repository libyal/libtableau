/*
 * Library string functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_libcerror.h"
#include "tableau_test_libtableau.h"
#include "tableau_test_macros.h"
#include "tableau_test_memory.h"
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_string.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

/* Tests the libtableau_string_trim_copy function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_string_trim_copy(
     void )
{
	uint8_t destination[ 32 ];
	uint8_t non_printable_source[ 4 ];
	uint8_t padded_source[ 12 ];
	uint8_t single_char_source[ 3 ];

	libcerror_error_t *error = NULL;
	ssize_t result_length    = 0;
	int result               = 0;

	non_printable_source[ 0 ] = 0x00;
	non_printable_source[ 1 ] = 0x20;
	non_printable_source[ 2 ] = 0x7f;
	non_printable_source[ 3 ] = 0xff;

	padded_source[ 0 ]  = 0x00;
	padded_source[ 1 ]  = ' ';
	padded_source[ 2 ]  = 'T';
	padded_source[ 3 ]  = 'a';
	padded_source[ 4 ]  = 'b';
	padded_source[ 5 ]  = ' ';
	padded_source[ 6 ]  = '1';
	padded_source[ 7 ]  = '2';
	padded_source[ 8 ]  = ' ';
	padded_source[ 9 ]  = 0x7f;
	padded_source[ 10 ] = 0x01;
	padded_source[ 11 ] = 0x00;

	single_char_source[ 0 ] = ' ';
	single_char_source[ 1 ] = 'A';
	single_char_source[ 2 ] = ' ';

	/* Test regular cases
	 */
	result_length = libtableau_string_trim_copy(
	                 destination,
	                 padded_source,
	                 12,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) 6 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          (char *) destination,
	          "Tab 12",
	          7 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 single_char_source,
	                 3,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          (char *) destination,
	          "A",
	          2 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 (const uint8_t *) "Tableau",
	                 7,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) 7 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          (char *) destination,
	          "Tableau",
	          8 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 non_printable_source,
	                 4,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "destination[ 0 ]",
	 destination[ 0 ],
	 0 );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 (const uint8_t *) "",
	                 0,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "destination[ 0 ]",
	 destination[ 0 ],
	 0 );

	/* Test error cases
	 */
	result_length = libtableau_string_trim_copy(
	                 NULL,
	                 padded_source,
	                 12,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 NULL,
	                 12,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 padded_source,
	                 (size_t) SSIZE_MAX + 1,
	                 &error );

	TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
	 "result_length",
	 result_length,
	 (ssize_t) -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libtableau_string_trim_copy with memcpy failing
	 */
	tableau_test_memcpy_attempts_before_fail = 0;

	result_length = libtableau_string_trim_copy(
	                 destination,
	                 padded_source,
	                 12,
	                 &error );

	if( tableau_test_memcpy_attempts_before_fail != -1 )
	{
		tableau_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		TABLEAU_TEST_ASSERT_EQUAL_SSIZE(
		 "result_length",
		 result_length,
		 (ssize_t) -1 );

		TABLEAU_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	TABLEAU_TEST_RUN(
	 "libtableau_string_trim_copy",
	 tableau_test_string_trim_copy );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
