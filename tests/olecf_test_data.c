/*
 * Test data generation functions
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

#include "olecf_test_data.h"
#include "olecf_test_libolecf.h"

/* Writes a 16-bit integer in the specified byte order
 */
static void olecf_test_data_set_uint16(
             uint8_t *buffer,
             uint16_t value,
             uint8_t byte_order )
{
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		byte_stream_copy_from_uint16_big_endian(
		 buffer,
		 value );
	}
	else
	{
		byte_stream_copy_from_uint16_little_endian(
		 buffer,
		 value );
	}
}

/* Writes a 32-bit integer in the specified byte order
 */
static void olecf_test_data_set_uint32(
             uint8_t *buffer,
             uint32_t value,
             uint8_t byte_order )
{
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		byte_stream_copy_from_uint32_big_endian(
		 buffer,
		 value );
	}
	else
	{
		byte_stream_copy_from_uint32_little_endian(
		 buffer,
		 value );
	}
}

/* Writes a 64-bit integer in the specified byte order
 */
static void olecf_test_data_set_uint64(
             uint8_t *buffer,
             uint64_t value,
             uint8_t byte_order )
{
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		byte_stream_copy_from_uint64_big_endian(
		 buffer,
		 value );
	}
	else
	{
		byte_stream_copy_from_uint64_little_endian(
		 buffer,
		 value );
	}
}

/* Writes a directory entry into a 128-byte buffer
 */
static void olecf_test_data_set_directory_entry(
             uint8_t *entry,
             const char *ascii_name,
             uint8_t type,
             uint8_t node_color,
             uint32_t previous_id,
             uint32_t next_id,
             uint32_t sub_id,
             uint32_t sector_id,
             uint32_t size,
             uint64_t creation_time,
             uint64_t modification_time,
             uint8_t byte_order )
{
	size_t index = 0;

	while( ( ascii_name[ index ] != 0 )
	    && ( index < 31 ) )
	{
		olecf_test_data_set_uint16(
		 &( entry[ index * 2 ] ),
		 (uint16_t) (uint8_t) ascii_name[ index ],
		 byte_order );

		index++;
	}
	olecf_test_data_set_uint16(
	 &( entry[ index * 2 ] ),
	 0,
	 byte_order );

	olecf_test_data_set_uint16(
	 &( entry[ 64 ] ),
	 (uint16_t) ( ( index + 1 ) * 2 ),
	 byte_order );

	entry[ 66 ] = type;
	entry[ 67 ] = node_color;

	olecf_test_data_set_uint32(
	 &( entry[ 68 ] ),
	 previous_id,
	 byte_order );

	olecf_test_data_set_uint32(
	 &( entry[ 72 ] ),
	 next_id,
	 byte_order );

	olecf_test_data_set_uint32(
	 &( entry[ 76 ] ),
	 sub_id,
	 byte_order );

	olecf_test_data_set_uint64(
	 &( entry[ 100 ] ),
	 creation_time,
	 byte_order );

	olecf_test_data_set_uint64(
	 &( entry[ 108 ] ),
	 modification_time,
	 byte_order );

	olecf_test_data_set_uint32(
	 &( entry[ 116 ] ),
	 sector_id,
	 byte_order );

	olecf_test_data_set_uint32(
	 &( entry[ 120 ] ),
	 size,
	 byte_order );
}

