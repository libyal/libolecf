/*
 * Tools mount_file_system type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_functions.h"
#include "olecf_test_libbfio.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libcpath.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/mount_file_system.h"

#if !defined( LIBOLECF_HAVE_BFIO )

LIBOLECF_EXTERN \
int libolecf_file_open_file_io_handle(
     libolecf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libolecf_error_t **error );

#endif /* !defined( LIBOLECF_HAVE_BFIO ) */

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error          = NULL;
	mount_file_system_t *file_system  = NULL;
	int result                        = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	/* Error cases
	 */
	result = mount_file_system_initialize(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_free(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		olecf_test_memset_attempts_before_fail = test_number;

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

static const system_character_t olecf_test_tools_mount_file_system_missing_path[ 9 ] = {
	LIBCPATH_SEPARATOR, 'M', 'i', 's', 's', 'i', 'n', 'g', 0 };

static const system_character_t olecf_test_tools_mount_file_system_root_path[ 2 ] = {
	LIBCPATH_SEPARATOR, 0 };

static const system_character_t olecf_test_tools_mount_file_system_stream_path[ 24 ] = {
	LIBCPATH_SEPARATOR, 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e',
	LIBCPATH_SEPARATOR, 'S', 'h', 'o', 'r', 't', 'S', 't', 'r', 'e', 'a', 'm', 0 };

/* Tests mount_file_system methods with an open OLECF file
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_file_system_functions(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	libolecf_file_t *retrieved_file  = NULL;
	libolecf_item_t *item            = NULL;
	mount_file_system_t *file_system = NULL;
	system_character_t *filename     = NULL;
	uint8_t *file_data               = NULL;
	size_t file_size                 = 0;
	size_t filename_size             = 0;
	uint64_t mounted_timestamp       = 0;
	int result                       = 0;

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

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_file / get_file / signal_abort / get_mounted_timestamp
	 */
	result = mount_file_system_set_file(
	          NULL,
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_set_file(
	          file_system,
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_file(
	          file_system,
	          &retrieved_file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_file(
	          NULL,
	          &retrieved_file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_file(
	          file_system,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_item_by_path
	 */
	result = mount_file_system_get_item_by_path(
	          file_system,
	          olecf_test_tools_mount_file_system_stream_path,
	          23,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	/* Test get_filename_from_item
	 */
	result = mount_file_system_get_filename_from_item(
	          file_system,
	          item,
	          &filename,
	          &filename_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "filename",
	 filename );

	memory_free(
	 filename );

	filename = NULL;

	/* Test get_filename_from_item error cases
	 */
	result = mount_file_system_get_filename_from_item(
	          NULL,
	          item,
	          &filename,
	          &filename_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_item(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_item(
	          file_system,
	          item,
	          NULL,
	          &filename_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_filename_from_item(
	          file_system,
	          item,
	          &filename,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_item_by_path not found and error cases
	 */
	result = mount_file_system_get_item_by_path(
	          file_system,
	          olecf_test_tools_mount_file_system_missing_path,
	          8,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_item_by_path(
	          NULL,
	          olecf_test_tools_mount_file_system_root_path,
	          1,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_item_by_path(
	          file_system,
	          NULL,
	          1,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_system_get_item_by_path(
	          file_system,
	          olecf_test_tools_mount_file_system_root_path,
	          1,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort
	 */
	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_signal_abort(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_system_free(
	          &file_system,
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
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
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
	 "mount_file_system_initialize",
	 olecf_test_tools_mount_file_system_initialize );

	OLECF_TEST_RUN(
	 "mount_file_system_functions",
	 olecf_test_tools_mount_file_system_functions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
