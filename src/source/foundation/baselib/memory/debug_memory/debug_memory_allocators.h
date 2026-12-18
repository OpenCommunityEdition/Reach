#pragma once
#ifndef __DEBUG_MEMORY_ALLOCATORS_H__
#define __DEBUG_MEMORY_ALLOCATORS_H__

/* ---------- headers */

/* ---------- constants */

enum e_debug_memory_flags
{
    _debug_memory_none = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

void * debug_realloc(void * pointer, unsigned int size, enum e_debug_memory_flags flags, char const * file, long line, long a6, char const * a7, char const * a8, char const * a9);

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_MEMORY_ALLOCATORS_H__