/* Generates a rich SummaryInformation property set stream
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *olecf_test_data_generate_summary_information_stream(
          size_t *data_size,
          uint8_t byte_order )
{
	uint8_t summary_guid[ 16 ] = {
		0xe0, 0x85, 0x9f, 0xf2, 0xf9, 0x4f, 0x68, 0x10,
		0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9 };
	uint8_t sample_guid[ 16 ]  = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t *data              = NULL;
	size_t list_offset         = 0;
	size_t section_offset      = 48;
	size_t stream_size         = 1024;
	size_t value_offset        = 0;
	uint32_t number_of_props   = 21;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    stream_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     stream_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* Property set header (28 bytes)
	 */
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 0 ] = 0xff;
		data[ 1 ] = 0xfe;
	}
	else
	{
		data[ 0 ] = 0xfe;
		data[ 1 ] = 0xff;
	}
	olecf_test_data_set_uint16(
	 &( data[ 2 ] ),
	 0,
	 byte_order );
	olecf_test_data_set_uint32(
	 &( data[ 4 ] ),
	 0x00020105UL,
	 byte_order );

	if( memory_copy(
	     &( data[ 8 ] ),
	     summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint16(
	 &( data[ 24 ] ),
	 1,
	 byte_order );

	/* Section list entry at offset 28 (20 bytes)
	 */
	if( memory_copy(
	     &( data[ 28 ] ),
	     summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint32(
	 &( data[ 44 ] ),
	 (uint32_t) section_offset,
	 byte_order );

	/* Section header at offset 48 (8 bytes)
	 */
	olecf_test_data_set_uint32(
	 &( data[ section_offset ] ),
	 (uint32_t) ( stream_size - section_offset ),
	 byte_order );
	olecf_test_data_set_uint32(
	 &( data[ section_offset + 4 ] ),
	 number_of_props,
	 byte_order );

	list_offset  = section_offset + 8;
	value_offset = 8 + ( number_of_props * 8 );

	/* Property 0: PID_CODEPAGE (0x01), INT16_SIGNED = 1252
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_CODEPAGE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 1252, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 1: PID_TITLE (0x02), STRING_ASCII = "Test"
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_TITLE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_ASCII, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 5, byte_order );
	data[ section_offset + value_offset + 8 ]  = 'T';
	data[ section_offset + value_offset + 9 ]  = 'e';
	data[ section_offset + value_offset + 10 ] = 's';
	data[ section_offset + value_offset + 11 ] = 't';
	data[ section_offset + value_offset + 12 ] = 0;
	list_offset  += 8;
	value_offset += 16;

	/* Property 2: PID_SUBJECT (0x03), STRING_UNICODE = "Sub" (UTF-16LE, 4 chars including NUL)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_SUBJECT, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_UNICODE, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
	data[ section_offset + value_offset + 8 ]  = 'S';
	data[ section_offset + value_offset + 10 ] = 'u';
	data[ section_offset + value_offset + 12 ] = 'b';
	list_offset  += 8;
	value_offset += 16;

	/* Property 3: PID_AUTHOR (0x04), BOOLEAN = 1
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_AUTHOR, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BOOLEAN, byte_order );
	data[ section_offset + value_offset + 4 ] = 1;
	list_offset  += 8;
	value_offset += 8;

	/* Property 4: PID_KEYWORDS (0x05), INTEGER_8BIT_SIGNED = 42
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_KEYWORDS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_8BIT_SIGNED, byte_order );
	data[ section_offset + value_offset + 4 ] = 42;
	list_offset  += 8;
	value_offset += 8;

	/* Property 5: PID_COMMENTS (0x06), INTEGER_16BIT_UNSIGNED = 1000
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_COMMENTS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 1000, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 6: PID_TEMPLATE (0x07), INTEGER_32BIT_SIGNED = 123456
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_TEMPLATE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 123456UL, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 7: PID_LAST_SAVED_BY (0x08), INTEGER_32BIT_UNSIGNED = 654321
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_LAST_SAVED_BY, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 654321UL, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 8: PID_REVISION_NUMBER (0x09), INTEGER_64BIT_SIGNED
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_REVISION_NUMBER, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_64BIT_SIGNED, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x0000000102030405ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 9: PID_EDITING_TIME (0x0a), FILETIME (duration / filetime)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_EDITING_TIME, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_FILETIME, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x01d0000000000000ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 10: PID_LAST_PRINTED_TIME (0x0b), FILETIME
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_LAST_PRINTED_TIME, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_FILETIME, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x01d0000012345678ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 11: PID_CREATION_TIME (0x0c), FLOAT_32BIT
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_CREATION_TIME, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_FLOAT_32BIT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0x3f800000UL, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 12: PID_LAST_WRITTEN_TIME (0x0d), DOUBLE_64BIT
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_LAST_WRITTEN_TIME, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_DOUBLE_64BIT, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x3ff0000000000000ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 13: PID_NUMBER_OF_PAGES (0x0e), CURRENCY (8 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_PAGES, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_CURRENCY, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 10000ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 14: PID_NUMBER_OF_WORDS (0x0f), GUID (16 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_WORDS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_GUID, byte_order );

	if( memory_copy(
	     &( data[ section_offset + value_offset + 4 ] ),
	     sample_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	list_offset  += 8;
	value_offset += 20;

	/* Property 15: PID_NUMBER_OF_CHARACTERS (0x10), FIXED_POINT_128BIT (16 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_CHARACTERS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_FIXED_POINT_128BIT, byte_order );
	list_offset  += 8;
	value_offset += 20;

	/* Property 16: PID_THUMBNAIL (0x11), CLIPBOARD_FORMAT (4-byte size + 8 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_THUMBNAIL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_CLIPBOARD_FORMAT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 8, byte_order );
	list_offset  += 8;
	value_offset += 16;

	/* Property 17: PID_APPLICATION_NAME (0x12), BINARY_DATA (4-byte size + 4 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_APPLICATION_NAME, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BINARY_DATA, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
	data[ section_offset + value_offset + 8 ]  = 0xde;
	data[ section_offset + value_offset + 9 ]  = 0xad;
	data[ section_offset + value_offset + 10 ] = 0xbe;
	data[ section_offset + value_offset + 11 ] = 0xef;
	list_offset  += 8;
	value_offset += 12;

	/* Property 18: PID_SECURITY (0x13), INTEGER_64BIT_UNSIGNED
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_SECURITY, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_64BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x0000000000000001ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* Property 19: 0x14, MULTI_VALUE_STRING_ASCII (2 items)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x00000014UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 2, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 8 ] ), 4, byte_order );
	data[ section_offset + value_offset + 12 ] = 'A';
	data[ section_offset + value_offset + 13 ] = 'B';
	data[ section_offset + value_offset + 14 ] = 'C';
	data[ section_offset + value_offset + 15 ] = 0;
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 16 ] ), 4, byte_order );
	data[ section_offset + value_offset + 20 ] = 'D';
	data[ section_offset + value_offset + 21 ] = 'E';
	data[ section_offset + value_offset + 22 ] = 'F';
	data[ section_offset + value_offset + 23 ] = 0;
	list_offset  += 8;
	value_offset += 24;

	/* Property 20: 0x15, EMPTY (size 0)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x00000015UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_EMPTY, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0, byte_order );

	*data_size = stream_size;

	return( data );
}

/* Generates a DocumentSummaryInformation property set stream
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *olecf_test_data_generate_document_summary_information_stream(
          size_t *data_size,
          uint8_t byte_order )
{
	uint8_t doc_summary_guid[ 16 ] = {
		0x02, 0xd5, 0xcd, 0xd5, 0x9c, 0x2e, 0x1b, 0x10,
		0x93, 0x97, 0x08, 0x00, 0x2b, 0x2c, 0xf9, 0xae };
	uint8_t *data                  = NULL;
	size_t list_offset             = 0;
	size_t section_offset          = 48;
	size_t stream_size             = 512;
	size_t value_offset            = 0;
	uint32_t number_of_props       = 6;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    stream_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     stream_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 0 ] = 0xff;
		data[ 1 ] = 0xfe;
	}
	else
	{
		data[ 0 ] = 0xfe;
		data[ 1 ] = 0xff;
	}
	olecf_test_data_set_uint16( &( data[ 2 ] ), 0, byte_order );
	olecf_test_data_set_uint32( &( data[ 4 ] ), 0x00020105UL, byte_order );

	if( memory_copy(
	     &( data[ 8 ] ),
	     doc_summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint16( &( data[ 24 ] ), 1, byte_order );

	if( memory_copy(
	     &( data[ 28 ] ),
	     doc_summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint32( &( data[ 44 ] ), (uint32_t) section_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset ] ), (uint32_t) ( stream_size - section_offset ), byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + 4 ] ), number_of_props, byte_order );

	list_offset  = section_offset + 8;
	value_offset = 8 + ( number_of_props * 8 );

	/* Property 0: PID_CODEPAGE (0x01), INT16_SIGNED = 1252
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_CODEPAGE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 1252, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 1: PID_CATEGORY (0x02), STRING_ASCII = "Cat"
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_CATEGORY, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_ASCII, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
	data[ section_offset + value_offset + 8 ]  = 'C';
	data[ section_offset + value_offset + 9 ]  = 'a';
	data[ section_offset + value_offset + 10 ] = 't';
	data[ section_offset + value_offset + 11 ] = 0;
	list_offset  += 8;
	value_offset += 12;

	/* Property 2: PID_COMPANY (0x0f), STRING_UNICODE = "Co"
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_COMPANY, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_UNICODE, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 3, byte_order );
	data[ section_offset + value_offset + 8 ]  = 'C';
	data[ section_offset + value_offset + 10 ] = 'o';
	list_offset  += 8;
	value_offset += 16;

	/* Property 3: PID_LINKS_DIRTY (0x10), BOOLEAN = 0
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_LINKS_DIRTY, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BOOLEAN, byte_order );
	data[ section_offset + value_offset + 4 ] = 0;
	list_offset  += 8;
	value_offset += 8;

	/* Property 4: PID_BYTE_COUNT (0x04), INTEGER_32BIT_SIGNED = 512
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_BYTE_COUNT, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 512, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* Property 5: 0x000000ffUL, unsupported type 0x00009999UL
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000ffUL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), 0x00009999UL, byte_order );

	*data_size = stream_size;

	return( data );
}

/* Generates a compound object stream
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *olecf_test_data_generate_compound_object_stream(
          size_t *data_size,
          uint8_t byte_order,
          uint32_t clipboard_size_value )
{
	uint8_t *data       = NULL;
	size_t data_offset  = 0;
	size_t stream_size  = 512;
	uint32_t clip_bytes = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    stream_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     stream_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	/* 28-byte compound object header
	 */
	olecf_test_data_set_uint32( &( data[ 0 ] ), 0xfffe0001UL, byte_order );
	olecf_test_data_set_uint32( &( data[ 4 ] ), 0x00000a03UL, byte_order );
	data_offset = 28;

	/* User type string ("TestUserType\0" = 13 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), 13, byte_order );
	data_offset += 4;
	if( memory_copy(
	     &( data[ data_offset ] ),
	     "TestUserType",
	     13 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	data_offset += 13;

	/* Clipboard data
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), clipboard_size_value, byte_order );
	data_offset += 4;

	if( ( clipboard_size_value == 0xffffffeUL )
	 || ( clipboard_size_value == 0xfffffffUL ) )
	{
		clip_bytes = 4;
	}
	else if( clipboard_size_value <= 0x190 )
	{
		clip_bytes = clipboard_size_value;
	}
	if( clip_bytes > 0 )
	{
		data[ data_offset ] = 0x11;
		data_offset        += clip_bytes;
	}
	/* Reserved string (4 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), 4, byte_order );
	data_offset += 4;
	data[ data_offset ] = 'R';
	data_offset        += 4;

	/* Unicode marker (0x71b239f4)
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), 0x71b239f4UL, byte_order );
	data_offset += 4;

	/* Unicode user type string (10 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), 10, byte_order );
	data_offset += 4;
	data[ data_offset ]     = 'U';
	data[ data_offset + 2 ] = 'T';
	data_offset            += 10;

	/* Unicode clipboard data
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), clipboard_size_value, byte_order );
	data_offset += 4;
	if( clip_bytes > 0 )
	{
		data[ data_offset ] = 0x22;
		data_offset        += clip_bytes;
	}
	/* Unicode reserved string (4 bytes)
	 */
	olecf_test_data_set_uint32( &( data[ data_offset ] ), 4, byte_order );
	data_offset += 4;
	data[ data_offset ] = 'U';

	*data_size = stream_size;

	return( data );
}

/* Generates a complete valid OLECF file image in memory
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *olecf_test_data_generate_file(
          size_t *data_size,
          uint8_t byte_order )
{
	uint8_t signature[ 8 ]       = { 0xd0, 0xcf, 0x11, 0xe0, 0xa1, 0xb1, 0x1a, 0xe1 };
	uint8_t *compobj_data        = NULL;
	uint8_t *data                = NULL;
	uint8_t *doc_summary_data    = NULL;
	uint8_t *summary_data        = NULL;
	size_t compobj_size          = 0;
	size_t doc_summary_size      = 0;
	size_t file_size             = 14 * 512;
	size_t index                 = 0;
	size_t sat_offset            = 512;
	size_t ssat_offset           = 1024;
	size_t dir_offset            = 1536;
	size_t short_stream_offset   = 2560;
	size_t summary_size          = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    file_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     file_size ) == NULL )
	{
		goto on_error;
	}
	/* File header (512 bytes)
	 */
	if( memory_copy(
	     data,
	     signature,
	     8 ) == NULL )
	{
		goto on_error;
	}
	olecf_test_data_set_uint16( &( data[ 24 ] ), 0x003e, byte_order );
	olecf_test_data_set_uint16( &( data[ 26 ] ), 0x0003, byte_order );

	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 28 ] = 0xff;
		data[ 29 ] = 0xfe;
	}
	else
	{
		data[ 28 ] = 0xfe;
		data[ 29 ] = 0xff;
	}
	/* sector_size = 2^9 = 512, short_sector_size = 2^6 = 64
	 */
	olecf_test_data_set_uint16( &( data[ 30 ] ), 9, byte_order );
	olecf_test_data_set_uint16( &( data[ 32 ] ), 6, byte_order );

	/* number_of_sat_sectors = 1, root_directory_sector_identifier = 2
	 */
	olecf_test_data_set_uint32( &( data[ 44 ] ), 1, byte_order );
	olecf_test_data_set_uint32( &( data[ 48 ] ), 2, byte_order );

	/* sector_stream_minimum_data_size = 512 (so >=512 uses SAT, <512 uses SSAT)
	 */
	olecf_test_data_set_uint32( &( data[ 56 ] ), 512, byte_order );

	/* ssat_sector_identifier = 1, number_of_ssat_sectors = 1
	 */
	olecf_test_data_set_uint32( &( data[ 60 ] ), 1, byte_order );
	olecf_test_data_set_uint32( &( data[ 64 ] ), 1, byte_order );

	/* msat_sector_identifier = END_OF_CHAIN, number_of_msat_sectors = 0
	 */
	olecf_test_data_set_uint32( &( data[ 68 ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ 72 ] ), 0, byte_order );

	/* MSAT in header: first entry = sector 0 (SAT), rest UNUSED
	 */
	olecf_test_data_set_uint32( &( data[ 76 ] ), 0, byte_order );

	for( index = 1;
	     index < 109;
	     index++ )
	{
		olecf_test_data_set_uint32(
		 &( data[ 76 + ( index * 4 ) ] ),
		 0xffffffffUL,
		 byte_order );
	}
	/* Sector 0 (offset 512): SAT (128 entries)
	 * 0: SAT, 1: SSAT (end), 2->3: Directory, 4: Short stream container (end),
	 * 5->6: SummaryInformation (1024 B), 7: DocumentSummaryInformation (512 B),
	 * 8->9: LargeStream (1024 B), 10: CompObj (512 B), 11: UNUSED (unallocated block),
	 * 12: UNUSED (unallocated block)
	 */
	for( index = 0;
	     index < 128;
	     index++ )
	{
		olecf_test_data_set_uint32(
		 &( data[ sat_offset + ( index * 4 ) ] ),
		 0xffffffffUL,
		 byte_order );
	}
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 0 * 4 ) ] ), 0xfffffffdUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 1 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 2 * 4 ) ] ), 3, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 3 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 4 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 5 * 4 ) ] ), 6, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 6 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 7 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 8 * 4 ) ] ), 9, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 9 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 10 * 4 ) ] ), 0xfffffffeUL, byte_order );

	/* Sector 1 (offset 1024): SSAT (128 entries)
	 * Short sector 0 -> 1 -> END (128 bytes for ShortStream)
	 */
	for( index = 0;
	     index < 128;
	     index++ )
	{
		olecf_test_data_set_uint32(
		 &( data[ ssat_offset + ( index * 4 ) ] ),
		 0xffffffffUL,
		 byte_order );
	}
	olecf_test_data_set_uint32( &( data[ ssat_offset + ( 0 * 4 ) ] ), 1, byte_order );
	olecf_test_data_set_uint32( &( data[ ssat_offset + ( 1 * 4 ) ] ), 0xfffffffeUL, byte_order );

	/* Sectors 2-3 (offset 1536..2559): Directory entries (8 entries)
	 */
	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 0 * 128 ) ] ),
	 "Root Entry",
	 LIBOLECF_ITEM_TYPE_ROOT_STORAGE,
	 1,
	 0xffffffffUL,
	 0xffffffffUL,
	 1,
	 4,
	 512,
	 0x01d0000000000000ULL,
	 0x01d0000010000000ULL,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 1 * 128 ) ] ),
	 "SubStorage",
	 LIBOLECF_ITEM_TYPE_STORAGE,
	 1,
	 2,
	 3,
	 4,
	 0,
	 0,
	 0x01d0000000000001ULL,
	 0x01d0000010000001ULL,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 2 * 128 ) ] ),
	 "\005SummaryInformation",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xffffffffUL,
	 5,
	 1024,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 3 * 128 ) ] ),
	 "\005DocumentSummaryInformation",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 7,
	 0xffffffffUL,
	 7,
	 512,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 4 * 128 ) ] ),
	 "ShortStream",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 1,
	 5,
	 6,
	 0xffffffffUL,
	 0,
	 128,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 5 * 128 ) ] ),
	 "EmptyStream",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xfffffffeUL,
	 0,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 6 * 128 ) ] ),
	 "LargeStream",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xffffffffUL,
	 8,
	 1024,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 7 * 128 ) ] ),
	 "\001CompObj",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 1,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xffffffffUL,
	 10,
	 512,
	 0,
	 0,
	 byte_order );

	/* Sector 4 (offset 2560): Short stream data (128 bytes pattern)
	 */
	for( index = 0;
	     index < 128;
	     index++ )
	{
		data[ short_stream_offset + index ] = (uint8_t) ( index & 0xff );
	}
	/* Sectors 5-6 (offset 3072): SummaryInformation stream (1024 bytes)
	 */
	summary_data = olecf_test_data_generate_summary_information_stream(
	                &summary_size,
	                byte_order );

	if( summary_data == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( data[ 512 + ( 5 * 512 ) ] ),
	     summary_data,
	     summary_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 summary_data );

	summary_data = NULL;

	/* Sector 7 (offset 4096): DocumentSummaryInformation stream (512 bytes)
	 */
	doc_summary_data = olecf_test_data_generate_document_summary_information_stream(
	                    &doc_summary_size,
	                    byte_order );

	if( doc_summary_data == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( data[ 512 + ( 7 * 512 ) ] ),
	     doc_summary_data,
	     doc_summary_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 doc_summary_data );

	doc_summary_data = NULL;

	/* Sectors 8-9 (offset 4608): LargeStream data (1024 bytes pattern)
	 */
	for( index = 0;
	     index < 1024;
	     index++ )
	{
		data[ 512 + ( 8 * 512 ) + index ] = (uint8_t) ( ( index + 0x20 ) & 0xff );
	}
	/* Sector 10 (offset 5632): CompObj stream (512 bytes)
	 */
	compobj_data = olecf_test_data_generate_compound_object_stream(
	                &compobj_size,
	                byte_order,
	                8 );

	if( compobj_data == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( data[ 512 + ( 10 * 512 ) ] ),
	     compobj_data,
	     compobj_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 compobj_data );

	compobj_data = NULL;

	*data_size = file_size;

	return( data );

