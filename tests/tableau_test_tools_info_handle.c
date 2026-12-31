/*
 * Tools info_handle type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_libcerror.h"
#include "tableau_test_libtableau.h"
#include "tableau_test_macros.h"
#include "tableau_test_memory.h"
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_handle.h"
#include "../libtableau/libtableau_io.h"
#include "../libtableau/tableau_header.h"
#include "../libtableau/tableau_page.h"
#include "../libtableau/tableau_query.h"

#include "../tableautools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( _WIN32 ) && ( defined( HAVE_GNU_LD_WRAP ) || defined( HAVE_SHARED_LIBRARY_FUNCTION_HOOK ) )

#define TABLEAU_TEST_TOOLS_INFO_HANDLE_MOCK_IO	1

enum TABLEAU_TEST_TOOLS_INFO_HANDLE_IO_MODES
{
	TABLEAU_TEST_IO_MODE_FAIL		= 0,
	TABLEAU_TEST_IO_MODE_FULL_RESPONSE	= 1,
	TABLEAU_TEST_IO_MODE_EMPTY_RESPONSE	= 2,
	TABLEAU_TEST_IO_MODE_BAD_HEADER		= 3,
	TABLEAU_TEST_IO_MODE_BAD_PAGE		= 4
};

static int tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_FAIL;

/* Populates a synthetic Tableau query response buffer
 * Returns 1 if successful or -1 on error
 */
