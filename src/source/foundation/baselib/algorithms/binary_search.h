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

template<typename t_compare, typename t_key, typename t_element>
long binary_search_elements_fast(t_key key, t_element const * elements, long count);

template<typename t_compare, typename t_key, typename t_element>
long binary_search_elements_fast_inlined(t_key key, t_element const * elements, long count);

/* ---------- globals */

/* ---------- public code */

template<typename t_compare, typename t_key, typename t_element>
long binary_search_elements_fast(t_key key, t_element const * elements, long count)
{
    return binary_search_elements_fast_inlined<t_compare, t_key, t_element>(key, elements, count);
}

template<typename t_compare, typename t_key, typename t_element>
long binary_search_elements_fast_inlined(t_key key, t_element const * elements, long count)
{
    long index_found = NONE;
    t_element const * base = elements;
    long remaining = count;
    t_element const * element;
    long comparison_value;

    for (; remaining != 0; remaining >>= 1)
    {
        element = base + (remaining >> 1);
        comparison_value = t_compare::compare(key, element);

        if (comparison_value == 0)
        {
            index_found = element - elements;
            break;
        }
        else if (comparison_value > 0)
        {
            base = element + 1;
            remaining--;
        }
    }

    return index_found;
}

#endif // __BINARY_SEARCH_H__