on_error:
	if( compobj_data != NULL )
	{
		memory_free(
		 compobj_data );
	}
	if( doc_summary_data != NULL )
	{
		memory_free(
		 doc_summary_data );
	}
	if( summary_data != NULL )
	{
		memory_free(
		 summary_data );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( NULL );
}

/* Writes a complete valid synthetic OLECF file to disk
 * Returns 1 if successful or -1 on error
 */
int olecf_test_data_write_file(
     const char *filename,
     uint8_t byte_order )
{
	FILE *file_stream = NULL;
	uint8_t *data     = NULL;
	size_t data_size  = 0;
	size_t write_size = 0;

	if( filename == NULL )
	{
		return( -1 );
	}
	data = olecf_test_data_generate_file(
	        &data_size,
	        byte_order );

	if( data == NULL )
	{
		return( -1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		memory_free(
		 data );

		return( -1 );
	}
	write_size = file_stream_write(
	              file_stream,
	              data,
	              data_size );

	file_stream_close(
	 file_stream );

	memory_free(
	 data );

	if( write_size != data_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Generates a full SummaryInformation property set stream covering all PIDSI_* IDs
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *olecf_test_data_generate_full_summary_stream(
                 size_t *data_size,
                 uint8_t byte_order )
{
	uint8_t summary_guid[ 16 ] = {
		0xe0, 0x85, 0x9f, 0xf2, 0xf9, 0x4f, 0x68, 0x10,
		0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9 };
	uint32_t string_pids[ 10 ] = {
		LIBOLECF_SUMMARY_INFORMATION_PID_TITLE,
		LIBOLECF_SUMMARY_INFORMATION_PID_SUBJECT,
		LIBOLECF_SUMMARY_INFORMATION_PID_AUTHOR,
		LIBOLECF_SUMMARY_INFORMATION_PID_KEYWORDS,
		LIBOLECF_SUMMARY_INFORMATION_PID_COMMENTS,
		LIBOLECF_SUMMARY_INFORMATION_PID_TEMPLATE,
		LIBOLECF_SUMMARY_INFORMATION_PID_LAST_SAVED_BY,
		LIBOLECF_SUMMARY_INFORMATION_PID_REVISION_NUMBER,
		LIBOLECF_SUMMARY_INFORMATION_PID_APPLICATION_NAME,
		0x000000ffUL };
	uint32_t int32_pids[ 5 ]   = {
		LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_PAGES,
		LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_WORDS,
		LIBOLECF_SUMMARY_INFORMATION_PID_NUMBER_OF_CHARACTERS,
		LIBOLECF_SUMMARY_INFORMATION_PID_SECURITY,
		0x000000feUL };
	uint32_t ft_pids[ 5 ]      = {
		LIBOLECF_SUMMARY_INFORMATION_PID_EDITING_TIME,
		LIBOLECF_SUMMARY_INFORMATION_PID_LAST_PRINTED_TIME,
		LIBOLECF_SUMMARY_INFORMATION_PID_CREATION_TIME,
		LIBOLECF_SUMMARY_INFORMATION_PID_LAST_WRITTEN_TIME,
		0x000000fdUL };
	uint8_t *data              = NULL;
	size_t idx                 = 0;
	size_t list_offset         = 0;
	size_t section_offset      = 48;
	size_t stream_size         = 1536;
	size_t value_offset        = 0;
	uint32_t number_of_props   = 30;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    stream_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     stream_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 0 ] = 0xff;
		data[ 1 ] = 0xfe;
	}
	else
	{
		data[ 0 ] = 0xfe;
		data[ 1 ] = 0xff;
	}
	olecf_test_data_set_uint16( &( data[ 2 ] ), 0, byte_order );
	olecf_test_data_set_uint32( &( data[ 4 ] ), 0x00020105UL, byte_order );

	if( memory_copy(
	     &( data[ 8 ] ),
	     summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint16( &( data[ 24 ] ), 1, byte_order );

	if( memory_copy(
	     &( data[ 28 ] ),
	     summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint32( &( data[ 44 ] ), (uint32_t) section_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset ] ), (uint32_t) ( stream_size - section_offset ), byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + 4 ] ), number_of_props, byte_order );

	list_offset  = section_offset + 8;
	value_offset = 8 + ( number_of_props * 8 );

	/* 2 x INT16_SIGNED (CODEPAGE + unknown)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_CODEPAGE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 1252, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000fcUL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 7, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* 5 x INT32_SIGNED
	 */
	for( idx = 0;
	     idx < 5;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), int32_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), (uint32_t) ( idx + 10 ), byte_order );
		list_offset  += 8;
		value_offset += 8;
	}
	/* 10 x STRING_ASCII
	 */
	for( idx = 0;
	     idx < 10;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), string_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_ASCII, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
		data[ section_offset + value_offset + 8 ]  = 'S';
		data[ section_offset + value_offset + 9 ]  = 't';
		data[ section_offset + value_offset + 10 ] = (uint8_t) ( '0' + idx );
		data[ section_offset + value_offset + 11 ] = 0;
		list_offset  += 8;
		value_offset += 12;
	}
	/* 5 x FILETIME
	 */
	for( idx = 0;
	     idx < 5;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), ft_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_FILETIME, byte_order );
		olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 0x01d0000000000000ULL + idx, byte_order );
		list_offset  += 8;
		value_offset += 12;
	}
	/* 2 x CLIPBOARD_FORMAT (THUMBNAIL + unknown)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_SUMMARY_INFORMATION_PID_THUMBNAIL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_CLIPBOARD_FORMAT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
	list_offset  += 8;
	value_offset += 12;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000fbUL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_CLIPBOARD_FORMAT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
	list_offset  += 8;
	value_offset += 12;

	/* 6 x extra types: BOOLEAN true, BOOLEAN false, UINT16, UINT32, INT64, UINT64
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f0UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BOOLEAN, byte_order );
	data[ section_offset + value_offset + 4 ] = 1;
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f1UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BOOLEAN, byte_order );
	data[ section_offset + value_offset + 4 ] = 0;
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f2UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 2000, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f3UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 30000UL, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f4UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_64BIT_SIGNED, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 400000ULL, byte_order );
	list_offset  += 8;
	value_offset += 12;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f5UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_64BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint64( &( data[ section_offset + value_offset + 4 ] ), 500000ULL, byte_order );

	*data_size = stream_size;

	return( data );
}

/* Generates a full DocumentSummaryInformation stream covering all PIDDSI_* IDs
 * Returns a newly allocated buffer if successful or NULL on error
 */
