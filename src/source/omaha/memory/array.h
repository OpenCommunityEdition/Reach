#ifndef __ARRAY_H__
#define __ARRAY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include <algorithm>
#include <limits.h>
#include <string.h>

/* ---------- constants */

#define USING_INPLACE_POINTER pointer_from_address(NONE)

/* ---------- definitions */

typedef unsigned char byte;

struct dynamic_array
{
    long element_size;
    long count;
    void * heap_elements;
    unsigned long inplace_memory_offset;
    long inplace_count;
};

struct s_dynamic_array_sort_data
{
    void * element_base;
    long element_count;
    long element_size;
    bool (* compare)(void const *, void const *, void const *);
    void const * user_data;
};

/* ---------- prototypes */

template<typename t_type>
bool operator!=(t_type const & lhs, e_none_sentinel const & rhs);

void * dynamic_array_elements_get(struct dynamic_array * array);
void * dynamic_array_inplace_memory_get(struct dynamic_array * array);
void * dynamic_array_get_element(struct dynamic_array const * array, long index, long element_size);

bool map_sort_compare_function(long inA, long inB, void const * pData);
void dynamic_array_new(struct dynamic_array * array, long element_size);
void dynamic_array_new(struct dynamic_array * array, long element_size, void * inplace_memory, long inplace_count);
void dynamic_array_inplace_memory_add(struct dynamic_array * array, void * inplace_memory, long inplace_count);
bool dynamic_array_resize(struct dynamic_array * array, long count);
bool dynamic_array_resize_no_fill(struct dynamic_array * array, long count);
bool dynamic_array_resize_fill(struct dynamic_array * array, long count, long fill);
bool dynamic_array_resize_fill(struct dynamic_array * array, long count, long fill, bool fill_flag);
void * dynamic_array_realloc(struct dynamic_array * array, long count);
long dynamic_array_actual_count(long count);
void dynamic_array_delete(struct dynamic_array * array);
long dynamic_array_add_element(struct dynamic_array * array);
bool dynamic_array_insert_element(struct dynamic_array * array, long index);
void dynamic_array_delete_element(struct dynamic_array * array, long index);
void dynamic_array_swap_elements(struct dynamic_array * array0, struct dynamic_array * array1);
long dynamic_array_get_total_size(struct dynamic_array const * array);

/* ---------- globals */

/* ---------- public code */

template<typename t_type>
struct array_template :
    public dynamic_array
{
public:
    array_template(void);
    ~array_template(void);

    unsigned int size(void) const;
    t_type & operator[](long index);
    t_type const & operator[](long index) const;
};

#endif // __ARRAY_H__

