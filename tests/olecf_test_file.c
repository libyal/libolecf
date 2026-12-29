/*
 * Library file type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_functions.h"
#include "olecf_test_getopt.h"
#include "olecf_test_libbfio.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"

#include "../libolecf/libolecf_file.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make olecf_test_file generate verbose output
#define OLECF_TEST_FILE_VERBOSE
 */

#if !defined( LIBOLECF_HAVE_BFIO )

LIBOLECF_EXTERN \
int libolecf_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBOLECF_EXTERN \
int libolecf_file_open_file_io_handle(
     libolecf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libolecf_error_t **error );

#endif /* !defined( LIBOLECF_HAVE_BFIO ) */

/* Minimal OLE Compound File (CF) test data
 *
 * The file contains a \x05SummaryInformation stream with a property set
 * stream with two sections, and a Stream1 stream with 10 bytes of data.
 */
uint8_t olecf_test_file_data1[ 3072 ] = {
	0xd0, 0xcf, 0x11, 0xe0, 0xa1, 0xb1, 0x1a, 0xe1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x03, 0x00, 0xfe, 0xff, 0x09, 0x00,
	0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x52, 0x00, 0x6f, 0x00, 0x6f, 0x00, 0x74, 0x00, 0x20, 0x00, 0x45, 0x00, 0x6e, 0x00, 0x74, 0x00,
	0x72, 0x00, 0x79, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x16, 0x00, 0x05, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x05, 0x00, 0x53, 0x00, 0x75, 0x00, 0x6d, 0x00, 0x6d, 0x00, 0x61, 0x00, 0x72, 0x00, 0x79, 0x00,
	0x49, 0x00, 0x6e, 0x00, 0x66, 0x00, 0x6f, 0x00, 0x72, 0x00, 0x6d, 0x00, 0x61, 0x00, 0x74, 0x00,
	0x69, 0x00, 0x6f, 0x00, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x28, 0x00, 0x02, 0x01, 0x02, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x53, 0x00, 0x74, 0x00, 0x72, 0x00, 0x65, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x31, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x10, 0x00, 0x02, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xfe, 0xff, 0xff, 0xff, 0xfd, 0xff, 0xff, 0xff, 0xfe, 0xff, 0xff, 0xff,
	0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	0xfe, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x99, 0x70, 0xa6, 0x88, 0x11, 0x5e,
	0x83, 0x2a, 0x00, 0x7f, 0x01, 0x00, 0x20, 0x35, 0x02, 0x00, 0x00, 0x00, 0xf2, 0x8a, 0xd2, 0x1b,
	0xa7, 0x5e, 0x4b, 0xc0, 0x8e, 0x61, 0x87, 0x13, 0xa2, 0x7d, 0x72, 0x8d, 0x50, 0x00, 0x00, 0x00,
	0xa2, 0x6b, 0xd2, 0x1b, 0xa7, 0x5e, 0x4b, 0xc0, 0x8e, 0x61, 0x87, 0x13, 0xa2, 0x7d, 0x72, 0x8d,
	0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
	0x02, 0x00, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x4f, 0x00, 0x00, 0x00,
	0x0b, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x4a, 0x01, 0x03, 0x00, 0x00, 0x00, 0x65,
	0x2b, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x80, 0x1a, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40,
	0x00, 0x00, 0x00, 0x15, 0x3b, 0x7b, 0x7f, 0xd8, 0xb1, 0xb1, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
	0x07, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x54, 0x69, 0x74, 0x6c, 0x65, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x54, 0x00,
	0x65, 0x00, 0x73, 0x00, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int olecf_test_file_open_source(
     libolecf_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "olecf_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libolecf_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libolecf_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libolecf_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int olecf_test_file_close_source(
     libolecf_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "olecf_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libolecf_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libolecf_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libolecf_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libolecf_file_t *file           = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_file_initialize(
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

	file = (libolecf_file_t *) 0x12345678UL;

	result = libolecf_file_initialize(
	          &file,
	          &error );

	file = NULL;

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
		/* Test libolecf_file_initialize with malloc failing
		 */
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_file_initialize(
		          &file,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libolecf_file_free(
				 &file,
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
			 "file",
			 file );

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
		/* Test libolecf_file_initialize with memset failing
		 */
		olecf_test_memset_attempts_before_fail = test_number;

		result = libolecf_file_initialize(
		          &file,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libolecf_file_free(
				 &file,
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
			 "file",
			 file );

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
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_file_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_file_free(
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

/* Tests the libolecf_file_open function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libolecf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = olecf_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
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

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libolecf_file_open(
	          file,
	          narrow_source,
	          LIBOLECF_OPEN_READ,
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
	result = libolecf_file_open(
	          NULL,
	          narrow_source,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open(
	          file,
	          NULL,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open(
	          file,
	          narrow_source,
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

	/* Test open when already opened
	 */
	result = libolecf_file_open(
	          file,
	          narrow_source,
	          LIBOLECF_OPEN_READ,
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
	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libolecf_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libolecf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = olecf_test_get_wide_source(
	          source,
	          wide_source,
	          256,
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

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libolecf_file_open_wide(
	          file,
	          wide_source,
	          LIBOLECF_OPEN_READ,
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
	result = libolecf_file_open_wide(
	          NULL,
	          wide_source,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open_wide(
	          file,
	          NULL,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open_wide(
	          file,
	          wide_source,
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

	/* Test open when already opened
	 */
	result = libolecf_file_open_wide(
	          file,
	          wide_source,
	          LIBOLECF_OPEN_READ,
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
	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libolecf_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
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

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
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

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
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

	/* Test error cases
	 */
	result = libolecf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBOLECF_OPEN_READ,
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

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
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

	/* Test open when already opened
	 */
	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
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
	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	return( 0 );
}

/* Tests the libolecf_file_close function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_file_close(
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

/* Tests the libolecf_file_open and libolecf_file_close functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libolecf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libolecf_file_open_wide(
	          file,
	          source,
	          LIBOLECF_OPEN_READ,
	          &error );
#else
	result = libolecf_file_open(
	          file,
	          source,
	          LIBOLECF_OPEN_READ,
	          &error );
#endif

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_close(
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libolecf_file_open_wide(
	          file,
	          source,
	          LIBOLECF_OPEN_READ,
	          &error );
#else
	result = libolecf_file_open(
	          file,
	          source,
	          LIBOLECF_OPEN_READ,
	          &error );
#endif

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_close(
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_signal_abort(
     libolecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libolecf_file_signal_abort(
	          file,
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
	result = libolecf_file_signal_abort(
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

/* Tests the libolecf_file_get_sector_size function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_sector_size(
     libolecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	size32_t sector_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_sector_size(
	          file,
	          &sector_size,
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
	result = libolecf_file_get_sector_size(
	          NULL,
	          &sector_size,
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

	result = libolecf_file_get_sector_size(
	          file,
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

/* Tests the libolecf_file_get_short_sector_size function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_short_sector_size(
     libolecf_file_t *file )
{
	libcerror_error_t *error   = NULL;
	size32_t short_sector_size = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_short_sector_size(
	          file,
	          &short_sector_size,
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
	result = libolecf_file_get_short_sector_size(
	          NULL,
	          &short_sector_size,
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

	result = libolecf_file_get_short_sector_size(
	          file,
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

/* Tests the libolecf_file_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_ascii_codepage(
     libolecf_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int ascii_codepage_is_set = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ascii_codepage_is_set = result;

	/* Test error cases
	 */
	result = libolecf_file_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	if( ascii_codepage_is_set != 0 )
	{
		result = libolecf_file_get_ascii_codepage(
		          file,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libolecf_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_set_ascii_codepage(
     libolecf_file_t *file )
{
	int supported_codepages[ 15 ] = {
		LIBOLECF_CODEPAGE_ASCII,
		LIBOLECF_CODEPAGE_WINDOWS_874,
		LIBOLECF_CODEPAGE_WINDOWS_932,
		LIBOLECF_CODEPAGE_WINDOWS_936,
		LIBOLECF_CODEPAGE_WINDOWS_949,
		LIBOLECF_CODEPAGE_WINDOWS_950,
		LIBOLECF_CODEPAGE_WINDOWS_1250,
		LIBOLECF_CODEPAGE_WINDOWS_1251,
		LIBOLECF_CODEPAGE_WINDOWS_1252,
		LIBOLECF_CODEPAGE_WINDOWS_1253,
		LIBOLECF_CODEPAGE_WINDOWS_1254,
		LIBOLECF_CODEPAGE_WINDOWS_1255,
		LIBOLECF_CODEPAGE_WINDOWS_1256,
		LIBOLECF_CODEPAGE_WINDOWS_1257,
		LIBOLECF_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBOLECF_CODEPAGE_ISO_8859_1,
		LIBOLECF_CODEPAGE_ISO_8859_2,
		LIBOLECF_CODEPAGE_ISO_8859_3,
		LIBOLECF_CODEPAGE_ISO_8859_4,
		LIBOLECF_CODEPAGE_ISO_8859_5,
		LIBOLECF_CODEPAGE_ISO_8859_6,
		LIBOLECF_CODEPAGE_ISO_8859_7,
		LIBOLECF_CODEPAGE_ISO_8859_8,
		LIBOLECF_CODEPAGE_ISO_8859_9,
		LIBOLECF_CODEPAGE_ISO_8859_10,
		LIBOLECF_CODEPAGE_ISO_8859_11,
		LIBOLECF_CODEPAGE_ISO_8859_13,
		LIBOLECF_CODEPAGE_ISO_8859_14,
		LIBOLECF_CODEPAGE_ISO_8859_15,
		LIBOLECF_CODEPAGE_ISO_8859_16,
		LIBOLECF_CODEPAGE_KOI8_R,
		LIBOLECF_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libolecf_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libolecf_file_set_ascii_codepage(
	          NULL,
	          LIBOLECF_CODEPAGE_ASCII,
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

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libolecf_file_set_ascii_codepage(
		          file,
		          codepage,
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
	}
	/* Clean up
	 */
	result = libolecf_file_set_ascii_codepage(
	          file,
	          LIBOLECF_CODEPAGE_WINDOWS_1252,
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

/* Tests the libolecf_file_get_number_of_unallocated_blocks function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_number_of_unallocated_blocks(
     libolecf_file_t *file )
{
	libcerror_error_t *error         = NULL;
	int number_of_unallocated_blocks = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_number_of_unallocated_blocks(
	          file,
	          &number_of_unallocated_blocks,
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
	result = libolecf_file_get_number_of_unallocated_blocks(
	          NULL,
	          &number_of_unallocated_blocks,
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

	result = libolecf_file_get_number_of_unallocated_blocks(
	          file,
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

/* Tests the libolecf_file_get_root_item function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_root_item(
     libolecf_file_t *file )
{
	libcerror_error_t *error   = NULL;
	libolecf_item_t *root_item = NULL;
	int result                 = 0;
	int root_item_is_set       = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_root_item(
	          file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	root_item_is_set = result;

	if( root_item_is_set != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "root_item",
		 root_item );

		result = libolecf_item_free(
		          &root_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libolecf_file_get_root_item(
	          NULL,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "root_item",
	 root_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( root_item_is_set != 0 )
	{
		result = libolecf_file_get_root_item(
		          file,
		          NULL,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "root_item",
		 root_item );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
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
	return( 0 );
}

/* Tests the libolecf_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_format_version(
     libolecf_file_t *file )
{
	libcerror_error_t *error     = NULL;
	uint16_t major_version       = 0;
	uint16_t minor_version       = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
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
	result = libolecf_file_get_format_version(
	          file,
	          NULL,
	          &minor_version,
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

	result = libolecf_file_get_format_version(
	          file,
	          &major_version,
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

	result = libolecf_file_get_format_version(
	          NULL,
	          &major_version,
	          &minor_version,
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

/* Tests the libolecf_file_get_item_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_item_by_utf8_path(
     libolecf_file_t *file )
{
	libcerror_error_t *error = NULL;
	libolecf_item_t *item    = NULL;
	int result               = 0;
	int root_item_is_set     = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_root_item(
	          file,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	root_item_is_set = result;

	if( root_item_is_set != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Retrieve the root item using an empty path
		 */
		result = libolecf_file_get_item_by_utf8_path(
		          file,
		          (const uint8_t *) "",
		          0,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Retrieve an item using a non-existing path
		 */
		result = libolecf_file_get_item_by_utf8_path(
		          file,
		          (const uint8_t *) "does_not_exist",
		          14,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libolecf_file_get_item_by_utf8_path(
	          NULL,
	          (const uint8_t *) "",
	          0,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "item",
	 item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (const uint8_t *) "",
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

	if( root_item_is_set != 0 )
	{
		result = libolecf_file_get_item_by_utf8_path(
		          file,
		          NULL,
		          0,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libolecf_file_get_item_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_item_by_utf16_path(
     libolecf_file_t *file )
{
	static const uint16_t summary_information_name[ 19 ] = {
		0x05, 'S', 'u', 'm', 'm', 'a', 'r', 'y', 'I', 'n', 'f', 'o',
		'r', 'm', 'a', 't', 'i', 'o', 'n' };
	static const uint16_t empty_string[ 1 ]              = { 0 };

	libcerror_error_t *error = NULL;
	libolecf_item_t *item    = NULL;
	int result               = 0;
	int root_item_is_set     = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_root_item(
	          file,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	root_item_is_set = result;

	if( root_item_is_set != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Retrieve the root item using an empty path
		 */
		result = libolecf_file_get_item_by_utf16_path(
		          file,
		          empty_string,
		          0,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Retrieve a sub-item using a path
		 */
		result = libolecf_file_get_item_by_utf16_path(
		          file,
		          summary_information_name,
		          19,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( result != 0 )
		{
			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "item",
			 item );

			result = libolecf_item_free(
			          &item,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "item",
			 item );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	/* Test error cases
	 */
	result = libolecf_file_get_item_by_utf16_path(
	          NULL,
	          empty_string,
	          0,
	          &item,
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

	if( root_item_is_set != 0 )
	{
		result = libolecf_file_get_item_by_utf16_path(
		          file,
		          NULL,
		          0,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "item",
		 item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libolecf_file_get_item_by_utf16_path(
	          file,
	          empty_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libolecf_file_get_unallocated_block function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_get_unallocated_block(
     libolecf_file_t *file )
{
	libcerror_error_t *error         = NULL;
	off64_t offset                   = 0;
	size64_t size                    = 0;
	int number_of_unallocated_blocks = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_number_of_unallocated_blocks(
	          file,
	          &number_of_unallocated_blocks,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_unallocated_blocks > 0 )
	{
		result = libolecf_file_get_unallocated_block(
		          file,
		          0,
		          &offset,
		          &size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libolecf_file_get_unallocated_block(
	          file,
	          number_of_unallocated_blocks,
	          &offset,
	          &size,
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

	result = libolecf_file_get_unallocated_block(
	          file,
	          -1,
	          &offset,
	          &size,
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

	result = libolecf_file_get_unallocated_block(
	          NULL,
	          0,
	          &offset,
	          &size,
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

	result = libolecf_file_get_unallocated_block(
	          file,
	          0,
	          NULL,
	          &size,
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

	result = libolecf_file_get_unallocated_block(
	          file,
	          0,
	          &offset,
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

/* Tests the libolecf_file_get_root_item, the libolecf_item and the libolecf_stream functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_root_and_sub_items(
     libolecf_file_t *file )
{
	static const uint8_t summary_information_name[ 19 ]  = { 0x05, 'S', 'u', 'm', 'm', 'a', 'r', 'y',
	'I', 'n', 'f', 'o', 'r', 'm', 'a', 't', 'i', 'o', 'n' };

	ssize_t read_count               = 0;
	size_t utf8_name_size            = 0;

	libcerror_error_t *error        = NULL;
	libolecf_item_t *root_item      = NULL;
	libolecf_item_t *stream_item    = NULL;
	libolecf_item_t *sub_item       = NULL;
	void *reallocation              = NULL;
	uint8_t *stream_buffer          = NULL;
	uint8_t item_type               = 0;
	uint8_t *utf8_name              = NULL;
	size_t read_size                = 0;
	size_t small_read_size          = 0;
	uint32_t item_size              = 0;
	uint64_t creation_time          = 0;
	uint64_t modification_time      = 0;
	int number_of_sub_items         = 0;
	int sub_item_index              = 0;
	int result                      = 0;
	off64_t seek_offset             = 0;
	off64_t stream_offset           = 0;

	/* Test regular cases
	 */
	result = libolecf_file_get_root_item(
	          file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result == 0 )
	{
		return( 1 );
	}
	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "root_item",
	 root_item );

	result = libolecf_item_get_type(
	          root_item,
	          &item_type,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT8(
	 "item_type",
	 item_type,
	 LIBOLECF_ITEM_TYPE_ROOT_STORAGE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_type(
	          NULL,
	          &item_type,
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

	result = libolecf_item_get_type(
	          root_item,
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

	result = libolecf_item_get_utf8_name_size(
	          root_item,
	          &utf8_name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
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

	result = libolecf_item_get_utf8_name_size(
	          root_item,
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

	if( utf8_name_size > 0 )
	{
		utf8_name = (uint8_t *) memory_allocate(
		                         sizeof( uint8_t ) * ( utf8_name_size + 1 ) );

		if( utf8_name == NULL )
		{
			fprintf(
			 stderr,
			 "Insufficient memory for utf8_name.\n" );

			goto on_error;
		}
		utf8_name[ utf8_name_size ] = 0;

		result = libolecf_item_get_utf8_name(
		          root_item,
		          utf8_name,
		          utf8_name_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_get_utf8_name(
		          root_item,
		          NULL,
		          utf8_name_size - 1,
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

		result = libolecf_item_get_utf8_name(
		          root_item,
		          NULL,
		          utf8_name_size,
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

		result = libolecf_item_get_utf8_name(
		          NULL,
		          utf8_name,
		          utf8_name_size,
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
	}
	result = libolecf_item_get_utf8_name(
	          root_item,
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

	result = libolecf_item_get_size(
	          root_item,
	          &item_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_size(
	          NULL,
	          &item_size,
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

	result = libolecf_item_get_size(
	          root_item,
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

	result = libolecf_item_get_creation_time(
	          root_item,
	          &creation_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_creation_time(
	          NULL,
	          &creation_time,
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

	result = libolecf_item_get_creation_time(
	          root_item,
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

	result = libolecf_item_get_modification_time(
	          root_item,
	          &modification_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_modification_time(
	          NULL,
	          &modification_time,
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

	result = libolecf_item_get_modification_time(
	          root_item,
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

	result = libolecf_item_get_number_of_sub_items(
	          root_item,
	          &number_of_sub_items,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_sub_items",
	 number_of_sub_items,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_number_of_sub_items(
	          NULL,
	          &number_of_sub_items,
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

	result = libolecf_item_get_number_of_sub_items(
	          root_item,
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

	for( sub_item_index = 0;
	     sub_item_index < number_of_sub_items;
	     sub_item_index++ )
	{
		result = libolecf_item_get_sub_item(
		          root_item,
		          sub_item_index,
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "sub_item",
		 sub_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_get_type(
		          sub_item,
		          &item_type,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_get_size(
		          sub_item,
		          &item_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_item_get_utf8_name_size(
		          sub_item,
		          &utf8_name_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( utf8_name_size > 0 )
		{
			reallocation = memory_reallocate(
			                utf8_name,
			                sizeof( uint8_t ) * ( utf8_name_size + 1 ) );

			if( reallocation == NULL )
			{
				fprintf(
				 stderr,
				 "Insufficient memory for utf8_name.\n" );

				goto on_error;
			}
			utf8_name = (uint8_t *) reallocation;

			utf8_name[ utf8_name_size ] = 0;

			result = libolecf_item_get_utf8_name(
			          sub_item,
			          utf8_name,
			          utf8_name_size,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = libolecf_item_free(
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "sub_item",
		 sub_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Retrieve a stream sub-item to test the libolecf_stream functions
	 */
	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (const uint8_t *) "Stream1",
	          7,
	          &stream_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "stream_item",
		 stream_item );
	}

	result = libolecf_item_get_sub_item(
	          root_item,
	          number_of_sub_items,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          root_item,
	          -1,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          NULL,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          root_item,
	          0,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Get a sub-item by name
	 */
	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          summary_information_name,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "sub_item",
		 sub_item );

		result = libolecf_item_free(
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "sub_item",
		 sub_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (const uint8_t *) "does_not_exist",
	          14,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          NULL,
	          summary_information_name,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          NULL,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          summary_information_name,
	          19,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Get a sub-item by relative path
	 */
	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          summary_information_name,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "sub_item",
		 sub_item );

		result = libolecf_item_free(
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "sub_item",
		 sub_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (const uint8_t *) "does_not_exist/does_not_exist",
	          29,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          NULL,
	          summary_information_name,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          summary_information_name,
	          19,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "sub_item",
		 sub_item );

		result = libolecf_item_get_sub_item_by_utf8_path(
		          root_item,
		          summary_information_name,
		          19,
		          &sub_item,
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
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "sub_item",
		 sub_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          summary_information_name,
	          19,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_item",
	 sub_item );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test the libolecf_stream functions using the first stream item
	 */
	if( stream_item != NULL )
	{
		result = libolecf_item_get_type(
		          stream_item,
		          &item_type,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( item_type == LIBOLECF_ITEM_TYPE_STREAM )
		{
			result = libolecf_item_get_size(
			          stream_item,
			          &item_size,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			seek_offset = libolecf_stream_seek_offset(
			               stream_item,
			               0,
			               SEEK_SET,
			               &error );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "seek_offset",
			 (ssize_t) seek_offset,
			 (ssize_t) 0 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			seek_offset = libolecf_stream_seek_offset(
			               stream_item,
			               -1,
			               SEEK_SET,
			               &error );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "seek_offset",
			 (ssize_t) seek_offset,
			 (ssize_t) -1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			seek_offset = libolecf_stream_seek_offset(
			               stream_item,
			               0,
			               -8,
			               &error );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "seek_offset",
			 (ssize_t) seek_offset,
			 (ssize_t) -1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			seek_offset = libolecf_stream_seek_offset(
			               NULL,
			               0,
			               SEEK_SET,
			               &error );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "seek_offset",
			 (ssize_t) seek_offset,
			 (ssize_t) -1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			seek_offset = libolecf_stream_seek_offset(
			               root_item,
			               0,
			               SEEK_SET,
			               &error );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "seek_offset",
			 (ssize_t) seek_offset,
			 (ssize_t) -1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libolecf_stream_get_offset(
			          stream_item,
			          &stream_offset,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_EQUAL_SSIZE(
			 "stream_offset",
			 (ssize_t) stream_offset,
			 (ssize_t) 0 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libolecf_stream_get_offset(
			          NULL,
			          &stream_offset,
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

			result = libolecf_stream_get_offset(
			          stream_item,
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

			if( item_size > 0 )
			{
				read_size = ( item_size > 512 ) ? 512 : (size_t) item_size;
				small_read_size = ( read_size > 4 ) ? 4 : read_size;

				stream_buffer = (uint8_t *) memory_allocate(
				                             sizeof( uint8_t ) * read_size );

				if( stream_buffer == NULL )
				{
					fprintf(
					 stderr,
					 "Insufficient memory for stream_buffer.\n" );

					goto on_error;
				}
				seek_offset = libolecf_stream_seek_offset(
				               stream_item,
				               0,
				               SEEK_SET,
				               &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "seek_offset",
				 (ssize_t) seek_offset,
				 (ssize_t) 0 );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				read_count = libolecf_stream_read_buffer(
				              stream_item,
				              stream_buffer,
				              small_read_size,
				              &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) small_read_size );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				seek_offset = libolecf_stream_seek_offset(
				               stream_item,
				               0,
				               SEEK_SET,
				               &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "seek_offset",
				 (ssize_t) seek_offset,
				 (ssize_t) 0 );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				read_count = libolecf_stream_read_buffer_at_offset(
				              stream_item,
				              stream_buffer,
				              small_read_size,
				              0,
				              &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) small_read_size );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				seek_offset = libolecf_stream_seek_offset(
				               stream_item,
				               0,
				               SEEK_SET,
				               &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "seek_offset",
				 (ssize_t) seek_offset,
				 (ssize_t) 0 );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				read_count = libolecf_stream_read_buffer(
				              stream_item,
				              stream_buffer,
				              read_size,
				              &error );

				OLECF_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) read_size );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
	}
	/* Test error cases
	 */
	read_count = libolecf_stream_read_buffer_at_offset(
	              NULL,
	              (uint8_t *) 0x12345678UL,
	              4,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libolecf_stream_read_buffer_at_offset(
	              root_item,
	              (uint8_t *) 0x12345678UL,
	              4,
	              0,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libolecf_stream_read_buffer(
	              NULL,
	              (uint8_t *) 0x12345678UL,
	              4,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libolecf_stream_read_buffer(
	              root_item,
	              (uint8_t *) 0x12345678UL,
	              4,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	if( stream_buffer != NULL )
	{
		memory_free(
		 stream_buffer );

		stream_buffer = NULL;
	}
	if( stream_item != NULL )
	{
		result = libolecf_item_free(
		          &stream_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "stream_item",
		 stream_item );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( utf8_name != NULL )
	{
		memory_free(
		 utf8_name );

		utf8_name = NULL;
	}
	result = libolecf_item_free(
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "root_item",
	 root_item );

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
	if( stream_buffer != NULL )
	{
		memory_free(
		 stream_buffer );
	}
	if( sub_item != NULL )
	{
		libolecf_item_free(
		 &sub_item,
		 NULL );
	}
	if( stream_item != NULL )
	{
		libolecf_item_free(
		 &stream_item,
		 NULL );
	}
	if( utf8_name != NULL )
	{
		memory_free(
		 utf8_name );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_property_set_stream_get_set, the libolecf_property_set, the libolecf_property_section and the libolecf_property_value functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_property_set_stream(
     libolecf_file_t *file )
{
	static const uint8_t summary_information_name[ 19 ]  = { 0x05, 'S', 'u', 'm', 'm', 'a', 'r', 'y',
	'I', 'n', 'f', 'o', 'r', 'm', 'a', 't', 'i', 'o', 'n' };

	int section_property_index       = 0;
	int section_index                = 0;

	libcerror_error_t *error        = NULL;
	libolecf_item_t *property_set_stream = NULL;
	libolecf_property_value_t *property_value = NULL;
	libolecf_property_section_t *property_section = NULL;
	libolecf_property_set_t *property_set = NULL;
	void *reallocation             = NULL;
	uint8_t class_identifier[ 16 ] = { 0 };
	uint8_t item_type              = 0;
	uint8_t value_boolean          = 0;
	uint16_t value_16bit          = 0;
	uint32_t item_size            = 0;
	uint32_t property_identifier  = 0;
	uint32_t value_32bit          = 0;
	uint64_t value_64bit          = 0;
	uint16_t *utf16_string        = NULL;
	uint32_t value_type           = 0;
	size_t utf8_string_size       = 0;
	size_t utf16_string_size      = 0;
	size_t data_size              = 0;
	int number_of_sections        = 0;
	int number_of_properties      = 0;
	int result                    = 0;
	uint8_t *utf8_string          = NULL;

	/* Test error cases
	 */
	result = libolecf_property_set_stream_get_set(
	          NULL,
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_set",
	 property_set );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libolecf_file_get_root_item(
	          file,
	          &property_set_stream,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result == 0 )
	{
		return( 1 );
	}
	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "property_set_stream",
	 property_set_stream );

	result = libolecf_item_free(
	          &property_set_stream,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_set_stream",
	 property_set_stream );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          summary_information_name,
	          19,
	          &property_set_stream,
	          &error );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 1 )
	{
		return( 1 );
	}
	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "property_set_stream",
	 property_set_stream );

	result = libolecf_item_get_type(
	          property_set_stream,
	          &item_type,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_item_get_size(
	          property_set_stream,
	          &item_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( ( item_type != LIBOLECF_ITEM_TYPE_STREAM )
	 || ( item_size == 0 ) )
	{
		result = libolecf_item_free(
		          &property_set_stream,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_set_stream",
		 property_set_stream );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		return( 1 );
	}
	result = libolecf_property_set_stream_get_set(
	          property_set_stream,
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

	result = libolecf_property_set_stream_get_set(
	          property_set_stream,
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "property_set",
	 property_set );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_property_set_get_class_identifier(
	          property_set,
	          NULL,
	          16,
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

	result = libolecf_property_set_get_number_of_sections(
	          property_set,
	          &number_of_sections,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_sections",
	 number_of_sections,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_property_set_get_number_of_sections(
	          property_set,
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

	result = libolecf_property_set_get_section_by_index(
	          property_set,
	          number_of_sections,
	          &property_section,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_section",
	 property_section );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	for( section_index = 0;
	     section_index < number_of_sections;
	     section_index++ )
	{
		result = libolecf_property_set_get_section_by_index(
		          property_set,
		          section_index,
		          &property_section,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "property_section",
		 property_section );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_property_section_get_class_identifier(
		          property_section,
		          class_identifier,
		          16,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_property_section_get_class_identifier(
		          property_section,
		          NULL,
		          16,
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

		result = libolecf_property_section_get_number_of_properties(
		          property_section,
		          &number_of_properties,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_properties",
		 number_of_properties,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_property_section_get_number_of_properties(
		          property_section,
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

		result = libolecf_property_section_get_property_by_index(
		          property_section,
		          number_of_properties,
		          &property_value,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_value",
		 property_value );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		for( section_property_index = 0;
		     section_property_index < number_of_properties;
		     section_property_index++ )
		{
			result = libolecf_property_section_get_property_by_index(
			          property_section,
			          section_property_index,
			          &property_value,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "property_value",
			 property_value );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libolecf_property_value_get_identifier(
			          property_value,
			          &property_identifier,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libolecf_property_value_get_identifier(
			          property_value,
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

			result = libolecf_property_value_get_value_type(
			          property_value,
			          &value_type,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libolecf_property_value_get_data_size(
			          property_value,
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

			if( ( value_type == LIBOLECF_VALUE_TYPE_BOOLEAN )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_16BIT_UNSIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_32BIT_UNSIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_64BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_64BIT_UNSIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_FILETIME )
			 || ( value_type == LIBOLECF_VALUE_TYPE_STRING_ASCII )
			 || ( value_type == LIBOLECF_VALUE_TYPE_STRING_UNICODE ) )
			{
				result = libolecf_property_value_get_data_size(
				          property_value,
				          &data_size,
				          &error );

				OLECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				OLECF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
			else
			{
				data_size = 0;
			}
			if( value_type == LIBOLECF_VALUE_TYPE_BOOLEAN )
			{
				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_boolean(
					          property_value,
					          &value_boolean,
					          &error );

					OLECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				result = libolecf_property_value_get_data_as_boolean(
				          property_value,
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
			}
			else if( ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_16BIT_UNSIGNED ) )
			{
				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_16bit_integer(
					          property_value,
					          &value_16bit,
					          &error );

					OLECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				result = libolecf_property_value_get_data_as_16bit_integer(
				          property_value,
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
			}
			else if( ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_32BIT_UNSIGNED ) )
			{
				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_32bit_integer(
					          property_value,
					          &value_32bit,
					          &error );

					OLECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				result = libolecf_property_value_get_data_as_32bit_integer(
				          property_value,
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
			}
			else if( ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_64BIT_SIGNED )
			 || ( value_type == LIBOLECF_VALUE_TYPE_INTEGER_64BIT_UNSIGNED ) )
			{
				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_64bit_integer(
					          property_value,
					          &value_64bit,
					          &error );

					OLECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				result = libolecf_property_value_get_data_as_64bit_integer(
				          property_value,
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
			}
			else if( value_type == LIBOLECF_VALUE_TYPE_FILETIME )
			{
				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_filetime(
					          property_value,
					          &value_64bit,
					          &error );

					OLECF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				result = libolecf_property_value_get_data_as_filetime(
				          property_value,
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
			}
			else if( ( value_type == LIBOLECF_VALUE_TYPE_STRING_ASCII )
			 || ( value_type == LIBOLECF_VALUE_TYPE_STRING_UNICODE ) )
			{
				result = libolecf_property_value_get_data_as_utf8_string_size(
				          property_value,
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

				result = libolecf_property_value_get_data_as_utf16_string_size(
				          property_value,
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

				if( data_size > 0 )
				{
					result = libolecf_property_value_get_data_as_utf8_string_size(
					          property_value,
					          &utf8_string_size,
					          &error );

					OLECF_TEST_ASSERT_NOT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					if( ( result != 0 )
					 && ( utf8_string_size > 0 ) )
					{
						reallocation = memory_reallocate(
						                utf8_string,
						                sizeof( uint8_t ) * ( utf8_string_size + 1 ) );

						if( reallocation == NULL )
						{
							fprintf(
							 stderr,
							 "Insufficient memory for utf8_string.\n" );

							goto on_error;
						}
						utf8_string = (uint8_t *) reallocation;

						utf8_string[ utf8_string_size ] = 0;

						result = libolecf_property_value_get_data_as_utf8_string(
						          property_value,
						          utf8_string,
						          utf8_string_size,
						          &error );

						OLECF_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						OLECF_TEST_ASSERT_IS_NULL(
						 "error",
						 error );
					}
					result = libolecf_property_value_get_data_as_utf16_string_size(
					          property_value,
					          &utf16_string_size,
					          &error );

					OLECF_TEST_ASSERT_NOT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					OLECF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					if( ( result != 0 )
					 && ( utf16_string_size > 0 ) )
					{
						reallocation = memory_reallocate(
						                utf16_string,
						                sizeof( uint16_t ) * ( utf16_string_size + 1 ) );

						if( reallocation == NULL )
						{
							fprintf(
							 stderr,
							 "Insufficient memory for utf16_string.\n" );

							goto on_error;
						}
						utf16_string = (uint16_t *) reallocation;

						utf16_string[ utf16_string_size ] = 0;

						result = libolecf_property_value_get_data_as_utf16_string(
						          property_value,
						          utf16_string,
						          utf16_string_size,
						          &error );

						OLECF_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						OLECF_TEST_ASSERT_IS_NULL(
						 "error",
						 error );
					}
				}
			}
			result = libolecf_property_value_free(
			          &property_value,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "property_value",
			 property_value );

			OLECF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		/* Error cases
		 */
		result = libolecf_property_section_get_property_by_index(
		          property_section,
		          -1,
		          &property_value,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_value",
		 property_value );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libolecf_property_section_get_property_by_index(
		          property_section,
		          0,
		          NULL,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_value",
		 property_value );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libolecf_property_section_get_property_by_index(
		          NULL,
		          0,
		          &property_value,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_value",
		 property_value );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libolecf_property_section_free(
		          &property_section,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_section",
		 property_section );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Error cases
	 */
	result = libolecf_property_set_get_section_by_index(
	          property_set,
	          -1,
	          &property_section,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_section",
	 property_section );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_property_set_get_section_by_index(
	          property_set,
	          0,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_section",
	 property_section );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_property_set_get_section_by_index(
	          NULL,
	          0,
	          &property_section,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_section",
	 property_section );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_property_set_get_class_identifier(
	          property_set,
	          class_identifier,
	          16,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "class_identifier",
	 class_identifier );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_property_set_free(
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_set",
	 property_set );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	if( utf16_string != NULL )
	{
		memory_free(
		 utf16_string );

		utf16_string = NULL;
	}
	if( utf8_string != NULL )
	{
		memory_free(
		 utf8_string );

		utf8_string = NULL;
	}
	result = libolecf_item_free(
	          &property_set_stream,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_set_stream",
	 property_set_stream );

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
	if( property_value != NULL )
	{
		libolecf_property_value_free(
		 &property_value,
		 NULL );
	}
	if( property_section != NULL )
	{
		libolecf_property_section_free(
		 &property_section,
		 NULL );
	}
	if( property_set != NULL )
	{
		libolecf_property_set_free(
		 &property_set,
		 NULL );
	}
	if( utf16_string != NULL )
	{
		memory_free(
		 utf16_string );
	}
	if( utf8_string != NULL )
	{
		memory_free(
		 utf8_string );
	}
	if( property_set_stream != NULL )
	{
		libolecf_item_free(
		 &property_set_stream,
		 NULL );
	}
	return( 0 );
}

/* Tests opening a synthetic OLECF file with unallocated blocks and property sets
 * Returns 1 if successful or 0 if not
 */
int olecf_test_file_open_synthetic(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	uint8_t *file_data               = NULL;
	off64_t block_offset             = 0;
	size64_t block_size              = 0;
	size_t file_size                 = 0;
	int block_index                  = 0;
	int number_of_blocks             = 0;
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

	result = libolecf_file_get_number_of_unallocated_blocks(
	          file,
	          &number_of_blocks,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( block_index = 0;
	     block_index < number_of_blocks;
	     block_index++ )
	{
		result = libolecf_file_get_unallocated_block(
		          file,
		          block_index,
		          &block_offset,
		          &block_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = olecf_test_file_property_set_stream(
	          file );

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
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = olecf_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( OLECF_TEST_FILE_VERBOSE )
	libolecf_notify_set_verbose(
	 1 );
	libolecf_notify_set_stream(
	 stderr,
	 NULL );
#endif

	OLECF_TEST_RUN(
	 "libolecf_file_initialize",
	 olecf_test_file_initialize );

	OLECF_TEST_RUN(
	 "libolecf_file_free",
	 olecf_test_file_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source == NULL )
	{
		/* No input file was specified: use the embedded OLE Compound
		 * File test data.
		 */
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
		          olecf_test_file_data1,
		          sizeof( olecf_test_file_data1 ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libolecf_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		result = libbfio_file_initialize(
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

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        OLECF_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libolecf_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		OLECF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		if( source != NULL )
		{
			OLECF_TEST_RUN_WITH_ARGS(
			 "libolecf_file_open",
			 olecf_test_file_open,
			 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

			OLECF_TEST_RUN_WITH_ARGS(
			 "libolecf_file_open_wide",
			 olecf_test_file_open_wide,
			 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

			OLECF_TEST_RUN_WITH_ARGS(
			 "libolecf_file_open_file_io_handle",
			 olecf_test_file_open_file_io_handle,
			 source );
		}

		OLECF_TEST_RUN(
		 "libolecf_file_close",
		 olecf_test_file_close );

		if( source != NULL )
		{
			OLECF_TEST_RUN_WITH_ARGS(
			 "libolecf_file_open_close",
			 olecf_test_file_open_close,
			 source );
		}

		/* Initialize file for tests
		 */
		result = olecf_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_signal_abort",
		 olecf_test_file_signal_abort,
		 file );

		OLECF_TEST_RUN(
		 "libolecf_file_open_synthetic",
		 olecf_test_file_open_synthetic );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_sector_size",
		 olecf_test_file_get_sector_size,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_short_sector_size",
		 olecf_test_file_get_short_sector_size,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_ascii_codepage",
		 olecf_test_file_get_ascii_codepage,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_set_ascii_codepage",
		 olecf_test_file_set_ascii_codepage,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_format_version",
		 olecf_test_file_get_format_version,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_number_of_unallocated_blocks",
		 olecf_test_file_get_number_of_unallocated_blocks,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_unallocated_block",
		 olecf_test_file_get_unallocated_block,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_root_item",
		 olecf_test_file_get_root_item,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_item_by_utf8_path",
		 olecf_test_file_get_item_by_utf8_path,
		 file );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_get_item_by_utf16_path",
		 olecf_test_file_get_item_by_utf16_path,
		 file );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_root_and_sub_items",
		 olecf_test_file_root_and_sub_items,
		 file );

		OLECF_TEST_RUN_WITH_ARGS(
		 "libolecf_file_property_set_stream",
		 olecf_test_file_property_set_stream,
		 file );
		/* Clean up
		 */
		result = olecf_test_file_close_source(
		          &file,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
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
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	return( EXIT_FAILURE );
}

