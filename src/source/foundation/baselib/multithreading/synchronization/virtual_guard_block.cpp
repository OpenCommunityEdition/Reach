#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\virtual_guard_block.cpp"

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\multithreading\synchronization\lock_tracker.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_virtual_guard_block const k_virtual_guard_block_invalid = { static_cast<unsigned long>(NONE) };

/* ---------- public code */

s_virtual_guard_block virtual_guard_block_declare(long group_index, s_virtual_guard_block_definition const * definition)
{
    s_virtual_guard_block guard;
    assert_tag_debug_untracked_jul_11_2011(27, definition);
    assert_tag_debug_untracked_jul_11_2011(28, definition->name);
    guard.handle.object_id = synchronization_declare_virtual_guard_block(group_index, definition);
    vassert_tag_debug_untracked_jul_11_2011(31, guard.handle.object_id != NONE, "too many virtual guard blocks, increase k_maximum_virtual_guard_blocks");
    return guard;
}

void virtual_guard_block_enter(s_virtual_guard_block guard)
{
    c_synchronization_object const * object = synchronization_get_virtual_guard_block(guard.handle.object_id);
    g_synchronization_lock_tracker->verify_push(object);
    g_synchronization_lock_tracker->push(object);
}

void virtual_guard_block_leave(s_virtual_guard_block guard)
{
    c_synchronization_object const * object = synchronization_get_virtual_guard_block(guard.handle.object_id);
    g_synchronization_lock_tracker->pop(object);
}

void virtual_guard_block_create(c_synchronization_object * virtual_guard_block_object, unsigned long object_id, long lock_node_index, s_virtual_guard_block_definition const * definition)
{
    assert_tag_debug_untracked_jul_11_2011(73, virtual_guard_block_object);
    assert_tag_debug_untracked_jul_11_2011(74, object_id!=k_synchronization_object_id_invalid);
    assert_tag_debug_untracked_jul_11_2011(75, !(SYNCHRONIZATION_OBJECT_GROUP(object_id)==k_synchronization_group_base && lock_node_index==NONE));
    assert_tag_debug_untracked_jul_11_2011(76, definition);
    assert_tag_debug_untracked_jul_11_2011(77, definition->name);
    virtual_guard_block_object->initialize(object_id);
    virtual_guard_block_object->set_lock_node_index(lock_node_index);
}

void virtual_guard_block_destroy(c_synchronization_object * virtual_guard_block_object)
{
    assert_tag_debug_untracked_jul_11_2011(86, virtual_guard_block_object);
}

/* ---------- private code */
