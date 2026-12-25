#pragma once
#ifndef __BASE_MEMORY_WINDOWS_H__
#define __BASE_MEMORY_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

enum e_base_memory_expanded_heap_status
{
    _base_memory_expanded_heap_uninitialized = 0,
    _base_memory_expanded_heap_unavailable = 1,
    _base_memory_expanded_heap_initialized = 2,
    k_base_memory_expanded_heap_status_count = 3,
};

/* ---------- definitions */

struct s_base_memory_information;

struct s_base_memory_globals
{
    e_base_memory_expanded_heap_status expanded_heap_status; // 0x0
};

/* ---------- prototypes */

extern "C"
{
    void * csmemcpy(void * destination, void const * source, unsigned int size);
    void * csmemset(void * buffer, int c, unsigned int size);
}

extern bool pointer_is_aligned(void const * pointer, long alignment_bits);
extern void * offset_pointer(void * pointer, long offset);
extern void * memcpy_big_crossplatform_internal(void * destination, void const * source, unsigned int size);

extern long base_memory_get_alignment_bits(void);
extern void base_heap_validate(void);
extern void * base_malloc(unsigned int size);
extern void base_free(void * pointer);
extern void * base_realloc(void * pointer, unsigned int size);
extern unsigned int base_memory_get_used_memory_size(void const * pointer);
extern void base_memory_information_get(s_base_memory_information * information);
extern e_base_memory_expanded_heap_status base_memory_get_expanded_heap_status(void);
extern bool expanded_heap_initialized(void);
extern bool expanded_heap_available(void);
extern bool expanded_heap_initialize(void);
extern unsigned int base_memory_get_page_size(void);
extern unsigned int base_memory_get_used_memory_size_internal(void * pointer);

/* ---------- globals */

/* ---------- public code */

#endif // __BASE_MEMORY_WINDOWS_H__

