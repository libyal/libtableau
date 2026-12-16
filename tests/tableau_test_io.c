/*
 * Library IO functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_libcerror.h"
#include "tableau_test_libtableau.h"
#include "tableau_test_macros.h"
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_io.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

/* Tests the libtableau_io_send_command function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_io_send_command(
     void )
{
	uint8_t command[ 6 ];
	uint8_t response[ 32 ];
	uint8_t sense[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	command[ 0 ] = 0xec;
	command[ 1 ] = 0x00;
	command[ 2 ] = 0x00;
	command[ 3 ] = 0xff;
	command[ 4 ] = 0x00;
	command[ 5 ] = 0x00;

	/* Test error cases
	 */
	result = libtableau_io_send_command(
	          -1,
	          command,
	          6,
	          response,
	          32,
	          sense,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          NULL,
	          6,
	          response,
	          32,
	          sense,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          (size_t) SSIZE_MAX + 1,
	          response,
	          32,
	          sense,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          6,
	          NULL,
	          32,
	          sense,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          6,
	          response,
	          (size_t) SSIZE_MAX + 1,
	          sense,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          6,
	          response,
	          32,
	          NULL,
	          64,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          6,
	          response,
	          32,
	          sense,
	          (size_t) SSIZE_MAX + 1,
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

	result = libtableau_io_send_command(
	          9999,
	          command,
	          6,
	          response,
	          32,
	          sense,
	          64,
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
	 "libtableau_io_send_command",
	 tableau_test_io_send_command );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