static uint8_t *olecf_test_data_generate_full_doc_summary_stream(
                 size_t *data_size,
                 uint8_t byte_order )
{
	uint8_t doc_summary_guid[ 16 ] = {
		0x02, 0xd5, 0xcd, 0xd5, 0x9c, 0x2e, 0x1b, 0x10,
		0x93, 0x97, 0x08, 0x00, 0x2b, 0x2c, 0xf9, 0xae };
	uint32_t int32_pids[ 8 ]       = {
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_BYTE_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_LINE_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_PARAGRAPH_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_SLIDE_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_NOTE_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_HIDDEN_SLIDE_COUNT,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_MMCLIP_COUNT,
		0x000000feUL };
	uint32_t bool_pids[ 3 ]        = {
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_SCALE,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_LINKS_DIRTY,
		0x000000fdUL };
	uint32_t string_pids[ 5 ]      = {
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_CATEGORY,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_PRESENTATION_TARGET,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_MANAGER,
		LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_COMPANY,
		0x000000fcUL };
	uint8_t *data                  = NULL;
	size_t idx                     = 0;
	size_t list_offset             = 0;
	size_t section_offset          = 48;
	size_t stream_size             = 1536;
	size_t value_offset            = 0;
	uint32_t number_of_props       = 23;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    stream_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     stream_size ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 0 ] = 0xff;
		data[ 1 ] = 0xfe;
	}
	else
	{
		data[ 0 ] = 0xfe;
		data[ 1 ] = 0xff;
	}
	olecf_test_data_set_uint16( &( data[ 2 ] ), 0, byte_order );
	olecf_test_data_set_uint32( &( data[ 4 ] ), 0x00020105UL, byte_order );

	if( memory_copy(
	     &( data[ 8 ] ),
	     doc_summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint16( &( data[ 24 ] ), 1, byte_order );

	if( memory_copy(
	     &( data[ 28 ] ),
	     doc_summary_guid,
	     16 ) == NULL )
	{
		memory_free(
		 data );

		return( NULL );
	}
	olecf_test_data_set_uint32( &( data[ 44 ] ), (uint32_t) section_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset ] ), (uint32_t) ( stream_size - section_offset ), byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + 4 ] ), number_of_props, byte_order );

	list_offset  = section_offset + 8;
	value_offset = 8 + ( number_of_props * 8 );

	/* 2 x INT16_SIGNED (CODEPAGE + unknown)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_CODEPAGE, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 1252, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000fbUL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_16BIT_SIGNED, byte_order );
	olecf_test_data_set_uint16( &( data[ section_offset + value_offset + 4 ] ), 9, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* 8 x INT32_SIGNED
	 */
	for( idx = 0;
	     idx < 8;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), int32_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_SIGNED, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), (uint32_t) ( idx + 100 ), byte_order );
		list_offset  += 8;
		value_offset += 8;
	}
	/* 3 x BOOLEAN
	 */
	for( idx = 0;
	     idx < 3;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), bool_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_BOOLEAN, byte_order );
		data[ section_offset + value_offset + 4 ] = (uint8_t) ( idx & 1 );
		list_offset  += 8;
		value_offset += 8;
	}
	/* 5 x STRING_ASCII
	 */
	for( idx = 0;
	     idx < 5;
	     idx++ )
	{
		olecf_test_data_set_uint32( &( data[ list_offset ] ), string_pids[ idx ], byte_order );
		olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_STRING_ASCII, byte_order );
		olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 4, byte_order );
		data[ section_offset + value_offset + 8 ]  = 'D';
		data[ section_offset + value_offset + 9 ]  = 's';
		data[ section_offset + value_offset + 10 ] = (uint8_t) ( '0' + idx );
		data[ section_offset + value_offset + 11 ] = 0;
		list_offset  += 8;
		value_offset += 12;
	}
	/* 2 x MULTI_VALUE_VARIANT (HEADING_PAIRS + unknown)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_HEADING_PAIRS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_MULTI_VALUE_VARIANT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000faUL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_MULTI_VALUE_VARIANT, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* 2 x MULTI_VALUE_STRING_ASCII (DOCUMENT_PARTS + unknown)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), LIBOLECF_DOCUMENT_SUMMARY_INFORMATION_PID_DOCUMENT_PARTS, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0, byte_order );
	list_offset  += 8;
	value_offset += 8;

	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f9UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_MULTI_VALUE_STRING_ASCII, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 0, byte_order );
	list_offset  += 8;
	value_offset += 8;

	/* 1 x default value type (UINT32)
	 */
	olecf_test_data_set_uint32( &( data[ list_offset ] ), 0x000000f8UL, byte_order );
	olecf_test_data_set_uint32( &( data[ list_offset + 4 ] ), (uint32_t) value_offset, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset ] ), LIBOLECF_VALUE_TYPE_INTEGER_32BIT_UNSIGNED, byte_order );
	olecf_test_data_set_uint32( &( data[ section_offset + value_offset + 4 ] ), 77, byte_order );

	*data_size = stream_size;

	return( data );
}

