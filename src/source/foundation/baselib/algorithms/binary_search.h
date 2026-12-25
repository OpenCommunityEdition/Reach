#pragma once
#ifndef __BINARY_SEARCH_H__
#define __BINARY_SEARCH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long binary_search_4byte(
    long key,
    long const * base,
    long count,
    long (* const compare_function)(long, long, void const *),
    void const * compare_data);

extern long binary_search_elements(
    void const * key,
    void const * base,
    long count,
    unsigned int element_size,
    long (* const compare_function)(void const *, void const *, void const *),
    void const * compare_data);

/* ---------- globals */

/* ---------- public code */

#endif // __BINARY_SEARCH_H__
