/*
 * Xbox 360 (Win32-derived) TIFF file I/O and memory management routines.
 * Reconstructed from libtiff/tif_xbox.cpp (Halo: Reach tag_debug).
 */

#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <xtl.h>

extern "C" {

typedef void* tdata_t;
typedef void* thandle_t;
typedef int tsize_t;
typedef unsigned int toff_t;

typedef struct tiff TIFF;

typedef tsize_t (*TIFFReadWriteProc)(thandle_t, tdata_t, tsize_t);
typedef toff_t (*TIFFSeekProc)(thandle_t, toff_t, int);
typedef int (*TIFFCloseProc)(thandle_t);
typedef toff_t (*TIFFSizeProc)(thandle_t);
typedef int (*TIFFMapFileProc)(thandle_t, tdata_t*, toff_t*);
typedef void (*TIFFUnmapFileProc)(thandle_t, tdata_t, toff_t);
typedef void (*TIFFErrorHandler)(const char*, const char*, va_list);

#include "libtiff/tiffiop.h"

TIFF* TIFFClientOpen(
    const char* name,
    const char* mode,
    thandle_t clientdata,
    TIFFReadWriteProc readproc,
    TIFFReadWriteProc writeproc,
    TIFFSeekProc seekproc,
    TIFFCloseProc closeproc,
    TIFFSizeProc sizeproc,
    TIFFMapFileProc mapproc,
    TIFFUnmapFileProc unmapproc);

int _TIFFgetMode(const char* mode, const char* module);
void TIFFErrorExt(thandle_t fd, const char* module, const char* fmt, ...);

static tsize_t _tiffReadProc(thandle_t fd, tdata_t buf, tsize_t size)
{
    DWORD dwSizeRead;
    if (!ReadFile(fd, buf, size, &dwSizeRead, NULL))
        return (0);
    return ((tsize_t)dwSizeRead);
}

static tsize_t _tiffWriteProc(thandle_t fd, tdata_t buf, tsize_t size)
{
    DWORD dwSizeWritten;
    if (!WriteFile(fd, buf, size, &dwSizeWritten, NULL))
        return (0);
    return ((tsize_t)dwSizeWritten);
}

static toff_t _tiffSeekProc(thandle_t fd, toff_t off, int whence)
{
    DWORD dwMoveMethod;
    LONG high;

    if (off == 0xffffffff)
        return (0xffffffff);

    switch (whence) {
    case SEEK_SET:
        dwMoveMethod = FILE_BEGIN;
        break;
    case SEEK_CUR:
        dwMoveMethod = FILE_CURRENT;
        break;
    case SEEK_END:
        dwMoveMethod = FILE_END;
        break;
    default:
        dwMoveMethod = FILE_BEGIN;
        break;
    }

    high = 0;
    return ((toff_t)SetFilePointer(fd, off, &high, dwMoveMethod));
}

static int _tiffCloseProc(thandle_t fd)
{
    return (CloseHandle(fd) ? 0 : -1);
}

static toff_t _tiffSizeProc(thandle_t fd)
{
    return ((toff_t)GetFileSize(fd, NULL));
}

static int _tiffMapProc(thandle_t fd, tdata_t* pbase, toff_t* psize)
{
    (void)fd;
    (void)pbase;
    (void)psize;
    return (0);
}

static void _tiffUnmapProc(thandle_t fd, tdata_t base, toff_t size)
{
    (void)fd;
    (void)base;
    (void)size;
}

TIFF* TIFFFdOpen(int ifd, const char* name, const char* mode)
{
    TIFF* tif;

    tif = TIFFClientOpen(
        name,
        mode,
        (thandle_t)ifd,
        _tiffReadProc,
        _tiffWriteProc,
        _tiffSeekProc,
        _tiffCloseProc,
        _tiffSizeProc,
        _tiffMapProc,
        _tiffUnmapProc);
    if (tif)
        tif->tif_fd = ifd;
    return (tif);
}

TIFF* TIFFOpen(const char* name, const char* mode)
{
    static const char module[] = "TIFFOpen";
    thandle_t fd;
    int m;
    DWORD dwMode;
    TIFF* tif;

    m = _TIFFgetMode(mode, module);

    switch (m) {
    case O_RDONLY:
        dwMode = OPEN_EXISTING;
        break;
    case O_RDWR:
        dwMode = OPEN_ALWAYS;
        break;
    case O_RDWR | O_CREAT:
        dwMode = OPEN_ALWAYS;
        break;
    case O_RDWR | O_TRUNC:
        dwMode = CREATE_ALWAYS;
        break;
    case O_RDWR | O_CREAT | O_TRUNC:
        dwMode = CREATE_ALWAYS;
        break;
    default:
        return ((TIFF*)0);
    }

    fd = (thandle_t)CreateFileA(
        name,
        (m == O_RDONLY) ? GENERIC_READ : (GENERIC_READ | GENERIC_WRITE),
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        dwMode,
        (m == O_RDONLY) ? FILE_ATTRIBUTE_READONLY : FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (fd == INVALID_HANDLE_VALUE) {
        TIFFErrorExt(0, module, "%s: Cannot open", name);
        return ((TIFF*)0);
    }

    tif = TIFFFdOpen((int)fd, name, mode);
    if (!tif)
        CloseHandle(fd);
    return (tif);
}

tdata_t _TIFFmalloc(tsize_t s)
{
    return ((tdata_t)GlobalAlloc(GMEM_FIXED, s));
}

void _TIFFfree(tdata_t p)
{
    GlobalFree(p);
}

tdata_t _TIFFrealloc(tdata_t p, tsize_t s)
{
    void* pvTmp;
    tsize_t old;

    if (p == NULL)
        return ((tdata_t)GlobalAlloc(GMEM_FIXED, s));

    old = GlobalSize(p);
    if (old >= s) {
        if ((pvTmp = GlobalAlloc(GMEM_FIXED, s)) != NULL) {
            memcpy(pvTmp, p, s);
            GlobalFree(p);
        }
    } else {
        if ((pvTmp = GlobalAlloc(GMEM_FIXED, s)) != NULL) {
            memcpy(pvTmp, p, old);
            GlobalFree(p);
        }
    }
    return ((tdata_t)pvTmp);
}

void _TIFFmemset(void* p, int v, tsize_t c)
{
    XMemSet(p, v, c);
}

void _TIFFmemcpy(void* d, const void* s, tsize_t c)
{
    XMemCpy(d, s, c);
}

int _TIFFmemcmp(const void* p1, const void* p2, tsize_t c)
{
    return (memcmp(p1, p2, c));
}

static void XboxWarningHandler(const char* module, const char* fmt, va_list ap)
{
    if (module != NULL)
        fprintf_s(stderr, "%s: ", module);
    fprintf_s(stderr, "Warning, ");
    vfprintf_s(stderr, fmt, ap);
    fprintf_s(stderr, ".\n");
}
TIFFErrorHandler _TIFFwarningHandler = XboxWarningHandler;

static void XboxErrorHandler(const char* module, const char* fmt, va_list ap)
{
    if (module != NULL)
        fprintf_s(stderr, "%s: ", module);
    vfprintf_s(stderr, fmt, ap);
    fprintf_s(stderr, ".\n");
}
TIFFErrorHandler _TIFFerrorHandler = XboxErrorHandler;

} // extern "C"
