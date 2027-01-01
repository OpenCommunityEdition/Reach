#ifndef __SCRATCHPAD_H__
#define __SCRATCHPAD_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib/multithreading/datatypes/scratchpad.h"

template<typename t_type, long k_size>
class c_scratchpad
{
public:
    t_type * get_scratchpad(void)
    {
        long id_to_use = m_used.increment() - 1;
        assert_tag_debug_untracked_jul_11_2011(27, id_to_use < k_size);
        return &m_storage[id_to_use];
    }

private:
    t_type m_storage[k_size];
    c_synchronized_int32 m_used;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCRATCHPAD_H__

