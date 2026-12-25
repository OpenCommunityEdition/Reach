#pragma once
#ifndef __VIRTUAL_GUARD_BLOCK_H__
#define __VIRTUAL_GUARD_BLOCK_H__

/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"

/* ---------- constants */

/* ---------- definitions */

struct s_virtual_guard_block
{
    s_synchronization_handle handle;
};

class c_virtual_guard_block_scope
{
public:
    c_virtual_guard_block_scope(s_virtual_guard_block guard);
    ~c_virtual_guard_block_scope(void);

private:
    s_virtual_guard_block m_guard;
};

/* ---------- prototypes */

extern void virtual_guard_block_enter(s_virtual_guard_block guard);
extern void virtual_guard_block_leave(s_virtual_guard_block guard);

/* ---------- globals */

/* ---------- public code */

#endif // __VIRTUAL_GUARD_BLOCK_H__

