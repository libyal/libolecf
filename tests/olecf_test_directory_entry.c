/*
 * Library directory_entry type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_libcdata.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_directory_entry.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_directory_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_entry_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	int result                                  = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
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

	/* Test error cases
	 */
	result = libolecf_directory_entry_initialize(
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

	directory_entry = (libolecf_directory_entry_t *) 0x12345678UL;

	result = libolecf_directory_entry_initialize(
	          &directory_entry,
	          &error );

	directory_entry = NULL;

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
		/* Test libolecf_directory_entry_initialize with malloc failing
		 */
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libolecf_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
		/* Test libolecf_directory_entry_initialize with memset failing
		 */
		olecf_test_memset_attempts_before_fail = test_number;

		result = libolecf_directory_entry_initialize(
		          &directory_entry,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( directory_entry != NULL )
			{
				libolecf_directory_entry_free(
				 &directory_entry,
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
			 "directory_entry",
			 directory_entry );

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
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_directory_entry_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_directory_entry_free(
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

/* Tests the libolecf_directory_entry_compare function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_entry_compare(
     void )
{
	libcerror_error_t *error                           = NULL;
	libolecf_directory_entry_t *first_directory_entry  = NULL;
	libolecf_directory_entry_t *second_directory_entry = NULL;
	int result                                         = 0;

	/* Initialize test
	 */
	result = libolecf_directory_entry_initialize(
	          &first_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "first_directory_entry",
	 first_directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_initialize(
	          &second_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "second_directory_entry",
	 second_directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libolecf_directory_entry_compare(
	          first_directory_entry,
	          second_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBCDATA_COMPARE_EQUAL );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_directory_entry_compare(
	          NULL,
	          second_directory_entry,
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

	result = libolecf_directory_entry_compare(
	          first_directory_entry,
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

	/* Clean up
	 */
	result = libolecf_directory_entry_free(
	          &second_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "second_directory_entry",
	 second_directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_free(
	          &first_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "first_directory_entry",
	 first_directory_entry );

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
	if( second_directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &second_directory_entry,
		 NULL );
	}
	if( first_directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &first_directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_directory_entry_free_not_in_tree function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_entry_free_not_in_tree(
     void )
{
	libcerror_error_t *error                      = NULL;
	libolecf_directory_entry_t *directory_entry   = NULL;
	int result                                    = 0;

	/* Test regular cases
	 */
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

	directory_entry->set_in_tree = 0;

	result = libolecf_directory_entry_free_not_in_tree(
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

	/* An entry that is set in the tree should not be freed
	 */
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

	directory_entry->set_in_tree = 1;

	result = libolecf_directory_entry_free_not_in_tree(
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

	/* Test error cases
	 */
	result = libolecf_directory_entry_free_not_in_tree(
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

	/* Clean up
	 */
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_directory_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_entry_read_data(
     void )
{
	uint8_t data[ 128 ];

	libcerror_error_t *error                           = NULL;
	libolecf_directory_entry_t *directory_entry        = NULL;
	libolecf_directory_entry_t *second_directory_entry = NULL;
	void *memset_result                                = NULL;
	int result                                         = 0;

	/* Test regular cases with a little endian directory entry
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* The name \"Test\" in UTF-16LE
	 */
	data[ 0 ] = 0x54;
	data[ 2 ] = 0x65;
	data[ 4 ] = 0x73;
	data[ 6 ] = 0x74;

	data[ 64 ] = 0x08;
	data[ 65 ] = 0x00;
	data[ 66 ] = LIBOLECF_ITEM_TYPE_STREAM;
	data[ 67 ] = 0x01;

	data[ 68 ] = 0xff;
	data[ 69 ] = 0xff;
	data[ 70 ] = 0xff;
	data[ 71 ] = 0xff;
	data[ 72 ] = 0x02;
	data[ 76 ] = 0x05;
	data[ 116 ] = 0x78;
	data[ 117 ] = 0x56;
	data[ 118 ] = 0x34;
	data[ 119 ] = 0x12;
	data[ 120 ] = 0x00;
	data[ 121 ] = 0x10;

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

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT8(
	 "type",
	 directory_entry->type,
	 LIBOLECF_ITEM_TYPE_STREAM );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 directory_entry->name_size,
	 (size_t) 8 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "name",
	 directory_entry->name );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "name",
	 memory_compare( directory_entry->name, data, 8 ),
	 0 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "previous_directory_identifier",
	 directory_entry->previous_directory_identifier,
	 0xffffffffu );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "next_directory_identifier",
	 directory_entry->next_directory_identifier,
	 0x00000002u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sub_directory_identifier",
	 directory_entry->sub_directory_identifier,
	 0x00000005u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifier",
	 directory_entry->sector_identifier,
	 0x12345678u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "size",
	 directory_entry->size,
	 0x00001000u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_identifier",
	 directory_entry->directory_identifier,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases with a big endian directory entry
	 */
	data[ 64 ] = 0x00;
	data[ 65 ] = 0x08;

	data[ 68 ] = 0xff;
	data[ 69 ] = 0xff;
	data[ 70 ] = 0xff;
	data[ 71 ] = 0xff;
	data[ 72 ] = 0x00;
	data[ 73 ] = 0x00;
	data[ 74 ] = 0x00;
	data[ 75 ] = 0x02;
	data[ 76 ] = 0x00;
	data[ 77 ] = 0x00;
	data[ 78 ] = 0x00;
	data[ 79 ] = 0x05;
	data[ 116 ] = 0x12;
	data[ 117 ] = 0x34;
	data[ 118 ] = 0x56;
	data[ 119 ] = 0x78;
	data[ 120 ] = 0x00;
	data[ 121 ] = 0x00;
	data[ 122 ] = 0x10;
	data[ 123 ] = 0x00;

	result = libolecf_directory_entry_initialize(
	          &second_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "second_directory_entry",
	 second_directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_read_data(
	          second_directory_entry,
	          1,
	          data,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_BIG,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "previous_directory_identifier",
	 second_directory_entry->previous_directory_identifier,
	 0xffffffffu );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "next_directory_identifier",
	 second_directory_entry->next_directory_identifier,
	 0x00000002u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sub_directory_identifier",
	 second_directory_entry->sub_directory_identifier,
	 0x00000005u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifier",
	 second_directory_entry->sector_identifier,
	 0x12345678u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "size",
	 second_directory_entry->size,
	 0x00001000u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_identifier",
	 second_directory_entry->directory_identifier,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an empty directory entry type
	 */
	data[ 66 ] = LIBOLECF_ITEM_TYPE_EMPTY;

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_directory_entry_read_data(
	          NULL,
	          0,
	          data,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          NULL,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          sizeof( data ) - 1,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          SIZE_MAX,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          sizeof( data ),
	          0,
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

	data[ 66 ] = LIBOLECF_ITEM_TYPE_STREAM;

	data[ 64 ] = 0x81;
	data[ 65 ] = 0x00;

	result = libolecf_directory_entry_read_data(
	          directory_entry,
	          0,
	          data,
	          sizeof( data ),
	          LIBOLECF_ENDIAN_LITTLE,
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

	/* Clean up
	 */
	result = libolecf_directory_entry_free(
	          &second_directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "second_directory_entry",
	 second_directory_entry );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( second_directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &second_directory_entry,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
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
	 "libolecf_directory_entry_initialize",
	 olecf_test_directory_entry_initialize );

	OLECF_TEST_RUN(
	 "libolecf_directory_entry_free",
	 olecf_test_directory_entry_free );

	OLECF_TEST_RUN(
	 "libolecf_directory_entry_free_not_in_tree",
	 olecf_test_directory_entry_free_not_in_tree );

	OLECF_TEST_RUN(
	 "libolecf_directory_entry_compare",
	 olecf_test_directory_entry_compare );

	OLECF_TEST_RUN(
	 "libolecf_directory_entry_read_data",
	 olecf_test_directory_entry_read_data );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */
}

