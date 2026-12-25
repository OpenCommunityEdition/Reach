#pragma once
#ifndef __BLAM_ZLIB_COMPRESS_H__
#define __BLAM_ZLIB_COMPRESS_H__

/* ---------- headers */

/* ---------- prototypes */

#ifdef __cplusplus
extern "C" {
#endif

extern int compress3(
    unsigned char * dest,
    unsigned long * destLen,
    unsigned char const * source,
    unsigned long sourceLen,
    int level,
    void * (*in_alloc)(void *, unsigned int, unsigned int),
    void (*in_free)(void *, void *),
    void * in_opaque);

extern int uncompress2(
    unsigned char * dest,
    unsigned long * destLen,
    unsigned char const * source,
    unsigned long sourceLen,
    void * (*in_alloc)(void *, unsigned int, unsigned int),
    void (*in_free)(void *, void *),
    void * in_opaque);

#ifdef __cplusplus
}
#endif

#endif // __BLAM_ZLIB_COMPRESS_H__
