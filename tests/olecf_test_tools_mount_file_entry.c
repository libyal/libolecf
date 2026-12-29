/*
 * Tools mount_file_entry type test program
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
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/mount_file_entry.h"
#include "../olecftools/mount_file_system.h"

#if !defined( LIBOLECF_HAVE_BFIO )

LIBOLECF_EXTERN \
int libolecf_file_open_file_io_handle(
     libolecf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libolecf_error_t **error );

#endif /* !defined( LIBOLECF_HAVE_BFIO ) */

/* Tests mount_file_entry functions on root, storage, and stream items
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_file_entry_functions(
     void )
{
	system_character_t name[ 64 ];
	uint8_t buffer[ 128 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	libolecf_file_t *file                 = NULL;
	libolecf_item_t *root_item            = NULL;
	libolecf_item_t *stream_item          = NULL;
	mount_file_entry_t *file_entry        = NULL;
	mount_file_entry_t *parent_entry      = NULL;
	mount_file_entry_t *stream_entry      = NULL;
	mount_file_entry_t *sub_file_entry    = NULL;
	mount_file_system_t *file_system      = NULL;
	uint8_t *file_data                    = NULL;
	size64_t entry_size                   = 0;
	size_t file_size                      = 0;
	size_t name_size                      = 0;
	ssize_t read_count                    = 0;
	uint64_t timestamp                    = 0;
	uint16_t file_mode                    = 0;
	int number_of_sub_entries             = 0;
	int result                            = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 2;
	int number_of_memset_fail_tests       = 1;
	int test_number                       = 0;
#endif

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

	result = mount_file_system_set_file(
	          file_system,
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_root_item(
	          file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\SubStorage\\ShortStream",
	          23,
	          &stream_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test initialize error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "root" ),
	          4,
	          root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "root" ),
	          4,
	          root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "root" ),
	          (size_t) SSIZE_MAX,
	          root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "root" ),
	          4,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "root" ),
		          4,
		          root_item,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				file_entry->olecf_item = NULL;
				mount_file_entry_free(
				 &file_entry,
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

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "root" ),
		          4,
		          root_item,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				file_entry->olecf_item = NULL;
				mount_file_entry_free(
				 &file_entry,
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

	/* Test regular initialize on root item
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "Root Entry" ),
	          10,
	          root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_item = NULL;

	/* Test getters on root/directory entry
	 */
	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &parent_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          file_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          file_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          file_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          file_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          file_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          &file_mode,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          file_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          file_entry,
	          &name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          file_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name(
	          NULL,
	          name,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          file_entry,
	          NULL,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_entries,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_entries,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	result = mount_file_entry_free(
	          &sub_file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test stream file entry: mode, size, read_buffer_at_offset, timestamps=0 fallback
	 */
	result = mount_file_entry_initialize(
	          &stream_entry,
	          file_system,
	          _SYSTEM_STRING( "ShortStream" ),
	          11,
	          stream_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream_item = NULL;

	result = mount_file_entry_get_file_mode(
	          stream_entry,
	          &file_mode,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          stream_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          stream_entry,
	          &timestamp,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_size(
	          stream_entry,
	          &entry_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT64(
	 "entry_size",
	 (uint64_t) entry_size,
	 (uint64_t) 128 );

	result = mount_file_entry_get_size(
	          NULL,
	          &entry_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          stream_entry,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              stream_entry,
	              buffer,
	              64,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              64,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              64,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &stream_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( stream_entry != NULL )
	{
		mount_file_entry_free(
		 &stream_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( stream_item != NULL )
	{
		libolecf_item_free(
		 &stream_item,
		 NULL );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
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
	 "mount_file_entry_functions",
	 olecf_test_tools_mount_file_entry_functions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
