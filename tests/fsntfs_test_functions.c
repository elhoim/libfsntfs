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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "fsntfs_test_functions.h"
#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libclocale.h"
#include "fsntfs_test_libuna.h"
#include "fsntfs_test_unused.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsntfs_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsntfs_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Copies a string of a decimal value to a 64-bit value
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_system_string_copy_from_64_bit_in_decimal(
     const system_character_t *string,
     size_t string_size,
     uint64_t *value_64bit,
     libcerror_error_t **error )
{
	static char *function              = "fsntfs_test_system_string_copy_from_64_bit_in_decimal";
	size_t string_index                = 0;
	system_character_t character_value = 0;
	uint8_t maximum_string_index       = 20;
	int8_t sign                        = 1;

	if( string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid string.",
		 function );

		return( -1 );
	}
	if( string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	if( value_64bit == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid value 64-bit.",
		 function );

		return( -1 );
	}
	*value_64bit = 0;

	if( string[ string_index ] == (system_character_t) '-' )
	{
		string_index++;
		maximum_string_index++;

		sign = -1;
	}
	else if( string[ string_index ] == (system_character_t) '+' )
	{
		string_index++;
		maximum_string_index++;
	}
	while( string_index < string_size )
	{
		if( string[ string_index ] == 0 )
		{
			break;
		}
		if( string_index > (size_t) maximum_string_index )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
			 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_LARGE,
			 "%s: string too large.",
			 function );

			return( -1 );
		}
		*value_64bit *= 10;

		if( ( string[ string_index ] >= (system_character_t) '0' )
		 && ( string[ string_index ] <= (system_character_t) '9' ) )
		{
			character_value = (system_character_t) ( string[ string_index ] - (system_character_t) '0' );
		}
		else
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE,
			 "%s: unsupported character value: %" PRIc_SYSTEM " at index: %d.",
			 function,
			 string[ string_index ],
			 string_index );

			return( -1 );
		}
		*value_64bit += character_value;

		string_index++;
	}
	if( sign == -1 )
	{
		*value_64bit *= (uint64_t) -1;
	}
	return( 1 );
}

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "fsntfs_test_open_file_io_handle";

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
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int fsntfs_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsntfs_test_close_file_io_handle";
	int result            = 0;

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
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Helper to write an ASCII string as UTF-16LE into a buffer
 */
static void fsntfs_test_write_utf16le(
             uint8_t *buffer,
             const char *ascii_string,
             size_t length )
{
	size_t character_index = 0;

	for( character_index = 0;
	     character_index < length;
	     character_index++ )
	{
		buffer[ character_index * 2 ]     = (uint8_t) ascii_string[ character_index ];
		buffer[ character_index * 2 + 1 ] = 0;
	}
}

/* Helper to write a resident attribute into an MFT entry buffer
 * Returns the aligned attribute size
 */
static size_t fsntfs_test_write_resident_attribute(
               uint8_t *buffer,
               uint32_t attribute_type,
               uint16_t attribute_id,
               const char *name_ascii,
               size_t name_length,
               const uint8_t *value_data,
               size_t value_data_size )
{
	size_t attribute_size = 0;
	size_t data_offset    = 0;

	data_offset    = ( 24 + ( name_length * 2 ) + 7 ) & ~( (size_t) 7 );
	attribute_size = ( data_offset + value_data_size + 7 ) & ~( (size_t) 7 );

	if( memory_set(
	     buffer,
	     0,
	     attribute_size ) == NULL )
	{
		return( 0 );
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) attribute_size );
	buffer[ 8 ] = 0;
	buffer[ 9 ] = (uint8_t) name_length;
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 24 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 attribute_id );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 (uint32_t) value_data_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 20 ] ),
	 (uint16_t) data_offset );

	if( name_length > 0 )
	{
		fsntfs_test_write_utf16le(
		 &( buffer[ 24 ] ),
		 name_ascii,
		 name_length );
	}
	if( ( value_data != NULL )
	 && ( value_data_size > 0 ) )
	{
		if( memory_copy(
		     &( buffer[ data_offset ] ),
		     value_data,
		     value_data_size ) == NULL )
		{
			return( 0 );
		}
	}
	return( attribute_size );
}

/* Helper to write a non-resident attribute with a single contiguous cluster run
 * Returns the aligned attribute size
 */
static size_t fsntfs_test_write_non_resident_attribute(
               uint8_t *buffer,
               uint32_t attribute_type,
               uint16_t attribute_id,
               const char *name_ascii,
               size_t name_length,
               uint8_t cluster_count,
               uint8_t start_lcn,
               uint64_t data_size )
{
	size_t attribute_size   = 0;
	size_t data_runs_offset = 0;
	uint64_t allocated_size = (uint64_t) cluster_count * 4096;

	data_runs_offset = 64 + ( name_length * 2 );
	attribute_size   = ( data_runs_offset + 8 + 7 ) & ~( (size_t) 7 );

	if( memory_set(
	     buffer,
	     0,
	     attribute_size ) == NULL )
	{
		return( 0 );
	}

	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) attribute_size );
	buffer[ 8 ] = 1;
	buffer[ 9 ] = (uint8_t) name_length;
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 64 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 attribute_id );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 16 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 24 ] ),
	 (uint64_t) ( cluster_count - 1 ) );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 32 ] ),
	 (uint16_t) data_runs_offset );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 ] ),
	 allocated_size );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 48 ] ),
	 data_size );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 56 ] ),
	 data_size );

	if( name_length > 0 )
	{
		fsntfs_test_write_utf16le(
		 &( buffer[ 64 ] ),
		 name_ascii,
		 name_length );
	}
	buffer[ data_runs_offset + 0 ] = 0x11;
	buffer[ data_runs_offset + 1 ] = cluster_count;
	buffer[ data_runs_offset + 2 ] = start_lcn;
	buffer[ data_runs_offset + 3 ] = 0x00;

	return( attribute_size );
}

/* Helper to write a $FILE_NAME value payload
 * Returns the payload size
 */
static size_t fsntfs_test_write_file_name_value(
               uint8_t *buffer,
               uint64_t parent_file_reference,
               uint64_t file_size,
               uint32_t file_attribute_flags,
               const char *name_ascii,
               size_t name_length )
{
	size_t value_size = 66 + ( name_length * 2 );

	if( memory_set(
	     buffer,
	     0,
	     value_size ) == NULL )
	{
		return( 0 );
	}

	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 0 ] ),
	 parent_file_reference );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 8 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 16 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 24 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 32 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 ] ),
	 file_size );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 48 ] ),
	 file_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 56 ] ),
	 file_attribute_flags );
	buffer[ 64 ] = (uint8_t) name_length;
	buffer[ 65 ] = 0x03;

	fsntfs_test_write_utf16le(
	 &( buffer[ 66 ] ),
	 name_ascii,
	 name_length );

	return( value_size );
}

