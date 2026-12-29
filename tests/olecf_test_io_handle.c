/*
 * Library io_handle type test program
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
#include "olecf_test_libcdata.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_allocation_table.h"
#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_directory_entry.h"
#include "../libolecf/libolecf_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libolecf_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_io_handle_initialize(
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

	io_handle = (libolecf_io_handle_t *) 0x12345678UL;

	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libolecf_io_handle_initialize with malloc failing
		 */
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libolecf_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libolecf_io_handle_initialize with memset failing
		 */
		olecf_test_memset_attempts_before_fail = test_number;

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libolecf_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_io_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_clear(
     void )
{
	libcerror_error_t *error        = NULL;
	libolecf_io_handle_t *io_handle = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libolecf_io_handle_clear(
	          io_handle,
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
	result = libolecf_io_handle_clear(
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

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test libolecf_io_handle_clear with memset failing
	 */
	olecf_test_memset_attempts_before_fail = 0;

	result = libolecf_io_handle_clear(
	          io_handle,
	          &error );

	if( olecf_test_memset_attempts_before_fail != -1 )
	{
		olecf_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_read_stream function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_stream(
     void )
{
	uint8_t data[ 8192 ];
	uint8_t buffer[ 1024 ];

	libcerror_error_t *error                    = NULL;
	libbfio_handle_t *file_io_handle            = NULL;
	libolecf_allocation_table_t *sat            = NULL;
	libolecf_allocation_table_t *ssat           = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	libolecf_io_handle_t *io_handle             = NULL;
	void *memset_result                         = NULL;
	off64_t data_offset                         = 0;
	off64_t offset                              = 0;
	ssize_t read_count                          = 0;
	int result                                  = 0;

	/* Create the test data: data[ i ] = i modulo 256
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	for( data_offset = 0;
	     data_offset < (off64_t) sizeof( data );
	     data_offset++ )
	{
		data[ data_offset ] = (uint8_t) data_offset;
	}

	/* Create the IO handle, the SAT and the file IO handle
	 */
	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->sector_size       = 512;
	io_handle->short_sector_size = 64;
	io_handle->sector_stream_minimum_data_size = 4096;
	io_handle->short_sector_stream_start_sector_identifier = 0;

	result = libolecf_allocation_table_initialize(
	          &sat,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sat",
	 sat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	sat->sector_identifiers[ 0 ] = 1;
	sat->sector_identifiers[ 1 ] = 2;
	sat->sector_identifiers[ 2 ] = 3;
	sat->sector_identifiers[ 3 ] = 4;
	sat->sector_identifiers[ 4 ] = 5;
	sat->sector_identifiers[ 5 ] = 6;
	sat->sector_identifiers[ 6 ] = 7;
	sat->sector_identifiers[ 7 ] = LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_initialize(
	          &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	directory_entry->sector_identifier = 0;
	directory_entry->size              = 8192;

	/* Test reading the stream data at increasing offsets, which walks
	 * and caches the sector chain
	 */
	for( data_offset = 0;
	     data_offset < 4096;
	     data_offset += 8 )
	{
		offset = data_offset;

		read_count = libolecf_io_handle_read_stream(
		              io_handle,
		              file_io_handle,
		              sat,
		              NULL,
		              directory_entry,
		              &offset,
		              buffer,
		              8,
		              &error );

		OLECF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "buffer",
		 memory_compare( buffer, &( data[ data_offset + 512 ] ), 8 ),
		 0 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* The read_stream function updates the offset
		 */
		OLECF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 data_offset + 8 );
	}
	offset = 0;

	/* Test reading the stream data at a decreasing offset
	 */
	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              NULL,
	              directory_entry,
	              &offset,
	              buffer,
	              8,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), 8 ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading multiple sectors at once
	 */
	offset = 0;

	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              NULL,
	              directory_entry,
	              &offset,
	              buffer,
	              sizeof( buffer ),
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), sizeof( buffer ) ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_io_handle_read_stream(
	          NULL,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          NULL,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          NULL,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          NULL,
	          buffer,
	          8,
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

	offset = -1;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	offset = 0;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          NULL,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          SIZE_MAX,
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

	/* Test reading at an offset beyond the number of sector identifiers
	 * in the SAT
	 */
	offset = 4096;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	offset = 0;

	/* Test error cases for a short-sector stream
	 */
	directory_entry->size = 64;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_allocation_table_initialize(
	          &ssat,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "ssat",
	 ssat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading the short-sector stream data
	 */
	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              ssat,
	              directory_entry,
	              &offset,
	              buffer,
	              64,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), 64 ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libolecf_allocation_table_free(
	          &ssat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "ssat",
	 ssat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_allocation_table_free(
	          &sat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sat",
	 sat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_free(
	          &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( ssat != NULL )
	{
		libolecf_allocation_table_free(
		 &ssat,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_read_msat, read_sat, read_ssat, and read_directory_entries functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_tables(
     void )
{
	uint8_t msat_buffer[ 2048 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcdata_list_t *directory_list   = NULL;
	libcerror_error_t *error          = NULL;
	libolecf_allocation_table_t *msat = NULL;
	libolecf_allocation_table_t *sat  = NULL;
	libolecf_allocation_table_t *ssat = NULL;
	libolecf_io_handle_t *io_handle   = NULL;
	uint8_t *file_data                = NULL;
	void *memset_result               = NULL;
	size_t file_size                  = 0;
	uint8_t byte_order                = 0;
	int byte_order_index              = 0;
	int result                        = 0;

	/* Test MSAT reading with an extra MSAT sector (both LE and BE)
	 */
	for( byte_order_index = 0;
	     byte_order_index < 2;
	     byte_order_index++ )
	{
		byte_order = ( byte_order_index == 0 ) ? LIBOLECF_ENDIAN_LITTLE : LIBOLECF_ENDIAN_BIG;

		memset_result = memory_set(
		                 msat_buffer,
		                 0xff,
		                 sizeof( msat_buffer ) );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		/* Sector 0 (offset 512): MSAT sector with 1 SAT entry (sector 1) and next = END_OF_CHAIN
		 */
		if( byte_order == LIBOLECF_ENDIAN_LITTLE )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( msat_buffer[ 512 ] ),
			 1 );
			byte_stream_copy_from_uint32_little_endian(
			 &( msat_buffer[ 512 + ( 127 * 4 ) ] ),
			 LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN );
		}
		else
		{
			byte_stream_copy_from_uint32_big_endian(
			 &( msat_buffer[ 512 ] ),
			 1 );
			byte_stream_copy_from_uint32_big_endian(
			 &( msat_buffer[ 512 + ( 127 * 4 ) ] ),
			 LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN );
		}
		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		io_handle->sector_size       = 512;
		io_handle->short_sector_size = 64;
		io_handle->byte_order        = byte_order;

		result = olecf_test_open_file_io_handle(
		          &file_io_handle,
		          msat_buffer,
		          sizeof( msat_buffer ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_initialize(
		          &msat,
		          109,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          msat,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test read_msat with UNUSED start sector (no-op)
		 */
		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          msat,
		          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
		          0,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test read_msat error cases
		 */
		result = libolecf_io_handle_read_msat(
		          NULL,
		          file_io_handle,
		          msat,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_allocation_table_free(
		          &msat,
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

		result = libolecf_io_handle_free(
		          &io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test read_sat, read_ssat, and read_directory_entries on synthetic LE & BE files + error cases
	 */
	for( byte_order_index = 0;
	     byte_order_index < 2;
	     byte_order_index++ )
	{
		byte_order = ( byte_order_index == 0 ) ? LIBOLECF_ENDIAN_LITTLE : LIBOLECF_ENDIAN_BIG;

		file_data = olecf_test_data_generate_file(
		             &file_size,
		             byte_order );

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

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		io_handle->sector_size       = 512;
		io_handle->short_sector_size = 64;
		io_handle->byte_order        = byte_order;

		result = libolecf_allocation_table_initialize(
		          &msat,
		          109,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		msat->sector_identifiers[ 0 ] = 0;

		result = libolecf_allocation_table_initialize(
		          &sat,
		          128,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_initialize(
		          &ssat,
		          128,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_list_initialize(
		          &directory_list,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          msat,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          sat,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          sat,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Error cases for read_sat, read_ssat, read_directory_entries
		 */
		result = libolecf_io_handle_read_sat(
		          NULL,
		          file_io_handle,
		          msat,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          msat,
		          NULL,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          NULL,
		          file_io_handle,
		          sat,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          sat,
		          NULL,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          NULL,
		          file_io_handle,
		          sat,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          NULL,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          sat,
		          NULL,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libcdata_list_free(
		          &directory_list,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_free(
		          &ssat,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_free(
		          &sat,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_free(
		          &msat,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_free(
		          &io_handle,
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

		file_data = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_list != NULL )
	{
		libcdata_list_free(
		 &directory_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	if( ssat != NULL )
	{
		libolecf_allocation_table_free(
		 &ssat,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( msat != NULL )
	{
		libolecf_allocation_table_free(
		 &msat,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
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

	OLECF_TEST_RUN(
	 "libolecf_io_handle_initialize",
	 olecf_test_io_handle_initialize );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_free",
	 olecf_test_io_handle_free );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_clear",
	 olecf_test_io_handle_clear );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_tables",
	 olecf_test_io_handle_read_tables );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_stream",
	 olecf_test_io_handle_read_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */
}

