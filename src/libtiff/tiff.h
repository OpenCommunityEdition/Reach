#ifndef _TIFF_
#define _TIFF_

#if defined(_MSC_VER)
typedef signed char int8;
typedef unsigned char uint8;
typedef short int16;
typedef unsigned short uint16;
typedef int int32;
typedef unsigned int uint32;
#else
typedef signed char int8;
typedef unsigned char uint8;
typedef short int16;
typedef unsigned short uint16;
typedef int int32;
typedef unsigned int uint32;
#endif

typedef struct {
    uint16 tiff_magic;
    uint16 tiff_version;
    uint32 tiff_diroff;
} TIFFHeader;

#define COMPRESSION_NONE          1
#define COMPRESSION_CCITTRLE      2
#define COMPRESSION_CCITTFAX3     3
#define COMPRESSION_CCITTFAX4     4
#define COMPRESSION_LZW           5
#define COMPRESSION_OJPEG         6
#define COMPRESSION_JPEG          7
#define COMPRESSION_NEXT          32766
#define COMPRESSION_CCITTRLEW     32771
#define COMPRESSION_PACKBITS      32773
#define COMPRESSION_THUNDERSCAN   32809
#define COMPRESSION_DEFLATE       32946
#define COMPRESSION_ADOBE_DEFLATE 8
#define COMPRESSION_PIXARLOG      32909
#define COMPRESSION_JBIG          34661
#define COMPRESSION_SGILOG        34676
#define COMPRESSION_SGILOG24      34677


#ifndef TIFFTAG_YCBCRSUBSAMPLING
#define TIFFTAG_YCBCRSUBSAMPLING 530
#endif
#ifndef PHOTOMETRIC_YCBCR
#define PHOTOMETRIC_YCBCR 6
#endif
#ifndef PLANARCONFIG_CONTIG
#define PLANARCONFIG_CONTIG 1
#define PLANARCONFIG_SEPARATE 2
#endif

#endif /* _TIFF_ */