/* Helper to write an $I30 index value entry
 * Returns the aligned entry size
 */
static size_t fsntfs_test_write_i30_index_value(
               uint8_t *buffer,
               uint64_t file_reference,
               uint64_t parent_file_reference,
               uint64_t file_size,
               uint32_t file_attribute_flags,
               const char *name_ascii,
               size_t name_length )
{
	size_t entry_size = 0;
	size_t key_size   = 0;

	key_size   = 66 + ( name_length * 2 );
	entry_size = ( 16 + key_size + 7 ) & ~( (size_t) 7 );

	if( memory_set(
	     buffer,
	     0,
	     entry_size ) == NULL )
	{
		return( 0 );
	}

	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 0 ] ),
	 file_reference );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 8 ] ),
	 (uint16_t) entry_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 (uint16_t) key_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 12 ] ),
	 0 );

	fsntfs_test_write_file_name_value(
	 &( buffer[ 16 ] ),
	 parent_file_reference,
	 file_size,
	 file_attribute_flags,
	 name_ascii,
	 name_length );

	return( entry_size );
}

/* Helper to finalize an MFT entry (write end marker, used size, and USA fixups)
 */
static void fsntfs_test_finalize_mft_entry(
             uint8_t *entry_data,
             uint32_t mft_entry_index,
             uint16_t flags,
             size_t attr_offset )
{
	if( memory_copy(
	     entry_data,
	     "FILE",
	     4 ) == NULL )
	{
		return;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 6 ] ),
	 3 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 16 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 18 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 20 ] ),
	 56 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 22 ] ),
	 flags );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 28 ] ),
	 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 44 ] ),
	 mft_entry_index );

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ attr_offset ] ),
	 0xffffffffUL );
	attr_offset += 8;

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 24 ] ),
	 (uint32_t) attr_offset );

	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 48 ] ),
	 0x0001 );
	entry_data[ 50 ] = entry_data[ 510 ];
	entry_data[ 51 ] = entry_data[ 511 ];
	entry_data[ 52 ] = entry_data[ 1022 ];
	entry_data[ 53 ] = entry_data[ 1023 ];
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 510 ] ),
	 0x0001 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry_data[ 1022 ] ),
	 0x0001 );
}

