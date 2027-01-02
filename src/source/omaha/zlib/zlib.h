#pragma once
#ifndef __ZLIB_H__
#define __ZLIB_H__

/* ---------- constants */

#define ZLIB_VERSION "1.1.4"

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_BUF_ERROR     (-5)

#define Z_NO_COMPRESSION       0
#define Z_BEST_SPEED           1
#define Z_BEST_COMPRESSION     9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_DEFLATED   8

/* ---------- definitions */

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned long uLongf;
typedef void * voidpf;

typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s
{
    Bytef * next_in;
    uInt avail_in;
    uLong total_in;

    Bytef * next_out;
    uInt avail_out;
    uLong total_out;

    char * msg;
    struct internal_state * state;

    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;

    int data_type;
    uLong adler;
    uLong reserved;
} z_stream;

typedef z_stream * z_streamp;

/* ---------- prototypes */

#ifdef __cplusplus
extern "C" {
#endif

extern int z_compress2(Bytef * dest, uLongf * destLen, Bytef const * source, uLong sourceLen, int level);
extern int z_uncompress(Bytef * dest, uLongf * destLen, Bytef const * source, uLong sourceLen);

extern int z_deflateInit_(z_streamp strm, int level, char const * version, int stream_size);
extern int z_inflateInit_(z_streamp strm, char const * version, int stream_size);

extern int z_deflate(z_streamp strm, int flush);
extern int z_inflate(z_streamp strm, int flush);

extern int z_deflateEnd(z_streamp strm);
extern int z_inflateEnd(z_streamp strm);

#ifdef __cplusplus
}
#endif

#define deflateInit(strm, level) z_deflateInit_((strm), (level), ZLIB_VERSION, sizeof(z_stream))
#define inflateInit(strm)        z_inflateInit_((strm), ZLIB_VERSION, sizeof(z_stream))
#define deflate(strm, flush)     z_deflate((strm), (flush))
#define inflate(strm, flush)     z_inflate((strm), (flush))
#define deflateEnd(strm)         z_deflateEnd((strm))
#define inflateEnd(strm)         z_inflateEnd((strm))

#endif // __ZLIB_H__
