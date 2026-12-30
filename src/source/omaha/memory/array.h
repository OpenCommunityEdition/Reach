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
#include <new>
#include <string.h>

/* ---------- constants */

#define USING_INPLACE_POINTER pointer_from_address(NONE)
#define MAXIMUM_ARRAY_SIZE 0x20000000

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
void const * dynamic_array_elements_get(struct dynamic_array const * array);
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

    t_type * begin(void);
    t_type * end(void);
    t_type * get_elements(void);
    t_type * get_element(long index);
    t_type const * get_element(long index) const
    {
        return static_cast<t_type const *>(dynamic_array_get_element(this, index, sizeof(t_type)));
    }

    bool is_valid_index(long index) const
    {
        return index >= 0 && index < count;
    }

    void clear(void)
    {
        resize(0);
    }

    t_type & element(long index);
    t_type const & element(long index) const;
    void delete_element(long index);
    void copy_from(array_template<t_type> const * source);

    void fill(t_type value);
    void resize(long new_count);
    void resize_fill(long new_count, long fill);
    long grow(long add_count);
    long grow_fill(long add_count, long fill);
    t_type & new_element(void);
    long new_element_index(void);
    long append(t_type const & element);
    void append(t_type const * source, long add_count);
    void bit_vector_new(long bit_count);
    void bit_vector_set_flag(long bit_index, bool value);
    bool bit_vector_test_flag(long bit_index) const;

protected:
    void signal_out_of_memory(void) const;
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\array.h"

template<typename t_type>
array_template<t_type>::array_template(void)
{
    dynamic_array_new(this, sizeof(t_type));
}

template<typename t_type>
array_template<t_type>::~array_template(void)
{
    resize(0);
    dynamic_array_delete(this);
}

template<typename t_type>
unsigned int array_template<t_type>::size(void) const
{
    return count;
}

template<typename t_type>
t_type & array_template<t_type>::operator[](long index)
{
    return element(index);
}

template<typename t_type>
t_type const & array_template<t_type>::operator[](long index) const
{
    return element(index);
}

template<typename t_type>
t_type * array_template<t_type>::begin(void)
{
    return size() ? get_element(0) : NULL;
}

template<typename t_type>
t_type * array_template<t_type>::end(void)
{
    return begin() + size();
}

template<typename t_type>
t_type * array_template<t_type>::get_elements(void)
{
    return static_cast<t_type *>(dynamic_array_elements_get(this));
}

template<typename t_type>
t_type * array_template<t_type>::get_element(long index)
{
    return static_cast<t_type *>(dynamic_array_get_element(this, index, sizeof(t_type)));
}

template<typename t_type>
t_type & array_template<t_type>::element(long index)
{
    return *static_cast<t_type *>(dynamic_array_get_element(this, index, sizeof(t_type)));
}

template<typename t_type>
t_type const & array_template<t_type>::element(long index) const
{
    return *static_cast<t_type const *>(dynamic_array_get_element(this, index, sizeof(t_type)));
}

template<typename t_type>
void array_template<t_type>::delete_element(long index)
{
    if (__is_class(t_type))
    {
        static_cast<t_type *>(dynamic_array_get_element(this, index, sizeof(t_type)))->~t_type();
    }
    dynamic_array_delete_element(this, index);
}

template<typename t_type>
void array_template<t_type>::copy_from(array_template<t_type> const * source)
{
    assert_tag_debug_untracked_jul_11_2011(480, source);
    resize(source->count);
    if (source->count > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(484, source->count>=count);
        assert_tag_debug_untracked_jul_11_2011(485, source->element_size==element_size);
        memcpy(dynamic_array_elements_get(this), dynamic_array_elements_get(source), count * element_size);
    }
}

template<typename t_type>
void array_template<t_type>::resize(long new_count)
{
    resize_fill(new_count, 0);
}

template<typename t_type>
void array_template<t_type>::resize_fill(long new_count, long fill)
{
    long old_count = count;
    long index;

    assert_tag_debug_untracked_jul_11_2011(372, (new_count >= 0) && (new_count < MAXIMUM_ARRAY_SIZE));

    if (__is_class(t_type))
    {
        for (index = new_count; index < old_count; index++)
        {
            static_cast<t_type *>(dynamic_array_get_element(this, index, sizeof(t_type)))->~t_type();
        }
    }

    if (!dynamic_array_resize_fill(this, new_count, fill))
    {
        signal_out_of_memory();
    }

    if (__is_class(t_type))
    {
        for (index = old_count; index < new_count; index++)
        {
            new (dynamic_array_get_element(this, index, sizeof(t_type))) t_type;
        }
    }
}

template<typename t_type>
long array_template<t_type>::grow(long add_count)
{
    return grow_fill(add_count, 0);
}

template<typename t_type>
long array_template<t_type>::grow_fill(long add_count, long fill)
{
    long old_count = count;

    assert_tag_debug_untracked_jul_11_2011(419, add_count>=0);
    resize_fill(count + add_count, fill);

    return old_count;
}

template<typename t_type>
t_type & array_template<t_type>::new_element(void)
{
    return element(new_element_index());
}

template<typename t_type>
long array_template<t_type>::new_element_index(void)
{
    long index = dynamic_array_add_element(this);

    if (index == NONE)
    {
        signal_out_of_memory();
    }
    if (__is_class(t_type))
    {
        new (dynamic_array_get_element(this, index, sizeof(t_type))) t_type;
    }

    return index;
}

template<typename t_type>
long array_template<t_type>::append(t_type const & element)
{
    long index = new_element_index();

    if (index != NONE)
    {
        t_type * new_element = static_cast<t_type *>(dynamic_array_get_element(this, index, sizeof(t_type)));

        *new_element = element;
    }

    return index;
}

template<typename t_type>
void array_template<t_type>::append(t_type const * source, long add_count)
{
    if (add_count > 0)
    {
        long old_count = count;

        assert_tag_debug_untracked_jul_11_2011(516, source);
        grow(add_count);
        memcpy(get_element(old_count), source, add_count * element_size);
    }
}

template<typename t_type>
void array_template<t_type>::signal_out_of_memory(void) const
{
    debug_notify_out_of_memory(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 163);
    halt_tag_debug_untracked_jul_11_2011(163, "dyanamic array out of memory");
}

template<typename t_type>
void array_template<t_type>::bit_vector_new(long bit_count)
{
#line 303
    assert_tag_debug_untracked_jul_11_2011(303, bit_count>=0);
    resize((bit_count + 31) >> 5);
    if (bit_count > 0)
    {
        memset(dynamic_array_elements_get(this), 0, (((count * 32) + 31) >> 5) * sizeof(unsigned long));
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ARRAY_H__