/* Builds a minimal 32 KiB synthetic NTFS volume in memory for testing
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_build_synthetic_ntfs_volume(
     uint8_t *volume_data,
     size_t volume_data_size )
{
	uint8_t file_name_buf[ 128 ];
	uint8_t index_root_buf[ 512 ];
	uint8_t reparse_buf[ 128 ];
	uint8_t std_info_buf[ 72 ];
	uint8_t valid_sd[ 100 ]      = {
		0x01, 0x00, 0x04, 0x80, 0x48, 0x00, 0x00, 0x00, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x14, 0x00, 0x00, 0x00, 0x02, 0x00, 0x34, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00,
		0x89, 0x00, 0x12, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x12, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x18, 0x00, 0x89, 0x00, 0x12, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x20, 0x02, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x12, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x20, 0x00, 0x00, 0x00,
		0x20, 0x02, 0x00, 0x00 };
	uint8_t vol_info_value[ 12 ] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x01, 0x01, 0x00 };
	uint8_t vol_name_value[ 14 ];

	uint8_t *entry_data    = NULL;
	size_t attr_offset     = 0;
	size_t fn_size         = 0;
	size_t root_val_offset = 0;

	if( ( volume_data == NULL )
	 || ( volume_data_size < 32768 ) )
	{
		return( -1 );
	}
	if( memory_set(
	     volume_data,
	     0,
	     volume_data_size ) == NULL )
	{
		return( -1 );
	}

	/* Cluster 0 (offset 0x0000): NTFS boot sector
	 */
	volume_data[ 0 ] = 0xeb;
	volume_data[ 1 ] = 0x52;
	volume_data[ 2 ] = 0x90;
	if( memory_copy(
	     &( volume_data[ 3 ] ),
	     "NTFS    ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 512 );
	volume_data[ 13 ] = 8;
	volume_data[ 21 ] = 0xf8;
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 40 ] ),
	 (uint64_t) 64 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 48 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 56 ] ),
	 (uint64_t) 1 );
	volume_data[ 64 ] = 0xf6;
	volume_data[ 68 ] = 0x01;
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 72 ] ),
	 (uint64_t) 0x1122334455667788ULL );
	volume_data[ 510 ] = 0x55;
	volume_data[ 511 ] = 0xaa;

	/* Standard information template (72 bytes, security_descriptor_identifier = 256)
	 */
	if( memory_set(
	     std_info_buf,
	     0,
	     72 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 0 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 8 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 16 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( std_info_buf[ 24 ] ),
	 (uint64_t) 0x01d08edc0cbccaadULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( std_info_buf[ 32 ] ),
	 0x00000020UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( std_info_buf[ 52 ] ),
	 256 );

	/* MFT Entry 0: $MFT (clusters 1..3 = 12288 bytes = 12 entries)
	 */
	entry_data  = &( volume_data[ 4096 + ( 0 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           12288,
	           0x06,
	           "$MFT",
	           4 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	attr_offset += fsntfs_test_write_non_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                NULL,
	                0,
	                3,
	                1,
	                12288 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 0,
	 0x0001,
	 attr_offset );

	/* MFT Entry 3: $Volume
	 */
	entry_data  = &( volume_data[ 4096 + ( 3 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           0,
	           0x06,
	           "$Volume",
	           7 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	fsntfs_test_write_utf16le(
	 vol_name_value,
	 "TestVol",
	 7 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x60,
	                2,
	                NULL,
	                0,
	                vol_name_value,
	                14 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x70,
	                3,
	                NULL,
	                0,
	                vol_info_value,
	                12 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 3,
	 0x0001,
	 attr_offset );

	/* MFT Entry 5: . (root directory) with $I30 entries: "$Extend" (7), "sub" (10), "test.txt" (11)
	 */
	entry_data  = &( volume_data[ 4096 + ( 5 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           0,
	           0x10000010UL,
	           ".",
	           1 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );

	if( memory_set(
	     index_root_buf,
	     0,
	     sizeof( index_root_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 0 ] ),
	 0x30 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 12 ] ),
	 1 );
	root_val_offset = 32;
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 7,
	                    ( (uint64_t) 1 << 48 ) | 5,
	                    0,
	                    0x10000010UL,
	                    "$Extend",
	                    7 );
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 0,
	                    ( (uint64_t) 1 << 48 ) | 5,
	                    12288,
	                    0x00000006UL,
	                    "$MFT",
	                    4 );
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 10,
	                    ( (uint64_t) 1 << 48 ) | 5,
	                    0,
	                    0x10000010UL,
	                    "sub",
	                    3 );
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 11,
	                    ( (uint64_t) 1 << 48 ) | 5,
	                    11,
	                    0x00000020UL,
	                    "test.txt",
	                    8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ root_val_offset + 8 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ root_val_offset + 12 ] ),
	 2 );
	root_val_offset += 16;

	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 16 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 20 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 24 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 28 ] ),
	 0 );

	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x90,
	                2,
	                "$I30",
	                4,
	                index_root_buf,
	                root_val_offset );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 5,
	 0x0003,
	 attr_offset );

	/* MFT Entry 6: $Bitmap with non-resident $DATA at cluster 6
	 */
	entry_data  = &( volume_data[ 4096 + ( 6 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           4096,
	           0x06,
	           "$Bitmap",
	           7 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	attr_offset += fsntfs_test_write_non_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                NULL,
	                0,
	                1,
	                6,
	                4096 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 6,
	 0x0001,
	 attr_offset );

	/* Cluster 6 (offset 24576): $Bitmap cluster data (mixed allocated and unallocated bits)
	 */
	volume_data[ 24576 ] = 0x7f;
	volume_data[ 24577 ] = 0xaa;

	/* MFT Entry 7: $Extend with $I30 entry "$UsnJrnl" (8)
	 */
	entry_data  = &( volume_data[ 4096 + ( 7 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           0,
	           0x10000010UL,
	           "$Extend",
	           7 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );

	if( memory_set(
	     index_root_buf,
	     0,
	     sizeof( index_root_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 0 ] ),
	 0x30 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 12 ] ),
	 1 );
	root_val_offset = 32;
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 8,
	                    ( (uint64_t) 1 << 48 ) | 7,
	                    4096,
	                    0x06,
	                    "$UsnJrnl",
	                    8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ root_val_offset + 8 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ root_val_offset + 12 ] ),
	 2 );
	root_val_offset += 16;

	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 16 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 20 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 24 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );

	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x90,
	                2,
	                "$I30",
	                4,
	                index_root_buf,
	                root_val_offset );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 7,
	 0x0003,
	 attr_offset );

	/* MFT Entry 8: $UsnJrnl with non-resident $J $DATA pointing to cluster 5
	 */
	entry_data  = &( volume_data[ 4096 + ( 8 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 7,
	           4096,
	           0x06,
	           "$UsnJrnl",
	           8 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	attr_offset += fsntfs_test_write_non_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                "$J",
	                2,
	                1,
	                5,
	                4096 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 8,
	 0x0001,
	 attr_offset );

	/* Cluster 5 (offset 20480): $J USN record (64 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 20480 ] ),
	 64 );
	volume_data[ 20484 ] = 0x02;

	/* MFT Entry 9: $Secure with $SII $INDEX_ROOT (id 256 -> offset 0, size 120) and $SDS $DATA at cluster 4
	 */
	entry_data  = &( volume_data[ 4096 + ( 9 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           0,
	           0x06,
	           "$Secure",
	           7 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	attr_offset += fsntfs_test_write_non_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                "$SDS",
	                4,
	                1,
	                4,
	                4096 );

	if( memory_set(
	     index_root_buf,
	     0,
	     sizeof( index_root_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 0 ] ),
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 4 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 12 ] ),
	 1 );
	/* $SII entry for id 256 (40 bytes) + IS_LAST (16 bytes)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ 32 + 8 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ 32 + 10 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 32 + 16 ] ),
	 256 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 32 + 20 ] ),
	 0x11223344UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 32 + 24 ] ),
	 256 );
	byte_stream_copy_from_uint64_little_endian(
	 &( index_root_buf[ 32 + 28 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 32 + 36 ] ),
	 120 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ 32 + 40 + 8 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 32 + 40 + 12 ] ),
	 2 );
	root_val_offset = 32 + 40 + 16;

	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 16 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 20 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 24 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );

	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x90,
	                3,
	                "$SII",
	                4,
	                index_root_buf,
	                root_val_offset );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 9,
	 0x0001,
	 attr_offset );

	/* Cluster 4 (offset 16384): $SDS stream with id 256 security descriptor
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 16384 ] ),
	 0x11223344UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 16388 ] ),
	 256 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 16392 ] ),
	 (uint64_t) 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 16400 ] ),
	 120 );
	if( memory_copy(
	     &( volume_data[ 16404 ] ),
	     valid_sd,
	     100 ) == NULL )
	{
		return( -1 );
	}

	/* MFT Entry 10: sub directory with $I30 entry "child.txt" (11)
	 */
	entry_data  = &( volume_data[ 4096 + ( 10 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           0,
	           0x10000010UL,
	           "sub",
	           3 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );

	if( memory_set(
	     index_root_buf,
	     0,
	     sizeof( index_root_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 0 ] ),
	 0x30 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 12 ] ),
	 1 );
	root_val_offset = 32;
	root_val_offset += fsntfs_test_write_i30_index_value(
	                    &( index_root_buf[ root_val_offset ] ),
	                    ( (uint64_t) 1 << 48 ) | 11,
	                    ( (uint64_t) 1 << 48 ) | 10,
	                    11,
	                    0x00000020UL,
	                    "child.txt",
	                    9 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_root_buf[ root_val_offset + 8 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ root_val_offset + 12 ] ),
	 2 );
	root_val_offset += 16;

	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 16 ] ),
	 16 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 20 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_buf[ 24 ] ),
	 (uint32_t) ( root_val_offset - 16 ) );

	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x90,
	                2,
	                "$I30",
	                4,
	                index_root_buf,
	                root_val_offset );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 10,
	 0x0003,
	 attr_offset );

	/* MFT Entry 11: test.txt with $STD_INFO, $FILE_NAME, $DATA, ADS "ads", and $REPARSE_POINT
	 */
	entry_data  = &( volume_data[ 4096 + ( 11 * 1024 ) ] );
	attr_offset = 56;
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x10,
	                0,
	                NULL,
	                0,
	                std_info_buf,
	                72 );
	fn_size = fsntfs_test_write_file_name_value(
	           file_name_buf,
	           ( (uint64_t) 1 << 48 ) | 5,
	           11,
	           0x00000420UL,
	           "test.txt",
	           8 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x30,
	                1,
	                NULL,
	                0,
	                file_name_buf,
	                fn_size );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                2,
	                NULL,
	                0,
	                (const uint8_t *) "Hello NTFS!",
	                11 );
	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0x80,
	                3,
	                "ads",
	                3,
	                (const uint8_t *) "ADS!",
	                4 );

	/* Symbolic link reparse point: substitute "\??\C:\target.txt" (17 chars = 34 bytes), print "C:\target.txt" (13 chars = 26 bytes)
	 */
	if( memory_set(
	     reparse_buf,
	     0,
	     sizeof( reparse_buf ) ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( reparse_buf[ 0 ] ),
	 0xa000000cUL );
	byte_stream_copy_from_uint16_little_endian(
	 &( reparse_buf[ 4 ] ),
	 12 + 34 + 26 );
	byte_stream_copy_from_uint16_little_endian(
	 &( reparse_buf[ 8 ] ),
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( reparse_buf[ 10 ] ),
	 34 );
	byte_stream_copy_from_uint16_little_endian(
	 &( reparse_buf[ 12 ] ),
	 34 );
	byte_stream_copy_from_uint16_little_endian(
	 &( reparse_buf[ 14 ] ),
	 26 );
	byte_stream_copy_from_uint32_little_endian(
	 &( reparse_buf[ 16 ] ),
	 0 );
	fsntfs_test_write_utf16le(
	 &( reparse_buf[ 20 ] ),
	 "\\??\\C:\\target.txt",
	 17 );
	fsntfs_test_write_utf16le(
	 &( reparse_buf[ 20 + 34 ] ),
	 "C:\\target.txt",
	 13 );

	attr_offset += fsntfs_test_write_resident_attribute(
	                &( entry_data[ attr_offset ] ),
	                0xc0,
	                4,
	                NULL,
	                0,
	                reparse_buf,
	                20 + 34 + 26 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 11,
	 0x0001,
	 attr_offset );

	return( 1 );
}

