#pragma once
#ifndef __OBJECT_LISTS_H__
#define __OBJECT_LISTS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cache\restricted_memory_regions.h"

/* ---------- constants */

enum
{
    MAXIMUM_OBJECT_LISTS_PER_MAP = 48,
    MAXIMUM_LISTED_OBJECTS_PER_MAP = 128,
};

/* ---------- definitions */

struct object_list_header_datum
{
    short identifier; // 0x0
    unsigned short pad; // 0x2
    short reference_count; // 0x4
    short count; // 0x6
    long first_reference_index; // 0x8
};

/* ---------- prototypes */

extern long object_list_new(void);
extern void object_list_add(long list_index, long object_index);
extern void __tls_set_g_object_list_header_data_allocator(void * new_address);
extern void __tls_set_g_object_list_data_allocator(void * new_address);
extern void object_lists_initialize(void);
extern void object_lists_dispose(void);
extern void object_lists_initialize_for_new_map(void);
extern void object_lists_dispose_from_old_map(void);
extern void object_list_delete(long list_index);
extern bool object_list_remove(long object_list_index, long object_index);
extern long object_list_get_first(long object_list_index, long * reference_index);
extern long object_list_get_next(long object_list_index, long * reference_index);
extern void object_list_add_reference(long object_list_index);
extern void object_list_remove_reference(long object_list_index);
extern void object_list_gc(void);
extern short object_list_count(long object_list_index);
extern short object_list_count_not_dead(long object_list_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * object_list_header_data;
extern __declspec(thread) s_data_array * object_list_data;
extern t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_object_list_header_data_allocator> g_object_list_header_data_allocator;
extern t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_object_list_data_allocator> g_object_list_data_allocator;

/* ---------- public code */

#endif // __OBJECT_LISTS_H__
