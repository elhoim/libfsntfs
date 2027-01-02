/*
 * Tools mount_fuse functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_SYS_STAT_H ) || defined( WINAPI )
#include <sys/stat.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsntfs_test_functions.h"
#include "fsntfs_test_libbfio.h"
#include "fsntfs_test_libcerror.h"
#include "fsntfs_test_libfsntfs.h"
#include "fsntfs_test_macros.h"
#include "fsntfs_test_memory.h"
#include "fsntfs_test_rwlock.h"
#include "fsntfs_test_unused.h"

#include "../fsntfstools/mount_file_entry.h"
#include "../fsntfstools/mount_file_system.h"
#include "../fsntfstools/mount_fuse.h"
#include "../fsntfstools/mount_handle.h"

/* The names of the members of mount_fuse_stat_t
 */
#if defined( __APPLE__ ) && defined( FUSE_DARWIN_ENABLE_EXTENSIONS ) && FUSE_DARWIN_ENABLE_EXTENSIONS == 1
#define FSNTFS_TEST_STAT_SIZE	size
#define FSNTFS_TEST_STAT_MODE	mode
#define FSNTFS_TEST_STAT_NLINK	nlink
#define FSNTFS_TEST_STAT_ATIME	atimespec.tv_sec
#define FSNTFS_TEST_STAT_CTIME	ctimespec.tv_sec
#define FSNTFS_TEST_STAT_MTIME	mtimespec.tv_sec
#else
#define FSNTFS_TEST_STAT_SIZE	st_size
#define FSNTFS_TEST_STAT_MODE	st_mode
#define FSNTFS_TEST_STAT_NLINK	st_nlink
#define FSNTFS_TEST_STAT_ATIME	st_atime
#define FSNTFS_TEST_STAT_CTIME	st_ctime
#define FSNTFS_TEST_STAT_MTIME	st_mtime
#endif

#if !defined( LIBFSNTFS_HAVE_BFIO )

LIBFSNTFS_EXTERN \
int libfsntfs_volume_open_file_io_handle(
     libfsntfs_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsntfs_error_t **error );

#endif /* !defined( LIBFSNTFS_HAVE_BFIO ) */

/* The mount handle used by the FUSE functions
 */
mount_handle_t *fsntfsmount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

/* The names passed to the directory filler
 */
static char fsntfs_test_tools_mount_fuse_names[ 16 ][ 32 ];

/* The stat info of the names passed to the directory filler
 */
static mount_fuse_stat_t fsntfs_test_tools_mount_fuse_stat_info[ 16 ];

/* The number of names passed to the directory filler
 */
static int fsntfs_test_tools_mount_fuse_number_of_names = 0;

/* The index of the name for which the directory filler returns that the buffer is full
 */
static int fsntfs_test_tools_mount_fuse_full_index = -1;

/* Directory filler
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
static int fsntfs_test_tools_mount_fuse_filler(
            void *buffer FSNTFS_TEST_ATTRIBUTE_UNUSED,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset FSNTFS_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags FSNTFS_TEST_ATTRIBUTE_UNUSED )
#else
static int fsntfs_test_tools_mount_fuse_filler(
            void *buffer FSNTFS_TEST_ATTRIBUTE_UNUSED,
            const char *name,
            const mount_fuse_stat_t *stat_info,
            off_t offset FSNTFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_length = 0;
	int name_index     = fsntfs_test_tools_mount_fuse_number_of_names;

	FSNTFS_TEST_UNREFERENCED_PARAMETER( buffer )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	FSNTFS_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( name_index == fsntfs_test_tools_mount_fuse_full_index )
	{
		return( 1 );
	}
	if( name_index < 16 )
	{
		name_length = narrow_string_length(
		               name );

		if( name_length > 31 )
		{
			name_length = 31;
		}
		narrow_string_copy(
		 fsntfs_test_tools_mount_fuse_names[ name_index ],
		 name,
		 name_length );

		fsntfs_test_tools_mount_fuse_names[ name_index ][ name_length ] = 0;
		fsntfs_test_tools_mount_fuse_stat_info[ name_index ]            = *stat_info;
	}
	fsntfs_test_tools_mount_fuse_number_of_names++;

	return( 0 );
}

/* Calls mount_fuse_getattr with the arguments of the FUSE version
 * Returns the result of mount_fuse_getattr
 */