/* Helper to write a non-resident attribute with the specified data runs
 * Returns the aligned attribute size
 */
static size_t fsntfs_test_write_data_runs_attribute(
               uint8_t *buffer,
               uint32_t attribute_type,
               uint16_t attribute_id,
               const char *name_ascii,
               size_t name_length,
               uint16_t data_flags,
               uint64_t number_of_clusters,
               uint64_t data_size,
               const uint8_t *data_runs,
               size_t data_runs_size )
{
	size_t attribute_size   = 0;
	size_t data_runs_offset = 0;
	size_t name_offset      = 64;

	if( ( data_flags & 0x00ff ) != 0 )
	{
		name_offset = 72;
	}
	data_runs_offset = name_offset + ( name_length * 2 );
	attribute_size   = ( data_runs_offset + data_runs_size + 7 ) & ~( (size_t) 7 );

	if( memory_set(
	     buffer,
	     0,
	     attribute_size ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 4 ] ),
	 (uint32_t) attribute_size );
	buffer[ 8 ] = 1;
	buffer[ 9 ] = (uint8_t) name_length;
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 (uint16_t) name_offset );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 12 ] ),
	 data_flags );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 attribute_id );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 24 ] ),
	 number_of_clusters - 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 32 ] ),
	 (uint16_t) data_runs_offset );

	if( ( data_flags & 0x00ff ) != 0 )
	{
		buffer[ 34 ] = 4;

		byte_stream_copy_from_uint64_little_endian(
		 &( buffer[ 64 ] ),
		 (uint64_t) 4096 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 40 ] ),
	 number_of_clusters * 4096 );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 48 ] ),
	 data_size );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 56 ] ),
	 data_size );

	fsntfs_test_write_utf16le(
	 &( buffer[ name_offset ] ),
	 name_ascii,
	 name_length );

	if( memory_copy(
	     &( buffer[ data_runs_offset ] ),
	     data_runs,
	     data_runs_size ) == NULL )
	{
		return( 0 );
	}
	return( attribute_size );
}

/* Helper to write the $STANDARD_INFORMATION and $FILE_NAME attributes of a MFT entry
 * Returns the offset of the next attribute
 */
static size_t fsntfs_test_write_entry_start(
               uint8_t *entry_data,
               uint64_t parent_file_reference,
               uint32_t file_attribute_flags,
               uint32_t security_descriptor_identifier,
               const char *name_ascii,
               size_t name_length )
{
	uint8_t file_name_data[ 128 ];
	uint8_t standard_information_data[ 72 ];

	size_t attribute_offset = 56;
	size_t value_size       = 0;
	int value_index         = 0;

	if( memory_set(
	     entry_data,
	     0,
	     1024 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     standard_information_data,
	     0,
	     72 ) == NULL )
	{
		return( 0 );
	}
	for( value_index = 0;
	     value_index < 4;
	     value_index++ )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( standard_information_data[ value_index * 8 ] ),
		 (uint64_t) 0x01d08edc0cbccaadULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( standard_information_data[ 32 ] ),
	 file_attribute_flags );
	byte_stream_copy_from_uint32_little_endian(
	 &( standard_information_data[ 52 ] ),
	 security_descriptor_identifier );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x10,
	                     0,
	                     NULL,
	                     0,
	                     standard_information_data,
	                     72 );

	value_size = fsntfs_test_write_file_name_value(
	              file_name_data,
	              parent_file_reference,
	              0,
	              file_attribute_flags,
	              name_ascii,
	              name_length );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x30,
	                     1,
	                     NULL,
	                     0,
	                     file_name_data,
	                     value_size );

	return( attribute_offset );
}

/* Helper to write the last index value and the node header of an index node
 * The node header starts at node_data and the values at offset values_offset of node_data
 * Returns the size of the node
 */
