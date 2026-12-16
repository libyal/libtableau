/*
 * Library handle type test program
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

#include "tableau_test_functions.h"
#include "tableau_test_libcerror.h"
#include "tableau_test_libtableau.h"
#include "tableau_test_macros.h"
#include "tableau_test_memory.h"
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_handle.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make tableau_test_handle generate verbose output
#define TABLEAU_TEST_HANDLE_VERBOSE
 */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int tableau_test_handle_open_source(
     libtableau_handle_t **handle,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "tableau_test_handle_open_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( libtableau_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libtableau_handle_open_wide(
	          *handle,
	          source,
	          LIBTABLEAU_OPEN_READ,
	          error );
#else
	result = libtableau_handle_open(
	          *handle,
	          source,
	          LIBTABLEAU_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libtableau_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int tableau_test_handle_close_source(
     libtableau_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "tableau_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libtableau_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libtableau_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libtableau_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libtableau_handle_t *handle     = NULL;
	int result                      = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_malloc_fail_tests = 28;
	int number_of_memset_fail_tests = 5;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_handle_initialize(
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

	handle = (libtableau_handle_t *) 0x12345678UL;

	result = libtableau_handle_initialize(
	          &handle,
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

	handle = NULL;

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_handle_initialize with malloc failing
		 */
		tableau_test_malloc_attempts_before_fail = test_number;

		result = libtableau_handle_initialize(
		          &handle,
		          &error );

		if( tableau_test_malloc_attempts_before_fail != -1 )
		{
			tableau_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libtableau_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libtableau_handle_initialize with memset failing
		 */
		tableau_test_memset_attempts_before_fail = test_number;

		result = libtableau_handle_initialize(
		          &handle,
		          &error );

		if( tableau_test_memset_attempts_before_fail != -1 )
		{
			tableau_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libtableau_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_free function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_free(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libtableau_handle_free(
	          &handle,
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
	result = libtableau_handle_free(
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	/* Test freeing a handle whose open file descriptor fails to close
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_open function error cases
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_open_error_cases(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_handle_open(
	          NULL,
	          "/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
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

	result = libtableau_handle_open(
	          handle,
	          NULL,
	          LIBTABLEAU_OPEN_READ,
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

	result = libtableau_handle_open(
	          handle,
	          "/nonexistent/tableau_device",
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

	result = libtableau_handle_open(
	          handle,
	          "/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	result = libtableau_handle_open(
	          handle,
	          "/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
	          &error );

	( (libtableau_internal_handle_t *) handle )->file_descriptor = -1;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libtableau_handle_open_wide function error cases
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_open_wide_error_cases(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_handle_open_wide(
	          NULL,
	          L"/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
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

	result = libtableau_handle_open_wide(
	          handle,
	          NULL,
	          LIBTABLEAU_OPEN_READ,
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

	result = libtableau_handle_open_wide(
	          handle,
	          L"/nonexistent/tableau_device",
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

	result = libtableau_handle_open_wide(
	          handle,
	          L"/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	result = libtableau_handle_open_wide(
	          handle,
	          L"/nonexistent/tableau_device",
	          LIBTABLEAU_OPEN_READ,
	          &error );

	( (libtableau_internal_handle_t *) handle )->file_descriptor = -1;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libtableau_handle_open function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = tableau_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libtableau_handle_open(
	          handle,
	          narrow_source,
	          LIBTABLEAU_OPEN_READ,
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
	result = libtableau_handle_open(
	          handle,
	          narrow_source,
	          LIBTABLEAU_OPEN_READ,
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
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libtableau_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = tableau_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libtableau_handle_open_wide(
	          handle,
	          wide_source,
	          LIBTABLEAU_OPEN_READ,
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
	result = libtableau_handle_open_wide(
	          handle,
	          wide_source,
	          LIBTABLEAU_OPEN_READ,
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
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libtableau_handle_close function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_close(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = libtableau_handle_close(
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

	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_close(
	          handle,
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	result = libtableau_handle_close(
	          handle,
	          &error );

	( (libtableau_internal_handle_t *) handle )->file_descriptor = -1;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_query function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_query(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) && defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int test_number             = 0;
#endif

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_handle_query(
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

	result = libtableau_handle_query(
	          handle,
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	result = libtableau_handle_query(
	          handle,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		/* Test libtableau_handle_query with memset failing
		 */
		tableau_test_memset_attempts_before_fail = test_number;

		result = libtableau_handle_query(
		          handle,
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

	( (libtableau_internal_handle_t *) handle )->file_descriptor = -1;

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_drive_number_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_drive_number_of_sectors(
     void )
{
	libcerror_error_t *error           = NULL;
	libtableau_handle_t *handle        = NULL;
	uint32_t drive_number_of_sectors   = 0;
	int drive_number_of_sectors_is_set = 0;
	int result                         = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_drive_number_of_sectors(
	          handle,
	          &drive_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	drive_number_of_sectors_is_set = result;

	/* Test error cases
	 */
	result = libtableau_handle_get_drive_number_of_sectors(
	          NULL,
	          &drive_number_of_sectors,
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

	if( drive_number_of_sectors_is_set != 0 )
	{
		result = libtableau_handle_get_drive_number_of_sectors(
		          handle,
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
	}
#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->security_values->drive_number_of_sectors = 123456;

	result = libtableau_handle_get_drive_number_of_sectors(
	          handle,
	          &drive_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "drive_number_of_sectors",
	 drive_number_of_sectors,
	 (uint32_t) 123456 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libtableau_security_values_free(
	 &( ( (libtableau_internal_handle_t *) handle )->security_values ),
	 NULL );

	result = libtableau_handle_get_drive_number_of_sectors(
	          handle,
	          &drive_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_hpa_number_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_hpa_number_of_sectors(
     void )
{
	libcerror_error_t *error         = NULL;
	libtableau_handle_t *handle      = NULL;
	uint32_t hpa_number_of_sectors   = 0;
	int hpa_number_of_sectors_is_set = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_hpa_number_of_sectors(
	          handle,
	          &hpa_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	hpa_number_of_sectors_is_set = result;

	/* Test error cases
	 */
	result = libtableau_handle_get_hpa_number_of_sectors(
	          NULL,
	          &hpa_number_of_sectors,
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

	if( hpa_number_of_sectors_is_set != 0 )
	{
		result = libtableau_handle_get_hpa_number_of_sectors(
		          handle,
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
	}
#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->security_values->hpa_number_of_sectors = 234567;

	result = libtableau_handle_get_hpa_number_of_sectors(
	          handle,
	          &hpa_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "hpa_number_of_sectors",
	 hpa_number_of_sectors,
	 (uint32_t) 234567 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libtableau_security_values_free(
	 &( ( (libtableau_internal_handle_t *) handle )->security_values ),
	 NULL );

	result = libtableau_handle_get_hpa_number_of_sectors(
	          handle,
	          &hpa_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_dco_number_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_dco_number_of_sectors(
     void )
{
	libcerror_error_t *error         = NULL;
	libtableau_handle_t *handle      = NULL;
	uint32_t dco_number_of_sectors   = 0;
	int dco_number_of_sectors_is_set = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_dco_number_of_sectors(
	          handle,
	          &dco_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	dco_number_of_sectors_is_set = result;

	/* Test error cases
	 */
	result = libtableau_handle_get_dco_number_of_sectors(
	          NULL,
	          &dco_number_of_sectors,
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

	if( dco_number_of_sectors_is_set != 0 )
	{
		result = libtableau_handle_get_dco_number_of_sectors(
		          handle,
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
	}
#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->security_values->dco_number_of_sectors = 345678;

	result = libtableau_handle_get_dco_number_of_sectors(
	          handle,
	          &dco_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "dco_number_of_sectors",
	 dco_number_of_sectors,
	 (uint32_t) 345678 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libtableau_security_values_free(
	 &( ( (libtableau_internal_handle_t *) handle )->security_values ),
	 NULL );

	result = libtableau_handle_get_dco_number_of_sectors(
	          handle,
	          &dco_number_of_sectors,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_number_of_values(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int number_of_values        = 0;
	int number_of_values_is_set = 0;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_number_of_values(
	          handle,
	          &number_of_values,
	          &error );

	TABLEAU_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_values_is_set = result;

	/* Test error cases
	 */
	result = libtableau_handle_get_number_of_values(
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

	if( number_of_values_is_set != 0 )
	{
		result = libtableau_handle_get_number_of_values(
		          handle,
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
	}
	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_value_identifier function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_value_identifier(
     void )
{
	char identifier[ 64 ];

	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_value_identifier(
	          handle,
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

	/* Test error cases
	 */
	result = libtableau_handle_get_value_identifier(
	          NULL,
	          0,
	          identifier,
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

	result = libtableau_handle_get_value_identifier(
	          handle,
	          0,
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

	result = libtableau_handle_get_value_identifier(
	          handle,
	          -1,
	          identifier,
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

	result = libtableau_handle_get_value_identifier(
	          handle,
	          0,
	          identifier,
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
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_get_value function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_get_value(
     void )
{
	char value_string[ 64 ];

	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_get_value(
	          handle,
	          "bridge_vendor",
	          value_string,
	          64,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_get_value(
	          handle,
	          "nonexistent",
	          value_string,
	          64,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	result = libtableau_values_table_set_value(
	          ( (libtableau_internal_handle_t *) handle )->values_table,
	          "bridge_vendor",
	          13,
	          "Tableau",
	          7,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libtableau_handle_get_value(
	          handle,
	          "bridge_vendor",
	          value_string,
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
	          value_string,
	          "Tableau",
	          8 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Test error cases
	 */
	result = libtableau_handle_get_value(
	          NULL,
	          "bridge_vendor",
	          value_string,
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

	result = libtableau_handle_get_value(
	          handle,
	          NULL,
	          value_string,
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

	result = libtableau_handle_get_value(
	          handle,
	          "bridge_vendor",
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

	result = libtableau_handle_get_value(
	          handle,
	          "bridge_vendor",
	          value_string,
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

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_detected_dco function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_detected_dco(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libtableau_handle_detected_dco(
	          handle,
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
	result = libtableau_handle_detected_dco(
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->security_values->hpa_number_of_sectors = 100;
	( (libtableau_internal_handle_t *) handle )->security_values->dco_number_of_sectors = 200;

	result = libtableau_handle_detected_dco(
	          handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	libtableau_security_values_free(
	 &( ( (libtableau_internal_handle_t *) handle )->security_values ),
	 NULL );

	result = libtableau_handle_detected_dco(
	          handle,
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

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_handle_remove_dco function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_handle_remove_dco(
     void )
{
	libcerror_error_t *error    = NULL;
	libtableau_handle_t *handle = NULL;
	int result                  = 0;

	/* Initialize test
	 */
	result = libtableau_handle_initialize(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libtableau_handle_remove_dco(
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

	result = libtableau_handle_remove_dco(
	          handle,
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

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

	( (libtableau_internal_handle_t *) handle )->file_descriptor = 9999;

	/* Test no DCO present returns 0
	 */
	result = libtableau_handle_remove_dco(
	          handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test DCO present sends command and returns -1 without device
	 */
	( (libtableau_internal_handle_t *) handle )->security_values->hpa_number_of_sectors = 100;
	( (libtableau_internal_handle_t *) handle )->security_values->dco_number_of_sectors = 200;

	result = libtableau_handle_remove_dco(
	          handle,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libtableau_handle_remove_dco with memset failing
	 */
	tableau_test_memset_attempts_before_fail = 0;

	result = libtableau_handle_remove_dco(
	          handle,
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
	/* Test libtableau_handle_remove_dco with memcpy failing
	 */
	tableau_test_memcpy_attempts_before_fail = 0;

	result = libtableau_handle_remove_dco(
	          handle,
	          &error );

	if( tableau_test_memcpy_attempts_before_fail != -1 )
	{
		tableau_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test missing security values error
	 */
	libtableau_security_values_free(
	 &( ( (libtableau_internal_handle_t *) handle )->security_values ),
	 NULL );

	result = libtableau_handle_remove_dco(
	          handle,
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

	( (libtableau_internal_handle_t *) handle )->file_descriptor = -1;

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libtableau_handle_free(
	          &handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libtableau_handle_free(
		 &handle,
		 NULL );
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
	 "libtableau_handle_initialize",
	 tableau_test_handle_initialize );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_free",
	 tableau_test_handle_free );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_open",
	 tableau_test_handle_open_error_cases );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	TABLEAU_TEST_RUN(
	 "libtableau_handle_open_wide",
	 tableau_test_handle_open_wide_error_cases );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	TABLEAU_TEST_RUN(
	 "libtableau_handle_close",
	 tableau_test_handle_close );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_query",
	 tableau_test_handle_query );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_drive_number_of_sectors",
	 tableau_test_handle_get_drive_number_of_sectors );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_hpa_number_of_sectors",
	 tableau_test_handle_get_hpa_number_of_sectors );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_dco_number_of_sectors",
	 tableau_test_handle_get_dco_number_of_sectors );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_number_of_values",
	 tableau_test_handle_get_number_of_values );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_value_identifier",
	 tableau_test_handle_get_value_identifier );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_get_value",
	 tableau_test_handle_get_value );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_detected_dco",
	 tableau_test_handle_detected_dco );

	TABLEAU_TEST_RUN(
	 "libtableau_handle_remove_dco",
	 tableau_test_handle_remove_dco );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

