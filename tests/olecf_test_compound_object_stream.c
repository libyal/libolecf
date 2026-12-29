/*
 * Library compound object stream functions test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_functions.h"
#include "olecf_test_libbfio.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_compound_object_stream.h"
#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_item.h"

/* Tests reading a synthetic compound object stream with the specified parameters
 * Returns 1 if successful or 0 if not
 */
static int olecf_test_compound_object_stream_read_variant(
            uint8_t byte_order,
            uint32_t clipboard_size_value,
            int expected_result )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	libolecf_item_t *compobj_item    = NULL;
	uint8_t *compobj_data            = NULL;
	uint8_t *file_data               = NULL;
	void *memcpy_result              = NULL;
	size_t compobj_size              = 0;
	size_t file_size                 = 0;
	int result                       = 0;

	file_data = olecf_test_data_generate_file(
	             &file_size,
	             byte_order );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	compobj_data = olecf_test_data_generate_compound_object_stream(
	                &compobj_size,
	                byte_order,
	                clipboard_size_value );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "compobj_data",
	 compobj_data );

	memcpy_result = memory_copy(
	                 &( file_data[ 512 + ( 10 * 512 ) ] ),
	                 compobj_data,
	                 compobj_size );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memory_free(
	 compobj_data );

	compobj_data = NULL;

	result = olecf_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\\001CompObj",
	          9,
	          &compobj_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "compobj_item",
	 compobj_item );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_compound_object_stream_read(
	          compobj_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	if( expected_result == 1 )
	{
		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = libolecf_item_free(
	          &compobj_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_close(
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compobj_item != NULL )
	{
		libolecf_item_free(
		 &compobj_item,
		 NULL );
	}
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( compobj_data != NULL )
	{
		memory_free(
		 compobj_data );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests the libolecf_compound_object_stream_read function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_compound_object_stream_read(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	libolecf_item_t *compobj_item    = NULL;
	libolecf_item_t *empty_item      = NULL;
	uint8_t *file_data               = NULL;
	size_t file_size                 = 0;
	int result                       = 0;

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )
	libolecf_directory_entry_t *saved_entry = NULL;
	libolecf_internal_file_t *saved_file    = NULL;
	libolecf_internal_item_t *internal_item = NULL;
	libolecf_io_handle_t *saved_io_handle   = NULL;
#endif

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 6;
	int test_number                         = 0;
#endif

	/* Test regular cases (little-endian and big-endian, different clipboard sizes)
	 */
	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_LITTLE,
	          8,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_LITTLE,
	          0xffffffeUL,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_LITTLE,
	          0xfffffffUL,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_LITTLE,
	          0,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_BIG,
	          8,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unsupported clipboard data size (> 0x190)
	 */
	result = olecf_test_compound_object_stream_read_variant(
	          LIBOLECF_ENDIAN_LITTLE,
	          0x200,
	          -1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libolecf_compound_object_stream_read(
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

	file_data = olecf_test_data_generate_file(
	             &file_size,
	             LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = olecf_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading from an empty stream (truncated header)
	 */
	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\SubStorage\\EmptyStream",
	          23,
	          &empty_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_compound_object_stream_read(
	          empty_item,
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

	result = libolecf_item_free(
	          &empty_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with user_type_string_size == 0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 512 + ( 10 * 512 ) + 28 ] ),
	 0 );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\\001CompObj",
	          9,
	          &compobj_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_compound_object_stream_read(
	          compobj_item,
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

	/* Restore valid user_type_string_size (13)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 512 + ( 10 * 512 ) + 28 ] ),
	 13 );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )
	internal_item   = (libolecf_internal_item_t *) compobj_item;
	saved_entry     = internal_item->directory_entry;
	saved_file      = internal_item->file;
	saved_io_handle = internal_item->io_handle;

	/* Test missing directory_entry, file, io_handle
	 */
	internal_item->directory_entry = NULL;

	result = libolecf_compound_object_stream_read(
	          compobj_item,
	          &error );

	internal_item->directory_entry = saved_entry;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_item->file = NULL;

	result = libolecf_compound_object_stream_read(
	          compobj_item,
	          &error );

	internal_item->file = saved_file;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_item->io_handle = NULL;

	result = libolecf_compound_object_stream_read(
	          compobj_item,
	          &error );

	internal_item->io_handle = saved_io_handle;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

#if defined( HAVE_OLECF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libolecf_stream_seek_offset(
		          compobj_item,
		          0,
		          SEEK_SET,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT64(
		 "result",
		 (int64_t) result,
		 (int64_t) 0 );

		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_compound_object_stream_read(
		          compobj_item,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	result = libolecf_item_free(
	          &compobj_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_close(
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_item != NULL )
	{
		libolecf_item_free(
		 &empty_item,
		 NULL );
	}
	if( compobj_item != NULL )
	{
		libolecf_item_free(
		 &compobj_item,
		 NULL );
	}
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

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

	OLECF_TEST_RUN(
	 "libolecf_compound_object_stream_read",
	 olecf_test_compound_object_stream_read );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
