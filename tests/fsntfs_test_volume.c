/*
 * Library volume type test program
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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_functions.h"
#include "fsntfs_test_getopt.h"
#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_rwlock.h"

#include "../libfsntfs/libfsntfs_directory_entry.h"
#include "../libfsntfs/libfsntfs_mft_entry.h"
#include "../libfsntfs/libfsntfs_mft_metadata_file.h"
#include "../libfsntfs/libfsntfs_volume.h"
#include "../libfsntfs/libfsntfs_io_handle.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsntfs_test_volume generate verbose output
#define FSNTFS_TEST_VOLUME_VERBOSE
 */

#if !defined( LIBFSNTFS_HAVE_BFIO )

LIBFSNTFS_EXTERN \
int libfsntfs_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBFSNTFS_EXTERN \
int libfsntfs_volume_open_file_io_handle(
     libfsntfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsntfs_error_t **error );

#endif /* !defined( LIBFSNTFS_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_volume_open_source(
     libfsntfs_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsntfs_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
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
	if( libfsntfs_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libfsntfs_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libfsntfs_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_volume_close_source(
     libfsntfs_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "fsntfs_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libfsntfs_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libfsntfs_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsntfs_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsntfs_volume_t *volume      = NULL;
	int result                      = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

#if defined( HAVE_FSNTFS_TEST_MEMORY ) && defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
	number_of_malloc_fail_tests += 1;
#endif

	/* Test regular cases
	 */
	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_initialize(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume = (libfsntfs_volume_t *) 0x12345678UL;

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

/* TODO determine why HAVE_PROFILER causes tests to be fail
 */
#if defined( HAVE_FSNTFS_TEST_MEMORY ) && !defined( HAVE_PROFILER )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsntfs_volume_initialize with malloc failing
		 */
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_volume_initialize(
		          &volume,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsntfs_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSNTFS_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfsntfs_volume_initialize with memset failing
		 */
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = libfsntfs_volume_initialize(
		          &volume,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libfsntfs_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSNTFS_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_volume_free function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsntfs_volume_free(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_open function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error   = NULL;
	libfsntfs_volume_t *volume = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = fsntfs_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsntfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_open(
	          NULL,
	          narrow_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open(
	          volume,
	          NULL,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open(
	          volume,
	          narrow_source,
	          -1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsntfs_volume_open(
	          volume,
	          narrow_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsntfs_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error   = NULL;
	libfsntfs_volume_t *volume = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = fsntfs_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsntfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_wide(
	          volume,
	          NULL,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsntfs_volume_open_wide(
	          volume,
	          wide_source,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsntfs_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsntfs_volume_t *volume       = NULL;
	size_t string_length             = 0;
	int result                       = 0;

        FSNTFS_TEST_ASSERT_IS_NOT_NULL(
         "source",
         source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        FSNTFS_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        FSNTFS_TEST_ASSERT_IS_NULL(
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
	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        FSNTFS_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

        FSNTFS_TEST_ASSERT_IS_NULL(
         "error",
         error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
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

/* Tests the libfsntfs_volume_close function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsntfs_volume_close(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_open and libfsntfs_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error   = NULL;
	libfsntfs_volume_t *volume = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsntfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSNTFS_OPEN_READ,
	          &error );
#else
	result = libfsntfs_volume_open(
	          volume,
	          source,
	          LIBFSNTFS_OPEN_READ,
	          &error );
#endif

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_close(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsntfs_volume_open_wide(
	          volume,
	          source,
	          LIBFSNTFS_OPEN_READ,
	          &error );
#else
	result = libfsntfs_volume_open(
	          volume,
	          source,
	          LIBFSNTFS_OPEN_READ,
	          &error );
#endif

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_close(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_signal_abort(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_signal_abort(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_signal_abort(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_bytes_per_sector(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error  = NULL;
	uint16_t bytes_per_sector = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_bytes_per_sector(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_cluster_block_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_cluster_block_size(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error    = NULL;
	size32_t cluster_block_size = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_cluster_block_size(
	          volume,
	          &cluster_block_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_cluster_block_size(
	          NULL,
	          &cluster_block_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_cluster_block_size(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_mft_entry_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_mft_entry_size(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size32_t mft_entry_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_mft_entry_size(
	          volume,
	          &mft_entry_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_mft_entry_size(
	          NULL,
	          &mft_entry_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_mft_entry_size(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_index_entry_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_index_entry_size(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error  = NULL;
	size32_t index_entry_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_index_entry_size(
	          volume,
	          &index_entry_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_index_entry_size(
	          NULL,
	          &index_entry_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_index_entry_size(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_utf8_name_size(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf8_name_size    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_utf8_name_size(
	          volume,
	          &utf8_name_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf8_name_size(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_utf8_name(
     libfsntfs_volume_t *volume )
{
	uint8_t utf8_name[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_utf8_name(
	          NULL,
	          utf8_name,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          NULL,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_utf16_name_size(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size_t utf16_name_size   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_utf16_name_size(
	          volume,
	          &utf16_name_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name_size(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_utf16_name(
     libfsntfs_volume_t *volume )
{
	uint16_t utf16_name[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_utf16_name(
	          NULL,
	          utf16_name,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name(
	          volume,
	          NULL,
	          512,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_flags function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_flags(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint16_t flags           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_flags(
	          volume,
	          &flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_flags(
	          NULL,
	          &flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_flags(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_serial_number function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_serial_number(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint64_t serial_number   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_serial_number(
	          volume,
	          &serial_number,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_serial_number(
	          NULL,
	          &serial_number,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_serial_number(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_number_of_file_entries function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_number_of_file_entries(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error        = NULL;
	uint64_t number_of_file_entries = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_number_of_file_entries(
	          volume,
	          &number_of_file_entries,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_number_of_file_entries(
	          NULL,
	          &number_of_file_entries,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_number_of_file_entries(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_file_entry_by_index function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_file_entry_by_index(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error           = NULL;
	libfsntfs_file_entry_t *file_entry = NULL;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          0,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          NULL,
	          0,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          0xffffffffffffffffUL,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsntfs_file_entry_t *) 0x12345678UL;

	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          0,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests the libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_internal_volume_get_mft_and_directory_entry_by_utf8_path(
     libfsntfs_volume_t *volume )
{
	uint8_t utf8_path[ 6 ]                       = { '\\', '$', 'M', 'F', 'T', 0 };
	libcerror_error_t *error                     = NULL;
	libfsntfs_directory_entry_t *directory_entry = NULL;
	libfsntfs_mft_entry_t *mft_entry             = NULL;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf8_path,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "mft_entry",
	 mft_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          NULL,
	          utf8_path,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          NULL,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf8_path,
	          (size_t) SSIZE_MAX + 1,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf8_path,
	          5,
	          NULL,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf8_path,
	          5,
	          &mft_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	directory_entry = (libfsntfs_directory_entry_t *) 0x12345678UL;

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf8_path,
	          5,
	          &mft_entry,
	          NULL,
	          &error );

	directory_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( directory_entry != NULL )
	{
		libfsntfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

/* Tests the libfsntfs_volume_get_file_entry_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_file_entry_by_utf8_path(
     libfsntfs_volume_t *volume )
{
	uint8_t utf8_path[ 6 ]             = { '\\', '$', 'M', 'F', 'T', 0 };
	libcerror_error_t *error           = NULL;
	libfsntfs_file_entry_t *file_entry = NULL;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          NULL,
	          utf8_path,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          NULL,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path,
	          5,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsntfs_file_entry_t *) 0x12345678UL;

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path,
	          5,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests the libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_internal_volume_get_mft_and_directory_entry_by_utf16_path(
     libfsntfs_volume_t *volume )
{
	uint16_t utf16_path[ 6 ]                     = { '\\', '$', 'M', 'F', 'T', 0 };
	libcerror_error_t *error                     = NULL;
	libfsntfs_directory_entry_t *directory_entry = NULL;
	libfsntfs_mft_entry_t *mft_entry             = NULL;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf16_path,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "mft_entry",
	 mft_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_directory_entry_free(
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          NULL,
	          utf16_path,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          NULL,
	          5,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf16_path,
	          (size_t) SSIZE_MAX + 1,
	          &mft_entry,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf16_path,
	          5,
	          NULL,
	          &directory_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf16_path,
	          5,
	          &mft_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	directory_entry = (libfsntfs_directory_entry_t *) 0x12345678UL;

	result = libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path(
	          (libfsntfs_internal_volume_t *) volume,
	          utf16_path,
	          5,
	          &mft_entry,
	          NULL,
	          &error );

	directory_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( directory_entry != NULL )
	{
		libfsntfs_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the volume functions with invalid arguments and internal values
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_invalid_internal_values(
     void )
{
	uint8_t utf8_name[ 64 ];
	uint16_t utf16_name[ 64 ];
	uint16_t utf16_path[ 16 ] = { '\\', 's', 'u', 'b', '\\', '\\', 'c', 'h', 'i', 'l', 'd', '.', 't', 'x', 't', 0 };

	libfsntfs_internal_volume_t *internal_volume        = NULL;
	libbfio_handle_t *file_io_handle                    = NULL;
	libcerror_error_t *error                            = NULL;
	libfsntfs_volume_t *volume                          = NULL;
	uint8_t *volume_data                                = NULL;
	libbfio_handle_t *handle                            = NULL;
	libfsntfs_attribute_t *attribute                    = NULL;
	libfsntfs_attribute_t *volume_information_attribute = NULL;
	libfsntfs_attribute_t *volume_name_attribute        = NULL;
	libfsntfs_file_entry_t *file_entry                  = NULL;
	libfsntfs_file_system_t *file_system                = NULL;
	libfsntfs_io_handle_t *io_handle                    = NULL;
	libfsntfs_mft_entry_t *mft_entry                    = NULL;
	libfsntfs_usn_change_journal_t *usn_change_journal  = NULL;
	libfsntfs_volume_header_t *volume_header            = NULL;
	size_t size                                         = 0;
	uint16_t value_16bit                                = 0;
	uint8_t major_version                               = 0;
	uint8_t minor_version                               = 0;
	int result                                          = 0;
	int attribute_index                                 = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume = (libfsntfs_internal_volume_t *) volume;

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libfsntfs_volume_signal_abort(
	          volume,
	          &error );

	internal_volume->io_handle = io_handle;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open(
	          volume,
	          "name",
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open(
	          volume,
	          "name",
	          LIBFSNTFS_ACCESS_FLAG_READ | LIBFSNTFS_ACCESS_FLAG_WRITE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The arguments are checked after whether the volume is already open
	 */
	handle = internal_volume->file_io_handle;
	internal_volume->file_io_handle = NULL;

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_ACCESS_FLAG_READ | LIBFSNTFS_ACCESS_FLAG_WRITE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->file_io_handle = handle;

	result = libfsntfs_internal_volume_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libfsntfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle = io_handle;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	volume_header = internal_volume->volume_header;
	internal_volume->volume_header = NULL;

	result = libfsntfs_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->volume_header = volume_header;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_volume_information_attribute(
	          NULL,
	          &attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_volume_information_attribute(
	          internal_volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_system = internal_volume->file_system;
	mft_entry   = internal_volume->volume_mft_entry;
	internal_volume->volume_mft_entry = NULL;
	internal_volume->file_system      = NULL;

	result = libfsntfs_internal_volume_get_volume_information_attribute(
	          internal_volume,
	          &attribute,
	          &error );

	internal_volume->file_system      = file_system;
	internal_volume->volume_mft_entry = mft_entry;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_volume_name_attribute(
	          NULL,
	          &attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_internal_volume_get_volume_name_attribute(
	          internal_volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_system = internal_volume->file_system;
	mft_entry   = internal_volume->volume_mft_entry;
	internal_volume->volume_mft_entry = NULL;
	internal_volume->file_system      = NULL;

	result = libfsntfs_internal_volume_get_volume_name_attribute(
	          internal_volume,
	          &attribute,
	          &error );

	internal_volume->file_system      = file_system;
	internal_volume->volume_mft_entry = mft_entry;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_flags(
	          volume,
	          &value_16bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume_information_attribute = internal_volume->volume_information_attribute;
	internal_volume->volume_information_attribute = NULL;

	mft_entry = internal_volume->volume_mft_entry;
	attribute_index = mft_entry->volume_information_attribute_index;
	mft_entry->volume_information_attribute_index = 100;

	result = libfsntfs_volume_get_flags(
	          volume,
	          &value_16bit,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mft_entry->volume_information_attribute_index = -1;

	result = libfsntfs_volume_get_flags(
	          volume,
	          &value_16bit,
	          &error );

	mft_entry->volume_information_attribute_index = attribute_index;
	internal_volume->volume_information_attribute = volume_information_attribute;

	volume_information_attribute = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	volume_name_attribute = internal_volume->volume_name_attribute;
	internal_volume->volume_name_attribute = NULL;

	mft_entry = internal_volume->volume_mft_entry;
	attribute_index = mft_entry->volume_name_attribute_index;
	mft_entry->volume_name_attribute_index = 100;

	result = libfsntfs_volume_get_utf8_name_size(
	          volume,
	          &size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          utf8_name,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name_size(
	          volume,
	          &size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_utf16_name(
	          volume,
	          utf16_name,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mft_entry->volume_name_attribute_index = -1;

	result = libfsntfs_volume_get_utf8_name_size(
	          volume,
	          &size,
	          &error );

	mft_entry->volume_name_attribute_index = attribute_index;
	internal_volume->volume_name_attribute = volume_name_attribute;

	volume_name_attribute = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_entry = (libfsntfs_file_entry_t *) 0x12345678UL;

	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          0,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsntfs_file_entry_t *) 0x12345678UL;

	result = libfsntfs_volume_get_root_directory(
	          volume,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "\\\xff",
	          2,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "\\sub\\\\child.txt",
	          15,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          15,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_system = internal_volume->file_system;
	internal_volume->file_system = NULL;

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          15,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_usn_change_journal(
	          volume,
	          &usn_change_journal,
	          &error );

	internal_volume->file_system = file_system;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	handle = internal_volume->file_io_handle;
	internal_volume->file_io_handle = NULL;

	result = libfsntfs_volume_close(
	          volume,
	          &error );

	internal_volume->file_io_handle = handle;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		/* Restore the values, so that they are freed
		 */
		if( handle != NULL )
		{
			internal_volume->file_io_handle = handle;
		}
		if( file_system != NULL )
		{
			internal_volume->file_system = file_system;
		}
		if( volume_information_attribute != NULL )
		{
			internal_volume->volume_information_attribute = volume_information_attribute;
		}
		if( volume_name_attribute != NULL )
		{
			internal_volume->volume_name_attribute = volume_name_attribute;
		}
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests opening and closing a volume with a failing file IO handle
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_failing_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsntfs_volume_t *volume       = NULL;
	uint8_t *volume_data             = NULL;
	int result                       = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_open_failing_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsntfs_test_file_io_is_open_attempts_before_fail = 0;

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	fsntfs_test_file_io_is_open_attempts_before_fail = -1;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	fsntfs_test_file_io_open_attempts_before_fail = 0;

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	fsntfs_test_file_io_open_attempts_before_fail = -1;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fsntfs_test_file_io_close_attempts_before_fail = 0;

	result = libfsntfs_volume_close(
	          volume,
	          &error );

	fsntfs_test_file_io_close_attempts_before_fail = -1;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	fsntfs_test_file_io_is_open_attempts_before_fail = -1;
	fsntfs_test_file_io_open_attempts_before_fail    = -1;
	fsntfs_test_file_io_close_attempts_before_fail   = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

/* Tests the libfsntfs_volume_get_file_entry_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_file_entry_by_utf16_path(
     libfsntfs_volume_t *volume )
{
	uint16_t utf16_path[ 6 ]           = { '\\', '$', 'M', 'F', 'T', 0 };
	libcerror_error_t *error           = NULL;
	libfsntfs_file_entry_t *file_entry = NULL;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_path,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          NULL,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          5,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file_entry = (libfsntfs_file_entry_t *) 0x12345678UL;

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_path,
	          5,
	          &file_entry,
	          &error );

	file_entry = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_volume_get_root_directory function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_root_directory(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error               = NULL;
	libfsntfs_file_entry_t *root_directory = 0;
	int result                             = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "root_directory",
	 root_directory );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_free(
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_root_directory(
	          NULL,
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_root_directory(
	          volume,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "root_directory",
	 root_directory );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( root_directory != NULL )
	{
		libfsntfs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_volume_get_usn_change_journal function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_usn_change_journal(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error                           = NULL;
	libfsntfs_usn_change_journal_t *usn_change_journal = 0;
	int result                                         = 0;
	int usn_change_journal_is_set                      = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_usn_change_journal(
	          volume,
	          &usn_change_journal,
	          &error );

	FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	usn_change_journal_is_set = result;

	if( usn_change_journal_is_set != 0 )
	{
		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
		 "usn_change_journal",
		 usn_change_journal );

		result = libfsntfs_usn_change_journal_free(
		          &usn_change_journal,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libfsntfs_volume_get_usn_change_journal(
	          NULL,
	          &usn_change_journal,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "usn_change_journal",
	 usn_change_journal );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( usn_change_journal_is_set != 0 )
	{
		result = libfsntfs_volume_get_usn_change_journal(
		          volume,
		          NULL,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "usn_change_journal",
		 usn_change_journal );

		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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
	if( usn_change_journal != NULL )
	{
		libfsntfs_usn_change_journal_free(
		 &usn_change_journal,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_volume_has_bitlocker_drive_encryption function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_has_bitlocker_drive_encryption(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_has_bitlocker_drive_encryption(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_has_bitlocker_drive_encryption(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_has_volume_shadow_snapshots function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_has_volume_shadow_snapshots(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_has_volume_shadow_snapshots(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_has_volume_shadow_snapshots(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfsntfs_volume_get_version function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_get_version(
     libfsntfs_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint8_t major_version    = 0;
	uint8_t minor_version    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsntfs_volume_get_version(
	          volume,
	          &major_version,
	          &minor_version,
	          &error );

	FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_volume_get_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_version(
	          volume,
	          NULL,
	          &minor_version,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_get_version(
	          volume,
	          &major_version,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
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

/* Exercises file entries, sub-entries, ADS, security descriptor, reparse point,
 * path hints, and data streams on the synthetic NTFS volume
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_synthetic_file_entries(
     libfsntfs_volume_t *volume )
{
	uint8_t buffer[ 128 ];
	uint8_t utf8_path_sub[ 15 ] = { '\\', 's', 'u', 'b', '\\', 'c', 'h', 'i', 'l', 'd', '.', 't', 'x', 't', 0 };
	uint8_t utf8_path_test[ 10 ] = { '\\', 't', 'e', 's', 't', '.', 't', 'x', 't', 0 };
	uint8_t utf8_ads_name[ 4 ]  = { 'a', 'd', 's', 0 };
	uint16_t utf16_ads_name[ 4 ] = { 'a', 'd', 's', 0 };
	uint16_t utf16_buffer[ 128 ];
	uint16_t utf16_sub_name[ 9 ] = { 't', 'e', 's', 't', '.', 't', 'x', 't', 0 };

	libcerror_error_t *error                = NULL;
	libfsntfs_attribute_t *attribute        = NULL;
	libfsntfs_data_stream_t *data_stream    = NULL;
	libfsntfs_file_entry_t *file_entry      = NULL;
	libfsntfs_file_entry_t *root_directory  = NULL;
	libfsntfs_file_entry_t *sub_file_entry  = NULL;
	size64_t data_size                      = 0;
	size64_t extent_size                    = 0;
	size64_t i30_size                       = 0;
	size_t string_size                      = 0;
	ssize_t read_count                      = 0;
	off64_t extent_offset                   = 0;
	off64_t offset                          = 0;
	uint64_t i30_file_reference             = 0;
	uint64_t i30_time                       = 0;
	uint32_t extent_flags                   = 0;
	uint32_t i30_file_attribute_flags       = 0;
	int attribute_index                     = 0;
	int number_of_ads                       = 0;
	int number_of_attributes                = 0;
	int number_of_extents                   = 0;
	int number_of_sub_entries               = 0;
	int result                              = 0;

	/* Open root directory and enumberate sub file entries
	 */
	result = libfsntfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_has_directory_entries_index(
	          root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_number_of_sub_file_entries(
	          root_directory,
	          &number_of_sub_entries,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_entries",
	 number_of_sub_entries,
	 4 );

	result = libfsntfs_file_entry_get_sub_file_entry_by_index(
	          root_directory,
	          0,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_directory,
	          &( utf8_path_test[ 1 ] ),
	          8,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_directory,
	          utf16_sub_name,
	          8,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Open nested path \sub\child.txt to exercise multi-level path traversal
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path_sub,
	          14,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Open \test.txt and exercise all properties, ADS, reparse point, SD, path hint, and data stream
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path_test,
	          9,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Path hints (exercises libfsntfs_file_system_get_path_hint; attribute 1 is $FILE_NAME)
	 */
	result = libfsntfs_file_entry_get_utf8_path_hint_size(
	          file_entry,
	          1,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf8_path_hint(
	          file_entry,
	          1,
	          buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf16_path_hint_size(
	          file_entry,
	          1,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf16_path_hint(
	          file_entry,
	          1,
	          utf16_buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Symbolic link target (from reparse point)
	 */
	result = libfsntfs_file_entry_get_utf8_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf8_symbolic_link_target(
	          file_entry,
	          buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf16_symbolic_link_target_size(
	          file_entry,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_utf16_symbolic_link_target(
	          file_entry,
	          utf16_buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Security descriptor lookup via $Secure ($SII/$SDS)
	 */
	result = libfsntfs_file_entry_get_security_descriptor_size(
	          file_entry,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 100 );

	result = libfsntfs_file_entry_get_security_descriptor(
	          file_entry,
	          buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Attributes enumberation
	 */
	result = libfsntfs_file_entry_get_number_of_attributes(
	          file_entry,
	          &number_of_attributes,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( attribute_index = 0;
	     attribute_index < number_of_attributes;
	     attribute_index++ )
	{
		result = libfsntfs_file_entry_get_attribute_by_index(
		          file_entry,
		          attribute_index,
		          &attribute,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_attribute_free(
		          &attribute,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Alternate data streams
	 */
	result = libfsntfs_file_entry_get_number_of_alternate_data_streams(
	          file_entry,
	          &number_of_ads,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_ads",
	 number_of_ads,
	 1 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_index(
	          file_entry,
	          0,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_data_stream_free(
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf8_name(
	          file_entry,
	          utf8_ads_name,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf16_name(
	          file_entry,
	          utf16_ads_name,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name(
	          file_entry,
	          utf8_ads_name,
	          3,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_data_stream_free(
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf16_name(
	          file_entry,
	          utf16_ads_name,
	          3,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_data_stream_free(
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Default data stream read, seek, size, offset, extents
	 */
	result = libfsntfs_file_entry_get_size(
	          file_entry,
	          &data_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "data_size",
	 data_size,
	 (uint64_t) 11 );

	read_count = libfsntfs_file_entry_read_buffer(
	              file_entry,
	              buffer,
	              11,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 11 );

	result = libfsntfs_file_entry_get_offset(
	          file_entry,
	          &offset,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	offset = libfsntfs_file_entry_seek_offset(
	          file_entry,
	          0,
	          SEEK_SET,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	read_count = libfsntfs_file_entry_read_buffer_at_offset(
	              file_entry,
	              buffer,
	              5,
	              0,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 5 );

	result = libfsntfs_file_entry_get_number_of_extents(
	          file_entry,
	          &number_of_extents,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( number_of_extents > 0 )
	{
		result = libfsntfs_file_entry_get_extent_by_index(
		          file_entry,
		          0,
		          &extent_offset,
		          &extent_size,
		          &extent_flags,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test is_corrupted, is_symbolic_link, and i30 getters on sub entry and symlink entry (MFT 11)
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path_test,
	          9,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_is_corrupted(
	          file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_is_corrupted(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_is_symbolic_link(
	          file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_is_symbolic_link(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_i30_entry(
	          file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_has_i30_entry(
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_file_reference(
	          file_entry,
	          &i30_file_reference,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_get_i30_file_reference(
	          NULL,
	          &i30_file_reference,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_file_reference(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_creation_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_creation_time(
	          NULL,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_creation_time(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_modification_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_modification_time(
	          NULL,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_access_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_access_time(
	          NULL,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_access_time(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_entry_modification_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_entry_modification_time(
	          NULL,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_entry_modification_time(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_size(
	          file_entry,
	          &i30_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_size(
	          NULL,
	          &i30_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_size(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_file_attribute_flags(
	          file_entry,
	          &i30_file_attribute_flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_i30_file_attribute_flags(
	          NULL,
	          &i30_file_attribute_flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_i30_file_attribute_flags(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test entry without $I30 directory entry and without symbolic link (MFT entry 5)
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          5,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_is_symbolic_link(
	          file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_file_entry_has_i30_entry(
	          file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_file_reference(
	          file_entry,
	          &i30_file_reference,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_creation_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_modification_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_access_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_entry_modification_time(
	          file_entry,
	          &i30_time,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_size(
	          file_entry,
	          &i30_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_i30_file_attribute_flags(
	          file_entry,
	          &i30_file_attribute_flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on file_entry path hints, security descriptor, ADS, sub-entries, and attributes
	 */
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          utf8_path_test,
	          9,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Path hint error cases
	 */
	result = libfsntfs_file_entry_get_utf8_path_hint_size(
	          NULL,
	          1,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint_size(
	          file_entry,
	          1,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint_size(
	          file_entry,
	          -1,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint_size(
	          file_entry,
	          99,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint(
	          NULL,
	          1,
	          buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint(
	          file_entry,
	          1,
	          NULL,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf8_path_hint(
	          file_entry,
	          1,
	          buffer,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf16_path_hint_size(
	          NULL,
	          1,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf16_path_hint_size(
	          file_entry,
	          1,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf16_path_hint(
	          NULL,
	          1,
	          utf16_buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf16_path_hint(
	          file_entry,
	          1,
	          NULL,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_utf16_path_hint(
	          file_entry,
	          1,
	          utf16_buffer,
	          1,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Security descriptor error cases
	 */
	result = libfsntfs_file_entry_get_security_descriptor_size(
	          NULL,
	          &string_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_security_descriptor_size(
	          file_entry,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_security_descriptor(
	          NULL,
	          buffer,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_security_descriptor(
	          file_entry,
	          NULL,
	          128,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_security_descriptor(
	          file_entry,
	          buffer,
	          4,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* ADS error cases and missing-name lookups
	 */
	result = libfsntfs_file_entry_get_alternate_data_stream_by_index(
	          NULL,
	          0,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_index(
	          file_entry,
	          99,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf8_name(
	          NULL,
	          utf8_ads_name,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf8_name(
	          file_entry,
	          NULL,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf8_name(
	          file_entry,
	          (uint8_t *) "nope",
	          4,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf16_name(
	          NULL,
	          utf16_ads_name,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf16_name(
	          file_entry,
	          NULL,
	          3,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_has_alternate_data_stream_by_utf16_name(
	          file_entry,
	          utf16_sub_name,
	          8,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name(
	          NULL,
	          utf8_ads_name,
	          3,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name(
	          file_entry,
	          utf8_ads_name,
	          3,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name(
	          file_entry,
	          (uint8_t *) "nope",
	          4,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf16_name(
	          NULL,
	          utf16_ads_name,
	          3,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf16_name(
	          file_entry,
	          utf16_ads_name,
	          3,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf16_name(
	          file_entry,
	          utf16_sub_name,
	          8,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Sub file entry error cases on non-directory
	 */
	result = libfsntfs_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (uint8_t *) "x",
	          1,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf8_name(
	          file_entry,
	          (uint8_t *) "x",
	          1,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_sub_name,
	          8,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_sub_name,
	          8,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf16_name(
	          file_entry,
	          utf16_sub_name,
	          8,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Attribute error cases
	 */
	result = libfsntfs_file_entry_get_attribute_by_index(
	          NULL,
	          0,
	          &attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_attribute_by_index(
	          file_entry,
	          0,
	          NULL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_attribute_by_index(
	          file_entry,
	          99,
	          &attribute,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root directory sub-entry missing lookup & out-of-bounds index
	 */
	result = libfsntfs_volume_get_root_directory(
	          volume,
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_sub_file_entry_by_index(
	          root_directory,
	          99,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf8_name(
	          root_directory,
	          (uint8_t *) "nonexistent.txt",
	          15,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_get_sub_file_entry_by_utf16_name(
	          root_directory,
	          utf16_ads_name,
	          3,
	          &sub_file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_file_entry_free(
	          &root_directory,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Enumerate attributes on all MFT entries 0..11 to exercise attribute value readers
	 */
	for( number_of_sub_entries = 0;
	     number_of_sub_entries < 12;
	     number_of_sub_entries++ )
	{
		result = libfsntfs_volume_get_file_entry_by_index(
		          volume,
		          (uint64_t) number_of_sub_entries,
		          &file_entry,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_file_entry_get_number_of_attributes(
		          file_entry,
		          &number_of_attributes,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( attribute_index = 0;
		     attribute_index < number_of_attributes;
		     attribute_index++ )
		{
			result = libfsntfs_file_entry_get_attribute_by_index(
			          file_entry,
			          attribute_index,
			          &attribute,
			          &error );

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libfsntfs_attribute_free(
			          &attribute,
			          &error );

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libfsntfs_file_entry_free(
		          &file_entry,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Exercise UTF-16 nested path, root path, missing path, and relative path on volume
	 */
	utf16_buffer[ 0 ]  = '\\';
	utf16_buffer[ 1 ]  = 's';
	utf16_buffer[ 2 ]  = 'u';
	utf16_buffer[ 3 ]  = 'b';
	utf16_buffer[ 4 ]  = '\\';
	utf16_buffer[ 5 ]  = 'c';
	utf16_buffer[ 6 ]  = 'h';
	utf16_buffer[ 7 ]  = 'i';
	utf16_buffer[ 8 ]  = 'l';
	utf16_buffer[ 9 ]  = 'd';
	utf16_buffer[ 10 ] = '.';
	utf16_buffer[ 11 ] = 't';
	utf16_buffer[ 12 ] = 'x';
	utf16_buffer[ 13 ] = 't';
	utf16_buffer[ 14 ] = 0;

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_buffer,
	          14,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          utf16_buffer,
	          1,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_file_entry_by_utf16_path(
	          volume,
	          &( utf16_buffer[ 1 ] ),
	          13,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "\\",
	          1,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "no_leading_slash",
	          16,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "\\sub\\missing.txt",
	          16,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attribute != NULL )
	{
		libfsntfs_attribute_free(
		 &attribute,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfsntfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( root_directory != NULL )
	{
		libfsntfs_file_entry_free(
		 &root_directory,
		 NULL );
	}
	return( 0 );
}

/* Tests volume open_file_io_handle and operations with corrupt data and malloc failures
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_synthetic_error_and_memory_paths(
     void )
{
	uint8_t corrupt_data[ 32768 ];
	uint8_t synthetic_data[ 32768 ];
#if defined( HAVE_FSNTFS_TEST_MEMORY )
	uint16_t utf16_path[ 15 ] = { '\\', 's', 'u', 'b', '\\', 'c', 'h', 'i', 'l', 'd', '.', 't', 'x', 't', 0 };
#endif

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libfsntfs_attribute_t *attribute     = NULL;
	libfsntfs_data_stream_t *data_stream = NULL;
	libfsntfs_file_entry_t *file_entry   = NULL;
	libfsntfs_volume_t *volume           = NULL;
	void *copy_result                    = NULL;
	int result                           = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	size_t string_size                   = 0;
	int test_number                      = 0;
#endif

	result = fsntfs_test_build_synthetic_ntfs_volume(
	          synthetic_data,
	          32768 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_file_io_handle with bad volume header signature
	 */
	copy_result = memory_copy(
	               corrupt_data,
	               synthetic_data,
	               32768 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "copy_result",
	 copy_result );

	corrupt_data[ 3 ] = 'X';

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          corrupt_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_file_io_handle with corrupted $MFT signature
	 */
	copy_result = memory_copy(
	               corrupt_data,
	               synthetic_data,
	               32768 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "copy_result",
	 copy_result );

	corrupt_data[ 4096 ] = 'X';

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          corrupt_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	/* Exercise allocation failure paths during volume_open_file_io_handle
	 */
	for( test_number = 0;
	     test_number < 120;
	     test_number++ )
	{
		result = libbfio_memory_range_initialize(
		          &file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_set(
		          file_io_handle,
		          synthetic_data,
		          32768,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_volume_initialize(
		          &volume,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSNTFS_OPEN_READ,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				libfsntfs_volume_close(
				 volume,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			libfsntfs_volume_free(
			 &volume,
			 NULL );
			libbfio_handle_free(
			 &file_io_handle,
			 NULL );

			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( result == 1 )
		{
			libfsntfs_volume_close(
			 volume,
			 NULL );
		}
		libfsntfs_volume_free(
		 &volume,
		 NULL );
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	/* Exercise allocation failure paths during path lookup, path hint, SD, attributes, and ADS
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          synthetic_data,
	          32768,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (uint8_t *) "\\sub\\child.txt",
		          14,
		          &file_entry,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsntfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( file_entry != NULL )
		{
			libfsntfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	result = libfsntfs_volume_get_file_entry_by_utf8_path(
	          volume,
	          (uint8_t *) "\\test.txt",
	          9,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_file_entry_get_utf8_path_hint_size(
		          file_entry,
		          1,
		          &string_size,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_file_entry_get_attribute_by_index(
		          file_entry,
		          1,
		          &attribute,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( attribute != NULL )
			{
				libfsntfs_attribute_free(
				 &attribute,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( attribute != NULL )
		{
			libfsntfs_attribute_free(
			 &attribute,
			 NULL );
		}
	}
	for( test_number = 0;
	     test_number < 15;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_file_entry_get_alternate_data_stream_by_index(
		          file_entry,
		          0,
		          &data_stream,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( data_stream != NULL )
			{
				libfsntfs_data_stream_free(
				 &data_stream,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( data_stream != NULL )
		{
			libfsntfs_data_stream_free(
			 &data_stream,
			 NULL );
		}
	}
	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise UTF-16 path lookup and security descriptor malloc failures
	 */
	for( test_number = 0;
	     test_number < 25;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_volume_get_file_entry_by_utf16_path(
		          volume,
		          utf16_path,
		          14,
		          &file_entry,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				libfsntfs_file_entry_free(
				 &file_entry,
				 NULL );
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		if( file_entry != NULL )
		{
			libfsntfs_file_entry_free(
			 &file_entry,
			 NULL );
		}
	}
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		result = libfsntfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (uint8_t *) "\\test.txt",
		          9,
		          &file_entry,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_file_entry_get_security_descriptor_size(
		          file_entry,
		          &string_size,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
			libfsntfs_file_entry_free(
			 &file_entry,
			 NULL );

			break;
		}
		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	result = libfsntfs_volume_close(
	          volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( attribute != NULL )
	{
		libfsntfs_attribute_free(
		 &attribute,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfsntfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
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

/* Tests the values of the synthetic volume with additional features
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_synthetic_features(
     void )
{
	uint8_t buffer[ 6000 ];
	uint8_t string[ 64 ];
	const char *paths[ 3 ] = { "\\comp.bin", "\\wof.bin", "\\sub\\child.txt" };
	size64_t expected_sizes[ 3 ] = { 4096, 6000, 11 };

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libfsntfs_data_stream_t *data_stream = NULL;
	libfsntfs_file_entry_t *file_entry   = NULL;
	libfsntfs_volume_t *volume           = NULL;
	uint8_t *volume_data                 = NULL;
	size64_t size                        = 0;
	size_t byte_index                    = 0;
	size_t string_size                   = 0;
	ssize_t read_count                   = 0;
	uint8_t expected_byte                = 0;
	int path_index                       = 0;
	int result                           = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the data of "comp.bin", "wof.bin" and "sub\child.txt"
	 */
	for( path_index = 0;
	     path_index < 3;
	     path_index++ )
	{
		result = libfsntfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (uint8_t *) paths[ path_index ],
		          narrow_string_length( paths[ path_index ] ),
		          &file_entry,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_file_entry_get_size(
		          file_entry,
		          &size,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_EQUAL_UINT64(
		 "size",
		 size,
		 expected_sizes[ path_index ] );

		read_count = libfsntfs_file_entry_read_buffer(
		              file_entry,
		              buffer,
		              6000,
		              &error );

		FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) expected_sizes[ path_index ] );

		for( byte_index = 0;
		     byte_index < (size_t) read_count;
		     byte_index++ )
		{
			if( path_index == 0 )
			{
				expected_byte = (uint8_t) 'A';
			}
			else if( path_index == 1 )
			{
				expected_byte = (uint8_t) ( byte_index % 251 );
			}
			else
			{
				expected_byte = (uint8_t) "Hello NTFS!"[ byte_index ];
			}
			FSNTFS_TEST_ASSERT_EQUAL_UINT8(
			 "buffer[ byte_index ]",
			 buffer[ byte_index ],
			 expected_byte );
		}
		/* The security descriptor of "comp.bin" has identifier 257, which is stored
		 * in the sub node of the $SII index
		 */
		result = libfsntfs_file_entry_get_security_descriptor_size(
		          file_entry,
		          &string_size,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_EQUAL_SIZE(
		 "string_size",
		 string_size,
		 (size_t) 100 );

		result = libfsntfs_file_entry_free(
		          &file_entry,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test the data stream of "list.bin" that is stored in an extension MFT entry
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          4,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name(
	          file_entry,
	          (uint8_t *) "extra",
	          5,
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libfsntfs_data_stream_read_buffer(
	              data_stream,
	              buffer,
	              6000,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 9 );

	result = memory_compare(
	          buffer,
	          "extension",
	          9 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_data_stream_free(
	          &data_stream,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_utf8_name(
	          volume,
	          string,
	          64,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          string,
	          "TestVol",
	          8 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfsntfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* The flags of the values that a scenario retrieves
 */
enum FSNTFS_TEST_VOLUME_SCENARIO_FLAGS
{
	/* Read the data, which is not available in a MFT metadata file
	 */
	FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA             = 0x01,

	/* Retrieve the sub file entries and the file entries by path
	 */
	FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES = 0x02
};

/* Mixes a value into the digest of a scenario
 */
static void fsntfs_test_volume_scenario_mix(
             uint64_t *digest,
             const uint8_t *data,
             size_t data_size )
{
	size_t data_index = 0;

	for( data_index = 0;
	     data_index < data_size;
	     data_index++ )
	{
		*digest = ( *digest ^ data[ data_index ] ) * (uint64_t) 0x00000100000001b3ULL;
	}
}

#define FSNTFS_TEST_VOLUME_SCENARIO_CALL( call ) \
	result = call; \
	if( result == -1 ) \
	{ \
		goto on_error; \
	} \
	fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &result, sizeof( int ) );

#define FSNTFS_TEST_VOLUME_SCENARIO_VALUE( call, value ) \
	if( memory_set( &( value ), 0, sizeof( value ) ) == NULL ) \
	{ \
		goto on_error; \
	} \
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( call ) \
	fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &( value ), sizeof( value ) );

/* Retrieves the values of an attribute
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_volume_scenario_attribute(
            libfsntfs_attribute_t *attribute,
            uint64_t *digest,
            libcerror_error_t **error )
{
	uint8_t guid_data[ 16 ];
	uint8_t string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsntfs_attribute_list_entry_t *attribute_list_entry = NULL;
	size_t string_size                                     = 0;
	uint64_t value_64bit                                   = 0;
	uint64_t second_value_64bit                            = 0;
	uint32_t attribute_type                                = 0;
	uint32_t value_32bit                                   = 0;
	uint16_t value_16bit                                   = 0;
	uint8_t value_8bit                                     = 0;
	uint8_t second_value_8bit                              = 0;
	int entry_index                                        = 0;
	int number_of_entries                                  = 0;
	int result                                             = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_type( attribute, &attribute_type, error ), attribute_type )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_data_flags( attribute, &value_16bit, error ), value_16bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_utf8_name_size( attribute, &string_size, error ), string_size )

	if( ( result == 1 )
	 && ( string_size > 0 ) )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_utf8_name( attribute, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_utf16_name_size( attribute, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_utf16_name( attribute, utf16_string, 256, error ), utf16_string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_attribute_get_data_vcn_range( attribute, &value_64bit, &second_value_64bit, error ) )

	if( result == 1 )
	{
		fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &value_64bit, 8 );
		fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &second_value_64bit, 8 );
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_data_size( attribute, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_get_valid_data_size( attribute, &value_64bit, error ), value_64bit )

	switch( attribute_type )
	{
		case LIBFSNTFS_ATTRIBUTE_TYPE_ATTRIBUTE_LIST:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_list_attribute_get_number_of_entries( attribute, &number_of_entries, error ), number_of_entries )

			for( entry_index = 0;
			     entry_index < number_of_entries;
			     entry_index++ )
			{
				FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_attribute_list_attribute_get_entry_by_index( attribute, entry_index, &attribute_list_entry, error ) )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_list_entry_get_attribute_type( attribute_list_entry, &value_32bit, error ), value_32bit )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_list_entry_get_file_reference( attribute_list_entry, &value_64bit, error ), value_64bit )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_list_entry_get_utf8_name_size( attribute_list_entry, &string_size, error ), string_size )

				if( string_size > 0 )
				{
					FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_attribute_list_entry_get_utf8_name( attribute_list_entry, string, 256, error ), string )
				}
				FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_attribute_list_entry_free( &attribute_list_entry, error ) )
			}
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_FILE_NAME:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_parent_file_reference( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_creation_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_modification_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_access_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_entry_modification_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_file_attribute_flags( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_name_space( attribute, &value_8bit, error ), value_8bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_utf8_name_size( attribute, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_utf8_name( attribute, string, 256, error ), string )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_utf16_name_size( attribute, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_name_attribute_get_utf16_name( attribute, utf16_string, 256, error ), utf16_string )
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_OBJECT_IDENTIFIER:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_object_identifier_attribute_get_droid_file_identifier( attribute, guid_data, 16, error ), guid_data )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_object_identifier_attribute_get_birth_droid_volume_identifier( attribute, guid_data, 16, error ), guid_data )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_object_identifier_attribute_get_birth_droid_file_identifier( attribute, guid_data, 16, error ), guid_data )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_object_identifier_attribute_get_birth_droid_domain_identifier( attribute, guid_data, 16, error ), guid_data )
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_REPARSE_POINT:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_tag( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_compression_method( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf8_substitute_name_size( attribute, &string_size, error ), string_size )

			if( ( result == 1 )
			 && ( string_size > 0 ) )
			{
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf8_substitute_name( attribute, string, 256, error ), string )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf16_substitute_name_size( attribute, &string_size, error ), string_size )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf16_substitute_name( attribute, utf16_string, 256, error ), utf16_string )
			}
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf8_print_name_size( attribute, &string_size, error ), string_size )

			if( ( result == 1 )
			 && ( string_size > 0 ) )
			{
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf8_print_name( attribute, string, 256, error ), string )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf16_print_name_size( attribute, &string_size, error ), string_size )
				FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_reparse_point_attribute_get_utf16_print_name( attribute, utf16_string, 256, error ), utf16_string )
			}
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_SECURITY_DESCRIPTOR:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_security_descriptor_attribute_get_security_descriptor_size( attribute, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_security_descriptor_attribute_get_security_descriptor( attribute, string, 256, error ), string )
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_STANDARD_INFORMATION:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_creation_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_modification_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_access_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_entry_modification_time( attribute, &value_64bit, error ), value_64bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_file_attribute_flags( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_owner_identifier( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_security_descriptor_identifier( attribute, &value_32bit, error ), value_32bit )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_standard_information_attribute_get_update_sequence_number( attribute, &value_64bit, error ), value_64bit )
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_VOLUME_INFORMATION:
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_information_attribute_get_version( attribute, &value_8bit, &second_value_8bit, error ) )
			fsntfs_test_volume_scenario_mix( digest, &value_8bit, 1 );
			fsntfs_test_volume_scenario_mix( digest, &second_value_8bit, 1 );
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_information_attribute_get_flags( attribute, &value_16bit, error ), value_16bit )
			break;

		case LIBFSNTFS_ATTRIBUTE_TYPE_VOLUME_NAME:
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_name_attribute_get_utf8_name_size( attribute, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_name_attribute_get_utf8_name( attribute, string, 256, error ), string )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_name_attribute_get_utf16_name_size( attribute, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_name_attribute_get_utf16_name( attribute, utf16_string, 256, error ), utf16_string )
			break;

		default:
			break;
	}
	return( 1 );

on_error:
	if( attribute_list_entry != NULL )
	{
		libfsntfs_attribute_list_entry_free(
		 &attribute_list_entry,
		 NULL );
	}
	return( -1 );
}

/* Retrieves the values of a data stream
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_volume_scenario_data_stream(
            libfsntfs_data_stream_t *data_stream,
            uint64_t *digest,
            int scenario_flags,
            libcerror_error_t **error )
{
	uint8_t buffer[ 512 ];
	uint8_t string[ 256 ];
	uint16_t utf16_string[ 256 ];

	size64_t size         = 0;
	size64_t extent_size  = 0;
	size_t string_size    = 0;
	ssize_t read_count    = 0;
	off64_t extent_offset = 0;
	off64_t offset        = 0;
	uint32_t extent_flags = 0;
	int extent_index      = 0;
	int number_of_extents = 0;
	int result            = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_utf8_name_size( data_stream, &string_size, error ), string_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_utf8_name( data_stream, string, 256, error ), string )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_utf16_name_size( data_stream, &string_size, error ), string_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_utf16_name( data_stream, utf16_string, 256, error ), utf16_string )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_size( data_stream, &size, error ), size )

	if( ( scenario_flags & FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA ) == 0 )
	{
		return( 1 );
	}
	read_count = libfsntfs_data_stream_read_buffer( data_stream, buffer, 512, error );

	if( read_count == -1 )
	{
		goto on_error;
	}
	fsntfs_test_volume_scenario_mix( digest, buffer, (size_t) read_count );

	offset = libfsntfs_data_stream_seek_offset( data_stream, 1, SEEK_SET, error );

	if( offset == -1 )
	{
		goto on_error;
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_offset( data_stream, &offset, error ), offset )

	read_count = libfsntfs_data_stream_read_buffer_at_offset( data_stream, buffer, 2, 1, error );

	if( read_count == -1 )
	{
		goto on_error;
	}
	fsntfs_test_volume_scenario_mix( digest, buffer, (size_t) read_count );

	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_data_stream_get_number_of_extents( data_stream, &number_of_extents, error ), number_of_extents )

	for( extent_index = 0;
	     extent_index < number_of_extents;
	     extent_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_data_stream_get_extent_by_index( data_stream, extent_index, &extent_offset, &extent_size, &extent_flags, error ) )
		fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &extent_offset, sizeof( off64_t ) );
		fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &extent_size, sizeof( size64_t ) );
	}
	return( 1 );

on_error:
	return( -1 );
}

/* Retrieves the values of a file entry
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_volume_scenario_file_entry(
            libfsntfs_file_entry_t *file_entry,
            uint64_t *digest,
            int scenario_flags,
            int recursion_depth,
            libcerror_error_t **error )
{
	uint8_t buffer[ 512 ];
	uint8_t string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsntfs_attribute_t *attribute       = NULL;
	libfsntfs_data_stream_t *data_stream   = NULL;
	libfsntfs_file_entry_t *sub_file_entry = NULL;
	size64_t extent_size                   = 0;
	size64_t size                          = 0;
	size_t name_size                       = 0;
	size_t string_size                     = 0;
	ssize_t read_count                     = 0;
	off64_t extent_offset                  = 0;
	off64_t offset                         = 0;
	uint64_t value_64bit                   = 0;
	uint32_t extent_flags                  = 0;
	uint32_t value_32bit                   = 0;
	int attribute_index                    = 0;
	int entry_index                        = 0;
	int extent_index                       = 0;
	int number_of_attributes               = 0;
	int number_of_entries                  = 0;
	int number_of_extents                  = 0;
	int result                             = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_is_empty( file_entry, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_is_allocated( file_entry, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_is_corrupted( file_entry, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_file_reference( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_base_record_file_reference( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_parent_file_reference( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_journal_sequence_number( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_creation_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_modification_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_access_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_entry_modification_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_file_attribute_flags( file_entry, &value_32bit, error ), value_32bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_file_reference( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_creation_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_modification_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_access_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_entry_modification_time( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_size( file_entry, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_i30_file_attribute_flags( file_entry, &value_32bit, error ), value_32bit )

	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name_size( file_entry, &name_size, error ), name_size )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name( file_entry, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name_size( file_entry, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name( file_entry, utf16_string, 256, error ), utf16_string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_name_attribute_index( file_entry, &attribute_index, error ), attribute_index )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_parent_file_reference_by_attribute_index( file_entry, attribute_index, &value_64bit, error ), value_64bit )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name_size_by_attribute_index( file_entry, attribute_index, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name_by_attribute_index( file_entry, attribute_index, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name_size_by_attribute_index( file_entry, attribute_index, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name_by_attribute_index( file_entry, attribute_index, utf16_string, 256, error ), utf16_string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_path_hint_size( file_entry, attribute_index, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_path_hint( file_entry, attribute_index, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_path_hint_size( file_entry, attribute_index, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_path_hint( file_entry, attribute_index, utf16_string, 256, error ), utf16_string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_is_symbolic_link( file_entry, error ) )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_symbolic_link_target_size( file_entry, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_symbolic_link_target( file_entry, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_symbolic_link_target_size( file_entry, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_symbolic_link_target( file_entry, utf16_string, 256, error ), utf16_string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_security_descriptor_size( file_entry, &string_size, error ), string_size )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_security_descriptor( file_entry, string, 256, error ), string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_number_of_attributes( file_entry, &number_of_attributes, error ), number_of_attributes )

	for( attribute_index = 0;
	     attribute_index < number_of_attributes;
	     attribute_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_attribute_by_index( file_entry, attribute_index, &attribute, error ) )

		if( fsntfs_test_volume_scenario_attribute(
		     attribute,
		     digest,
		     error ) != 1 )
		{
			goto on_error;
		}
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_attribute_free( &attribute, error ) )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_has_directory_entries_index( file_entry, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_has_i30_entry( file_entry, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_has_default_data_stream( file_entry, error ) )

	if( ( result == 1 )
	 && ( ( scenario_flags & FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA ) != 0 ) )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_size( file_entry, &size, error ), size )

		read_count = libfsntfs_file_entry_read_buffer( file_entry, buffer, 512, error );

		if( read_count == -1 )
		{
			goto on_error;
		}
		fsntfs_test_volume_scenario_mix( digest, buffer, (size_t) read_count );

		offset = libfsntfs_file_entry_seek_offset( file_entry, 1, SEEK_SET, error );

		if( offset == -1 )
		{
			goto on_error;
		}
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_offset( file_entry, &offset, error ), offset )

		read_count = libfsntfs_file_entry_read_buffer_at_offset( file_entry, buffer, 2, 1, error );

		if( read_count == -1 )
		{
			goto on_error;
		}
		fsntfs_test_volume_scenario_mix( digest, buffer, (size_t) read_count );

		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_number_of_extents( file_entry, &number_of_extents, error ), number_of_extents )

		for( extent_index = 0;
		     extent_index < number_of_extents;
		     extent_index++ )
		{
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_extent_by_index( file_entry, extent_index, &extent_offset, &extent_size, &extent_flags, error ) )
			fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &extent_offset, sizeof( off64_t ) );
			fsntfs_test_volume_scenario_mix( digest, (uint8_t *) &extent_size, sizeof( size64_t ) );
		}
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_number_of_alternate_data_streams( file_entry, &number_of_entries, error ), number_of_entries )

	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_alternate_data_stream_by_index( file_entry, entry_index, &data_stream, error ) )

		if( fsntfs_test_volume_scenario_data_stream(
		     data_stream,
		     digest,
		     scenario_flags,
		     error ) != 1 )
		{
			goto on_error;
		}
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_data_stream_free( &data_stream, error ) )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_has_alternate_data_stream_by_utf8_name( file_entry, (uint8_t *) "ads", 3, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_alternate_data_stream_by_utf8_name( file_entry, (uint8_t *) "ads", 3, &data_stream, error ) )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_data_stream_free( &data_stream, error ) )
	}
	utf16_string[ 0 ] = 'e';
	utf16_string[ 1 ] = 'x';
	utf16_string[ 2 ] = 't';
	utf16_string[ 3 ] = 'r';
	utf16_string[ 4 ] = 'a';
	utf16_string[ 5 ] = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_has_alternate_data_stream_by_utf16_name( file_entry, utf16_string, 5, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_alternate_data_stream_by_utf16_name( file_entry, utf16_string, 5, &data_stream, error ) )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_data_stream_free( &data_stream, error ) )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_number_of_sub_file_entries( file_entry, &number_of_entries, error ), number_of_entries )

	if( ( scenario_flags & FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES ) == 0 )
	{
		number_of_entries = 0;
	}
	for( entry_index = 0;
	     entry_index < number_of_entries;
	     entry_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_sub_file_entry_by_index( file_entry, entry_index, &sub_file_entry, error ) )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name_size( sub_file_entry, &name_size, error ), name_size )

		if( result == 1 )
		{
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf8_name( sub_file_entry, string, 256, error ), string )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name_size( sub_file_entry, &string_size, error ), string_size )
			FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_file_entry_get_utf16_name( sub_file_entry, utf16_string, 256, error ), utf16_string )
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &sub_file_entry, error ) )

			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_sub_file_entry_by_utf8_name( file_entry, string, name_size - 1, &sub_file_entry, error ) )

			if( result == 1 )
			{
				FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &sub_file_entry, error ) )
			}
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_get_sub_file_entry_by_utf16_name( file_entry, utf16_string, string_size - 1, &sub_file_entry, error ) )
		}
		if( sub_file_entry != NULL )
		{
			if( ( recursion_depth < 1 )
			 && ( fsntfs_test_volume_scenario_file_entry(
			       sub_file_entry,
			       digest,
			       scenario_flags,
			       recursion_depth + 1,
			       error ) != 1 ) )
			{
				goto on_error;
			}
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &sub_file_entry, error ) )
		}
	}
	return( 1 );

on_error:
	if( sub_file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfsntfs_data_stream_free(
		 &data_stream,
		 NULL );
	}
	if( attribute != NULL )
	{
		libfsntfs_attribute_free(
		 &attribute,
		 NULL );
	}
	return( -1 );
}

/* Opens a volume and retrieves all its values
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_volume_scenario(
            libbfio_handle_t *file_io_handle,
            uint64_t *digest,
            int scenario_flags,
            libcerror_error_t **error )
{
	const char *paths[ 8 ] = {
		"\\", "\\sub", "\\sub\\child.txt", "\\comp.bin", "\\list.bin", "\\wof.bin", "\\sub\\missing", "\\$Extend\\$UsnJrnl" };

	uint8_t record_data[ 512 ];
	uint8_t string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsntfs_file_entry_t *file_entry                 = NULL;
	libfsntfs_usn_change_journal_t *usn_change_journal = NULL;
	libfsntfs_volume_t *volume                         = NULL;
	size32_t value_size                                = 0;
	size_t path_index                                  = 0;
	size_t path_length                                 = 0;
	size_t string_size                                 = 0;
	ssize_t read_count                                 = 0;
	off64_t offset                                     = 0;
	uint64_t number_of_file_entries                    = 0;
	uint64_t value_64bit                               = 0;
	uint64_t entry_index                               = 0;
	uint16_t value_16bit                               = 0;
	uint8_t major_version                              = 0;
	uint8_t minor_version                              = 0;
	int character_index                                = 0;
	int result                                         = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_initialize( &volume, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_open_file_io_handle( volume, file_io_handle, LIBFSNTFS_OPEN_READ, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_bytes_per_sector( volume, &value_16bit, error ), value_16bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_cluster_block_size( volume, &value_size, error ), value_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_mft_entry_size( volume, &value_size, error ), value_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_index_entry_size( volume, &value_size, error ), value_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_utf8_name_size( volume, &string_size, error ), string_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_utf8_name( volume, string, 256, error ), string )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_utf16_name_size( volume, &string_size, error ), string_size )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_utf16_name( volume, utf16_string, 256, error ), utf16_string )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_version( volume, &major_version, &minor_version, error ) )
	fsntfs_test_volume_scenario_mix( digest, &major_version, 1 );
	fsntfs_test_volume_scenario_mix( digest, &minor_version, 1 );
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_flags( volume, &value_16bit, error ), value_16bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_serial_number( volume, &value_64bit, error ), value_64bit )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_has_bitlocker_drive_encryption( volume, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_has_volume_shadow_snapshots( volume, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_volume_get_number_of_file_entries( volume, &number_of_file_entries, error ), number_of_file_entries )

	for( entry_index = 0;
	     entry_index < number_of_file_entries;
	     entry_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_file_entry_by_index( volume, entry_index, &file_entry, error ) )

		if( fsntfs_test_volume_scenario_file_entry(
		     file_entry,
		     digest,
		     scenario_flags,
		     1,
		     error ) != 1 )
		{
			goto on_error;
		}
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &file_entry, error ) )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_root_directory( volume, &file_entry, error ) )

	if( fsntfs_test_volume_scenario_file_entry(
	     file_entry,
	     digest,
	     scenario_flags,
	     0,
	     error ) != 1 )
	{
		goto on_error;
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &file_entry, error ) )

	for( path_index = 0;
	     ( path_index < 8 ) && ( ( scenario_flags & FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES ) != 0 );
	     path_index++ )
	{
		path_length = narrow_string_length(
		               paths[ path_index ] );

		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_file_entry_by_utf8_path( volume, (uint8_t *) paths[ path_index ], path_length, &file_entry, error ) )

		if( result == 1 )
		{
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &file_entry, error ) )
		}
		for( character_index = 0;
		     character_index <= (int) path_length;
		     character_index++ )
		{
			utf16_string[ character_index ] = (uint16_t) paths[ path_index ][ character_index ];
		}
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_file_entry_by_utf16_path( volume, utf16_string, path_length, &file_entry, error ) )

		if( result == 1 )
		{
			FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &file_entry, error ) )
		}
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_get_usn_change_journal( volume, &usn_change_journal, error ) )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_usn_change_journal_get_offset( usn_change_journal, &offset, error ), offset )

		do
		{
			read_count = libfsntfs_usn_change_journal_read_usn_record( usn_change_journal, record_data, 512, error );

			if( read_count == -1 )
			{
				goto on_error;
			}
			fsntfs_test_volume_scenario_mix( digest, record_data, (size_t) read_count );
		}
		while( read_count > 0 );

		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_usn_change_journal_free( &usn_change_journal, error ) )
	}
	result = libfsntfs_volume_close( volume, error );

	if( result != 0 )
	{
		goto on_error;
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_volume_free( &volume, error ) )

	return( 1 );

on_error:
	if( usn_change_journal != NULL )
	{
		libfsntfs_usn_change_journal_free(
		 &usn_change_journal,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
		/* The values that were read are only freed on close, which requires the file IO handle
		 * that is not set if the lock failed at the end of open
		 */
		if( ( (libfsntfs_internal_volume_t *) volume )->file_io_handle == NULL )
		{
			( (libfsntfs_internal_volume_t *) volume )->file_io_handle = file_io_handle;
		}
#endif
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	return( -1 );
}

#if !defined( LIBFSNTFS_HAVE_BFIO )

LIBFSNTFS_EXTERN \
int libfsntfs_mft_metadata_file_open_file_io_handle(
     libfsntfs_mft_metadata_file_t *mft_metadata_file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsntfs_error_t **error );

#endif /* !defined( LIBFSNTFS_HAVE_BFIO ) */

/* Opens a MFT metadata file and retrieves all its values
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_volume_scenario_mft_metadata_file(
            libbfio_handle_t *file_io_handle,
            uint64_t *digest,
            int scenario_flags,
            libcerror_error_t **error )
{
	uint8_t string[ 256 ];
	uint16_t utf16_string[ 256 ];

	libfsntfs_file_entry_t *file_entry               = NULL;
	libfsntfs_mft_metadata_file_t *mft_metadata_file = NULL;
	size_t string_size                               = 0;
	uint64_t entry_index                             = 0;
	uint64_t number_of_file_entries                  = 0;
	uint16_t value_16bit                             = 0;
	uint8_t major_version                            = 0;
	uint8_t minor_version                            = 0;
	int result                                       = 0;

	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_mft_metadata_file_initialize( &mft_metadata_file, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_mft_metadata_file_open_file_io_handle( mft_metadata_file, file_io_handle, LIBFSNTFS_OPEN_READ, error ) )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_utf8_volume_name_size( mft_metadata_file, &string_size, error ), string_size )

	if( result == 1 )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_utf8_volume_name( mft_metadata_file, string, 256, error ), string )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_utf16_volume_name_size( mft_metadata_file, &string_size, error ), string_size )
		FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_utf16_volume_name( mft_metadata_file, utf16_string, 256, error ), utf16_string )
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_mft_metadata_file_get_volume_version( mft_metadata_file, &major_version, &minor_version, error ) )
	fsntfs_test_volume_scenario_mix( digest, &major_version, 1 );
	fsntfs_test_volume_scenario_mix( digest, &minor_version, 1 );
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_volume_flags( mft_metadata_file, &value_16bit, error ), value_16bit )
	FSNTFS_TEST_VOLUME_SCENARIO_VALUE( libfsntfs_mft_metadata_file_get_number_of_file_entries( mft_metadata_file, &number_of_file_entries, error ), number_of_file_entries )

	for( entry_index = 0;
	     entry_index < number_of_file_entries;
	     entry_index++ )
	{
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_mft_metadata_file_get_file_entry_by_index( mft_metadata_file, entry_index, &file_entry, error ) )

		if( fsntfs_test_volume_scenario_file_entry(
		     file_entry,
		     digest,
		     scenario_flags,
		     1,
		     error ) != 1 )
		{
			goto on_error;
		}
		FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_file_entry_free( &file_entry, error ) )
	}
	result = libfsntfs_mft_metadata_file_close( mft_metadata_file, error );

	if( result != 0 )
	{
		goto on_error;
	}
	FSNTFS_TEST_VOLUME_SCENARIO_CALL( libfsntfs_mft_metadata_file_free( &mft_metadata_file, error ) )

	return( 1 );

on_error:
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mft_metadata_file != NULL )
	{
#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
		/* The values that were read are only freed on close, which requires the file IO handle
		 * that is not set if the lock failed at the end of open
		 */
		if( ( (libfsntfs_internal_mft_metadata_file_t *) mft_metadata_file )->file_io_handle == NULL )
		{
			( (libfsntfs_internal_mft_metadata_file_t *) mft_metadata_file )->file_io_handle = file_io_handle;
		}
#endif
		libfsntfs_mft_metadata_file_free(
		 &mft_metadata_file,
		 NULL );
	}
	return( -1 );
}

/* The types of failures
 */
enum FSNTFS_TEST_VOLUME_FAULT_TYPES
{
	FSNTFS_TEST_VOLUME_FAULT_TYPE_READ,
	FSNTFS_TEST_VOLUME_FAULT_TYPE_SEEK,
	FSNTFS_TEST_VOLUME_FAULT_TYPE_MALLOC,
	FSNTFS_TEST_VOLUME_FAULT_TYPE_RDLOCK,
	FSNTFS_TEST_VOLUME_FAULT_TYPE_WRLOCK,
	FSNTFS_TEST_VOLUME_FAULT_TYPE_UNLOCK
};

/* Retrieves a pointer to the fault injection counter of a specific type
 * Returns the pointer or NULL if not supported
 */
static int *fsntfs_test_volume_get_fault_counter(
             int fault_type )
{
	switch( fault_type )
	{
		case FSNTFS_TEST_VOLUME_FAULT_TYPE_READ:
			return( &fsntfs_test_file_io_read_attempts_before_fail );

		case FSNTFS_TEST_VOLUME_FAULT_TYPE_SEEK:
			return( &fsntfs_test_file_io_seek_attempts_before_fail );

#if defined( HAVE_FSNTFS_TEST_MEMORY )
		case FSNTFS_TEST_VOLUME_FAULT_TYPE_MALLOC:
			return( &fsntfs_test_malloc_attempts_before_fail );
#endif
#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
		case FSNTFS_TEST_VOLUME_FAULT_TYPE_RDLOCK:
			return( &fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail );

		case FSNTFS_TEST_VOLUME_FAULT_TYPE_WRLOCK:
			return( &fsntfs_test_pthread_rwlock_wrlock_attempts_before_fail );

#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
		case FSNTFS_TEST_VOLUME_FAULT_TYPE_UNLOCK:
			return( &fsntfs_test_pthread_rwlock_unlock_attempts_before_fail );
#endif
#endif
		default:
			break;
	}
	return( NULL );
}

/* Runs a scenario with every call of the functions of the fault types failing once
 * Every call that is not affected by the failure must return the same values
 * Returns 1 if successful or 0 if not
 */
static int fsntfs_test_volume_scenario_with_faults(
            int (*scenario_function)(
                   libbfio_handle_t *file_io_handle,
                   uint64_t *digest,
                   int scenario_flags,
                   libcerror_error_t **error ),
            uint8_t *data,
            size_t data_size,
            int scenario_flags,
            int first_fault_type,
            int last_fault_type )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int *fault_counter               = NULL;
	uint64_t digest                  = 0;
	uint64_t expected_digest         = (uint64_t) 0xcbf29ce484222325ULL;
	int consumed                     = 0;
	int fault_type                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	result = fsntfs_test_open_failing_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scenario_function(
	          file_io_handle,
	          &expected_digest,
	          scenario_flags,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( fault_type = first_fault_type;
	     fault_type <= last_fault_type;
	     fault_type++ )
	{
		fault_counter = fsntfs_test_volume_get_fault_counter(
		                 fault_type );

		if( fault_counter == NULL )
		{
			continue;
		}
		test_number = 0;

		do
		{
			digest = (uint64_t) 0xcbf29ce484222325ULL;

			*fault_counter = test_number;

			result = scenario_function(
			          file_io_handle,
			          &digest,
			          scenario_flags,
			          &error );

			consumed       = (int) ( *fault_counter == -1 );
			*fault_counter = -1;

			if( result != 1 )
			{
				FSNTFS_TEST_ASSERT_EQUAL_INT(
				 "consumed",
				 consumed,
				 1 );

				FSNTFS_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			else
			{
				FSNTFS_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				/* A failure that is not reported must not change a value, except that
				 * failing file IO can result in a file entry being flagged as corrupted
				 */
				if( ( consumed == 0 )
				 || ( ( fault_type != FSNTFS_TEST_VOLUME_FAULT_TYPE_READ )
				  &&  ( fault_type != FSNTFS_TEST_VOLUME_FAULT_TYPE_SEEK ) ) )
				{
					FSNTFS_TEST_ASSERT_EQUAL_UINT64(
					 "digest",
					 digest,
					 expected_digest );
				}
			}
			test_number++;
		}
		while( consumed != 0 );

		/* At least one call must have failed
		 */
		FSNTFS_TEST_ASSERT_GREATER_THAN_INT(
		 "test_number",
		 test_number,
		 1 );
	}
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "fault type: %d test number: %d\n",
	 fault_type,
	 test_number );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the volume and file entry functions with failing file IO, memory and lock functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_fault_injection(
     void )
{
	uint8_t *volume_data = NULL;
	int result           = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_volume_scenario_with_faults(
	          &fsntfs_test_volume_scenario,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA | FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_READ,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_SEEK );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsntfs_test_synthetic_ntfs_volume_use_regular_data(
	 volume_data );

	result = fsntfs_test_volume_scenario_with_faults(
	          &fsntfs_test_volume_scenario,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA | FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_MALLOC,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_WRLOCK );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_volume_scenario_with_faults(
	          &fsntfs_test_volume_scenario,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          FSNTFS_TEST_VOLUME_SCENARIO_FLAG_DATA,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_RDLOCK,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_UNLOCK );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the MFT metadata file functions with failing file IO, memory and lock functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_mft_metadata_file_fault_injection(
     void )
{
	uint8_t *volume_data = NULL;
	int result           = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsntfs_test_synthetic_ntfs_volume_use_regular_data(
	 volume_data );

	result = fsntfs_test_volume_scenario_with_faults(
	          &fsntfs_test_volume_scenario_mft_metadata_file,
	          &( volume_data[ FSNTFS_TEST_FEATURE_VOLUME_MFT_OFFSET ] ),
	          FSNTFS_TEST_FEATURE_VOLUME_MFT_SIZE,
	          FSNTFS_TEST_VOLUME_SCENARIO_FLAG_SUB_FILE_ENTRIES,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_READ,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_WRLOCK );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_volume_scenario_with_faults(
	          &fsntfs_test_volume_scenario_mft_metadata_file,
	          &( volume_data[ FSNTFS_TEST_FEATURE_VOLUME_MFT_OFFSET ] ),
	          FSNTFS_TEST_FEATURE_VOLUME_MFT_SIZE,
	          0,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_RDLOCK,
	          FSNTFS_TEST_VOLUME_FAULT_TYPE_UNLOCK );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests reading a volume of which the $MFT has an attribute list
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_mft_with_attribute_list(
     void )
{
	/* MFT entry 0: the first part of $MFT, clusters 1 and 2
	 */
	uint8_t mft_entry_data[ 1024 ] = {
		0x46, 0x49, 0x4c, 0x45, 0x30, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x01, 0x00, 0x38, 0x00, 0x01, 0x00, 0x48, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x20, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x01, 0x00,
		0x60, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x1a,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x1a,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
		0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x1a,
		0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
		0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x40, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x02, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	/* MFT entry 6: extension record with the last part of $MFT, cluster 3
	 */
	uint8_t extension_mft_entry_data[ 1024 ] = {
		0x46, 0x49, 0x4c, 0x45, 0x30, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x01, 0x00, 0x38, 0x00, 0x01, 0x00, 0x88, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x40, 0x00, 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfsntfs_file_entry_t *file_entry = NULL;
	libfsntfs_volume_t *volume         = NULL;
	uint8_t *volume_data               = NULL;
	uint64_t file_reference            = 0;
	uint64_t number_of_file_entries    = 0;
	int result                         = 0;

	/* The fix-up placeholder value at the end of a sector
	 */
	mft_entry_data[ 510 ]            = 0x01;
	mft_entry_data[ 1022 ]           = 0x01;
	extension_mft_entry_data[ 510 ]  = 0x01;
	extension_mft_entry_data[ 1022 ] = 0x01;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_copy(
	     &( volume_data[ 4096 ] ),
	     mft_entry_data,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 4096 + ( 6 * 1024 ) ] ),
	     extension_mft_entry_data,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	result = fsntfs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_number_of_file_entries(
	          volume,
	          &number_of_file_entries,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_file_entries",
	 number_of_file_entries,
	 (uint64_t) 12 );

	/* MFT entry 11 is stored in the part of $MFT that the extension record describes
	 */
	result = libfsntfs_volume_get_file_entry_by_index(
	          volume,
	          11,
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_file_entry_get_file_reference(
	          file_entry,
	          &file_reference,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_reference",
	 file_reference,
	 (uint64_t) 0x000100000000000bULL );

	result = libfsntfs_file_entry_free(
	          &file_entry,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests reading a USN change journal block that is filled with records up to its end
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_usn_change_journal_full_block(
     void )
{
	uint8_t record_data[ 128 ];

	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libfsntfs_usn_change_journal_t *usn_change_journal = NULL;
	libfsntfs_volume_t *volume                         = NULL;
	uint8_t *volume_data                               = NULL;
	size_t data_offset                                 = 0;
	ssize_t read_count                                 = 0;
	int number_of_records                              = 0;
	int result                                         = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Cluster 5 contains 51 records of 80 bytes
	 */
	for( data_offset = 0;
	     data_offset < ( 51 * 80 );
	     data_offset += 80 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( volume_data[ ( 5 * 4096 ) + data_offset ] ),
		 80 );

		volume_data[ ( 5 * 4096 ) + data_offset + 4 ] = 2;
	}
	result = fsntfs_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_initialize(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSNTFS_OPEN_READ,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_get_usn_change_journal(
	          volume,
	          &usn_change_journal,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	do
	{
		read_count = libfsntfs_usn_change_journal_read_usn_record(
		              usn_change_journal,
		              record_data,
		              128,
		              &error );

		FSNTFS_TEST_ASSERT_NOT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		if( read_count > 0 )
		{
			FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 80 );

			number_of_records++;
		}
	}
	while( read_count > 0 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_records",
	 number_of_records,
	 51 );

	result = libfsntfs_usn_change_journal_free(
	          &usn_change_journal,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsntfs_volume_free(
	          &volume,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( usn_change_journal != NULL )
	{
		libfsntfs_usn_change_journal_free(
		 &usn_change_journal,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Reads all the records of the USN change journal of a volume
 * Returns the number of records or -1 on error
 */
static int fsntfs_test_volume_crafted_read_usn_records(
            libfsntfs_volume_t *volume,
            libcerror_error_t **error )
{
	uint8_t record_data[ 512 ];

	libfsntfs_usn_change_journal_t *usn_change_journal = NULL;
	ssize_t read_count                                 = 0;
	int number_of_records                              = 0;

	if( libfsntfs_volume_get_usn_change_journal(
	     volume,
	     &usn_change_journal,
	     error ) != 1 )
	{
		return( -1 );
	}
	do
	{
		read_count = libfsntfs_usn_change_journal_read_usn_record(
		              usn_change_journal,
		              record_data,
		              512,
		              error );

		if( read_count > 0 )
		{
			number_of_records++;
		}
	}
	while( read_count > 0 );

	libfsntfs_usn_change_journal_free(
	 &usn_change_journal,
	 NULL );

	if( read_count < 0 )
	{
		return( -1 );
	}
	return( number_of_records );
}

/* The operations used to test crafted values
 */
enum FSNTFS_TEST_VOLUME_OPERATIONS
{
	FSNTFS_TEST_VOLUME_OPERATION_OPEN,
	FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES,
	FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH,
	FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE,
	FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT,
	FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH,
	FSNTFS_TEST_VOLUME_OPERATION_READ_USN_RECORDS
};

/* Performs an operation on a volume
 * The MFT entry index is that of the file entry to use or that is expected to be found by path
 * Returns the result of the operation or -3 if the values do not match the expected values
 */
static int fsntfs_test_volume_crafted_operation(
            libfsntfs_volume_t *volume,
            int operation,
            int mft_entry_index,
            const char *path,
            const char *expected_string,
            libcerror_error_t **error )
{
	uint8_t string[ 64 ];
	uint16_t utf16_path[ 64 ];

	libfsntfs_file_entry_t *file_entry = NULL;
	size_t character_index             = 0;
	size_t path_length                 = 0;
	size_t string_size                 = 0;
	uint64_t file_reference            = 0;
	int number_of_entries              = 0;
	int result                         = 0;

	if( operation == FSNTFS_TEST_VOLUME_OPERATION_READ_USN_RECORDS )
	{
		return( fsntfs_test_volume_crafted_read_usn_records(
		         volume,
		         error ) );
	}
	if( operation == FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH )
	{
		path_length = narrow_string_length(
		               path );

		for( character_index = 0;
		     character_index <= path_length;
		     character_index++ )
		{
			utf16_path[ character_index ] = (uint16_t) path[ character_index ];
		}
		result = libfsntfs_volume_get_file_entry_by_utf16_path(
		          volume,
		          utf16_path,
		          path_length,
		          &file_entry,
		          error );
	}
	else if( operation == FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH )
	{
		result = libfsntfs_volume_get_file_entry_by_utf8_path(
		          volume,
		          (uint8_t *) path,
		          narrow_string_length( path ),
		          &file_entry,
		          error );
	}
	else
	{
		result = libfsntfs_volume_get_file_entry_by_index(
		          volume,
		          mft_entry_index,
		          &file_entry,
		          error );

		if( ( result == 1 )
		 && ( operation == FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES ) )
		{
			result = libfsntfs_file_entry_get_number_of_sub_file_entries(
			          file_entry,
			          &number_of_entries,
			          error );

			if( result == 1 )
			{
				result = number_of_entries;
			}
		}
		else if( ( result == 1 )
		      && ( operation == FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE ) )
		{
			result = libfsntfs_file_entry_get_security_descriptor_size(
			          file_entry,
			          &string_size,
			          error );
		}
		else if( ( result == 1 )
		      && ( operation == FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT ) )
		{
			result = libfsntfs_file_entry_get_utf8_path_hint(
			          file_entry,
			          1,
			          string,
			          64,
			          error );

			if( ( result == 1 )
			 && ( narrow_string_compare(
			       (char *) string,
			       expected_string,
			       narrow_string_length( expected_string ) + 1 ) != 0 ) )
			{
				result = -3;
			}
		}
	}
	if( ( result == 1 )
	 && ( path != NULL ) )
	{
		if( libfsntfs_file_entry_get_file_reference(
		     file_entry,
		     &file_reference,
		     error ) != 1 )
		{
			result = -1;
		}
		else if( ( file_reference & 0xffffffffffffULL ) != (uint64_t) mft_entry_index )
		{
			result = -3;
		}
	}
	if( file_entry != NULL )
	{
		libfsntfs_file_entry_free(
		 &file_entry,
		 NULL );
	}
	return( result );
}

/* Tests reading a volume with crafted values
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_volume_crafted_values(
     void )
{
	struct
	{
		struct
		{
			size_t offset;
			size_t size;
			uint8_t data[ 9 ];
		}
		patches[ 5 ];

		int operation;
		int mft_entry_index;
		const char *path;
		int expected_result;
		const char *expected_string;
	}
	test_cases[ 43 ] = {
		/* $MFT data is compressed
		 */
		{ { { 4364, 2, { 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_OPEN, 0, NULL, -1, NULL },
		/* root directory index of an unsupported attribute type
		 */
		{ { { 9496, 4, { 0x31, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 5, NULL, -1, NULL },
		/* root directory index with an unsupported collation type
		 */
		{ { { 9500, 4, { 0x02, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 5, NULL, -1, NULL },
		/* "sub" directory index with an unsupported index entry size
		 */
		{ { { 14624, 4, { 0x00, 0x20, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 10, NULL, -1, NULL },
		/* "sub" directory index sub node VCN out of bounds
		 */
		{ { { 14664, 8, { 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 10, NULL, -1, NULL },
		/* "sub" directory index sub node VCN out of bounds, lookup by name
		 */
		{ { { 14664, 8, { 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* "sub" directory index sub node that is not allocated
		 */
		{ { { 14784, 1, { 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 10, NULL, 0, NULL },
		/* "sub" directory index sub node that is not allocated, lookup by name
		 */
		{ { { 14784, 1, { 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\sub\\child.txt", 0, NULL },
		/* $SII index sub node VCN out of bounds
		 */
		{ { { 13768, 8, { 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE, 2, NULL, -1, NULL },
		/* $SII index value that is too small
		 */
		{ { { 45152, 2, { 0x20, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE, 2, NULL, -1, NULL },
		/* $SII index value with a data size without a security descriptor
		 */
		{ { { 45180, 4, { 0x14, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE, 2, NULL, -1, NULL },
		/* two short names of the same file in a directory
		 */
		{ { { 9728, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } }, { 9705, 1, { 0x02 } }, { 9809, 1, { 0x02 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 5, NULL, -1, NULL },
		/* directory entry with a MFT entry index out of bounds
		 */
		{ { { 9624, 8, { 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\comp.bin", -1, NULL },
		/* directory entry that refers to a MFT entry that does not exist
		 */
		{ { { 9624, 8, { 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\comp.bin", -1, NULL },
		/* unmodified volume
		 */
		{ { { 0, 0, { 0 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "\\sub\\child.txt" },
		/* parent with another sequence number
		 */
		{ { { 7344, 8, { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "$Orphan\\child.txt" },
		/* parent is the root directory
		 */
		{ { { 7344, 8, { 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "\\child.txt" },
		/* parent is the file itself
		 */
		{ { { 7344, 8, { 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "child.txt" },
		/* parent that does not exist
		 */
		{ { { 7344, 8, { 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, -1, NULL },
		/* parent that was deleted and reused
		 */
		{ { { 14358, 2, { 0x02, 0x00 } }, { 7344, 8, { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "$Orphan\\child.txt" },
		/* root directory
		 */
		{ { { 0, 0, { 0 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 5, NULL, 1, "\\" },
		/* parent that was deleted
		 */
		{ { { 14358, 2, { 0x02, 0x00 } }, { 14352, 2, { 0x02, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "\\sub\\child.txt" },
		/* "sub" is its own parent
		 */
		{ { { 14512, 8, { 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "sub\\child.txt" },
		/* "sub" has a parent with another sequence number
		 */
		{ { { 14512, 8, { 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "$Orphan\\sub\\child.txt" },
		/* "sub" has a parent that does not exist
		 */
		{ { { 14512, 8, { 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, -1, NULL },
		/* "sub" has another directory as parent
		 */
		{ { { 14512, 8, { 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_PATH_HINT, 3, NULL, 1, "\\$Extend\\sub\\child.txt" },
		/* long and short name of the same file
		 */
		{ { { 9728, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } }, { 9809, 1, { 0x02 } }, { 9705, 1, { 0x01 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 2, "\\comp.bin", 1, NULL },
		/* long and short name of the same file, by short name
		 */
		{ { { 9728, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } }, { 9809, 1, { 0x02 } }, { 9705, 1, { 0x01 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 2, "\\list.bin", 1, NULL },
		/* long and short name of the same file, UTF-16 lookup
		 */
		{ { { 9728, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } }, { 9809, 1, { 0x02 } }, { 9705, 1, { 0x01 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 2, "\\comp.bin", 1, NULL },
		/* long and short name of the same file, UTF-16 lookup by short name
		 */
		{ { { 9728, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } }, { 9809, 1, { 0x02 } }, { 9705, 1, { 0x01 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 2, "\\list.bin", 1, NULL },
		/* "sub" directory index sub node VCN out of bounds, UTF-16 lookup
		 */
		{ { { 14664, 8, { 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* "sub" directory index sub node that is not allocated, UTF-16 lookup
		 */
		{ { { 14784, 1, { 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 0, "\\sub\\child.txt", 0, NULL },
		/* directory entry that refers to a MFT entry that does not exist, UTF-16 lookup
		 */
		{ { { 9624, 8, { 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 0, "\\comp.bin", -1, NULL },
		/* MFT offset out of bounds
		 */
		{ { { 48, 8, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_OPEN, 0, NULL, -1, NULL },
		/* "sub" directory index entry without a signature
		 */
		{ { { 40960, 1, { 0x58 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* "sub" directory index entry without a signature, UTF-16 lookup
		 */
		{ { { 40960, 1, { 0x58 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF16_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* "sub" directory index entry without a signature, number of entries
		 */
		{ { { 40960, 1, { 0x58 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_NUMBER_OF_SUB_FILE_ENTRIES, 10, NULL, -1, NULL },
		/* $SII index entry without a signature
		 */
		{ { { 45056, 1, { 0x58 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_SECURITY_DESCRIPTOR_SIZE, 2, NULL, -1, NULL },
		/* USN change journal with a sparse first extent
		 */
		{ { { 12576, 8, { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12592, 8, { 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12600, 8, { 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12608, 8, { 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12620, 6, { 0x01, 0x01, 0x11, 0x01, 0x05, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_READ_USN_RECORDS, 0, NULL, 1, NULL },
		/* index entry with fix-up values after the index values
		 */
		{ { { 40964, 2, { 0xc8, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* index entry with unused data before the fix-up values
		 */
		{ { { 40964, 2, { 0x30, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 3, "\\sub\\child.txt", 1, NULL },
		/* index entry with fix-up values that overlap the index values
		 */
		{ { { 40966, 2, { 0x64, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_GET_FILE_ENTRY_BY_UTF8_PATH, 0, "\\sub\\child.txt", -1, NULL },
		/* USN change journal with a sparse extent between data extents
		 */
		{ { { 12576, 8, { 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12592, 8, { 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12600, 8, { 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12608, 8, { 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { 12620, 9, { 0x11, 0x01, 0x05, 0x01, 0x01, 0x11, 0x01, 0x00, 0x00 } } },
		  FSNTFS_TEST_VOLUME_OPERATION_READ_USN_RECORDS, 0, NULL, 2, NULL } };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsntfs_volume_t *volume       = NULL;
	uint8_t *volume_data             = NULL;
	size_t byte_index                = 0;
	int patch_index                  = 0;
	int result                       = 0;
	int test_number                  = 0;

	volume_data = (uint8_t *) memory_allocate(
	                           FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	for( test_number = 0;
	     test_number < 43;
	     test_number++ )
	{
		result = fsntfs_test_build_synthetic_ntfs_volume_with_features(
		          volume_data,
		          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( patch_index = 0;
		     patch_index < 5;
		     patch_index++ )
		{
			for( byte_index = 0;
			     byte_index < test_cases[ test_number ].patches[ patch_index ].size;
			     byte_index++ )
			{
				volume_data[ test_cases[ test_number ].patches[ patch_index ].offset + byte_index ] = test_cases[ test_number ].patches[ patch_index ].data[ byte_index ];
			}
		}
		result = fsntfs_test_open_file_io_handle(
		          &file_io_handle,
		          volume_data,
		          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_volume_initialize(
		          &volume,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsntfs_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBFSNTFS_OPEN_READ,
		          &error );

		if( test_cases[ test_number ].operation != FSNTFS_TEST_VOLUME_OPERATION_OPEN )
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = fsntfs_test_volume_crafted_operation(
			          volume,
			          test_cases[ test_number ].operation,
			          test_cases[ test_number ].mft_entry_index,
			          test_cases[ test_number ].path,
			          test_cases[ test_number ].expected_string,
			          &error );
		}
		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_cases[ test_number ].expected_result );

		if( result == -1 )
		{
			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			FSNTFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}

		result = libfsntfs_volume_free(
		          &volume,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	fprintf(
	 stdout,
	 "test number: %d\n",
	 test_number );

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
	uint8_t synthetic_volume_data[ 32768 ];
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	char temp_volume_filename[ 64 ];
#endif

	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libfsntfs_volume_t *volume        = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int result                        = 0;
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int temp_volume_file_created      = 0;
#endif

	while( ( option = fsntfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:" ) ) ) != (system_integer_t) -1 )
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

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = fsntfs_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSNTFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSNTFS_TEST_VOLUME_VERBOSE )
	libfsntfs_notify_set_verbose(
	 1 );
	libfsntfs_notify_set_stream(
	 stderr,
	 NULL );
#endif

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_initialize",
	 fsntfs_test_volume_initialize );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_free",
	 fsntfs_test_volume_free );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_synthetic_features",
	 fsntfs_test_volume_synthetic_features );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_crafted_values",
	 fsntfs_test_volume_crafted_values );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_usn_change_journal_full_block",
	 fsntfs_test_volume_usn_change_journal_full_block );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_mft_with_attribute_list",
	 fsntfs_test_volume_mft_with_attribute_list );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_fault_injection",
	 fsntfs_test_volume_fault_injection );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_mft_metadata_file_fault_injection",
	 fsntfs_test_volume_mft_metadata_file_fault_injection );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        FSNTFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSNTFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        FSNTFS_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libfsntfs_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		result = fsntfs_test_build_synthetic_ntfs_volume(
		          synthetic_volume_data,
		          32768 );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_memory_range_initialize(
		          &file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_memory_range_set(
		          file_io_handle,
		          synthetic_volume_data,
		          32768,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSNTFS_TEST_RUN(
		 "libfsntfs_volume_close",
		 fsntfs_test_volume_close );

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = fsntfs_test_create_temp_file(
		          temp_volume_filename,
		          64,
		          synthetic_volume_data,
		          32768,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		temp_volume_file_created = 1;

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open",
		 fsntfs_test_volume_open,
		 temp_volume_filename );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_wide",
		 fsntfs_test_volume_open_wide,
		 temp_volume_filename );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_file_io_handle",
		 fsntfs_test_volume_open_file_io_handle,
		 temp_volume_filename );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_close",
		 fsntfs_test_volume_open_close,
		 temp_volume_filename );

		unlink(
		 temp_volume_filename );

		temp_volume_file_created = 0;
#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

		result = 1;
	}
	if( ( source != NULL )
	 && ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open",
		 fsntfs_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_wide",
		 fsntfs_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_file_io_handle",
		 fsntfs_test_volume_open_file_io_handle,
		 source );

		FSNTFS_TEST_RUN(
		 "libfsntfs_volume_close",
		 fsntfs_test_volume_close );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_open_close",
		 fsntfs_test_volume_open_close,
		 source );

		/* TODO: add tests for libfsntfs_internal_volume_open_read
		 */

		/* TODO: add tests for libfsntfs_internal_volume_read_bitmap
		 */

		/* TODO: add tests for libfsntfs_internal_volume_read_security_descriptors
		 */
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = fsntfs_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_signal_abort",
		 fsntfs_test_volume_signal_abort,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_has_bitlocker_drive_encryption",
		 fsntfs_test_volume_has_bitlocker_drive_encryption,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_has_volume_shadow_snapshots",
		 fsntfs_test_volume_has_volume_shadow_snapshots,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_bytes_per_sector",
		 fsntfs_test_volume_get_bytes_per_sector,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_cluster_block_size",
		 fsntfs_test_volume_get_cluster_block_size,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_mft_entry_size",
		 fsntfs_test_volume_get_mft_entry_size,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_index_entry_size",
		 fsntfs_test_volume_get_index_entry_size,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_utf8_name_size",
		 fsntfs_test_volume_get_utf8_name_size,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_utf8_name",
		 fsntfs_test_volume_get_utf8_name,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_utf16_name_size",
		 fsntfs_test_volume_get_utf16_name_size,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_utf16_name",
		 fsntfs_test_volume_get_utf16_name,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_version",
		 fsntfs_test_volume_get_version,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_flags",
		 fsntfs_test_volume_get_flags,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_serial_number",
		 fsntfs_test_volume_get_serial_number,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_number_of_file_entries",
		 fsntfs_test_volume_get_number_of_file_entries,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_file_entry_by_index",
		 fsntfs_test_volume_get_file_entry_by_index,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf8_path",
		 fsntfs_test_internal_volume_get_mft_and_directory_entry_by_utf8_path,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_file_entry_by_utf8_path",
		 fsntfs_test_volume_get_file_entry_by_utf8_path,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_internal_volume_get_mft_and_directory_entry_by_utf16_path",
		 fsntfs_test_internal_volume_get_mft_and_directory_entry_by_utf16_path,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_file_entry_by_utf16_path",
		 fsntfs_test_volume_get_file_entry_by_utf16_path,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_root_directory",
		 fsntfs_test_volume_get_root_directory,
		 volume );

		FSNTFS_TEST_RUN_WITH_ARGS(
		 "libfsntfs_volume_get_usn_change_journal",
		 fsntfs_test_volume_get_usn_change_journal,
		 volume );

		if( source == NULL )
		{
			FSNTFS_TEST_RUN_WITH_ARGS(
			 "libfsntfs_volume_synthetic_file_entries",
			 fsntfs_test_volume_synthetic_file_entries,
			 volume );

			FSNTFS_TEST_RUN(
			 "libfsntfs_volume_synthetic_error_and_memory_paths",
			 fsntfs_test_volume_synthetic_error_and_memory_paths );
		}

		/* Clean up
		 */
		result = fsntfs_test_volume_close_source(
		          &volume,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		FSNTFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

	FSNTFS_TEST_RUN(
	 "libfsntfs_internal_volume_open_read",
	 fsntfs_test_volume_invalid_internal_values );

	FSNTFS_TEST_RUN(
	 "libfsntfs_volume_close",
	 fsntfs_test_volume_failing_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( temp_volume_file_created != 0 )
	{
		unlink(
		 temp_volume_filename );
	}
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsntfs_volume_free(
		 &volume,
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

