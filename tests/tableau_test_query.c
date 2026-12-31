/*
 * Library query functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "tableau_test_libcerror.h"
#include "tableau_test_libtableau.h"
#include "tableau_test_macros.h"
#include "tableau_test_memory.h"
#include "tableau_test_unused.h"

#include "../libtableau/libtableau_definitions.h"
#include "../libtableau/libtableau_query.h"
#include "../libtableau/libtableau_security_values.h"
#include "../libtableau/libtableau_values.h"
#include "../libtableau/libtableau_values_table.h"

#include "../libtableau/tableau_header.h"
#include "../libtableau/tableau_page.h"

#if defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT )

/* Helper to verify a string value in a values table
 * Returns 1 if successful or 0 if not
 */
int tableau_test_query_check_value(
     libtableau_values_table_t *values_table,
     const char *identifier,
     const char *expected_value )
{
	char value_string[ 64 ];

	libcerror_error_t *error = NULL;
	size_t expected_length   = 0;
	size_t identifier_length = 0;
	int result               = 0;

	identifier_length = narrow_string_length(
	                     identifier );

	expected_length = narrow_string_length(
	                   expected_value );

	result = libtableau_values_table_get_value_by_identifier(
	          values_table,
	          identifier,
	          identifier_length,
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
	          expected_value,
	          expected_length + 1 );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libtableau_query_parse_tableau_header function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_query_parse_tableau_header(
     void )
{
	uint8_t header_data[ sizeof( tableau_header_t ) ];
	uint8_t serial_bytes[ 8 ];

	libcerror_error_t *error                = NULL;
	libtableau_values_table_t *values_table = NULL;
	tableau_header_t *tableau_header        = NULL;
	void *memcpy_result                     = NULL;
	void *memset_result                     = NULL;
	int result                              = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 20;
	int test_number                         = 0;
#endif

	serial_bytes[ 0 ] = 0x01;
	serial_bytes[ 1 ] = 0x23;
	serial_bytes[ 2 ] = 0x45;
	serial_bytes[ 3 ] = 0x67;
	serial_bytes[ 4 ] = 0x89;
	serial_bytes[ 5 ] = 0xab;
	serial_bytes[ 6 ] = 0xcd;
	serial_bytes[ 7 ] = 0xef;

	/* Initialize test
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

	memset_result = memory_set(
	                 header_data,
	                 0,
	                 sizeof( tableau_header_t ) );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
	tableau_header = (tableau_header_t *) header_data;

	tableau_header->response_size     = (uint8_t) sizeof( tableau_header_t );
	tableau_header->signature[ 0 ]    = 0x0e;
	tableau_header->signature[ 1 ]    = 0xcc;
	tableau_header->firmware_stepping = 123;
	tableau_header->channel_data      = ( 12 << 4 ) | TABLEAU_HEADER_CHANNEL_TYPE_PATA;
	tableau_header->flags             = TABLEAU_HEADER_FLAG_DEBUG_FIRMWARE
	                                  | TABLEAU_HEADER_FLAG_WRITE_PERMITTED
	                                  | TABLEAU_HEADER_FLAG_WRITE_BLOCKED_REPORTING
	                                  | TABLEAU_HEADER_FLAG_WRITE_ERROR_REPORTING;

	memcpy_result = memory_copy(
	                 tableau_header->bridge_serial_number,
	                 serial_bytes,
	                 8 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->bridge_vendor,
	                 "Tableau ",
	                 8 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->bridge_model,
	                 " T35es  ",
	                 8 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->bridge_firmware_date,
	                 "Jan 01 2020 ",
	                 12 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->bridge_firmware_time,
	                 " 12:34:56   ",
	                 12 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->drive_vendor,
	                 "  WDC   ",
	                 8 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->drive_model,
	                 " WD5000AAKS                 ",
	                 28 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->drive_serial_number,
	                 " WD-WCAS81234567    ",
	                 20 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	memcpy_result = memory_copy(
	                 tableau_header->drive_revision_number,
	                 " 01.03B ",
	                 8 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* Test regular case: 3-digit stepping, 2-digit channel index, PATA, all flags set
	 */
	result = libtableau_query_parse_tableau_header(
	          tableau_header,
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_firmware_stepping",
	          "123" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_firmware_stepping",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_index",
	          "12" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_index",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_type",
	          "PATA" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_type",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_debug_firmware",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_debug_firmware",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_mode_read_only",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_mode_read_only",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_report_read_only",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_report_read_only",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_report_write_error",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_report_write_error",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_serial_number",
	          "0123456789abcdef" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_serial_number",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_vendor",
	          "Tableau" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_vendor",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_model",
	          "T35es" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_model",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_firmware_date",
	          "Jan 01 2020" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_firmware_date",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_firmware_time",
	          "12:34:56" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_firmware_time",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_vendor",
	          "WDC" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_vendor",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_model",
	          "WD5000AAKS" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_model",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_serial_number",
	          "WD-WCAS81234567" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_serial_number",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_revision_number",
	          "01.03B" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_revision_number",
	 result,
	 1 );

	/* Test SATA, single-digit stepping/index, flags cleared
	 */
	tableau_header->firmware_stepping = 5;
	tableau_header->channel_data      = ( 2 << 4 ) | TABLEAU_HEADER_CHANNEL_TYPE_SATA;
	tableau_header->flags             = 0x00;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_firmware_stepping",
	          "5" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_firmware_stepping",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_index",
	          "2" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_index",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_type",
	          "SATA" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_type",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_debug_firmware",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_debug_firmware",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_mode_read_only",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_mode_read_only",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_report_read_only",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_report_read_only",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_report_write_error",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_report_write_error",
	 result,
	 1 );

	/* Test SCSI, USB, and unknown channel types
	 */
	tableau_header->firmware_stepping = 42;
	tableau_header->channel_data      = TABLEAU_HEADER_CHANNEL_TYPE_SCSI;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_firmware_stepping",
	          "42" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_firmware_stepping",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_type",
	          "SCSI" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_type",
	 result,
	 1 );

	tableau_header->channel_data = TABLEAU_HEADER_CHANNEL_TYPE_USB;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_type",
	          "USB" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_type",
	 result,
	 1 );

	tableau_header->channel_data = 0x0f;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
	          values_table,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "bridge_channel_type",
	          "Unknown" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "bridge_channel_type",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libtableau_query_parse_tableau_header(
	          NULL,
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

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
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

	/* Test invalid response size
	 */
	tableau_header->response_size = 4;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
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

	tableau_header->response_size = (uint8_t) sizeof( tableau_header_t );

	/* Test invalid signature bytes
	 */
	tableau_header->signature[ 0 ] = 0xff;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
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

	tableau_header->signature[ 0 ] = 0x0e;
	tableau_header->signature[ 1 ] = 0xff;

	result = libtableau_query_parse_tableau_header(
	          tableau_header,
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

	tableau_header->signature[ 1 ] = 0xcc;

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_query_parse_tableau_header with malloc failing
		 */
		tableau_test_malloc_attempts_before_fail = test_number;

		result = libtableau_query_parse_tableau_header(
		          tableau_header,
		          values_table,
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
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < 24;
	     test_number++ )
	{
		/* Test libtableau_query_parse_tableau_header with memcpy failing
		 */
		tableau_test_memcpy_attempts_before_fail = test_number;

		result = libtableau_query_parse_tableau_header(
		          tableau_header,
		          values_table,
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

/* Tests the libtableau_query_parse_tableau_page function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_query_parse_tableau_page(
     void )
{
	uint8_t page_data[ sizeof( tableau_page_data_hpa_dco_t ) ];
	uint8_t page_header_data[ sizeof( tableau_page_t ) ];

	libcerror_error_t *error                      = NULL;
	libtableau_security_values_t *security_values = NULL;
	libtableau_values_table_t *values_table       = NULL;
	tableau_page_t *tableau_page                  = NULL;
	void *memset_result                           = NULL;
	int result                                    = 0;

	/* Initialize test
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

	result = libtableau_security_values_initialize(
	          &security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "security_values",
	 security_values );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 page_header_data,
	                 0,
	                 sizeof( tableau_page_t ) );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
	memset_result = memory_set(
	                 page_data,
	                 0,
	                 sizeof( tableau_page_data_hpa_dco_t ) );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	tableau_page = (tableau_page_t *) page_header_data;

	tableau_page->identifier = TABLEAU_PAGE_IDENTIFIER_HPA_DCO;
	tableau_page->size       = (uint8_t) ( sizeof( tableau_page_t ) + sizeof( tableau_page_data_hpa_dco_t ) );

	/* Test regular cases
	 */
	result = libtableau_query_parse_tableau_page(
	          tableau_page,
	          page_data,
	          values_table,
	          security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported page identifier
	 */
	tableau_page->identifier = 0x7f;

	result = libtableau_query_parse_tableau_page(
	          tableau_page,
	          page_data,
	          values_table,
	          security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	tableau_page->identifier = TABLEAU_PAGE_IDENTIFIER_HPA_DCO;

	/* Test error cases
	 */
	result = libtableau_query_parse_tableau_page(
	          NULL,
	          page_data,
	          values_table,
	          security_values,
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

	result = libtableau_query_parse_tableau_page(
	          tableau_page,
	          NULL,
	          values_table,
	          security_values,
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

	/* Test invalid HPA/DCO page size
	 */
	tableau_page->size = 4;

	result = libtableau_query_parse_tableau_page(
	          tableau_page,
	          page_data,
	          values_table,
	          security_values,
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

	tableau_page->size = (uint8_t) ( sizeof( tableau_page_t ) + sizeof( tableau_page_data_hpa_dco_t ) );

	/* Test HPA/DCO page data parse failure
	 */
	result = libtableau_query_parse_tableau_page(
	          tableau_page,
	          page_data,
	          NULL,
	          security_values,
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
	result = libtableau_security_values_free(
	          &security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "security_values",
	 security_values );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( security_values != NULL )
	{
		libtableau_security_values_free(
		 &security_values,
		 NULL );
	}
	if( values_table != NULL )
	{
		libtableau_values_table_free(
		 &values_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libtableau_query_parse_tableau_page_data_hpa_dco function
 * Returns 1 if successful or 0 if not
 */
int tableau_test_query_parse_tableau_page_data_hpa_dco(
     void )
{
	uint8_t hpa_dco_data[ sizeof( tableau_page_data_hpa_dco_t ) ];

	libcerror_error_t *error                               = NULL;
	libtableau_security_values_t *security_values          = NULL;
	libtableau_values_table_t *values_table                = NULL;
	tableau_page_data_hpa_dco_t *tableau_page_data_hpa_dco = NULL;
	void *memset_result                                    = NULL;
	int result                                             = 0;

#if defined( HAVE_TABLEAU_TEST_MEMORY )
	int number_of_malloc_fail_tests                        = 8;
	int test_number                                        = 0;
#endif

	/* Initialize test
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

	result = libtableau_security_values_initialize(
	          &security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "security_values",
	 security_values );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memset_result = memory_set(
	                 hpa_dco_data,
	                 0,
	                 sizeof( tableau_page_data_hpa_dco_t ) );

	TABLEAU_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	tableau_page_data_hpa_dco = (tableau_page_data_hpa_dco_t *) hpa_dco_data;

	/* Test regular case: all flags cleared
	 */
	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          tableau_page_data_hpa_dco,
	          values_table,
	          security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_hpa_support",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_hpa_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_hpa_in_use",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_hpa_in_use",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_dco_support",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_dco_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_dco_in_use",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_dco_in_use",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_security_support",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_security_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_security_in_use",
	          "false" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_security_in_use",
	 result,
	 1 );

	/* Test regular case: all flags set, sector counts, challenge key
	 */
	tableau_page_data_hpa_dco->flags = TABLEAU_PAGE_DATA_HPA_DCO_FLAG_HPA_SUPPORT
	                                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_HPA_IN_USE
	                                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_DCO_SUPPORT
	                                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_DCO_IN_USE
	                                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_SECURITY_SUPPORT
	                                 | TABLEAU_PAGE_DATA_HPA_DCO_FLAG_SECURITY_IN_USE;

	tableau_page_data_hpa_dco->drive_number_of_sectors[ 0 ] = 0x00;
	tableau_page_data_hpa_dco->drive_number_of_sectors[ 1 ] = 0x01;
	tableau_page_data_hpa_dco->drive_number_of_sectors[ 2 ] = 0x02;
	tableau_page_data_hpa_dco->drive_number_of_sectors[ 3 ] = 0x03;

	tableau_page_data_hpa_dco->hpa_number_of_sectors[ 0 ] = 0x00;
	tableau_page_data_hpa_dco->hpa_number_of_sectors[ 1 ] = 0x02;
	tableau_page_data_hpa_dco->hpa_number_of_sectors[ 2 ] = 0x03;
	tableau_page_data_hpa_dco->hpa_number_of_sectors[ 3 ] = 0x04;

	tableau_page_data_hpa_dco->dco_number_of_sectors[ 0 ] = 0x00;
	tableau_page_data_hpa_dco->dco_number_of_sectors[ 1 ] = 0x03;
	tableau_page_data_hpa_dco->dco_number_of_sectors[ 2 ] = 0x04;
	tableau_page_data_hpa_dco->dco_number_of_sectors[ 3 ] = 0x05;

	tableau_page_data_hpa_dco->dco_challenge_key[ 0 ] = 0xde;
	tableau_page_data_hpa_dco->dco_challenge_key[ 1 ] = 0xad;
	tableau_page_data_hpa_dco->dco_challenge_key[ 2 ] = 0xbe;
	tableau_page_data_hpa_dco->dco_challenge_key[ 3 ] = 0xef;

	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          tableau_page_data_hpa_dco,
	          values_table,
	          security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->hpa_support",
	 security_values->hpa_support,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->hpa_in_use",
	 security_values->hpa_in_use,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->dco_support",
	 security_values->dco_support,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->dco_in_use",
	 security_values->dco_in_use,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->security_support",
	 security_values->security_support,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->security_in_use",
	 security_values->security_in_use,
	 1 );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "security_values->drive_number_of_sectors",
	 security_values->drive_number_of_sectors,
	 (uint32_t) 0x00010203UL );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "security_values->hpa_number_of_sectors",
	 security_values->hpa_number_of_sectors,
	 (uint32_t) 0x00020304UL );

	TABLEAU_TEST_ASSERT_EQUAL_UINT32(
	 "security_values->dco_number_of_sectors",
	 security_values->dco_number_of_sectors,
	 (uint32_t) 0x00030405UL );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->dco_challenge_key[ 0 ]",
	 security_values->dco_challenge_key[ 0 ],
	 0xde );

	TABLEAU_TEST_ASSERT_EQUAL_UINT8(
	 "security_values->dco_challenge_key[ 3 ]",
	 security_values->dco_challenge_key[ 3 ],
	 0xef );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_hpa_support",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_hpa_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_hpa_in_use",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_hpa_in_use",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_dco_support",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_dco_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_dco_in_use",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_dco_in_use",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_security_support",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_security_support",
	 result,
	 1 );

	result = tableau_test_query_check_value(
	          values_table,
	          "drive_security_in_use",
	          "true" );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "drive_security_in_use",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          NULL,
	          values_table,
	          security_values,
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

	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          tableau_page_data_hpa_dco,
	          NULL,
	          security_values,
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

	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          tableau_page_data_hpa_dco,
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

#if defined( HAVE_TABLEAU_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libtableau_query_parse_tableau_page_data_hpa_dco with malloc failing
		 */
		tableau_test_malloc_attempts_before_fail = test_number;

		result = libtableau_query_parse_tableau_page_data_hpa_dco(
		          tableau_page_data_hpa_dco,
		          values_table,
		          security_values,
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
	}
#endif /* defined( HAVE_TABLEAU_TEST_MEMORY ) */

#if defined( HAVE_TABLEAU_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libtableau_query_parse_tableau_page_data_hpa_dco with memcpy failing
	 */
	tableau_test_memcpy_attempts_before_fail = 0;

	result = libtableau_query_parse_tableau_page_data_hpa_dco(
	          tableau_page_data_hpa_dco,
	          values_table,
	          security_values,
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

	/* Clean up
	 */
	result = libtableau_security_values_free(
	          &security_values,
	          &error );

	TABLEAU_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	TABLEAU_TEST_ASSERT_IS_NULL(
	 "security_values",
	 security_values );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( security_values != NULL )
	{
		libtableau_security_values_free(
		 &security_values,
		 NULL );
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
	 "libtableau_query_parse_tableau_header",
	 tableau_test_query_parse_tableau_header );

	TABLEAU_TEST_RUN(
	 "libtableau_query_parse_tableau_page",
	 tableau_test_query_parse_tableau_page );

	TABLEAU_TEST_RUN(
	 "libtableau_query_parse_tableau_page_data_hpa_dco",
	 tableau_test_query_parse_tableau_page_data_hpa_dco );

#endif /* defined( __GNUC__ ) && !defined( LIBTABLEAU_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
