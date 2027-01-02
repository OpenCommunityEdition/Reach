#ifndef _TIFFIOP_
#define _TIFFIOP_

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "tiffio.h"
#include "tif_dir.h"

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifndef O_RDONLY
#define O_RDONLY 0x0000
#endif

typedef unsigned char* tidata_t;

typedef tsize_t (*TIFFReadWriteProc)(thandle_t, tdata_t, tsize_t);
typedef toff_t (*TIFFSeekProc)(thandle_t, toff_t, int);
typedef int (*TIFFCloseProc)(thandle_t);
typedef toff_t (*TIFFSizeProc)(thandle_t);

typedef void (*TIFFVoidMethod)(TIFF*);
typedef int (*TIFFBoolMethod)(TIFF*);
typedef int (*TIFFPreMethod)(TIFF*, tsample_t);
typedef int (*TIFFCodeMethod)(TIFF*, tidata_t, tsize_t, tsample_t);
typedef int (*TIFFSeekMethod)(TIFF*, uint32);
typedef void (*TIFFPostMethod)(TIFF*, tidata_t, tsize_t);
typedef uint32 (*TIFFStripMethod)(TIFF*, uint32);
typedef void (*TIFFTileMethod)(TIFF*, uint32*, uint32*);

#define TIFF_FILLORDER      0x00003U
#define TIFF_DIRTYHEADER    0x00004U
#define TIFF_DIRTYDIRECT    0x00008U
#define TIFF_BUFFERSETUP    0x00010U
#define TIFF_CODERSETUP     0x00020U
#define TIFF_BEENWRITING    0x00040U
#define TIFF_SWAB           0x00080U
#define TIFF_NOBITREV       0x00100U
#define TIFF_MYBUFFER       0x00200U
#define TIFF_ISTILED        0x00400U
#define TIFF_MAPPED         0x00800U
#define TIFF_POSTENCODE     0x01000U
#define TIFF_INSUBIFD       0x02000U
#define TIFF_UPSAMPLED      0x04000U
#define TIFF_STRIPCHOP      0x08000U
#define TIFF_HEADERONLY     0x10000U
#define TIFF_NOREADRAW      0x20000U
#define TIFF_INCUSTOMIFD    0x40000U
#define TIFF_BIGTIFF        0x80000U

#define PLANARCONFIG_CONTIG   1
#define PLANARCONFIG_SEPARATE 2

#define FIELD_IMAGEDIMENSIONS 1
#define FIELD_TILEDIMENSIONS  2
#define FIELD_IMAGELENGTH     2
#define FIELD_ROWSPERSTRIP    17
#define FIELD_PLANARCONFIG    20
#define FIELD_STRIPOFFSETS    25
#define FIELD_STRIPBYTECOUNTS 24

#define TIFFFieldSet(tif, field) \
    ((tif)->tif_dir.td_fieldsset[(field) / 32] & (1UL << ((field) & 0x1f)))
#define TIFFSetFieldBit(tif, field) \
    ((tif)->tif_dir.td_fieldsset[(field) / 32] |= (1UL << ((field) & 0x1f)))

#define isUnspecified(tif, f) \
    (TIFFFieldSet(tif, f) && (tif)->tif_dir.td_imagelength == 0)

#define isTiled(tif)        (((tif)->tif_flags & TIFF_ISTILED) != 0)
#define isMapped(tif)       (((tif)->tif_flags & TIFF_MAPPED) != 0)
#define isFillOrder(tif, o) (((tif)->tif_flags & (o)) != 0)
#define isUpSampled(tif)    (((tif)->tif_flags & TIFF_UPSAMPLED) != 0)
#define isBigEndian(tif)    (((tif)->tif_flags & TIFF_SWAB) == 0)

#define TIFFhowmany(x, y)   ((((uint32)(x)) + (((uint32)(y)) - 1)) / ((uint32)(y)))
#define TIFFhowmany8(x)     (((x) & 0x07) ? ((uint32)(x) >> 3) + 1 : (uint32)(x) >> 3)
#define TIFFroundup(x, y)   (TIFFhowmany(x, y) * (y))

#define TIFFmax(A, B)       ((A) > (B) ? (A) : (B))
#define TIFFmin(A, B)       ((A) < (B) ? (A) : (B))

#define SeekOK(tif, off) \
    (TIFFSeekFile((tif), (off), 0) == (off))
#define WriteOK(tif, buf, size) \
    (TIFFWriteFile((tif), (buf), (size)) == (size))

#define TIFFSeekFile(tif, off, whence) \
    ((*(tif)->tif_seekproc)((tif)->tif_clientdata, (off), (whence)))
#define TIFFWriteFile(tif, buf, size) \
    ((*(tif)->tif_writeproc)((tif)->tif_clientdata, (buf), (size)))