static size_t fsntfs_test_finalize_index_node(
               uint8_t *node_data,
               size_t values_offset,
               size_t data_offset,
               int sub_node_vcn )
{
	uint32_t value_flags = 2;
	uint16_t value_size  = 16;

	if( sub_node_vcn >= 0 )
	{
		value_size   = 24;
		value_flags |= 1;

		byte_stream_copy_from_uint64_little_endian(
		 &( node_data[ data_offset + 16 ] ),
		 (uint64_t) sub_node_vcn );

		byte_stream_copy_from_uint32_little_endian(
		 &( node_data[ 12 ] ),
		 1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( node_data[ data_offset + 8 ] ),
	 value_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( node_data[ data_offset + 12 ] ),
	 value_flags );

	data_offset += value_size;

	byte_stream_copy_from_uint32_little_endian(
	 &( node_data[ 0 ] ),
	 (uint32_t) values_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( node_data[ 4 ] ),
	 (uint32_t) data_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( node_data[ 8 ] ),
	 (uint32_t) data_offset );

	return( data_offset );
}

/* Helper to write the header of an index root
 */
static void fsntfs_test_write_index_root_header(
             uint8_t *index_root_data,
             uint32_t attribute_type,
             uint32_t collation_type )
{
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_data[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_data[ 4 ] ),
	 collation_type );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_data[ 8 ] ),
	 4096 );
	byte_stream_copy_from_uint32_little_endian(
	 &( index_root_data[ 12 ] ),
	 1 );
}

/* Helper to write the header and fix-up values of an index entry (INDX) of a single cluster
 */
static void fsntfs_test_finalize_index_entry(
             uint8_t *index_entry_data,
             uint64_t vcn )
{
	size_t sector_offset = 0;
	int sector_index     = 0;

	index_entry_data[ 0 ] = 'I';
	index_entry_data[ 1 ] = 'N';
	index_entry_data[ 2 ] = 'D';
	index_entry_data[ 3 ] = 'X';

	byte_stream_copy_from_uint16_little_endian(
	 &( index_entry_data[ 4 ] ),
	 40 );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_entry_data[ 6 ] ),
	 9 );
	byte_stream_copy_from_uint64_little_endian(
	 &( index_entry_data[ 16 ] ),
	 vcn );
	byte_stream_copy_from_uint16_little_endian(
	 &( index_entry_data[ 40 ] ),
	 0x0001 );

	for( sector_index = 0;
	     sector_index < 8;
	     sector_index++ )
	{
		sector_offset = (size_t) ( sector_index * 512 ) + 510;

		index_entry_data[ 42 + ( sector_index * 2 ) ] = index_entry_data[ sector_offset ];
		index_entry_data[ 43 + ( sector_index * 2 ) ] = index_entry_data[ sector_offset + 1 ];

		byte_stream_copy_from_uint16_little_endian(
		 &( index_entry_data[ sector_offset ] ),
		 0x0001 );
	}
}

/* Helper to write a $SII index value
 * Returns the value size
 */
static size_t fsntfs_test_write_sii_index_value(
               uint8_t *buffer,
               uint32_t identifier,
               uint64_t data_offset,
               int sub_node_vcn )
{
	uint16_t value_size = 40;

	if( sub_node_vcn >= 0 )
	{
		value_size = 48;

		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ 12 ] ),
		 1 );
		byte_stream_copy_from_uint64_little_endian(
		 &( buffer[ 40 ] ),
		 (uint64_t) sub_node_vcn );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 8 ] ),
	 value_size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 10 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 identifier );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 20 ] ),
	 0x11223344UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 24 ] ),
	 identifier );
	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 28 ] ),
	 data_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 36 ] ),
	 120 );

	return( value_size );
}

/* Helper to write an attribute list entry
 */
static void fsntfs_test_write_attribute_list_entry(
             uint8_t *buffer,
             uint32_t attribute_type,
             uint64_t file_reference,
             uint16_t attribute_id )
{
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0 ] ),
	 attribute_type );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 32 );
	buffer[ 7 ] = 26;

	byte_stream_copy_from_uint64_little_endian(
	 &( buffer[ 16 ] ),
	 file_reference );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 24 ] ),
	 attribute_id );
}