static int fsntfs_test_tools_mount_fuse_getattr(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Calls mount_fuse_readdir with the directory filler and the arguments of the FUSE version
 * Returns the result of mount_fuse_readdir
 */
static int fsntfs_test_tools_mount_fuse_readdir(
            const char *path,
            struct fuse_file_info *file_info )
{
	fsntfs_test_tools_mount_fuse_number_of_names = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &fsntfs_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &fsntfs_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Creates the mount handle and opens the volume data
 * Returns 1 if successful or -1 on error
 */
static int fsntfs_test_tools_mount_fuse_open_volume(
            uint8_t *volume_data,
            libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	libfsntfs_volume_t *volume       = NULL;

	if( mount_handle_initialize(
	     &fsntfsmount_mount_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( fsntfs_test_open_file_io_handle(
	     &file_io_handle,
	     volume_data,
	     FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libfsntfs_volume_initialize(
	     &volume,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libfsntfs_volume_open_file_io_handle(
	     volume,
	     file_io_handle,
	     LIBFSNTFS_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_file_system_set_volume(
	     fsntfsmount_mount_handle->file_system,
	     volume,
	     error ) != 1 )
	{
		goto on_error;
	}
	fsntfsmount_mount_handle->file_io_handle = file_io_handle;

	return( 1 );

on_error:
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
	mount_handle_free(
	 &fsntfsmount_mount_handle,
	 NULL );

	return( -1 );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          S_IFDIR | 0555,
	          (int64_t) 1000000001LL,
	          (int64_t) 2000000002LL,
	          (int64_t) 3000000003LL,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_size",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_SIZE,
	 (int64_t) 1234 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "st_nlink",
	 (int) stat_info.FSNTFS_TEST_STAT_NLINK,
	 2 );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_atime",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_ATIME,
	 (int64_t) 1 );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_ctime",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_CTIME,
	 (int64_t) 2 );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_mtime",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_MTIME,
	 (int64_t) 3 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          1234,
	          S_IFREG,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) INT64_MAX + 1,
	          S_IFREG,
	          0,
	          0,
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

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          "name",
	          &stat_info,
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

/* Tests the mount_fuse file and directory functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_fuse_functions(
     void )
{
	const char *expected_names[ 7 ] = {
		".", "..", "$Extend", "comp.bin", "list.bin", "sub", "wof.bin" };

	char buffer[ 64 ];
	mount_fuse_stat_t stat_info;
	struct fuse_file_info file_info;

	libcerror_error_t *error = NULL;
	uint8_t *volume_data     = NULL;
	int name_index           = 0;
	int result               = 0;

#if defined( HAVE_FSNTFS_TEST_MEMORY )
	int test_number          = 0;
#endif

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		return( 0 );
	}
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

	result = fsntfs_test_tools_mount_fuse_open_volume(
	          volume_data,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = fsntfs_test_tools_mount_fuse_getattr(
	          "/comp.bin",
	          &stat_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "st_mode",
	 (int) stat_info.FSNTFS_TEST_STAT_MODE,
	 (int) ( S_IFREG | 0444 ) );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_size",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_SIZE,
	 (int64_t) 4096 );

	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_mtime",
	 (int64_t) stat_info.FSNTFS_TEST_STAT_MTIME,
	 (int64_t) 1431672895 );

	result = fsntfs_test_tools_mount_fuse_getattr(
	          "/sub",
	          &stat_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "st_mode",
	 (int) stat_info.FSNTFS_TEST_STAT_MODE,
	 (int) ( S_IFDIR | 0555 ) );

	result = fsntfs_test_tools_mount_fuse_getattr(
	          "/missing",
	          &stat_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsntfs_test_tools_mount_fuse_getattr(
	          "",
	          &stat_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsntfs_test_tools_mount_fuse_getattr(
	          NULL,
	          &stat_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsntfs_test_tools_mount_fuse_getattr(
	          "/",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open, mount_fuse_read and mount_fuse_release
	 */
	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/comp.bin",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/missing",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/comp.bin",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/comp.bin",
	          buffer,
	          64,
	          0,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/comp.bin",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/comp.bin",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/comp.bin",
	          buffer,
	          64,
	          4094,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 2 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 1 ]",
	 (int) buffer[ 1 ],
	 (int) 'A' );

	result = mount_fuse_read(
	          "/comp.bin",
	          buffer,
	          64,
	          -1,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          64,
	          0,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/comp.bin",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/comp.bin",
	          buffer,
	          64,
	          0,
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/comp.bin",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/comp.bin",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/missing",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = fsntfs_test_tools_mount_fuse_readdir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsntfs_test_tools_mount_fuse_readdir(
	          NULL,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsntfs_test_tools_mount_fuse_readdir(
	          "/",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsntfs_test_tools_mount_fuse_readdir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_names",
	 fsntfs_test_tools_mount_fuse_number_of_names,
	 7 );

	for( name_index = 0;
	     name_index < 7;
	     name_index++ )
	{
		result = narrow_string_compare(
		          fsntfs_test_tools_mount_fuse_names[ name_index ],
		          expected_names[ name_index ],
		          narrow_string_length( expected_names[ name_index ] ) + 1 );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	FSNTFS_TEST_ASSERT_EQUAL_INT64(
	 "st_size",
	 (int64_t) fsntfs_test_tools_mount_fuse_stat_info[ 6 ].FSNTFS_TEST_STAT_SIZE,
	 (int64_t) 6000 );

	/* Test a filler that reports the buffer is full
	 */
	for( name_index = 0;
	     name_index < 3;
	     name_index++ )
	{
		fsntfs_test_tools_mount_fuse_full_index      = name_index;

		result = fsntfs_test_tools_mount_fuse_readdir(
		          "/",
		          &file_info );

		fsntfs_test_tools_mount_fuse_full_index = -1;

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "number_of_names",
		 fsntfs_test_tools_mount_fuse_number_of_names,
		 name_index );
	}
#if defined( HAVE_FSNTFS_TEST_MEMORY )

	/* Test mount_fuse_readdir with malloc failing
	 */
	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail      = test_number;
		/* The malloc function sets errno on failure, the replacement does not
		 */
		errno = ENOMEM;

		result = fsntfs_test_tools_mount_fuse_readdir(
		          "/",
		          &file_info );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			break;
		}
		/* A failure that is not reported must not change the listing
		 */
		if( result == 0 )
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "number_of_names",
			 fsntfs_test_tools_mount_fuse_number_of_names,
			 7 );
		}
	}
	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSNTFS_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	/* Test mount_fuse_getattr with malloc and memset failing
	 */
	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		fsntfs_test_malloc_attempts_before_fail = test_number;
		errno                                   = ENOMEM;

		result = fsntfs_test_tools_mount_fuse_getattr(
		          "/list.bin",
		          &stat_info );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			break;
		}
		/* A failure that is not reported must not change the values
		 */
		if( result == 0 )
		{
			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "st_mode",
			 (int) stat_info.FSNTFS_TEST_STAT_MODE,
			 (int) ( S_IFREG | 0444 ) );
		}
	}
	FSNTFS_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 1000 );

	fsntfs_test_memset_attempts_before_fail = 0;
	errno                                   = ENOMEM;

	result = fsntfs_test_tools_mount_fuse_getattr(
	          "/list.bin",
	          &stat_info );

	/* The compiler can replace the memset function by inline code
	 */
	if( fsntfs_test_memset_attempts_before_fail != -1 )
	{
		fsntfs_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}

