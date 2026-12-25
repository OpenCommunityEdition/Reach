/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib/multithreading/datatypes/initialization_container.inl"

/* ---------- public code */

template<typename t_type>
t_type const * t_initialization_container<t_type>::get(void (* const initialize_function)(t_type *))
{
    if (m_initialized.peek() == 0)
    {
        if (m_initializing.set_if_equal(1, 0) == 0)
        {
            s_thread_id current_thread_id = thread_get_current_id();
            m_initializing_thread_id = current_thread_id;
            initialize_function(&m_value);
            assert_tag_debug_untracked_jul_11_2011(31, m_initializing_thread_id.id==current_thread_id.id);
            m_initialized.set(1);
            m_initializing.set(0);
        }
        else
        {
            s_thread_id current_thread_id = thread_get_current_id();
            vassert_tag_debug_untracked_jul_11_2011(43, m_initializing_thread_id.id != current_thread_id.id, "t_initialization_container attempted to reentrantly initialize");
            do
            {
                thread_switch();
            }
            while (m_initialized.peek() == 0);
        }
    }

    return &m_value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