/* Builds a 64 KiB synthetic NTFS volume with additional features
 *
 * MFT entry 1: extension record of MFT entry 4 with the "extra" data stream
 * MFT entry 2: "comp.bin", LZNT1 compressed data of 4096 x 'A'
 * MFT entry 3: "child.txt", which also has the volume name and information attributes
 * MFT entry 4: "list.bin", with an attribute list, security descriptor, object identifier
 *              and transactional data attributes
 * MFT entry 5: root directory, which also contains "wof.bin"
 * MFT entry 9: $Secure with a $SII index sub node that contains identifier 257
 * MFT entry 10: "sub" directory with an index sub node that contains "child.txt"
 * MFT entry 11: "wof.bin", Windows Overlay Filter compressed data of 6000 bytes
 *
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_build_synthetic_ntfs_volume_with_features(
     uint8_t *volume_data,
     size_t volume_data_size )
{
	uint8_t object_identifier[ 64 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	uint8_t wof_reparse_data[ 24 ] = {
		0x17, 0x00, 0x00, 0x80, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	uint8_t attribute_list_data[ 160 ];
	uint8_t index_root_data[ 768 ];
	uint8_t compressed_data_runs[ 7 ] = { 0x11, 0x01, 0x07, 0x01, 0x0f, 0x00, 0x00 };
	uint8_t data_runs[ 4 ] = { 0x11, 0x01, 0x00, 0x00 };
	uint8_t sparse_data_runs[ 3 ] = { 0x01, 0x02, 0x00 };
	uint8_t transactional_data[ 56 ] = { 0 };

	uint8_t *entry_data     = NULL;
	size_t attribute_offset = 0;
	size_t data_offset      = 0;
	size_t data_index       = 0;
	uint64_t root_reference = ( (uint64_t) 1 << 48 ) | 5;

	if( ( volume_data == NULL )
	 || ( volume_data_size < FSNTFS_TEST_FEATURE_VOLUME_SIZE ) )
	{
		return( -1 );
	}
	if( memory_set(
	     volume_data,
	     0,
	     volume_data_size ) == NULL )
	{
		return( -1 );
	}
	if( fsntfs_test_build_synthetic_ntfs_volume(
	     volume_data,
	     32768 ) != 1 )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 40 ] ),
	 (uint64_t) 128 );

	/* MFT entry 2: "comp.bin", cluster 7 contains the compressed data
	 */
	entry_data       = &( volume_data[ 4096 + ( 2 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x00000820UL,
	                    257,
	                    "comp.bin",
	                    8 );
	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     2,
	                     "",
	                     0,
	                     0x0001,
	                     16,
	                     4096,
	                     compressed_data_runs,
	                     7 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 2,
	 0x0001,
	 attribute_offset );

	/* LZNT1 compressed chunk: literal 'A' followed by a copy of 4095 bytes
	 */
	data_offset = 7 * 4096;

	volume_data[ data_offset ]     = 0x03;
	volume_data[ data_offset + 1 ] = 0xb0;
	volume_data[ data_offset + 2 ] = 0x02;
	volume_data[ data_offset + 3 ] = 'A';
	volume_data[ data_offset + 4 ] = 0xfc;
	volume_data[ data_offset + 5 ] = 0x0f;

	/* MFT entry 11: "wof.bin", the chunks of the WofCompressedData stream are stored uncompressed
	 * in clusters 8 and 9
	 */
	entry_data       = &( volume_data[ 4096 + ( 11 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x00000620UL,
	                    256,
	                    "wof.bin",
	                    7 );
	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     2,
	                     "",
	                     0,
	                     0x8000,
	                     2,
	                     6000,
	                     sparse_data_runs,
	                     3 );
	data_runs[ 1 ] = 2;
	data_runs[ 2 ] = 8;

	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     3,
	                     "WofCompressedData",
	                     17,
	                     0,
	                     2,
	                     6004,
	                     data_runs,
	                     4 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0xc0,
	                     4,
	                     NULL,
	                     0,
	                     wof_reparse_data,
	                     24 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 11,
	 0x0001,
	 attribute_offset );

	data_offset = 8 * 4096;

	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ data_offset ] ),
	 4096 );

	for( data_index = 0;
	     data_index < 6000;
	     data_index++ )
	{
		volume_data[ data_offset + 4 + data_index ] = (uint8_t) ( data_index % 251 );
	}

	/* MFT entry 1: extension record of MFT entry 4
	 */
	entry_data = &( volume_data[ 4096 + ( 1 * 1024 ) ] );

	if( memory_set(
	     entry_data,
	     0,
	     1024 ) == NULL )
	{
		return( -1 );
	}
	attribute_offset  = 56;
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     6,
	                     "extra",
	                     5,
	                     (const uint8_t *) "extension",
	                     9 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entry_data[ 32 ] ),
	 ( (uint64_t) 1 << 48 ) | 4 );

	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 1,
	 0x0001,
	 attribute_offset );

	/* MFT entry 4: "list.bin"
	 */
	entry_data       = &( volume_data[ 4096 + ( 4 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x00000020UL,
	                    0,
	                    "list.bin",
	                    8 );

	if( memory_set(
	     attribute_list_data,
	     0,
	     sizeof( attribute_list_data ) ) == NULL )
	{
		return( -1 );
	}
	fsntfs_test_write_attribute_list_entry(
	 &( attribute_list_data[ 0 ] ),
	 0x10,
	 ( (uint64_t) 1 << 48 ) | 4,
	 0 );
	fsntfs_test_write_attribute_list_entry(
	 &( attribute_list_data[ 32 ] ),
	 0x30,
	 ( (uint64_t) 1 << 48 ) | 4,
	 1 );
	fsntfs_test_write_attribute_list_entry(
	 &( attribute_list_data[ 64 ] ),
	 0x80,
	 ( (uint64_t) 1 << 48 ) | 1,
	 6 );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x20,
	                     2,
	                     NULL,
	                     0,
	                     attribute_list_data,
	                     96 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x40,
	                     3,
	                     NULL,
	                     0,
	                     object_identifier,
	                     64 );
	/* The security descriptor is a copy of the one in the $SDS stream
	 */
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x50,
	                     4,
	                     NULL,
	                     0,
	                     &( volume_data[ 16404 ] ),
	                     100 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x100,
	                     5,
	                     "$TXF_DATA",
	                     9,
	                     transactional_data,
	                     56 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 4,
	 0x0001,
	 attribute_offset );

	/* MFT entry 5: root directory
	 */
	entry_data       = &( volume_data[ 4096 + ( 5 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x10000006UL,
	                    256,
	                    ".",
	                    1 );

	if( memory_set(
	     index_root_data,
	     0,
	     sizeof( index_root_data ) ) == NULL )
	{
		return( -1 );
	}
	fsntfs_test_write_index_root_header(
	 index_root_data,
	 0x30,
	 1 );

	data_offset  = 32;
	data_offset += fsntfs_test_write_i30_index_value(
	                &( index_root_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 7,
	                root_reference,
	                0,
	                0x10000010UL,
	                "$Extend",
	                7 );
	data_offset += fsntfs_test_write_i30_index_value(
	                &( index_root_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 2,
	                root_reference,
	                4096,
	                0x00000820UL,
	                "comp.bin",
	                8 );
	data_offset += fsntfs_test_write_i30_index_value(
	                &( index_root_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 4,
	                root_reference,
	                0,
	                0x00000020UL,
	                "list.bin",
	                8 );
	data_offset += fsntfs_test_write_i30_index_value(
	                &( index_root_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 10,
	                root_reference,
	                0,
	                0x10000010UL,
	                "sub",
	                3 );
	data_offset += fsntfs_test_write_i30_index_value(
	                &( index_root_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 11,
	                root_reference,
	                6000,
	                0x00000620UL,
	                "wof.bin",
	                7 );
	data_offset = 16 + fsntfs_test_finalize_index_node(
	                    &( index_root_data[ 16 ] ),
	                    16,
	                    data_offset - 16,
	                    -1 );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x90,
	                     2,
	                     "$I30",
	                     4,
	                     index_root_data,
	                     data_offset );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 5,
	 0x0003,
	 attribute_offset );

	/* MFT entry 10: "sub" directory, the index sub node is stored in cluster 10
	 */
	entry_data       = &( volume_data[ 4096 + ( 10 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x10000010UL,
	                    256,
	                    "sub",
	                    3 );

	if( memory_set(
	     index_root_data,
	     0,
	     sizeof( index_root_data ) ) == NULL )
	{
		return( -1 );
	}
	fsntfs_test_write_index_root_header(
	 index_root_data,
	 0x30,
	 1 );

	data_offset = 16 + fsntfs_test_finalize_index_node(
	                    &( index_root_data[ 16 ] ),
	                    16,
	                    16,
	                    0 );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x90,
	                     2,
	                     "$I30",
	                     4,
	                     index_root_data,
	                     data_offset );
	data_runs[ 1 ] = 1;
	data_runs[ 2 ] = 10;

	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0xa0,
	                     3,
	                     "$I30",
	                     4,
	                     0,
	                     1,
	                     4096,
	                     data_runs,
	                     4 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0xb0,
	                     4,
	                     "$I30",
	                     4,
	                     (const uint8_t *) "\x01\x00\x00\x00\x00\x00\x00\x00",
	                     8 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 10,
	 0x0003,
	 attribute_offset );

	entry_data  = &( volume_data[ 10 * 4096 ] );
	data_offset = 88;

	data_offset += fsntfs_test_write_i30_index_value(
	                &( entry_data[ data_offset ] ),
	                ( (uint64_t) 1 << 48 ) | 3,
	                ( (uint64_t) 1 << 48 ) | 10,
	                11,
	                0x00000020UL,
	                "child.txt",
	                9 );
	fsntfs_test_finalize_index_node(
	 &( entry_data[ 24 ] ),
	 64,
	 data_offset - 24,
	 -1 );
	fsntfs_test_finalize_index_entry(
	 entry_data,
	 0 );

	/* MFT entry 9: $Secure, the $SII sub node is stored in cluster 11
	 */
	entry_data       = &( volume_data[ 4096 + ( 9 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    root_reference,
	                    0x00000006UL,
	                    256,
	                    "$Secure",
	                    7 );
	data_runs[ 2 ] = 4;

	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     2,
	                     "$SDS",
	                     4,
	                     0,
	                     1,
	                     4096,
	                     data_runs,
	                     4 );

	if( memory_set(
	     index_root_data,
	     0,
	     sizeof( index_root_data ) ) == NULL )
	{
		return( -1 );
	}
	fsntfs_test_write_index_root_header(
	 index_root_data,
	 0,
	 16 );

	data_offset  = 32;
	data_offset += fsntfs_test_write_sii_index_value(
	                &( index_root_data[ data_offset ] ),
	                256,
	                0,
	                -1 );
	data_offset = 16 + fsntfs_test_finalize_index_node(
	                    &( index_root_data[ 16 ] ),
	                    16,
	                    data_offset - 16,
	                    0 );

	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x90,
	                     3,
	                     "$SII",
	                     4,
	                     index_root_data,
	                     data_offset );
	data_runs[ 2 ] = 11;

	attribute_offset += fsntfs_test_write_data_runs_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0xa0,
	                     4,
	                     "$SII",
	                     4,
	                     0,
	                     1,
	                     4096,
	                     data_runs,
	                     4 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0xb0,
	                     5,
	                     "$SII",
	                     4,
	                     (const uint8_t *) "\x01\x00\x00\x00\x00\x00\x00\x00",
	                     8 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 9,
	 0x0001,
	 attribute_offset );

	entry_data  = &( volume_data[ 11 * 4096 ] );
	data_offset = 88;

	data_offset += fsntfs_test_write_sii_index_value(
	                &( entry_data[ data_offset ] ),
	                257,
	                128,
	                -1 );
	fsntfs_test_finalize_index_node(
	 &( entry_data[ 24 ] ),
	 64,
	 data_offset - 24,
	 -1 );
	fsntfs_test_finalize_index_entry(
	 entry_data,
	 0 );

	/* Second security descriptor in the $SDS stream
	 */
	if( memory_copy(
	     &( volume_data[ 16384 + 128 ] ),
	     &( volume_data[ 16384 ] ),
	     120 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( volume_data[ 16384 + 132 ] ),
	 257 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 16384 + 136 ] ),
	 (uint64_t) 128 );

	/* MFT entry 3: "child.txt" in "sub"
	 */
	entry_data       = &( volume_data[ 4096 + ( 3 * 1024 ) ] );
	attribute_offset = fsntfs_test_write_entry_start(
	                    entry_data,
	                    ( (uint64_t) 1 << 48 ) | 10,
	                    0x00000020UL,
	                    256,
	                    "child.txt",
	                    9 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x60,
	                     2,
	                     NULL,
	                     0,
	                     (const uint8_t *) "T\0e\0s\0t\0V\0o\0l\0",
	                     14 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x70,
	                     3,
	                     NULL,
	                     0,
	                     (const uint8_t *) "\0\0\0\0\0\0\0\0\x03\x01\x01\0",
	                     12 );
	attribute_offset += fsntfs_test_write_resident_attribute(
	                     &( entry_data[ attribute_offset ] ),
	                     0x80,
	                     4,
	                     NULL,
	                     0,
	                     (const uint8_t *) "Hello NTFS!",
	                     11 );
	fsntfs_test_finalize_mft_entry(
	 entry_data,
	 3,
	 0x0001,
	 attribute_offset );

	return( 1 );
}

/* Renames the "WofCompressedData" stream of "wof.bin" to "XofCompressedData",
 * so that "wof.bin" is read as regular data
 */
void fsntfs_test_synthetic_ntfs_volume_use_regular_data(
      uint8_t *volume_data )
{
	size_t data_offset      = 0;
	size_t mft_entry_offset = FSNTFS_TEST_FEATURE_VOLUME_MFT_OFFSET + ( 11 * 1024 );

	for( data_offset = mft_entry_offset;
	     data_offset < mft_entry_offset + 1022;
	     data_offset++ )
	{
		if( ( volume_data[ data_offset ] == 'W' )
		 && ( volume_data[ data_offset + 2 ] == 'o' ) )
		{
			volume_data[ data_offset ] = 'X';
		}
	}
}

/* The number of calls of a file IO function before it fails once, where -1 represents that it does not fail
 */
int fsntfs_test_file_io_open_attempts_before_fail    = -1;
int fsntfs_test_file_io_read_attempts_before_fail    = -1;
int fsntfs_test_file_io_seek_attempts_before_fail    = -1;
int fsntfs_test_file_io_close_attempts_before_fail   = -1;
int fsntfs_test_file_io_is_open_attempts_before_fail = -1;

typedef struct fsntfs_test_file_io_handle fsntfs_test_file_io_handle_t;

struct fsntfs_test_file_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the handle is open
	 */
	int is_open;
};

/* Determines if a file IO function should fail
 * Returns 1 if the function should fail or 0 if not
 */
static int fsntfs_test_file_io_attempt_fails(
            int *attempts_before_fail )
{
	if( *attempts_before_fail == 0 )
	{
		*attempts_before_fail = -1;

		return( 1 );
	}
	else if( *attempts_before_fail > 0 )
	{
		*attempts_before_fail -= 1;
	}
	return( 0 );
}

/* Frees a failing file IO handle
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_file_io_free(
            intptr_t **io_handle,
            libcerror_error_t **error FSNTFS_TEST_ATTRIBUTE_UNUSED )
{
	FSNTFS_TEST_UNREFERENCED_PARAMETER( error )

	memory_free(
	 *io_handle );

	*io_handle = NULL;

	return( 1 );
}

/* Opens a failing file IO handle
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_file_io_open(
            intptr_t *io_handle,
            int access_flags FSNTFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error )
{
	FSNTFS_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( fsntfs_test_file_io_attempt_fails(
	     &fsntfs_test_file_io_open_attempts_before_fail ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "fsntfs_test_file_io_open: unable to open." );

		return( -1 );
	}
	( (fsntfs_test_file_io_handle_t *) io_handle )->is_open = 1;

	return( 1 );
}

/* Closes a failing file IO handle
 * Returns 0 if successful or -1 on error
 */
static int fsntfs_test_file_io_close(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	if( fsntfs_test_file_io_attempt_fails(
	     &fsntfs_test_file_io_close_attempts_before_fail ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "fsntfs_test_file_io_close: unable to close." );

		return( -1 );
	}
	( (fsntfs_test_file_io_handle_t *) io_handle )->is_open = 0;

	return( 0 );
}

/* Reads from a failing file IO handle
 * Returns the number of bytes read or -1 on error
 */
static ssize_t fsntfs_test_file_io_read(
                intptr_t *io_handle,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error )
{
	fsntfs_test_file_io_handle_t *test_io_handle = (fsntfs_test_file_io_handle_t *) io_handle;
	size_t data_index                            = 0;

	if( fsntfs_test_file_io_attempt_fails(
	     &fsntfs_test_file_io_read_attempts_before_fail ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "fsntfs_test_file_io_read: unable to read." );

		return( -1 );
	}
	if( (size_t) test_io_handle->offset >= test_io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( test_io_handle->data_size - (size_t) test_io_handle->offset ) )
	{
		size = test_io_handle->data_size - (size_t) test_io_handle->offset;
	}
	/* Do not use memory_copy so that the memory test counters are not affected
	 */
	for( data_index = 0;
	     data_index < size;
	     data_index++ )
	{
		buffer[ data_index ] = test_io_handle->data[ test_io_handle->offset + data_index ];
	}
	test_io_handle->offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in a failing file IO handle
 * Returns the offset or -1 on error
 */
static off64_t fsntfs_test_file_io_seek_offset(
                intptr_t *io_handle,
                off64_t offset,
                int whence,
                libcerror_error_t **error )
{
	fsntfs_test_file_io_handle_t *test_io_handle = (fsntfs_test_file_io_handle_t *) io_handle;

	if( whence == SEEK_CUR )
	{
		offset += test_io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) test_io_handle->data_size;
	}
	if( ( offset < 0 )
	 || ( fsntfs_test_file_io_attempt_fails(
	       &fsntfs_test_file_io_seek_attempts_before_fail ) != 0 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_SEEK_FAILED,
		 "fsntfs_test_file_io_seek_offset: unable to seek offset." );

		return( -1 );
	}
	test_io_handle->offset = offset;

	return( offset );
}

/* Determines if a failing file IO handle exists
 * Returns 1
 */
static int fsntfs_test_file_io_exists(
            intptr_t *io_handle FSNTFS_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error FSNTFS_TEST_ATTRIBUTE_UNUSED )
{
	FSNTFS_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* Determines if a failing file IO handle is open
 * Returns 1 if open or 0 if not
 */
static int fsntfs_test_file_io_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	if( fsntfs_test_file_io_attempt_fails(
	     &fsntfs_test_file_io_is_open_attempts_before_fail ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "fsntfs_test_file_io_is_open: unable to determine if open." );

		return( -1 );
	}
	return( ( (fsntfs_test_file_io_handle_t *) io_handle )->is_open );
}

/* Retrieves the size of a failing file IO handle
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_file_io_get_size(
            intptr_t *io_handle,
            size64_t *size,
            libcerror_error_t **error FSNTFS_TEST_ATTRIBUTE_UNUSED )
{
	FSNTFS_TEST_UNREFERENCED_PARAMETER( error )

	*size = (size64_t) ( (fsntfs_test_file_io_handle_t *) io_handle )->data_size;

	return( 1 );
}

/* Creates and opens a file IO handle of which the open, close, read, seek
 * and is open functions can be made to fail
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_open_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	fsntfs_test_file_io_handle_t *io_handle = NULL;

	io_handle = memory_allocate_structure(
	             fsntfs_test_file_io_handle_t );

	if( io_handle == NULL )
	{
		return( -1 );
	}
	io_handle->data      = data;
	io_handle->data_size = data_size;
	io_handle->offset    = 0;
	io_handle->is_open   = 0;

	if( libbfio_handle_initialize(
	     file_io_handle,
	     (intptr_t *) io_handle,
	     &fsntfs_test_file_io_free,
	     NULL,
	     &fsntfs_test_file_io_open,
	     &fsntfs_test_file_io_close,
	     &fsntfs_test_file_io_read,
	     NULL,
	     &fsntfs_test_file_io_seek_offset,
	     &fsntfs_test_file_io_exists,
	     &fsntfs_test_file_io_is_open,
	     &fsntfs_test_file_io_get_size,
	     LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	     error ) != 1 )
	{
		memory_free(
		 io_handle );

		return( -1 );
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

#if defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

/* Creates a temporary file containing the specified data
 * Returns 1 if successful or -1 on error
 */
int fsntfs_test_create_temp_file(
     char *filename,
     size_t filename_size,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function    = "fsntfs_test_create_temp_file";
	const char *template_str = "fsntfs_test_XXXXXX";
	size_t template_length   = 18;
	size_t write_offset      = 0;
	ssize_t write_count      = 0;
	int file_descriptor      = -1;

	if( filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid filename.",
		 function );

		return( -1 );
	}
	if( filename_size <= template_length )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: invalid filename size value too small.",
		 function );

		return( -1 );
	}
	if( data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid data.",
		 function );

		return( -1 );
	}
	if( memory_copy(
	     filename,
	     template_str,
	     template_length + 1 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy filename template.",
		 function );

		return( -1 );
	}
	file_descriptor = mkstemp(
	                   filename );

	if( file_descriptor == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to create temporary file.",
		 function );

		return( -1 );
	}
#if defined( __MINGW32__ ) && defined( _O_BINARY )
	_setmode(
	 file_descriptor,
	 _O_BINARY );
#endif
	while( write_offset < data_size )
	{
		write_count = write(
		               file_descriptor,
		               &( data[ write_offset ] ),
		               data_size - write_offset );

		if( write_count <= 0 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_IO,
			 LIBCERROR_IO_ERROR_WRITE_FAILED,
			 "%s: unable to write temporary file.",
			 function );

			close(
			 file_descriptor );
			unlink(
			 filename );

			return( -1 );
		}
		write_offset += (size_t) write_count;
	}
	if( close(
	     file_descriptor ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close temporary file.",
		 function );

		unlink(
		 filename );

		return( -1 );
	}
	return( 1 );
}

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

