/*
 * Library values functions test program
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
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_definitions.h"
#include "../libtableau/libtableau_values.h"
#include "../libtableau/libtableau_values_table.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

/* Tests the libtableau_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_initialize(
     void )
{
	char identifier[ 64 ];

	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int number_of_values                    = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          LIBTABLEAU_DEFAULT_NUMBER_OF_TABLEAU_VALUES,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "values_table",
	 values_table );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_initialize(
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          identifier,
	          64,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          identifier,
	          "bridge_firmware_stepping",
	          25 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libtableau_values_table_get_identifier(
	          values_table,
	          21,
	          identifier,
	          64,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          identifier,
	          "drive_security_in_use",
	          22 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libtableau_values_table_free(
	          &values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "values_table",
	 values_table );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_values_initialize(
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

	/* Test with undersized values tables to exercise every identifier error path
	 */
	for( number_of_values = 1;
	     number_of_values < LIBTABLEAU_DEFAULT_NUMBER_OF_TABLEAU_VALUES;
	     number_of_values++ )
	{
		result = libtableau_values_table_initialize(
		          &values_table,
		          number_of_values,
		          &error );

		TABLEAU_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		TABLEAU_TEST_ASSERT_IS_NOT_NULL(
		 "values_table",
		 values_table );

		TABLEAU_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libtableau_values_initialize(
		          values_table,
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

		result = libtableau_values_table_free(
		          &values_table,
		          &error );

		TABLEAU_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		TABLEAU_TEST_ASSERT_IS_NULL(
		 "values_table",
		 values_table );

		TABLEAU_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test identifier 0 failure with zero-capacity values table
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          1,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "values_table",
	 values_table );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	values_table->number_of_values = 0;

	result = libtableau_values_initialize(
	          values_table,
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

	values_table->number_of_values = 1;

	result = libtableau_values_table_free(
	          &values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "values_table",
	 values_table );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( values_table != NULL )
	{
		libtableau_values_table_free(
		 &values_table,
		 NULL );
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
	 "libtableau_values_initialize",
	 tableau_test_values_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
