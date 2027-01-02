#ifndef _TIFFIO_
#define _TIFFIO_

#include "tiff.h"

typedef struct tiff TIFF;

typedef uint32 ttag_t;
typedef uint16 tdir_t;
typedef uint16 tsample_t;
typedef uint32 tstrip_t;
typedef uint32 ttile_t;
typedef int32 tsize_t;
typedef void* tdata_t;
typedef uint32 toff_t;
typedef void* thandle_t;

typedef int (*TIFFInitMethod)(TIFF*, int);

typedef struct {
    char* name;
    uint16 scheme;
    TIFFInitMethod init;
} TIFFCodec;

typedef int (*TIFFMapFileProc)(thandle_t, tdata_t*, toff_t*);
typedef void (*TIFFUnmapFileProc)(thandle_t, tdata_t, toff_t);

#if defined(__cplusplus)
extern "C" {
#endif

extern const TIFFCodec* TIFFFindCODEC(uint16);
extern int TIFFIsCODECConfigured(uint16);
extern void TIFFErrorExt(thandle_t, const char*, const char*, ...);

#if defined(__cplusplus)
}
#endif


#include <stdarg.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*TIFFErrorHandler)(const char*, const char*, va_list);
typedef void (*TIFFErrorHandlerExt)(thandle_t, const char*, const char*, va_list);
typedef tsize_t (*TIFFReadWriteProc)(thandle_t, tdata_t, tsize_t);
typedef toff_t (*TIFFSeekProc)(thandle_t, toff_t, int);
typedef int (*TIFFCloseProc)(thandle_t);
typedef toff_t (*TIFFSizeProc)(thandle_t);
extern TIFFErrorHandler _TIFFerrorHandler;
extern TIFFErrorHandler TIFFSetErrorHandler(TIFFErrorHandler);
extern TIFFErrorHandlerExt TIFFSetErrorHandlerExt(TIFFErrorHandlerExt);
extern void TIFFError(const char*, const char*, ...);
extern int TIFFGetField(TIFF*, ttag_t, ...);
extern tstrip_t TIFFComputeStrip(TIFF*, uint32, tsample_t);
extern tstrip_t TIFFNumberOfStrips(TIFF*);
extern tsize_t TIFFVStripSize(TIFF*, uint32);
extern tsize_t TIFFRawStripSize(TIFF*, tstrip_t);
extern tsize_t TIFFStripSize(TIFF*);
extern uint32 TIFFDefaultStripSize(TIFF*, uint32);
extern tsize_t TIFFScanlineSize(TIFF*);
extern tsize_t TIFFRasterScanlineSize(TIFF*);
extern int TIFFWriteDirectory(TIFF*);
#ifdef __cplusplus
}
#endif

#endif /* _TIFFIO_ */