#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	FSNTFS_TEST_ASSERT_IS_NULL(
	 "fsntfsmount_mount_handle",
	 fsntfsmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	/* Test mount_fuse_readlink on a volume with a symbolic link
	 */
	result = fsntfs_test_build_synthetic_ntfs_volume(
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsntfs_test_tools_mount_fuse_open_volume(
	          volume_data,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_readlink(
	          "/test.txt",
	          buffer,
	          64 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "\\??\\C:\\target.txt",
	          18 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_readlink(
	          "/test.txt",
	          buffer,
	          2 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_readlink(
	          "/missing",
	          buffer,
	          64 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          "",
	          buffer,
	          64 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_readlink(
	          NULL,
	          buffer,
	          64 );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	mount_fuse_destroy(
	 NULL );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	/* Free the file entry of a file or directory that is still open
	 */
	if( file_info.fh != (uint64_t) 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	mount_fuse_destroy(
	 NULL );

	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the mount handle, mount file system and FUSE functions with internal values
 * that are missing and failing lock functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_fuse_invalid_internal_values(
     void )
{
#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
	mount_fuse_stat_t stat_info;
#endif
	struct fuse_file_info file_info;

	mount_file_system_t *file_system = NULL;
	mount_file_entry_t *file_entry   = NULL;
	libcerror_error_t *error         = NULL;
	uint8_t *volume_data             = NULL;
	int result                       = 0;

#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )
	int test_number                  = 0;
#endif

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		return( 0 );
	}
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

	result = fsntfs_test_tools_mount_fuse_open_volume(
	          volume_data,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a mount handle without a file system
	 */
	file_system                           = fsntfsmount_mount_handle->file_system;
	fsntfsmount_mount_handle->file_system = NULL;

	result = mount_handle_signal_abort(
	          fsntfsmount_mount_handle,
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

	result = mount_handle_close(
	          fsntfsmount_mount_handle,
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

	/* The mount handle is not freed when it cannot be closed
	 */
	mount_fuse_destroy(
	 NULL );

	FSNTFS_TEST_ASSERT_IS_NOT_NULL(
	 "fsntfsmount_mount_handle",
	 fsntfsmount_mount_handle );

	fsntfsmount_mount_handle->file_system = file_system;

	/* Test an empty path and a file entry that is already set
	 */
	result = mount_handle_get_file_entry_by_path(
	          fsntfsmount_mount_handle,
	          "",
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

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_handle_get_file_entry_by_path(
	          fsntfsmount_mount_handle,
	          "/comp.bin",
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

	result = mount_file_system_initialize(
	          &file_system,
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

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK )

	/* Test mount_fuse_getattr with a failing lock
	 */
	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = fsntfs_test_tools_mount_fuse_getattr(
		          "/comp.bin",
		          &stat_info );

		if( fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

			break;
		}
		FSNTFS_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_readdir with a failing lock
	 */
	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = fsntfs_test_tools_mount_fuse_readdir(
		          "/",
		          &file_info );

		if( fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			fsntfs_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

			break;
		}
		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_FSNTFS_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSNTFS_TEST_MEMORY )

	/* Test mount_fuse_readdir with memset failing
	 */
	fsntfs_test_memset_attempts_before_fail = 0;

	result = fsntfs_test_tools_mount_fuse_readdir(
	          "/",
	          &file_info );

	/* The compiler can replace the memset function by inline code
	 */
	if( fsntfs_test_memset_attempts_before_fail != -1 )
	{
		fsntfs_test_memset_attempts_before_fail = -1;
	}
	else
	{
		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}

#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	/* Restore the file system, so that it is freed
	 */
	if( ( fsntfsmount_mount_handle != NULL )
	 && ( fsntfsmount_mount_handle->file_system == NULL ) )
	{
		fsntfsmount_mount_handle->file_system = file_system;
	}
	/* Free the file entry of a file or directory that is still open
	 */
	if( file_info.fh != (uint64_t) 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	mount_fuse_destroy(
	 NULL );

	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#if defined( HAVE_FSNTFS_TEST_MEMORY ) && defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

/* Tests the mount_handle_open function with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsntfs_test_tools_mount_fuse_open_memory_failure(
     void )
{
	char temp_filename[ 64 ];

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	uint8_t *volume_data         = NULL;
	int result                   = 0;
	int temp_file_created        = 0;
	int test_number              = 0;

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

	result = fsntfs_test_create_temp_file(
	          temp_filename,
	          64,
	          volume_data,
	          FSNTFS_TEST_FEATURE_VOLUME_SIZE,
	          &error );

	FSNTFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	temp_file_created = 1;

	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsntfs_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          temp_filename,
		          &error );

		if( fsntfs_test_malloc_attempts_before_fail != -1 )
		{
			fsntfs_test_malloc_attempts_before_fail = -1;

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_close(
			          mount_handle,
			          &error );

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = mount_handle_free(
			          &mount_handle,
			          &error );

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			break;
		}
		/* An allocation failure can be recovered from, in which case the volume is opened
		 */
		if( result == 1 )
		{
			result = mount_handle_close(
			          mount_handle,
			          &error );

			FSNTFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			FSNTFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		result = mount_handle_free(
		          &mount_handle,
		          &error );

		FSNTFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	unlink(
	 temp_filename );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	fsntfs_test_malloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( temp_file_created != 0 )
	{
		unlink(
		 temp_filename );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSNTFS_TEST_MEMORY ) && defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	FSNTFS_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fsntfs_test_tools_mount_fuse_set_stat_info );

	FSNTFS_TEST_RUN(
	 "mount_fuse_functions",
	 fsntfs_test_tools_mount_fuse_functions );

	FSNTFS_TEST_RUN(
	 "mount_fuse_invalid_internal_values",
	 fsntfs_test_tools_mount_fuse_invalid_internal_values );

#if defined( HAVE_FSNTFS_TEST_MEMORY ) && defined( HAVE_MKSTEMP ) && defined( HAVE_UNLINK ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	FSNTFS_TEST_RUN(
	 "mount_handle_open",
	 fsntfs_test_tools_mount_fuse_open_memory_failure );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
#else
	return( EXIT_SUCCESS );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */
}
