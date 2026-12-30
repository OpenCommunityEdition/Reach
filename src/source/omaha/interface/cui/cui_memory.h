#ifndef __CUI_MEMORY_H__
#define __CUI_MEMORY_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_memory.h"

template<typename t_type>
class c_cui_unique_ptr
{
public:
    typedef t_type * c_cui_unique_ptr::* t_safe_bool;

    c_cui_unique_ptr(void) : m_ptr(NULL) {}
    explicit c_cui_unique_ptr(t_type * ptr) : m_ptr(ptr) {}

    ~c_cui_unique_ptr(void)
    {
        if (m_ptr)
        {
            ui_track_delete(m_ptr);
        }
    }

    t_type * operator->(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(38, m_ptr);
        return m_ptr;
    }

    t_type * get(void) const { return m_ptr; }
    operator t_safe_bool(void) const { return m_ptr ? &c_cui_unique_ptr::m_ptr : NULL; }

    void swap(c_cui_unique_ptr & other)
    {
        t_type * ptr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = ptr;
    }

    void reset(t_type * ptr = NULL)
    {
        if (ptr != m_ptr)
        {
            c_cui_unique_ptr(ptr).swap(*this);
        }
    }

private:
    c_cui_unique_ptr(c_cui_unique_ptr const &);
    c_cui_unique_ptr & operator=(c_cui_unique_ptr const &);
    t_type * m_ptr;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_MEMORY_H__