static int tableau_test_tools_info_handle_build_response(
            uint8_t *response,
            size_t response_size,
            int mode )
{
	tableau_header_t *header               = NULL;
	tableau_page_t *page                   = NULL;
	tableau_page_data_hpa_dco_t *page_data = NULL;
	size_t total_size                      = 0;

	total_size = sizeof( tableau_header_t )
	           + sizeof( tableau_page_t )
	           + sizeof( tableau_page_data_hpa_dco_t );

	if( ( response == NULL )
	 || ( response_size < total_size ) )
	{
		return( -1 );
	}
	if( memory_set(
	     response,
	     0,
	     response_size ) == NULL )
	{
		return( -1 );
	}
	header = (tableau_header_t *) response;

	if( mode == TABLEAU_TEST_IO_MODE_BAD_HEADER )
	{
		header->response_size  = (uint8_t) sizeof( tableau_header_t );
		header->signature[ 0 ] = 0xff;
		header->signature[ 1 ] = 0xff;

		return( 1 );
	}
	header->signature[ 0 ]    = 0x0e;
	header->signature[ 1 ]    = 0xcc;
	header->firmware_stepping = 12;
	header->channel_data      = ( 1 << 4 ) | TABLEAU_HEADER_CHANNEL_TYPE_SATA;
	header->flags             = TABLEAU_HEADER_FLAG_WRITE_BLOCKED_REPORTING;

	if( mode == TABLEAU_TEST_IO_MODE_EMPTY_RESPONSE )
	{
		header->response_size = (uint8_t) sizeof( tableau_header_t );

		return( 1 );
	}
	header->response_size = (uint8_t) total_size;

	header->bridge_serial_number[ 0 ] = 0x01;
	header->bridge_serial_number[ 1 ] = 0x23;
	header->bridge_serial_number[ 2 ] = 0x45;
	header->bridge_serial_number[ 3 ] = 0x67;
	header->bridge_serial_number[ 4 ] = 0x89;
	header->bridge_serial_number[ 5 ] = 0xab;
	header->bridge_serial_number[ 6 ] = 0xcd;
	header->bridge_serial_number[ 7 ] = 0xef;

	if( memory_copy(
	     header->bridge_vendor,
	     "Tableau ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->bridge_model,
	     " T35es  ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->bridge_firmware_date,
	     "Jan 01 2020 ",
	     12 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->bridge_firmware_time,
	     " 12:34:56   ",
	     12 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->drive_vendor,
	     "  WDC   ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->drive_model,
	     " WD5000AAKS                 ",
	     28 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->drive_serial_number,
	     " WD-WCAS81234567    ",
	     20 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     header->drive_revision_number,
	     " 01.03B ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	page = (tableau_page_t *) &( response[ sizeof( tableau_header_t ) ] );

	page->identifier = TABLEAU_PAGE_IDENTIFIER_HPA_DCO;

	if( mode == TABLEAU_TEST_IO_MODE_BAD_PAGE )
	{
		page->size = 4;

		return( 1 );
	}
	page->size = (uint8_t) ( sizeof( tableau_page_t ) + sizeof( tableau_page_data_hpa_dco_t ) );

	page_data = (tableau_page_data_hpa_dco_t *) &( response[ sizeof( tableau_header_t ) + sizeof( tableau_page_t ) ] );

	page_data->flags = TABLEAU_PAGE_DATA_HPA_DCO_FLAG_HPA_SUPPORT
	                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_DCO_SUPPORT
	                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_SECURITY_SUPPORT;

	page_data->drive_number_of_sectors[ 2 ] = 0x10;
	page_data->hpa_number_of_sectors[ 2 ]   = 0x20;
	page_data->dco_number_of_sectors[ 2 ]   = 0x30;
	page_data->dco_challenge_key[ 0 ]       = 0xde;
	page_data->dco_challenge_key[ 1 ]       = 0xad;
	page_data->dco_challenge_key[ 2 ]       = 0xbe;
	page_data->dco_challenge_key[ 3 ]       = 0xef;

	return( 1 );
}

/* Mock libtableau_io_send_command for exercising info_handle_device_fprint
 * Returns 1 if successful or -1 on error
 */
int libtableau_io_send_command(
     int file_descriptor,
     uint8_t *command,
     size_t size_command,
     uint8_t *response,
     size_t size_response,
     uint8_t *sense,
     size_t size_sense,
     libcerror_error_t **error )
{
	static char *function = "libtableau_io_send_command";

	if( ( file_descriptor < 0 )
	 || ( command == NULL )
	 || ( size_command == 0 )
	 || ( response == NULL )
	 || ( sense == NULL )
	 || ( size_sense == 0 )
	 || ( tableau_test_tools_info_handle_io_mode == TABLEAU_TEST_IO_MODE_FAIL ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: mock IO failure.",
		 function );

		return( -1 );
	}
	if( ( size_command == 6 )
	 && ( command[ 2 ] == TABLEAU_QUERY_SUBCOMMAND_QUERY ) )
	{
		if( tableau_test_tools_info_handle_build_response(
		     response,
		     size_response,
		     tableau_test_tools_info_handle_io_mode ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GENERIC,
			 "%s: unable to build mock response.",
			 function );

			return( -1 );
		}
	}
	return( 1 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && !defined( _WIN32 ) && ( defined( HAVE_GNU_LD_WRAP ) || defined( HAVE_SHARED_LIBRARY_FUNCTION_HOOK ) ) */

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		tableau_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( tableau_test_malloc_attempts_before_fail != -1 )
		{
			tableau_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		tableau_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( tableau_test_memset_attempts_before_fail != -1 )
		{
			tableau_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_info_handle_free(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	result = info_handle_free(
	          &info_handle,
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
	result = info_handle_free(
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

	/* Test freeing an info handle whose input handle fails to close
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libtableau_internal_handle_t *) info_handle->input_handle )->file_descriptor = 9999;

	result = info_handle_free(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "info_handle->abort",
	 info_handle->abort,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input and info_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_info_handle_open_input(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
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

	result = info_handle_close_input(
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

	/* Test opening and closing a non-existent device
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent/tableau_device" ),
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

	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_device_fprint function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_tools_info_handle_device_fprint(
     void )
{
#if defined( TABLEAU_TEST_TOOLS_INFO_HANDLE_MOCK_IO )
	char buffer[ 2048 ];

	libtableau_internal_handle_t *internal_handle = NULL;
	libtableau_security_values_t *security_values = NULL;
	FILE *notify_stream                           = NULL;
	char *search_result                           = NULL;
	size_t read_count                             = 0;
#endif
	info_handle_t *info_handle                    = NULL;
	libcerror_error_t *error                      = NULL;
	int result                                    = 0;

	/* Test error cases
	 */
	result = info_handle_device_fprint(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unopened handle (query fails)
	 */
	result = info_handle_device_fprint(
	          info_handle,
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

#if defined( TABLEAU_TEST_TOOLS_INFO_HANDLE_MOCK_IO )

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "tableau_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	internal_handle = (libtableau_internal_handle_t *) info_handle->input_handle;
	internal_handle->file_descriptor = 9999;

	/* Test full synthetic Tableau query response
	 */
	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_FULL_RESPONSE;

	result = info_handle_device_fprint(
	          info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libtableau_handle_remove_dco success path via mock IO
	 */
	result = libtableau_handle_remove_dco(
	          info_handle->input_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test empty response with NULL security values (covers result == 0 paths)
	 */
	security_values                  = internal_handle->security_values;
	internal_handle->security_values = NULL;

	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_EMPTY_RESPONSE;

	result = info_handle_device_fprint(
	          info_handle,
	          &error );

	internal_handle->security_values = security_values;
	security_values                  = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test bad header response (covers libtableau_handle_query header parse error)
	 */
	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_BAD_HEADER;

	result = info_handle_device_fprint(
	          info_handle,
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

	/* Test bad page response (covers libtableau_handle_query page parse error)
	 */
	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_BAD_PAGE;

	result = info_handle_device_fprint(
	          info_handle,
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

	/* Restore file_descriptor so info_handle_free does not attempt to close 9999
	 */
	internal_handle->file_descriptor       = -1;
	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_FAIL;

	result = file_stream_close(
	          notify_stream );

	notify_stream              = NULL;
	info_handle->notify_stream = stdout;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "tableau_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_READ );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	read_count = file_stream_read(
	              notify_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	TABLEAU_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Tableau",
	                 7 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "WD5000AAKS",
	                 10 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( TABLEAU_TEST_TOOLS_INFO_HANDLE_MOCK_IO ) */

	result = info_handle_free(
	          &info_handle,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
#if defined( TABLEAU_TEST_TOOLS_INFO_HANDLE_MOCK_IO )
	if( ( info_handle != NULL )
	 && ( info_handle->input_handle != NULL ) )
	{
		if( security_values != NULL )
		{
			( (libtableau_internal_handle_t *) info_handle->input_handle )->security_values = security_values;
		}
		( (libtableau_internal_handle_t *) info_handle->input_handle )->file_descriptor = -1;
	}
	tableau_test_tools_info_handle_io_mode = TABLEAU_TEST_IO_MODE_FAIL;
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
#endif
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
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
	 "info_handle_initialize",
	 tableau_test_tools_info_handle_initialize );

	TABLEAU_TEST_RUN(
	 "info_handle_free",
	 tableau_test_tools_info_handle_free );

	TABLEAU_TEST_RUN(
	 "info_handle_signal_abort",
	 tableau_test_tools_info_handle_signal_abort );

	TABLEAU_TEST_RUN(
	 "info_handle_open_input",
	 tableau_test_tools_info_handle_open_input );

	TABLEAU_TEST_RUN(
	 "info_handle_device_fprint",
	 tableau_test_tools_info_handle_device_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
