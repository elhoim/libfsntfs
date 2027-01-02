/*
 * Functions for testing
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if !defined( _FSNTFS_TEST_FUNCTIONS_H )
#define _FSNTFS_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

int fsntfs_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int fsntfs_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int fsntfs_test_system_string_copy_from_64_bit_in_decimal(
     const system_character_t *string,
     size_t string_size,
     uint64_t *value_64bit,
     libcerror_error_t **error );

int fsntfs_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int fsntfs_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error );

int fsntfs_test_build_synthetic_ntfs_volume(
     uint8_t *volume_data,
     size_t volume_data_size );

/* The size of the synthetic NTFS volume with additional features
 */
#define FSNTFS_TEST_FEATURE_VOLUME_SIZE		65536

/* The offset and size of the $MFT of the synthetic NTFS volume with additional features
 */
#define FSNTFS_TEST_FEATURE_VOLUME_MFT_OFFSET	4096
#define FSNTFS_TEST_FEATURE_VOLUME_MFT_SIZE	12288

int fsntfs_test_build_synthetic_ntfs_volume_with_features(
     uint8_t *volume_data,
     size_t volume_data_size );

void fsntfs_test_synthetic_ntfs_volume_use_regular_data(
      uint8_t *volume_data );

extern int fsntfs_test_file_io_open_attempts_before_fail;

extern int fsntfs_test_file_io_read_attempts_before_fail;

extern int fsntfs_test_file_io_seek_attempts_before_fail;

extern int fsntfs_test_file_io_close_attempts_before_fail;

extern int fsntfs_test_file_io_is_open_attempts_before_fail;

int fsntfs_test_open_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

int fsntfs_test_create_temp_file(
     char *filename,
     size_t filename_size,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSNTFS_TEST_FUNCTIONS_H ) */

