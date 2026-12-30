#pragma once
#ifndef __SCRATCHPAD_H__
#define __SCRATCHPAD_H__

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"

template<typename t_type, long k_slot_count>
class c_scratchpad
{
public:
    c_scratchpad(void) : m_in_use() {}
    ~c_scratchpad(void) {}

    t_type * get_scratchpad(void)
    {
        long id_to_use = m_in_use.increment() - 1;
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib/multithreading/datatypes/scratchpad.h"
        vassert_tag_debug_untracked_jul_11_2011(27, id_to_use < k_slot_count, "id_to_use < k_size");
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        return &m_slots[id_to_use];
    }

private:
    t_type m_slots[k_slot_count];
    c_synchronized_int32 m_in_use;
};

#endif // __SCRATCHPAD_H__
