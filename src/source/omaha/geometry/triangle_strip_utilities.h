#pragma once
#ifndef __TRIANGLE_STRIP_UTILITIES_H__
#define __TRIANGLE_STRIP_UTILITIES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void count_strip_triangles(unsigned short const * indices, long index_count, long * valid_triangles, long * degenerate_triangles);
extern long find_next_valid_strip_triangle(unsigned short const * indices, long index_count, long previous_triangle_index);
extern long find_triangle(unsigned short a, unsigned short b, unsigned short c, unsigned short const * indices, long index_count, bool triangle_strip, long * rotation);
extern long find_triangle_long(long a, long b, long c, long const * indices, long index_count, bool triangle_strip, long * rotation);

/* ---------- globals */

/* ---------- public code */

#endif // __TRIANGLE_STRIP_UTILITIES_H__

