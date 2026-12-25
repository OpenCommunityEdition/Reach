#pragma once
#ifndef __MINIZIP_ZIP_H__
#define __MINIZIP_ZIP_H__

/* ---------- headers */

#include "omaha\zlib\zlib.h"

/* ---------- definitions */

typedef void * zipFile;

typedef struct tm_zip_s
{
    uInt tm_sec;
    uInt tm_min;
    uInt tm_hour;
    uInt tm_mday;
    uInt tm_mon;
    uInt tm_year;
} tm_zip;

typedef struct
{
    tm_zip tmz_date;
    uLong dosDate;
    uLong internal_fa;
    uLong external_fa;
} zip_fileinfo;

/* ---------- prototypes */

#ifdef __cplusplus
extern "C" {
#endif

extern zipFile zipOpen(char const * pathname, int append);
extern int zipOpenNewFileInZip(
    zipFile file,
    char const * filename,
    zip_fileinfo const * zipfi,
    void const * extrafield_local,
    uInt size_extrafield_local,
    void const * extrafield_global,
    uInt size_extrafield_global,
    char const * comment,
    int method,
    int level);
extern int zipWriteInFileInZip(zipFile file, void const * buf, unsigned int len);
extern int zipCloseFileInZip(zipFile file);
extern int zipClose(zipFile file, char const * global_comment);

#ifdef __cplusplus
}
#endif

#endif // __MINIZIP_ZIP_H__
