/*
 * Tools getopt functions test program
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_macros.h"
#include "olecf_test_unused.h"

#include "../olecftools/olecftools_getopt.h"

static const olecftools_option_t olecf_test_tools_getopt_options[] =
{
	{ 'c', "codepage", "The ASCII codepage of extended ASCII strings" },
	{ 'h', NULL, "Shows this help message and exits" },
	{ 0, "source", "The source OLECF file to process, with a very long description that wraps across multiple lines when formatted to eighty columns" },
	{ 'v', NULL, NULL }
};

/* Tests the olecftools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = olecftools_getopt_get_options_string(
	          olecf_test_tools_getopt_options,
	          4,
	          options_string,
	          16 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "c:h" ),
	                  3 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = olecftools_getopt_get_options_string(
	          olecf_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = olecftools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = olecftools_getopt_get_options_string(
	          olecf_test_tools_getopt_options,
	          4,
	          NULL,
	          16 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = olecftools_getopt_get_options_string(
	          olecf_test_tools_getopt_options,
	          4,
	          options_string,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = olecftools_getopt_get_options_string(
	          olecf_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the olecftools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *long_text  = "This is a long line of text that should wrap cleanly across multiple lines at word boundaries and also handle verylongunbreakabletokenwithoutanyspaces.";
	const char *newline_tx = "Line one\nLine two\nLine three";
	FILE *stream           = NULL;
	size_t text_length     = 0;

	stream = file_stream_open(
	          "olecf_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	text_length = narrow_string_length(
	               long_text );

	olecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 10,
	 "    ",
	 long_text,
	 text_length );

	text_length = narrow_string_length(
	               newline_tx );

	olecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "  ",
	 newline_tx,
	 text_length );

	olecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 NULL,
	 "Short",
	 5 );

	/* Error / boundary cases
	 */
	olecftools_getopt_wrapped_fprint(
	 NULL,
	 40,
	 0,
	 "  ",
	 "Short",
	 5 );

	olecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "  ",
	 NULL,
	 5 );

	olecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "  ",
	 "Short",
	 0 );

	file_stream_close(
	 stream );

	remove(
	 "olecf_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
	}
	return( 0 );
}

/* Tests the olecftools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_getopt_usage_fprint(
     void )
{
	const char *long_desc = "Use olecfinfo to determine information about an Object Linking and Embedding (OLE) Compound File (CF) with a description long enough to wrap.";
	FILE *stream          = NULL;

	stream = file_stream_open(
	          "olecf_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	olecftools_getopt_usage_fprint(
	 stream,
	 "olecfinfo",
	 long_desc,
	 olecf_test_tools_getopt_options,
	 4 );

	olecftools_getopt_usage_fprint(
	 stream,
	 "olecfinfo",
	 NULL,
	 olecf_test_tools_getopt_options,
	 4 );

	olecftools_getopt_usage_fprint(
	 stream,
	 "olecfinfo",
	 "Short desc",
	 olecf_test_tools_getopt_options,
	 0 );

	/* Error cases
	 */
	olecftools_getopt_usage_fprint(
	 NULL,
	 "olecfinfo",
	 "Short desc",
	 olecf_test_tools_getopt_options,
	 4 );

	olecftools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "Short desc",
	 olecf_test_tools_getopt_options,
	 4 );

	olecftools_getopt_usage_fprint(
	 stream,
	 "olecfinfo",
	 "Short desc",
	 NULL,
	 4 );

	file_stream_close(
	 stream );

	remove(
	 "olecf_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		file_stream_close(
		 stream );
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
	 "olecftools_getopt_get_options_string",
	 olecf_test_tools_getopt_get_options_string );

	OLECF_TEST_RUN(
	 "olecftools_getopt_wrapped_fprint",
	 olecf_test_tools_getopt_wrapped_fprint );

	OLECF_TEST_RUN(
	 "olecftools_getopt_usage_fprint",
	 olecf_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
