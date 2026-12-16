/*
 * Library values_table type test program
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

#include "../libtableau/libtableau_values_table.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

/* Tests the libtableau_values_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_initialize(
     void )
{
	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int result                              = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 3;
	int number_of_memset_fail_tests         = 3;
	int test_number                         = 0;
#endif

	/* Test regular cases
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          4,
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
	result = libtableau_values_table_initialize(
	          NULL,
	          4,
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

	values_table = (libtableau_values_table_t *) 0x12345678UL;

	result = libtableau_values_table_initialize(
	          &values_table,
	          4,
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

	values_table = NULL;

	result = libtableau_values_table_initialize(
	          &values_table,
	          0,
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

	result = libtableau_values_table_initialize(
	          &values_table,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_values_table_initialize with malloc failing
		 */
		tableau_test_malloc_attempts_before_fail = test_number;

		result = libtableau_values_table_initialize(
		          &values_table,
		          4,
		          &error );

		if( tableau_test_malloc_attempts_before_fail != -1 )
		{
			tableau_test_malloc_attempts_before_fail = -1;

			if( values_table != NULL )
			{
				libtableau_values_table_free(
				 &values_table,
				 NULL );
			}
		}
		else
		{
			TABLEAU_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			TABLEAU_TEST_ASSERT_IS_NULL(
			 "values_table",
			 values_table );

			TABLEAU_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_values_table_initialize with memset failing
		 */
		tableau_test_memset_attempts_before_fail = test_number;

		result = libtableau_values_table_initialize(
		          &values_table,
		          4,
		          &error );

		if( tableau_test_memset_attempts_before_fail != -1 )
		{
			tableau_test_memset_attempts_before_fail = -1;

			if( values_table != NULL )
			{
				libtableau_values_table_free(
				 &values_table,
				 NULL );
			}
		}
		else
		{
			TABLEAU_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			TABLEAU_TEST_ASSERT_IS_NULL(
			 "values_table",
			 values_table );

			TABLEAU_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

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

/* Tests the libtableau_values_table_free function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_free(
     void )
{
	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int result                              = 0;

	/* Test regular cases
	 */
	result = libtableau_values_table_free(
	          &values_table,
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
	result = libtableau_values_table_free(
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

/* Tests the libtableau_values_table_resize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_resize(
     void )
{
	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int number_of_values                    = 0;
	int result                              = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_realloc_fail_tests        = 2;
	int number_of_memset_fail_tests         = 2;
	int test_number                         = 0;
#endif

	/* Initialize test
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          2,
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

	/* Test regular cases
	 */
	result = libtableau_values_table_resize(
	          values_table,
	          4,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_number_of_values(
	          values_table,
	          &number_of_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 4 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_values_table_resize(
	          NULL,
	          8,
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

	values_table->number_of_values = 0;

	result = libtableau_values_table_resize(
	          values_table,
	          8,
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

	values_table->number_of_values = 4;

	result = libtableau_values_table_resize(
	          values_table,
	          0,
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

	result = libtableau_values_table_resize(
	          values_table,
	          4,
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

	result = libtableau_values_table_resize(
	          values_table,
	          2,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_realloc_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_values_table_resize with realloc failing
		 */
		tableau_test_realloc_attempts_before_fail = test_number;

		result = libtableau_values_table_resize(
		          values_table,
		          values_table->number_of_values + 2,
		          &error );

		if( tableau_test_realloc_attempts_before_fail != -1 )
		{
			tableau_test_realloc_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_values_table_resize with memset failing
		 */
		tableau_test_memset_attempts_before_fail = test_number;

		result = libtableau_values_table_resize(
		          values_table,
		          values_table->number_of_values + 2,
		          &error );

		if( tableau_test_memset_attempts_before_fail != -1 )
		{
			tableau_test_memset_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Clean up
	 */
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

/* Tests the libtableau_values_table_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_get_number_of_values(
     void )
{
	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int number_of_values                    = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          3,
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

	/* Test regular cases
	 */
	result = libtableau_values_table_get_number_of_values(
	          values_table,
	          &number_of_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 3 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_values_table_get_number_of_values(
	          NULL,
	          &number_of_values,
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

	result = libtableau_values_table_get_number_of_values(
	          values_table,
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

	/* Clean up
	 */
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

/* Tests the libtableau_values_table_get_index function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_get_index(
     void )
{
	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int result                              = 0;

	/* Initialize test
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          2,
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

	/* Test missing identifier slot error
	 */
	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          4,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "key1",
	          4,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libtableau_values_table_set_identifier(
	          values_table,
	          1,
	          "key_two",
	          7,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          4,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_index(
	          values_table,
	          "key_two",
	          7,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_index(
	          values_table,
	          "missing",
	          7,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 2 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_values_table_get_index(
	          NULL,
	          "key1",
	          4,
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

	values_table->number_of_values = 0;

	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          4,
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

	values_table->number_of_values = 2;

	result = libtableau_values_table_get_index(
	          values_table,
	          NULL,
	          4,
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

	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          0,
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

	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          (size_t) SSIZE_MAX,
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

	/* Test empty stored identifier error
	 */
	( values_table->identifiers[ 0 ] )[ 0 ] = 0;

	result = libtableau_values_table_get_index(
	          values_table,
	          "key1",
	          4,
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

	/* Clean up
	 */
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

/* Tests the libtableau_values_table_get_identifier and set_identifier functions
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_get_and_set_identifier(
     void )
{
	char string[ 32 ];

	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int result                              = 0;

	/* Initialize test
	 */
	result = libtableau_values_table_initialize(
	          &values_table,
	          2,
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

	/* Test missing identifier error
	 */
	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          string,
	          32,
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

	/* Test set and overwrite identifier
	 */
	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "first",
	          5,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "updated",
	          7,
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
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "updated",
	          8 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_identifier error cases
	 */
	result = libtableau_values_table_get_identifier(
	          NULL,
	          0,
	          string,
	          32,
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

	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          NULL,
	          32,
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

	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          string,
	          0,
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

	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          string,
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

	result = libtableau_values_table_get_identifier(
	          values_table,
	          -1,
	          string,
	          32,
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

	result = libtableau_values_table_get_identifier(
	          values_table,
	          2,
	          string,
	          32,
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

	/* Test string buffer too small
	 */
	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          string,
	          4,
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

	/* Test empty stored identifier returns 0
	 */
	( values_table->identifiers[ 0 ] )[ 0 ] = 0;

	result = libtableau_values_table_get_identifier(
	          values_table,
	          0,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_identifier error cases
	 */
	result = libtableau_values_table_set_identifier(
	          NULL,
	          0,
	          "test",
	          4,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          NULL,
	          4,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "test",
	          0,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "test",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          -1,
	          "test",
	          4,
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          2,
	          "test",
	          4,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	/* Test libtableau_values_table_set_identifier with malloc failing
	 */
	tableau_test_malloc_attempts_before_fail = 0;

	result = libtableau_values_table_set_identifier(
	          values_table,
	          1,
	          "test",
	          4,
	          &error );

	if( tableau_test_malloc_attempts_before_fail != -1 )
	{
		tableau_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

	/* Clean up
	 */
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

/* Tests the libtableau_values_table_get_value_by_identifier and set_value functions
 * Returns 1 if successful or 0 if not
 */
int tableau_test_values_table_get_and_set_value(
     void )
{
	char string[ 32 ];

	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	int number_of_values                    = 0;
	int result                              = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int test_number                         = 0;
#endif

	/* Initialize test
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

	result = libtableau_values_table_set_identifier(
	          values_table,
	          0,
	          "key1",
	          4,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unset value returns 0
	 */
	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unknown identifier returns 0
	 */
	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "unknown",
	          7,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set, overwrite, and retrieve value
	 */
	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          4,
	          "val1",
	          4,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          4,
	          "value_one",
	          9,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "value_one",
	          10 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test adding a new identifier triggers resize
	 */
	result = libtableau_values_table_set_value(
	          values_table,
	          "key2",
	          4,
	          "value_two",
	          9,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_number_of_values(
	          values_table,
	          &number_of_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 2 );

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key2",
	          4,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = narrow_string_compare(
	          string,
	          "value_two",
	          10 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test clearing a value with NULL or zero length
	 */
	result = libtableau_values_table_set_value(
	          values_table,
	          "key2",
	          4,
	          NULL,
	          0,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key2",
	          4,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test empty stored value returns 0
	 */
	( values_table->values[ 0 ] )[ 0 ] = 0;

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
	          32,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Restore non-empty value for buffer-too-small test
	 */
	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          4,
	          "value_one",
	          9,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_value_by_identifier error cases
	 */
	result = libtableau_values_table_get_value_by_identifier(
	          NULL,
	          "key1",
	          4,
	          string,
	          32,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          NULL,
	          4,
	          string,
	          32,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          NULL,
	          32,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
	          0,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          0,
	          string,
	          32,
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

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          "key1",
	          4,
	          string,
	          4,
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

	/* Test set_value error cases
	 */
	result = libtableau_values_table_set_value(
	          NULL,
	          "key1",
	          4,
	          "val",
	          3,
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

	result = libtableau_values_table_set_value(
	          values_table,
	          NULL,
	          4,
	          "val",
	          3,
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

	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          0,
	          "val",
	          3,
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

	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          4,
	          "val",
	          (size_t) MEMORY_MAXIMUM_ALLOCATION_SIZE,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	/* Test set_value resize failure via realloc failing
	 */
	tableau_test_realloc_attempts_before_fail = 0;

	result = libtableau_values_table_set_value(
	          values_table,
	          "key_fail_resize",
	          15,
	          "val",
	          3,
	          &error );

	if( tableau_test_realloc_attempts_before_fail != -1 )
	{
		tableau_test_realloc_attempts_before_fail = -1;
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
	/* Test set_value malloc failure when setting existing value
	 */
	tableau_test_malloc_attempts_before_fail = 0;

	result = libtableau_values_table_set_value(
	          values_table,
	          "key1",
	          4,
	          "val",
	          3,
	          &error );

	if( tableau_test_malloc_attempts_before_fail != -1 )
	{
		tableau_test_malloc_attempts_before_fail = -1;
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
	/* Test set_value malloc failure when setting new identifier after resize
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		tableau_test_malloc_attempts_before_fail = test_number;

		result = libtableau_values_table_set_value(
		          values_table,
		          "key_new_fail",
		          12,
		          "val",
		          3,
		          &error );

		if( tableau_test_malloc_attempts_before_fail != -1 )
		{
			tableau_test_malloc_attempts_before_fail = -1;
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
		if( values_table->identifiers[ values_table->number_of_values - 1 ] == NULL )
		{
			libtableau_values_table_set_identifier(
			 values_table,
			 values_table->number_of_values - 1,
			 "placeholder",
			 11,
			 NULL );
		}
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

	/* Clean up
	 */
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
	 "libtableau_values_table_initialize",
	 tableau_test_values_table_initialize );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_free",
	 tableau_test_values_table_free );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_resize",
	 tableau_test_values_table_resize );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_get_number_of_values",
	 tableau_test_values_table_get_number_of_values );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_get_index",
	 tableau_test_values_table_get_index );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_get_and_set_identifier",
	 tableau_test_values_table_get_and_set_identifier );

	TABLEAU_TEST_RUN(
	 "libtableau_values_table_get_and_set_value",
	 tableau_test_values_table_get_and_set_value );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
