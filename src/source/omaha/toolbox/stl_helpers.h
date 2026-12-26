#ifndef __STL_HELPERS_H__
#define __STL_HELPERS_H__
#pragma once

/* ---------- headers */

#include <algorithm>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\stl_helpers.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_value>
class c_memcmp_value_compare
{
public:
    c_memcmp_value_compare(t_value const & value) :
        m_value(&value)
    {
    }

    bool operator()(t_value const & other) const
    {
        return memcmp(m_value, &other, sizeof(t_value)) == 0;
    }

private:
    t_value const * m_value;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename t_value>
c_memcmp_value_compare<t_value> value_compare(t_value const & value)
{
    return c_memcmp_value_compare<t_value>(value);
}

template<typename t_container, typename t_predicate, typename t_iterator>
bool find_if_container_value(t_container const & container, t_predicate predicate, t_iterator * out_value_iterator)
{
#line 296
    assert_tag_debug_untracked_jul_11_2011(296, out_value_iterator);
    bool result = false;
    t_iterator value_iterator = std::find_if(container.begin(), container.end(), predicate);
    if (value_iterator != container.end())
    {
        *out_value_iterator = value_iterator;
        result = true;
    }
    return result;
}

template<typename t_container, typename t_value>
bool find_container_value_index(t_container const & container, t_value const & value, long * out_index)
{
#line 312
    assert_tag_debug_untracked_jul_11_2011(312, out_index);
    bool result = false;
    t_value const * value_iterator;
    if (find_if_container_value(container, value_compare(value), &value_iterator))
    {
        *out_index = static_cast<long>(value_iterator - container.begin());
        result = true;
    }
    return result;
}

template<typename t_container, typename t_value>
long find_or_add_container_value(t_container * container, t_value const & value)
{
    long result = NONE;
    t_value const * value_iterator;
    if (find_if_container_value(*container, value_compare(value), &value_iterator))
    {
        result = static_cast<long>(value_iterator - container->begin());
    }
    else
    {
        result = container->new_element_index();
        (*container)[result] = value;
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __STL_HELPERS_H__
