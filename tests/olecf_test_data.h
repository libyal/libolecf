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

#if !defined( _OLECF_TEST_DATA_H )
#define _OLECF_TEST_DATA_H

#include <common.h>
#include <types.h>

#if defined( __cplusplus )
extern "C" {
#endif

uint8_t *olecf_test_data_generate_summary_information_stream(
          size_t *data_size,
          uint8_t byte_order );

uint8_t *olecf_test_data_generate_document_summary_information_stream(
          size_t *data_size,
          uint8_t byte_order );

uint8_t *olecf_test_data_generate_compound_object_stream(
          size_t *data_size,
          uint8_t byte_order,
          uint32_t clipboard_size_value );

uint8_t *olecf_test_data_generate_file(
          size_t *data_size,
          uint8_t byte_order );

int olecf_test_data_write_file(
     const char *filename,
     uint8_t byte_order );

uint8_t *olecf_test_data_generate_property_info_file(
          size_t *data_size,
          uint8_t byte_order );

int olecf_test_data_write_property_info_file(
     const char *filename,
     uint8_t byte_order );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _OLECF_TEST_DATA_H ) */
