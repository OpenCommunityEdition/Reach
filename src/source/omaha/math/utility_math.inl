#pragma once
#ifndef __UTILITY_MATH_INL__
#define __UTILITY_MATH_INL__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\math\\utility_math.inl"

/* ---------- public code */

template<typename t_array_type>
void array_index_min_and_max(t_array_type const & values, long count, long * out_min_index, long * out_max_index)
{
    long min_index = 0;
    long max_index = 0;

    assert_tag_debug_untracked_jul_11_2011(51, out_min_index && out_max_index);

    for (long index = 1; index < count; index++)
    {
        if (values[index] < values[min_index])
        {
            min_index = index;
        }
        if (values[index] > values[max_index])
        {
            max_index = index;
        }
    }

    *out_min_index = min_index;
    *out_max_index = max_index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __UTILITY_MATH_INL__
