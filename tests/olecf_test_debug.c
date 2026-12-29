/*
 * Library debug functions test program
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

#include "olecf_test_functions.h"
#include "olecf_test_libbfio.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_debug.h"
#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_libfdatetime.h"
#include "../libolecf/libolecf_libfguid.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libolecf_debug_print_item_type function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_debug_print_item_type(
     void )
{
	const char *string = NULL;

	/* Test regular cases
	 */
	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_EMPTY );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_STORAGE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_STREAM );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_LOCK_BYTES );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_PROPERTY );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          LIBOLECF_ITEM_TYPE_ROOT_STORAGE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libolecf_debug_print_item_type(
	          0xff );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libolecf_debug_print_filetime_value function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_debug_print_filetime_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd0, 0x01 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libolecf_debug_print_filetime_value(
	          "olecf_test_debug_print_filetime_value",
	          "filetime",
	          byte_stream,
	          8,
	          LIBOLECF_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_debug_print_filetime_value(
	          "olecf_test_debug_print_filetime_value",
	          "filetime",
	          NULL,
	          8,
	          LIBOLECF_ENDIAN_LITTLE,
	          LIBFDATETIME_STRING_FORMAT_TYPE_CTIME | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME_NANO_SECONDS,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libolecf_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libolecf_debug_print_guid_value(
	          "olecf_test_debug_print_guid_value",
	          "guid",
	          byte_stream,
	          16,
	          LIBOLECF_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_debug_print_guid_value(
	          "olecf_test_debug_print_guid_value",
	          "guid",
	          NULL,
	          16,
	          LIBOLECF_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libolecf_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_debug_print_utf16_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 'T', 0, 'e', 0, 's', 0, 't', 0 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libolecf_debug_print_utf16_string_value(
	          "olecf_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_debug_print_utf16_string_value(
	          "olecf_test_debug_print_utf16_string_value",
	          "name",
	          NULL,
	          0,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libolecf_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ]               = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = olecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	/* Test regular case
	 */
	result = libolecf_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_debug_print_read_offsets(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = olecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc OLECF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] OLECF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc OLECF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] OLECF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	OLECF_TEST_UNREFERENCED_PARAMETER( argc )
	OLECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	OLECF_TEST_RUN(
	 "libolecf_debug_print_item_type",
	 olecf_test_debug_print_item_type );

	OLECF_TEST_RUN(
	 "libolecf_debug_print_filetime_value",
	 olecf_test_debug_print_filetime_value );

	OLECF_TEST_RUN(
	 "libolecf_debug_print_guid_value",
	 olecf_test_debug_print_guid_value );

	OLECF_TEST_RUN(
	 "libolecf_debug_print_utf16_string_value",
	 olecf_test_debug_print_utf16_string_value );

	OLECF_TEST_RUN(
	 "libolecf_debug_print_read_offsets",
	 olecf_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */
}
