/* ---------- headers */

#include "omaha\interface\cui\animation\cui_active_animation_collection.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\animation\\cui_active_animation_collection.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_cui_active_animation_collection::add(class c_cui_active_animation const * animation)
{
    assert_tag_debug_untracked_jul_11_2011(24, animation);

    bool added = false;
    if (m_size < NUMBEROF(m_elements))
    {
        m_elements[m_size] = *animation;
        m_size++;
        added = true;
    }

    return added;
}

void c_cui_active_animation_collection::sort(void)
{
    qsort_elements(m_elements, m_size, sizeof(c_cui_active_animation), cui_active_animation_compare_sort, NULL);
}

class c_cui_active_animation * c_cui_active_animation_collection::remove(class c_cui_active_animation * iter)
{
    assert_tag_debug_untracked_jul_11_2011(47, VALID_INDEX(iter - m_elements, m_size));

    for (; iter < &m_elements[m_size] - 1; iter++)
    {
        *iter = *(iter + 1);
    }

    m_size--;
    return iter;
}

class c_cui_active_animation const * c_cui_active_animation_collection::find(long name) const
{
    long index = binary_search_elements_fast<s_compare_active_animation_search>(name, m_elements, m_size);
    return (index != NONE) ? &m_elements[index] : end();
}

class c_cui_active_animation * c_cui_active_animation_collection::find(long name)
{
    long index = binary_search_elements_fast<s_compare_active_animation_search>(name, m_elements, m_size);
    return (index != NONE) ? &m_elements[index] : end();
}

long s_compare_active_animation_search::compare(long name, class c_cui_active_animation const * animation)
{
    return name - animation->get_name();
}

long c_cui_active_animation::get_name(void) const
{
    return m_name;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
