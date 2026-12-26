#ifndef __CUI_TAG_UTILITIES_H__
#define __CUI_TAG_UTILITIES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_tag_utilities.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool tag_block_swap_elements(s_tag_block * block, long element_index_a, long element_index_b);

/* ---------- globals */

/* ---------- public code */

template<typename t_comparator>
long cui_tag_block_qsort_partition(
    s_tag_block *tag_block,
    long left_index,
    long right_index,
    long pivot_index,
    t_comparator comparator)
{
#line 28
    assert_tag_debug_untracked_jul_11_2011(28, tag_block);
#line 29
    assert_tag_debug_untracked_jul_11_2011(29, VALID_INDEX(left_index, tag_block->count));
#line 30
    assert_tag_debug_untracked_jul_11_2011(30, VALID_INDEX(right_index, tag_block->count));
#line 31
    assert_tag_debug_untracked_jul_11_2011(31, pivot_index >= left_index && pivot_index <= right_index);

    typename t_comparator::t_element_type const *pivot_element = NULL;
    long swap_index = left_index;
    if (pivot_index != right_index)
    {
        tag_block_swap_elements(tag_block, pivot_index, right_index);
    }
    pivot_element = static_cast<typename t_comparator::t_element_type const *>(
        tag_block_get_element_with_size(tag_block, right_index, sizeof(typename t_comparator::t_element_type)));
    for (long index = left_index; index < right_index; ++index)
    {
        typename t_comparator::t_element_type const *element = static_cast<typename t_comparator::t_element_type const *>(
            tag_block_get_element_with_size(tag_block, index, sizeof(typename t_comparator::t_element_type)));
        if (comparator(element, pivot_element))
        {
            if (index != swap_index)
            {
                tag_block_swap_elements(tag_block, index, swap_index);
            }
            ++swap_index;
        }
    }
    if (right_index != swap_index)
    {
        tag_block_swap_elements(tag_block, right_index, swap_index);
    }
    return swap_index;
}

template<typename t_comparator>
void cui_tag_block_qsort(
    s_tag_block *tag_block,
    long left_index,
    long right_index,
    t_comparator comparator)
{
#line 73
    assert_tag_debug_untracked_jul_11_2011(73, tag_block);
#line 74
    assert_tag_debug_untracked_jul_11_2011(74, VALID_INDEX(left_index, tag_block->count));
#line 75
    assert_tag_debug_untracked_jul_11_2011(75, VALID_INDEX(right_index, tag_block->count));
#line 76
    assert_tag_debug_untracked_jul_11_2011(76, right_index >= left_index);

    long count = right_index - left_index + 1;
    if (count > 1)
    {
        long pivot_index = left_index + count / 2;
        pivot_index = cui_tag_block_qsort_partition(tag_block, left_index, right_index, pivot_index, comparator);
        if (pivot_index > left_index)
        {
            cui_tag_block_qsort(tag_block, left_index, pivot_index - 1, comparator);
        }
        if (pivot_index < right_index)
        {
            cui_tag_block_qsort(tag_block, pivot_index + 1, right_index, comparator);
        }
    }
}

template<typename t_comparator>
void cui_tag_block_sort(
    s_tag_block *tag_block,
    t_comparator comparator)
{
#line 103
    assert_tag_debug_untracked_jul_11_2011(103, tag_block);

    if (tag_block->count > 1)
    {
        cui_tag_block_qsort(tag_block, 0, tag_block->count - 1, comparator);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_TAG_UTILITIES_H__

