#pragma once
#ifndef __UNICODE_H__
#define __UNICODE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern int usnzprintf(wchar_t * string, long size, wchar_t const * format, ...);

extern wchar_t * ustrncpy(wchar_t * s1, wchar_t const * s2, long size);
extern wchar_t * ustrnzcpy(wchar_t * s1, wchar_t const * s2, long s1_size);
extern int ustrncmp(wchar_t const * s1, wchar_t const * s2, long size);
extern int usnzprintf(wchar_t * buffer, long buffer_size, wchar_t const * format, ...);

/* ---------- globals */

/* ---------- public code */

#endif // __UNICODE_H__