struct tiff {
    char* tif_name;
    int tif_fd;
    int tif_mode;
    uint32 tif_flags;
    toff_t tif_diroff;
    toff_t tif_nextdiroff;
    toff_t* tif_dirlist;
    uint16 tif_dirnumber;
    TIFFDirectory tif_dir;
    TIFFHeader tif_header;
    const int* tif_typeshift;
    const long* tif_typemask;
    uint32 tif_row;
    tdir_t tif_curdir;
    tstrip_t tif_curstrip;
    toff_t tif_curoff;
    toff_t tif_dataoff;
    uint16 tif_nsubifd;
    toff_t tif_subifdoff;
    uint32 tif_col;
    ttile_t tif_curtile;
    tsize_t tif_tilesize;
    int tif_decodestatus;
    TIFFBoolMethod tif_setupdecode;
    TIFFPreMethod tif_predecode;
    TIFFBoolMethod tif_setupencode;
    int tif_encodestatus;
    TIFFPreMethod tif_preencode;
    TIFFBoolMethod tif_postencode;
    TIFFCodeMethod tif_decoderow;
    TIFFCodeMethod tif_encoderow;
    TIFFCodeMethod tif_decodestrip;
    TIFFCodeMethod tif_encodestrip;
    TIFFCodeMethod tif_decodetile;
    TIFFCodeMethod tif_encodetile;
    TIFFVoidMethod tif_close;
    TIFFSeekMethod tif_seek;
    TIFFVoidMethod tif_cleanup;
    TIFFStripMethod tif_defstripsize;
    TIFFTileMethod tif_deftilesize;
    tidata_t tif_data;
    tsize_t tif_scanlinesize;
    tsize_t tif_scanlineskew;
    tidata_t tif_rawdata;
    tsize_t tif_rawdatasize;
    tidata_t tif_rawcp;
    tsize_t tif_rawcc;
    tidata_t tif_base;
    toff_t tif_size;
    TIFFMapFileProc tif_mapproc;
    TIFFUnmapFileProc tif_unmapproc;
    thandle_t tif_clientdata;
    TIFFReadWriteProc tif_readproc;
    TIFFReadWriteProc tif_writeproc;
    TIFFSeekProc tif_seekproc;
    TIFFCloseProc tif_closeproc;
    TIFFSizeProc tif_sizeproc;
    TIFFPostMethod tif_postdecode;
};

#define STRIPINCR 20

#define TIFFSetWriteState(tif, on) \
    if (on) (tif)->tif_flags |= TIFF_BEENWRITING; \
    else (tif)->tif_flags &= ~TIFF_BEENWRITING

#if defined(__cplusplus)
extern "C" {
#endif

extern tdata_t _TIFFmalloc(tsize_t);
extern tdata_t _TIFFrealloc(tdata_t, tsize_t);
extern void _TIFFmemset(tdata_t, int, tsize_t);
extern void _TIFFfree(tdata_t);

extern void TIFFReverseBits(unsigned char*, unsigned long);
extern int TIFFFlushData(TIFF*);
extern int TIFFFlushData1(TIFF*);
extern tsize_t TIFFScanlineSize(TIFF*);
extern tsize_t TIFFStripSize(TIFF*);
extern tsize_t TIFFTileSize(TIFF*);
extern tstrip_t TIFFNumberOfStrips(TIFF*);
extern ttile_t TIFFNumberOfTiles(TIFF*);
extern int TIFFCheckTile(TIFF*, uint32, uint32, uint32, tsample_t);
extern ttile_t TIFFComputeTile(TIFF*, uint32, uint32, uint32, tsample_t);

extern int TIFFWriteCheck(TIFF*, int, const char*);
extern int TIFFWriteBufferSetup(TIFF*, tdata_t, tsize_t);
extern int TIFFSetupStrips(TIFF*);
extern void TIFFSetWriteOffset(TIFF*, toff_t);

extern int TIFFWriteScanline(TIFF*, tdata_t, uint32, tsample_t);
extern tsize_t TIFFWriteEncodedStrip(TIFF*, tstrip_t, tdata_t, tsize_t);
extern tsize_t TIFFWriteRawStrip(TIFF*, tstrip_t, tdata_t, tsize_t);
extern tsize_t TIFFWriteTile(TIFF*, tdata_t, uint32, uint32, uint32, tsample_t);
extern tsize_t TIFFWriteEncodedTile(TIFF*, ttile_t, tdata_t, tsize_t);
extern tsize_t TIFFWriteRawTile(TIFF*, ttile_t, tdata_t, tsize_t);

extern int TIFFInitDumpMode(TIFF*, int);
extern int TIFFInitLZW(TIFF*, int);
extern int TIFFInitPackBits(TIFF*, int);
extern int TIFFInitThunderScan(TIFF*, int);
extern int TIFFInitNeXT(TIFF*, int);
extern int TIFFInitCCITTRLE(TIFF*, int);
extern int TIFFInitCCITTRLEW(TIFF*, int);
extern int TIFFInitCCITTFax3(TIFF*, int);
extern int TIFFInitCCITTFax4(TIFF*, int);
extern int TIFFInitSGILog(TIFF*, int);

#if defined(__cplusplus)
}
#endif


#ifndef isUpSampled
#define isUpSampled(tif) (((tif)->tif_flags & TIFF_UPSAMPLED) != 0)
#endif
#ifndef TIFF_UPSAMPLED
#define TIFF_UPSAMPLED 0x04000
#endif
#ifndef TIFFhowmany
#define TIFFhowmany(x, y) ((((uint32)(x)) + (((uint32)(y)) - 1)) / ((uint32)(y)))
#endif
#ifndef TIFFhowmany8
#define TIFFhowmany8(x) (((x) & 0x07) ? ((uint32)(x) >> 3) + 1 : (uint32)(x) >> 3)
#endif
#ifndef TIFFroundup
#define TIFFroundup(x, y) (TIFFhowmany(x, y) * (y))
#endif
#ifdef __cplusplus
extern "C" {
#endif
extern void _TIFFmemcpy(void* d, const void* s, tsize_t c);
extern void TIFFCleanup(TIFF*);
extern void TIFFClose(TIFF*);
extern void TIFFWarningExt(thandle_t, const char*, const char*, ...);
#ifdef __cplusplus
}
#endif

#endif /* _TIFFIOP_ */
