#pragma once
#ifndef __SCRATCHPAD_H__
#define __SCRATCHPAD_H__

#include "baselib\synchronized_value_windows.h"

template<typename t_type, long k_slot_count>
class c_scratchpad
{
private:
    t_type m_slots[k_slot_count];
    c_synchronized_int32 m_in_use;
};

#endif // __SCRATCHPAD_H__
