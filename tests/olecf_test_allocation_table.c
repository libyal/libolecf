/*
 * Library allocation_table type test program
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

#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_allocation_table.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_allocation_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_allocation_table_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libolecf_allocation_table_t *allocation_table = NULL;
	int result                                    = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libolecf_allocation_table_initialize(
	          &allocation_table,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_allocation_table_free(
	          &allocation_table,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_allocation_table_initialize(
	          NULL,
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

	allocation_table = (libolecf_allocation_table_t *) 0x12345678UL;

	result = libolecf_allocation_table_initialize(
	          &allocation_table,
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

	allocation_table = NULL;

#if defined( HAVE_OLECF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libolecf_allocation_table_initialize with malloc failing
		 */
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_allocation_table_initialize(
		          &allocation_table,
		          0,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( allocation_table != NULL )
			{
				libolecf_allocation_table_free(
				 &allocation_table,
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
			 "allocation_table",
			 allocation_table );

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
		/* Test libolecf_allocation_table_initialize with memset failing
		 */
		olecf_test_memset_attempts_before_fail = test_number;

		result = libolecf_allocation_table_initialize(
		          &allocation_table,
		          0,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( allocation_table != NULL )
			{
				libolecf_allocation_table_free(
				 &allocation_table,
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
			 "allocation_table",
			 allocation_table );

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
	if( allocation_table != NULL )
	{
		libolecf_allocation_table_free(
		 &allocation_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_allocation_table_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_allocation_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_allocation_table_free(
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

/* Tests the libolecf_allocation_table_resize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_allocation_table_resize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libolecf_allocation_table_t *allocation_table = NULL;
	int result                                    = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_realloc_fail_tests              = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libolecf_allocation_table_initialize(
	          &allocation_table,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	allocation_table->sector_identifiers[ 0 ] = 0x11111111u;

	result = libolecf_allocation_table_resize(
	          allocation_table,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sector_identifiers",
	 allocation_table->number_of_sector_identifiers,
	 8 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sector_identifiers",
	 allocation_table->sector_identifiers );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifiers[ 0 ]",
	 allocation_table->sector_identifiers[ 0 ],
	 0x11111111u );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifiers[ 7 ]",
	 allocation_table->sector_identifiers[ 7 ],
	 0x00000000u );

	/* Resizing to a smaller or the same number of sector identifiers
	 * should not change the allocation table
	 */
	result = libolecf_allocation_table_resize(
	          allocation_table,
	          2,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sector_identifiers",
	 allocation_table->number_of_sector_identifiers,
	 8 );

	result = libolecf_allocation_table_resize(
	          allocation_table,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sector_identifiers",
	 allocation_table->number_of_sector_identifiers,
	 8 );

	/* Test error cases
	 */
	result = libolecf_allocation_table_resize(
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

	result = libolecf_allocation_table_resize(
	          allocation_table,
	          -1,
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

	result = libolecf_allocation_table_resize(
	          allocation_table,
	          (int) INT_MAX,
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

	for( test_number = 0;
	     test_number < number_of_realloc_fail_tests;
	     test_number++ )
	{
		/* Test libolecf_allocation_table_resize with realloc failing
		 */
		olecf_test_realloc_attempts_before_fail = test_number;

		result = libolecf_allocation_table_resize(
		          allocation_table,
		          16,
		          &error );

		if( olecf_test_realloc_attempts_before_fail != -1 )
		{
			olecf_test_realloc_attempts_before_fail = -1;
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

	/* Clean up
	 */
	result = libolecf_allocation_table_free(
	          &allocation_table,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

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
	if( allocation_table != NULL )
	{
		libolecf_allocation_table_free(
		 &allocation_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_allocation_table_get_sector_identifier_by_index function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_allocation_table_get_sector_identifier_by_index(
     void )
{
	libcerror_error_t *error                      = NULL;
	libolecf_allocation_table_t *allocation_table = NULL;
	uint32_t sector_identifier                    = 0;
	int result                                    = 0;

	/* Test regular cases
	 */
	result = libolecf_allocation_table_initialize(
	          &allocation_table,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "allocation_table",
	 allocation_table );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	allocation_table->sector_identifiers[ 0 ] = 0x11111111u;
	allocation_table->sector_identifiers[ 3 ] = 0x44444444u;

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          0,
	          &sector_identifier,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifier",
	 sector_identifier,
	 0x11111111u );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          1,
	          &sector_identifier,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifier",
	 sector_identifier,
	 0x00000000u );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          3,
	          &sector_identifier,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "sector_identifier",
	 sector_identifier,
	 0x44444444u );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          NULL,
	          0,
	          &sector_identifier,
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

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          -1,
	          &sector_identifier,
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

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          4,
	          &sector_identifier,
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

	result = libolecf_allocation_table_get_sector_identifier_by_index(
	          allocation_table,
	          0,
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
	result = libolecf_allocation_table_free(
	          &allocation_table,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "allocation_table",
	 allocation_table );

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
	if( allocation_table != NULL )
	{
		libolecf_allocation_table_free(
		 &allocation_table,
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
	 "libolecf_allocation_table_initialize",
	 olecf_test_allocation_table_initialize );

	OLECF_TEST_RUN(
	 "libolecf_allocation_table_free",
	 olecf_test_allocation_table_free );

	OLECF_TEST_RUN(
	 "libolecf_allocation_table_resize",
	 olecf_test_allocation_table_resize );

	OLECF_TEST_RUN(
	 "libolecf_allocation_table_get_sector_identifier_by_index",
	 olecf_test_allocation_table_get_sector_identifier_by_index );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */
}

