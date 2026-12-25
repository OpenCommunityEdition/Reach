#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\synchronization_dependencies.cpp"
/* ---------- headers */

#include "foundation\baselib\multithreading\synchronization\synchronization_dependencies.h"
#include "foundation\baselib\multithreading\synchronization\lock_hierarchy.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void critical_section_dependency(s_critical_section parent, s_critical_section child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void critical_section_mutex_dependency(s_critical_section parent, s_mutex child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void critical_section_semaphore_dependency(s_critical_section parent, s_semaphore child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void critical_section_virtual_guard_block_dependency(s_critical_section parent, s_virtual_guard_block child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void virtual_guard_block_critical_section_dependency(s_virtual_guard_block parent, s_critical_section child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void virtual_guard_block_semaphore_dependency(s_virtual_guard_block parent, s_semaphore child)
{
    synchronization_object_set_dependency(parent.handle.object_id, child.handle.object_id);
}

void critical_section_optional_dependency(s_critical_section parent, s_critical_section optional_child)
{
    synchronization_object_set_optional_dependency(parent.handle.object_id, optional_child.handle.object_id);
}

void critical_section_reverse_dependency(s_critical_section child, s_critical_section reverse_parent)
{
    synchronization_object_set_reverse_dependency(child.handle.object_id, reverse_parent.handle.object_id);
}

void synchronization_object_set_dependency(unsigned long parent_object_id, unsigned long child_object_id)
{
    long parent_node_index = synchronization_object_get_lock_node_index(parent_object_id);
    long child_node_index = synchronization_object_get_lock_node_index(child_object_id);
    vassert_tag_debug_untracked_jul_11_2011(97, parent_node_index != NONE, "parent synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    vassert_tag_debug_untracked_jul_11_2011(98, child_node_index != NONE, "child synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    synchronization_get_lock_hierarchy()->declare_blocking_dependency(parent_node_index, child_node_index);
}

void synchronization_object_set_optional_dependency(unsigned long parent_object_id, unsigned long optional_child_object_id)
{
    long parent_node_index = synchronization_object_get_lock_node_index(parent_object_id);
    long optional_child_node_index = synchronization_object_get_lock_node_index(optional_child_object_id);
    vassert_tag_debug_untracked_jul_11_2011(110, parent_node_index != NONE, "parent synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    vassert_tag_debug_untracked_jul_11_2011(111, optional_child_node_index != NONE, "optional-child synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    synchronization_get_lock_hierarchy()->declare_optional_dependency(parent_node_index, optional_child_node_index);
}

void synchronization_object_set_reverse_dependency(unsigned long child_object_id, unsigned long reverse_parent_object_id)
{
    long child_node_index = synchronization_object_get_lock_node_index(child_object_id);
    long reverse_parent_node_index = synchronization_object_get_lock_node_index(reverse_parent_object_id);
    vassert_tag_debug_untracked_jul_11_2011(123, child_node_index != NONE, "child synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    vassert_tag_debug_untracked_jul_11_2011(124, reverse_parent_node_index != NONE, "reverse-parent synchronization object not part of hierarchy (only the base group is tracked in the hierarchy)");
    synchronization_get_lock_hierarchy()->declare_reverse_dependency(child_node_index, reverse_parent_node_index);
}