/* Generates an OLECF file containing full SummaryInformation and DocumentSummaryInformation streams
 * Returns a newly allocated buffer if successful or NULL on error
 */
uint8_t *olecf_test_data_generate_property_info_file(
          size_t *data_size,
          uint8_t byte_order )
{
	uint8_t signature[ 8 ]    = { 0xd0, 0xcf, 0x11, 0xe0, 0xa1, 0xb1, 0x1a, 0xe1 };
	uint8_t *data             = NULL;
	uint8_t *doc_summary_data = NULL;
	uint8_t *summary_data     = NULL;
	size_t dir_offset         = 1024;
	size_t doc_summary_size   = 0;
	size_t file_size          = 9 * 512;
	size_t index              = 0;
	size_t sat_offset         = 512;
	size_t summary_size       = 0;

	if( data_size == NULL )
	{
		return( NULL );
	}
	data = (uint8_t *) memory_allocate(
	                    file_size );

	if( data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     data,
	     0,
	     file_size ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     data,
	     signature,
	     8 ) == NULL )
	{
		goto on_error;
	}
	olecf_test_data_set_uint16( &( data[ 24 ] ), 0x003e, byte_order );
	olecf_test_data_set_uint16( &( data[ 26 ] ), 0x0003, byte_order );

	if( byte_order == LIBOLECF_ENDIAN_BIG )
	{
		data[ 28 ] = 0xff;
		data[ 29 ] = 0xfe;
	}
	else
	{
		data[ 28 ] = 0xfe;
		data[ 29 ] = 0xff;
	}
	olecf_test_data_set_uint16( &( data[ 30 ] ), 9, byte_order );
	olecf_test_data_set_uint16( &( data[ 32 ] ), 6, byte_order );
	olecf_test_data_set_uint32( &( data[ 44 ] ), 1, byte_order );
	olecf_test_data_set_uint32( &( data[ 48 ] ), 1, byte_order );
	olecf_test_data_set_uint32( &( data[ 56 ] ), 512, byte_order );
	olecf_test_data_set_uint32( &( data[ 60 ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ 64 ] ), 0, byte_order );
	olecf_test_data_set_uint32( &( data[ 68 ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ 72 ] ), 0, byte_order );
	olecf_test_data_set_uint32( &( data[ 76 ] ), 0, byte_order );

	for( index = 1;
	     index < 109;
	     index++ )
	{
		olecf_test_data_set_uint32(
		 &( data[ 76 + ( index * 4 ) ] ),
		 0xffffffffUL,
		 byte_order );
	}
	/* SAT in sector 0:
	 * 0: SAT, 1: Dir (end), 2->3->4: Summary (1536 B), 5->6->7: DocSummary (1536 B)
	 */
	for( index = 0;
	     index < 128;
	     index++ )
	{
		olecf_test_data_set_uint32(
		 &( data[ sat_offset + ( index * 4 ) ] ),
		 0xffffffffUL,
		 byte_order );
	}
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 0 * 4 ) ] ), 0xfffffffdUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 1 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 2 * 4 ) ] ), 3, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 3 * 4 ) ] ), 4, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 4 * 4 ) ] ), 0xfffffffeUL, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 5 * 4 ) ] ), 6, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 6 * 4 ) ] ), 7, byte_order );
	olecf_test_data_set_uint32( &( data[ sat_offset + ( 7 * 4 ) ] ), 0xfffffffeUL, byte_order );

	/* Directory entries in sector 1
	 */
	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 0 * 128 ) ] ),
	 "Root Entry",
	 LIBOLECF_ITEM_TYPE_ROOT_STORAGE,
	 1,
	 0xffffffffUL,
	 0xffffffffUL,
	 1,
	 0xfffffffeUL,
	 0,
	 0x01d0000000000000ULL,
	 0x01d0000010000000ULL,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 1 * 128 ) ] ),
	 "\005SummaryInformation",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 2,
	 0xffffffffUL,
	 2,
	 1536,
	 0,
	 0,
	 byte_order );

	olecf_test_data_set_directory_entry(
	 &( data[ dir_offset + ( 2 * 128 ) ] ),
	 "\005DocumentSummaryInformation",
	 LIBOLECF_ITEM_TYPE_STREAM,
	 0,
	 0xffffffffUL,
	 0xffffffffUL,
	 0xffffffffUL,
	 5,
	 1536,
	 0,
	 0,
	 byte_order );

	summary_data = olecf_test_data_generate_full_summary_stream(
	                &summary_size,
	                byte_order );

	if( summary_data == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( data[ 512 + ( 2 * 512 ) ] ),
	     summary_data,
	     summary_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 summary_data );

	summary_data = NULL;

	doc_summary_data = olecf_test_data_generate_full_doc_summary_stream(
	                    &doc_summary_size,
	                    byte_order );

	if( doc_summary_data == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( data[ 512 + ( 5 * 512 ) ] ),
	     doc_summary_data,
	     doc_summary_size ) == NULL )
	{
		goto on_error;
	}
	memory_free(
	 doc_summary_data );

	doc_summary_data = NULL;

	*data_size = file_size;

	return( data );

on_error:
	if( doc_summary_data != NULL )
	{
		memory_free(
		 doc_summary_data );
	}
	if( summary_data != NULL )
	{
		memory_free(
		 summary_data );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( NULL );
}

/* Writes the full property info synthetic OLECF file to disk
 * Returns 1 if successful or -1 on error
 */
int olecf_test_data_write_property_info_file(
     const char *filename,
     uint8_t byte_order )
{
	FILE *file_stream = NULL;
	uint8_t *data     = NULL;
	size_t data_size  = 0;
	size_t write_size = 0;

	if( filename == NULL )
	{
		return( -1 );
	}
	data = olecf_test_data_generate_property_info_file(
	        &data_size,
	        byte_order );

	if( data == NULL )
	{
		return( -1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		memory_free(
		 data );

		return( -1 );
	}
	write_size = file_stream_write(
	              file_stream,
	              data,
	              data_size );

	file_stream_close(
	 file_stream );

	memory_free(
	 data );

	if( write_size != data_size )
	{
		return( -1 );
	}
	return( 1 );
}
