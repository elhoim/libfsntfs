/*
 * Library index_value type test program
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_unused.h"

#include "../libfsntfs/libfsntfs_index_value.h"

uint8_t fsntfs_test_index_value_data1[ 24 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

/* Tests the libfsntfs_index_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_index_value_initialize(
     void )
{
	libcerror_error_t *error             = NULL;
	libfsntfs_index_value_t *index_value = NULL;
	int result                           = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 1;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Test regular cases
	 */
	result = libfsntfs_index_value_initialize(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "index_value",
	 index_value );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsntfs_index_value_free(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "index_value",
	 index_value );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsntfs_index_value_initialize(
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

	index_value = (libfsntfs_index_value_t *) 0x12345678UL;

	result = libfsntfs_index_value_initialize(
	          &index_value,
	          &error );

	index_value = NULL;

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsntfs_index_value_initialize with malloc failing
		 */
		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = libfsntfs_index_value_initialize(
		          &index_value,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			if( index_value != NULL )
			{
				libfsntfs_index_value_free(
				 &index_value,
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
			 "index_value",
			 index_value );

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
		/* Test libfsntfs_index_value_initialize with memset failing
		 */
		fsntfs_test_memset_attempts_before_fail = test_number;

		result = libfsntfs_index_value_initialize(
		          &index_value,
		          &error );

		if( fsntfs_test_memset_attempts_before_fail != -1 )
		{
			fsntfs_test_memset_attempts_before_fail = -1;

			if( index_value != NULL )
			{
				libfsntfs_index_value_free(
				 &index_value,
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
			 "index_value",
			 index_value );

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
	if( index_value != NULL )
	{
		libfsntfs_index_value_free(
		 &index_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_index_value_free function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_index_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsntfs_index_value_free(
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

/* Tests the libfsntfs_index_index_value_read function
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_index_value_read(
     void )
{
	libcerror_error_t *error             = NULL;
	libfsntfs_index_value_t *index_value = NULL;
	ssize_t read_count                   = 0;
	int index_value_entry                = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libfsntfs_index_value_initialize(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "index_value",
	 index_value );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_count = libfsntfs_index_value_read(
	              index_value,
	              0,
	              &index_value_entry,
	              fsntfs_test_index_value_data1,
	              24,
	              0,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 24 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libfsntfs_index_value_read(
	              NULL,
	              0,
	              &index_value_entry,
	              fsntfs_test_index_value_data1,
	              24,
	              0,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsntfs_index_value_read(
	              index_value,
	              0,
	              &index_value_entry,
	              NULL,
	              24,
	              0,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libfsntfs_index_value_read(
	              index_value,
	              0,
	              &index_value_entry,
	              fsntfs_test_index_value_data1,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	FSNTFS_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsntfs_index_value_free(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "index_value",
	 index_value );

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
	if( index_value != NULL )
	{
		libfsntfs_index_value_free(
		 &index_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_index_value_read function with invalid values
 * The first test case is valid, the others have a smaller data size or 1 or 2 values changed
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_index_value_invalid_values(
     void )
{
	struct
	{
		size_t data_size;
		size_t value_offset[ 2 ];
		int value_size[ 2 ];
		uint64_t value[ 2 ];
	}
	test_cases[ 7 ] = {
		{ 32, { 0, 0 }, { 0, 0 }, { 0x0, 0x0 } },
		{ 8, { 0, 0 }, { 0, 0 }, { 0x0, 0x0 } },
		{ 32, { 8, 0 }, { 2, 0 }, { 0x8, 0x0 } },
		{ 32, { 8, 0 }, { 2, 0 }, { 0x40, 0x0 } },
		{ 32, { 10, 0 }, { 2, 0 }, { 0x20, 0x0 } },
		{ 32, { 8, 0 }, { 2, 0 }, { 0x1c, 0x0 } },
		{ 24, { 8, 10 }, { 2, 2 }, { 0x18, 0x10 } } };

	uint8_t base_data[ 32 ] = {
		0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x20, 0x00, 0x08, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	uint8_t data[ 32 ];

	libcerror_error_t *error = NULL;
	libfsntfs_index_value_t *index_value = NULL;
	int index_value_entry    = 0;
	size_t byte_index        = 0;
	int result               = 0;
	int test_number          = 0;
	int value_index          = 0;

	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		for( byte_index = 0;
		     byte_index < 32;
		     byte_index++ )
		{
			data[ byte_index ] = base_data[ byte_index ];
		}
		for( value_index = 0;
		     value_index < 2;
		     value_index++ )
		{
			for( byte_index = 0;
			     byte_index < (size_t) test_cases[ test_number ].value_size[ value_index ];
			     byte_index++ )
			{
				data[ test_cases[ test_number ].value_offset[ value_index ] + byte_index ] = (uint8_t) ( test_cases[ test_number ].value[ value_index ] >> ( byte_index * 8 ) );
			}
		}
		result = libfsntfs_index_value_initialize(
		          &index_value,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = (int) libfsntfs_index_value_read(
		          index_value,
		          0,
		          &index_value_entry,
		          data,
		          test_cases[ test_number ].data_size,
		          0,
		          &error );

		if( test_number == 0 )
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 32 );

			FSNTFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = libfsntfs_index_value_free(
		          &index_value,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( index_value != NULL )
	{
		libfsntfs_index_value_free(
		 &index_value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsntfs_index_value_read function with invalid arguments
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_index_value_read_invalid_arguments(
     void )
{
	uint8_t data[ 32 ] = { 0 };

	libcerror_error_t *error             = NULL;
	libfsntfs_index_value_t *index_value = NULL;
	int index_value_entry                = 0;
	int result                           = 0;

	result = libfsntfs_index_value_initialize(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = (int) libfsntfs_index_value_read(
	          index_value,
	          0,
	          NULL,
	          data,
	          32,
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

	result = (int) libfsntfs_index_value_read(
	          index_value,
	          0,
	          &index_value_entry,
	          data,
	          32,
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

	result = (int) libfsntfs_index_value_read(
	          index_value,
	          0,
	          &index_value_entry,
	          data,
	          32,
	          32,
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

	result = (int) libfsntfs_index_value_read(
	          index_value,
	          0,
	          &index_value_entry,
	          data,
	          32,
	          24,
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

	result = libfsntfs_index_value_initialize(
	          &index_value,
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

	result = libfsntfs_index_value_free(
	          &index_value,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( index_value != NULL )
	{
		libfsntfs_index_value_free(
		 &index_value,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSNTFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSNTFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSNTFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSNTFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

	FSNTFS_TEST_RUN(
	 "libfsntfs_index_value_initialize",
	 fsntfs_test_index_value_initialize );

	FSNTFS_TEST_RUN(
	 "libfsntfs_index_value_free",
	 fsntfs_test_index_value_free );

	FSNTFS_TEST_RUN(
	 "libfsntfs_index_value_read",
	 fsntfs_test_index_value_read );

	FSNTFS_TEST_RUN(
	 "libfsntfs_index_value_read",
	 fsntfs_test_index_value_invalid_values );

	FSNTFS_TEST_RUN(
	 "libfsntfs_index_value_read",
	 fsntfs_test_index_value_read_invalid_arguments );

#endif /* defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSNTFS_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

