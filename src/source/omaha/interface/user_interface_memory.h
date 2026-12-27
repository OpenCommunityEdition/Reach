#ifndef __USER_INTERFACE_MEMORY_H__
#define __USER_INTERFACE_MEMORY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/user_interface_memory.h"

/* ---------- constants */

enum e_ui_allocation_marker
{
    _ui_allocation_marker = 0
};

/* ---------- definitions */

class c_allocation_interface;

/* ---------- prototypes */

void *operator new(unsigned int size, char const *file, long line, e_ui_allocation_marker marker);
void *user_interface_malloc_tracked(unsigned int size, char const *file, long line);
void user_interface_free(void const *memory);
extern c_allocation_interface * user_interface_memory_allocation(void);
void user_interface_memory_set_aggressive(bool aggressive);

/* ---------- globals */

/* ---------- public code */

inline void *operator new(unsigned int size, char const *file, long line, e_ui_allocation_marker marker)
{
    return user_interface_malloc_tracked(size, file, line);
}

template<typename T>
void ui_track_delete(T *object)
{
    assert_tag_debug_untracked_jul_11_2011(128, object!=NULL);
    object->~T();
    user_interface_free(object);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __USER_INTERFACE_MEMORY_H__

