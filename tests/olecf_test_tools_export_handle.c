/*
 * Tools export_handle type test program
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

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/export_handle.h"
#include "../olecftools/log_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases
	 */
	result = export_handle_initialize(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests export_handle methods on a synthetic OLECF file
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_functions(
     void )
{
	export_handle_t *export_handle = NULL;
	FILE *output_stream            = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *root_item     = NULL;
	log_handle_t *log_handle       = NULL;
	system_character_t *path_out   = NULL;
	size_t path_out_size           = 0;
	int result                     = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_memcpy_fail_tests = 2;
	int test_number                 = 0;
#endif

	result = olecf_test_data_write_file(
	          "export_handle_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "export_handle_test_out.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "export_handle_test.log" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = output_stream;

	/* Test set_ascii_codepage
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_target_path error cases and regular case
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir/" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Overwrite target path to exercise free-existing-target-path branch
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_export_path error cases
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          (size_t) SSIZE_MAX + 1,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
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

		libcerror_error_free(
		 &error );
	}
	olecf_test_memcpy_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	if( olecf_test_memcpy_attempts_before_fail != -1 )
	{
		olecf_test_memcpy_attempts_before_fail = -1;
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
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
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

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		olecf_test_memcpy_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "base" ),
		          4,
		          _SYSTEM_STRING( ".ext" ),
		          4,
		          &path_out,
		          &path_out_size,
		          &error );

		if( olecf_test_memcpy_attempts_before_fail != -1 )
		{
			olecf_test_memcpy_attempts_before_fail = -1;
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
	if( path_out != NULL )
	{
		memory_free(
		 path_out );

		path_out      = NULL;
		path_out_size = 0;
	}
	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_create_items_export_path(
	          export_handle,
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

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          NULL,
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          NULL,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test create_items_export_path
	 */
	result = export_handle_create_items_export_path(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_input error cases and regular open
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "export_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent_export_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_file error cases and regular export
	 */
	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          NULL,
	          NULL,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          export_handle,
	          NULL,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling export_file a second time when items_export_path already exists returns -1
	 */
	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Export sub items directly into the existing directory to hit Item%05d fallback
	 */
	result = libolecf_file_get_root_item(
	          export_handle->input_file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_item(
	          export_handle,
	          root_item,
	          0,
	          1,
	          NULL,
	          0,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          root_item,
	          NULL,
	          0,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          root_item,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_free(
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling create_items_export_path again now sees existing dir -> returns 0
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test signal_abort and close
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_signal_abort(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_close(
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	/* Clean up exported files and directories
	 */
	remove(
	 "export_handle_test_dir.export/SubStorage/ShortStream" );
	remove(
	 "export_handle_test_dir.export/SubStorage/EmptyStream" );
	remove(
	 "export_handle_test_dir.export/SubStorage/LargeStream" );
	rmdir(
	 "export_handle_test_dir.export/SubStorage" );
	remove(
	 "export_handle_test_dir.export/_005SummaryInformation" );
	remove(
	 "export_handle_test_dir.export/_005DocumentSummaryInformation" );
	remove(
	 "export_handle_test_dir.export/_001CompObj" );
	rmdir(
	 "export_handle_test_dir.export" );
	remove(
	 "export_handle_test.log" );
	remove(
	 "export_handle_test_out.log" );
	remove(
	 "export_handle_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
		 NULL );
	}
	if( path_out != NULL )
	{
		memory_free(
		 path_out );
	}
	if( export_handle != NULL )
	{
		export_handle_close(
		 export_handle,
		 NULL );
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "export_handle_test.log" );
	remove(
	 "export_handle_test_out.log" );
	remove(
	 "export_handle_test.olecf" );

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
	 "export_handle_initialize",
	 olecf_test_tools_export_handle_initialize );

	OLECF_TEST_RUN(
	 "export_handle_functions",
	 olecf_test_tools_export_handle_functions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
