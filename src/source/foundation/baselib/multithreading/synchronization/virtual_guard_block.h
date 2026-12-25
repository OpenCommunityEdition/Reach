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

struct s_virtual_guard_block_definition
{
    char const * name;
};

/* ---------- prototypes */

extern s_virtual_guard_block virtual_guard_block_declare(long group_index, s_virtual_guard_block_definition const * definition);
extern void virtual_guard_block_enter(s_virtual_guard_block guard);
extern void virtual_guard_block_leave(s_virtual_guard_block guard);
extern void virtual_guard_block_create(c_synchronization_object * virtual_guard_block_object, unsigned long object_id, long lock_node_index, s_virtual_guard_block_definition const * definition);
extern void virtual_guard_block_destroy(c_synchronization_object * virtual_guard_block_object);

/* ---------- globals */

extern s_virtual_guard_block const k_virtual_guard_block_invalid;

/* ---------- public code */

#endif // __VIRTUAL_GUARD_BLOCK_H__

