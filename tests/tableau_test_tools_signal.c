/*
 * Tools signal functions test program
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

#include "tableau_test_function_hooks.h"
#include "tableau_test_libcerror.h"
#include "tableau_test_macros.h"
#include "tableau_test_unused.h"

#include "../tableautools/tableautools_signal.h"

void tableau_test_tools_signal_handler_function(
      tableautools_signal_t signal TABLEAU_TEST_ATTRIBUTE_UNUSED )
{
	TABLEAU_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the tableautools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = tableautools_signal_handler(
	          CTRL_C_EVENT );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 (int) TRUE );

	result = tableautools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the tableautools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = tableautools_signal_attach(
	          tableau_test_tools_signal_handler_function,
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
	result = tableautools_signal_attach(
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

#if !defined( WINAPI ) && defined( TABLEAU_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	tableau_test_signal_attempts_before_fail = 0;

	result = tableautools_signal_attach(
	          tableau_test_tools_signal_handler_function,
	          &error );

	if( tableau_test_signal_attempts_before_fail != -1 )
	{
		tableau_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( TABLEAU_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the tableautools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = tableautools_signal_detach(
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( TABLEAU_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	tableau_test_signal_attempts_before_fail = 0;

	result = tableautools_signal_detach(
	          &error );

	if( tableau_test_signal_attempts_before_fail != -1 )
	{
		tableau_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = tableautools_signal_detach(
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( WINAPI ) && defined( TABLEAU_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

#if defined( WINAPI )

	TABLEAU_TEST_RUN(
	 "tableautools_signal_handler",
	 tableau_test_tools_signal_handler );

#endif /* defined( WINAPI ) */

	TABLEAU_TEST_RUN(
	 "tableautools_signal_attach",
	 tableau_test_tools_signal_attach );

	TABLEAU_TEST_RUN(
	 "tableautools_signal_detach",
	 tableau_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
