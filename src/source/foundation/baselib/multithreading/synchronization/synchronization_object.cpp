#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\synchronization_object.cpp"

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\lock_hierarchy.h"
#include "foundation\baselib\multithreading\synchronization\mutex_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_synchronization_object::get_synchronization_group_index(void) const
{
    return SYNCHRONIZATION_OBJECT_GROUP(m_object_id);
}

char const * c_synchronization_object::get_name(void) const
{
    return synchronization_object_get_name(m_object_id);
}

void c_synchronization_object::acquire_prerequisites(void) const
{
    if (m_lock_node_index != NONE)
    {
        c_lock_hierarchy const * hierarchy = synchronization_get_lock_hierarchy_const();
        s_static_array<unsigned long, k_maximum_lock_prerequisites> prerequisites;
        long prerequisite_count = hierarchy->query_prerequisites(m_lock_node_index, prerequisites.get_count(), NULL, prerequisites.get_elements());
        for (long index = 0; index < prerequisite_count; index++)
        {
            unsigned long object_id = prerequisites[index];
            long object_type = SYNCHRONIZATION_OBJECT_TYPE(object_id);
            switch (object_type)
            {
            case _synchronization_object_type_critical_section:
            {
                s_critical_section critical_section = *reinterpret_cast<s_critical_section const *>(&object_id);
                critical_section_enter_internal(critical_section, _critical_section_recursive_1);
                break;
            }
            case _synchronization_object_type_mutex:
            {
                s_mutex mutex = *reinterpret_cast<s_mutex const *>(&object_id);
                mutex_take_internal(mutex, _mutex_recursive_1);
                break;
            }
            default:
                halt_tag_debug_untracked_jul_11_2011(70, "unreachable");
                break;
            }
        }
    }
}

void c_synchronization_object::release_prerequisites(void) const
{
    if (m_lock_node_index != NONE)
    {
        c_lock_hierarchy const * hierarchy = synchronization_get_lock_hierarchy_const();
        s_static_array<unsigned long, k_maximum_lock_prerequisites> prerequisites;
        long prerequisite_count = hierarchy->query_prerequisites(m_lock_node_index, prerequisites.get_count(), NULL, prerequisites.get_elements());
        for (long index = prerequisite_count - 1; index >= 0; index--)
        {
            unsigned long object_id = prerequisites[index];
            long object_type = SYNCHRONIZATION_OBJECT_TYPE(object_id);
            switch (object_type)
            {
            case _synchronization_object_type_critical_section:
            {
                s_critical_section critical_section = *reinterpret_cast<s_critical_section const *>(&object_id);
                critical_section_leave_internal(critical_section, _critical_section_recursive_1);
                break;
            }
            case _synchronization_object_type_mutex:
            {
                s_mutex mutex = *reinterpret_cast<s_mutex const *>(&object_id);
                mutex_release_internal(mutex, _mutex_recursive_1);
                break;
            }
            default:
                halt_tag_debug_untracked_jul_11_2011(111, "unreachable");
                break;
            }
        }
    }
}

/* ---------- private code */
