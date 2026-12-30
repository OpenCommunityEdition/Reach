#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\multithreading\\synchronization\\synchronization_manager.cpp"

/* ---------- headers */

#include <xtl.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\files\simple_file.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "foundation\baselib\multithreading\primitives\synchronized_array.h"
#include "foundation\baselib\multithreading\synchronization\busy_wait.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\lock_hierarchy.h"
#include "foundation\baselib\multithreading\synchronization\lock_tracker.h"
#include "foundation\baselib\multithreading\synchronization\mutex_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_event_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_object.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

enum
{
    k_synchronization_group_count = 2,
    k_maximum_critical_sections = 100,
    k_maximum_mutexes = 4,
    k_maximum_events = 10,
    k_maximum_semaphores = 13,
    k_maximum_busy_waits = 10,
    k_maximum_virtual_guard_blocks = 3,
};

enum
{
    _synchronization_object_critical_section = 1,
    _synchronization_object_mutex = 2,
    _synchronization_object_event = 3,
    _synchronization_object_semaphore = 4,
    _synchronization_object_busy_wait = 5,
    _synchronization_object_virtual_guard_block = 6,
};

#define SYNCHRONIZATION_OBJECT_INDEX(object_id) ((object_id) & 0xFFFFFF)
#define SYNCHRONIZATION_OBJECT_ID(group_index, type, index) (((unsigned long)(group_index) << 28) | ((unsigned long)(type) << 24) | (unsigned long)(index))
#undef SYNCHRONIZATION_OBJECT_TYPE
#define SYNCHRONIZATION_OBJECT_TYPE(object_id) ((long)(((object_id) >> 24) & 0xF))

/* ---------- definitions */

struct s_critical_section_declaration
{
    long synchronization_group_index;
    long lock_node_index;
    s_critical_section_definition definition;
};

struct s_mutex_declaration
{
    long synchronization_group_index;
    long lock_node_index;
    s_mutex_definition definition;
};

struct s_event_declaration
{
    long synchronization_group_index;
    s_synchronization_event_definition definition;
};

struct s_semaphore_declaration
{
    long synchronization_group_index;
    long lock_node_index;
    s_semaphore_definition definition;
};

struct s_busy_wait_declaration
{
    long synchronization_group_index;
    s_busy_wait_definition definition;
};

struct s_virtual_guard_block_declaration
{
    long synchronization_group_index;
    long lock_node_index;
    s_virtual_guard_block_definition definition;
};

struct s_synchronization_globals
{
    bool initialized;
    long group_count;
    unsigned long group_created_mask;
    c_lock_hierarchy lock_hierarchy;
    c_allocation_interface * allocator;
    c_static_stack<s_critical_section_declaration, k_maximum_critical_sections> critical_section_declarations;
    c_static_stack<s_mutex_declaration, k_maximum_mutexes> mutex_declarations;
    c_static_stack<s_event_declaration, k_maximum_events> event_declarations;
    c_static_stack<s_semaphore_declaration, k_maximum_semaphores> semaphore_declarations;
    c_static_stack<s_busy_wait_declaration, k_maximum_busy_waits> busy_wait_declarations;
    c_static_stack<s_virtual_guard_block_declaration, k_maximum_virtual_guard_blocks> virtual_guard_block_declarations;
    s_static_array<c_critical_section_instance, k_maximum_critical_sections> critical_sections;
    s_static_array<c_synchronization_handle, k_maximum_mutexes> mutexes;
    s_static_array<c_synchronization_handle, k_maximum_events> events;
    s_static_array<c_semaphore_instance, k_maximum_semaphores> semaphores;
    s_static_array<c_synchronization_object, k_maximum_virtual_guard_blocks> virtual_guard_blocks;
    c_synchronized_bitvector<k_synchronization_maximum_registered_threads> declared_thread_vector;
    c_synchronized_bitvector<k_synchronization_maximum_registered_threads> registered_thread_vector;
    s_static_array<c_lock_tracker, k_synchronization_maximum_registered_threads> lock_trackers;
};

/* ---------- prototypes */

void synchronization_manager_initialize(c_allocation_interface * allocator);
void synchronization_declare_threads_explicit(long const * thread_indices, long thread_count);
void synchronization_declare_threads(long thread_count, long * out_thread_indices);
void synchronization_register_thread(long thread_index);
void synchronization_unregister_thread(long thread_index);
bool synchronization_is_thread_registered(void);
long synchronization_get_maximum_declared_threads(void);
long synchronization_get_declared_threads(void);
long synchronization_get_available_thread_declarations(void);
unsigned long synchronization_declare_critical_section(long synchronization_group_index, s_critical_section_definition const * definition);
c_synchronization_object * synchronization_get_object(unsigned long object_id);
c_critical_section_instance * synchronization_get_critical_section(unsigned long object_id);
long create_lock_node_index(long synchronization_group_index, unsigned long object_id, char const * name);

/* ---------- globals */

char const * const k_hierarchy_dump_text_filename = "lock_hierarchy.txt";
char const * const k_hierarchy_dump_graphviz_filename = "lock_hierarchy.dot";

s_synchronization_globals g_synchronization_globals;

static __declspec(thread) bool g_thread_registered;
static __declspec(thread) long g_current_thread_index;
__declspec(thread) c_lock_tracker * g_synchronization_lock_tracker;

/* ---------- public code */

void synchronization_manager_initialize(c_allocation_interface * allocator)
{
    assert_tag_debug_untracked_jul_11_2011(151, !g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(152, allocator);
    g_synchronization_globals.allocator = allocator;
    g_synchronization_globals.lock_hierarchy.initialize(allocator);
    g_synchronization_globals.initialized = true;
}

void synchronization_manager_dispose(void)
{
    if (g_synchronization_globals.initialized)
    {
        for (long group_index = 0; group_index < g_synchronization_globals.group_count; group_index++)
        {
            synchronization_destroy_object_group(group_index);
        }
        assert_tag_debug_untracked_jul_11_2011(171, g_synchronization_globals.group_created_mask==0);
        g_synchronization_globals.critical_section_declarations.clear();
        g_synchronization_globals.mutex_declarations.clear();
        g_synchronization_globals.event_declarations.clear();
        g_synchronization_globals.semaphore_declarations.clear();
        g_synchronization_globals.busy_wait_declarations.clear();
        g_synchronization_globals.virtual_guard_block_declarations.clear();
        g_synchronization_globals.group_count = 0;
        g_synchronization_globals.declared_thread_vector.clear();
        g_synchronization_globals.registered_thread_vector.clear();
        g_synchronization_globals.lock_hierarchy.dispose();
        g_synchronization_globals.allocator = NULL;
        g_synchronization_globals.initialized = false;
    }
}

bool synchronization_manager_initialized(void)
{
    return g_synchronization_globals.initialized;
}

long synchronization_declare_object_group(void)
{
    long group_index = g_synchronization_globals.group_count;
    assert_tag_debug_untracked_jul_11_2011(208, VALID_INDEX(group_index, k_synchronization_group_count));
    g_synchronization_globals.group_count++;
    return group_index;
}

void synchronization_create_object_group(long group_index)
{
    assert_tag_debug_untracked_jul_11_2011(218, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(219, VALID_INDEX(group_index, g_synchronization_globals.group_count));
    assert_tag_debug_untracked_jul_11_2011(220, !TEST_BIT(g_synchronization_globals.group_created_mask, group_index));

    for (long index = 0; index < g_synchronization_globals.critical_section_declarations.count(); index++)
    {
        s_critical_section_declaration & declaration = g_synchronization_globals.critical_section_declarations[index];
        if (declaration.synchronization_group_index == group_index)
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(group_index, _synchronization_object_critical_section, index);
            critical_section_create(&g_synchronization_globals.critical_sections[index], object_id, declaration.lock_node_index, &declaration.definition);
        }
    }

    for (long index = 0; index < g_synchronization_globals.mutex_declarations.count(); index++)
    {
        s_mutex_declaration & declaration = g_synchronization_globals.mutex_declarations[index];
        if (declaration.synchronization_group_index == group_index)
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(group_index, _synchronization_object_mutex, index);
            mutex_create(&g_synchronization_globals.mutexes[index], object_id, declaration.lock_node_index, &declaration.definition);
        }
    }

    for (long index = 0; index < g_synchronization_globals.event_declarations.count(); index++)
    {
        s_event_declaration & declaration = g_synchronization_globals.event_declarations[index];
        if (declaration.synchronization_group_index == group_index)
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(group_index, _synchronization_object_event, index);
            synchronization_event_create(&g_synchronization_globals.events[index], object_id, &declaration.definition);
        }
    }

    for (long index = 0; index < g_synchronization_globals.semaphore_declarations.count(); index++)
    {
        s_semaphore_declaration & declaration = g_synchronization_globals.semaphore_declarations[index];
        if (declaration.synchronization_group_index == group_index)
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(group_index, _synchronization_object_semaphore, index);
            semaphore_create(&g_synchronization_globals.semaphores[index], object_id, declaration.lock_node_index, &declaration.definition);
        }
    }

    for (long index = 0; index < g_synchronization_globals.virtual_guard_block_declarations.count(); index++)
    {
        s_virtual_guard_block_declaration & declaration = g_synchronization_globals.virtual_guard_block_declarations[index];
        if (declaration.synchronization_group_index == group_index)
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(group_index, _synchronization_object_virtual_guard_block, index);
            virtual_guard_block_create(&g_synchronization_globals.virtual_guard_blocks[index], object_id, declaration.lock_node_index, &declaration.definition);
        }
    }

    SET_FLAG(g_synchronization_globals.group_created_mask, group_index, true);

    if (group_index == k_synchronization_group_base)
    {
        g_synchronization_globals.lock_hierarchy.finalize();
        {
            c_simple_file text_file(k_hierarchy_dump_text_filename);
            if (text_file.open(FLAG(_simple_file_open_write_bit)))
            {
                g_synchronization_globals.lock_hierarchy.dump_as_text(&text_file);
            }
        }
        {
            c_simple_file graphviz_file(k_hierarchy_dump_graphviz_filename);
            if (graphviz_file.open(FLAG(_simple_file_open_write_bit)))
            {
                g_synchronization_globals.lock_hierarchy.dump_as_graphviz(&graphviz_file);
            }
        }
    }
}

void synchronization_destroy_object_group(long group_index)
{
    bool group_created = TEST_BIT(g_synchronization_globals.group_created_mask, group_index);
    assert_tag_debug_untracked_jul_11_2011(326, g_synchronization_globals.initialized);

    if (group_created)
    {
        SET_FLAG(g_synchronization_globals.group_created_mask, group_index, false);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.critical_section_declarations.count(); index++)
        {
            if (g_synchronization_globals.critical_section_declarations[index].synchronization_group_index == group_index)
            {
                if (group_created)
                {
                    critical_section_destroy(&g_synchronization_globals.critical_sections[index]);
                }
                g_synchronization_globals.critical_section_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.critical_section_declarations.resize(last_valid_index + 1);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.mutex_declarations.count(); index++)
        {
            if (g_synchronization_globals.mutex_declarations[index].synchronization_group_index == group_index)
            {
                if (group_created)
                {
                    mutex_destroy(&g_synchronization_globals.mutexes[index]);
                }
                g_synchronization_globals.mutex_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.mutex_declarations.resize(last_valid_index + 1);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.event_declarations.count(); index++)
        {
            if (g_synchronization_globals.event_declarations[index].synchronization_group_index == group_index)
            {
                if (group_created)
                {
                    synchronization_event_destroy(&g_synchronization_globals.events[index]);
                }
                g_synchronization_globals.event_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.event_declarations.resize(last_valid_index + 1);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.semaphore_declarations.count(); index++)
        {
            if (g_synchronization_globals.semaphore_declarations[index].synchronization_group_index == group_index)
            {
                if (group_created)
                {
                    semaphore_destroy(&g_synchronization_globals.semaphores[index]);
                }
                g_synchronization_globals.semaphore_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.semaphore_declarations.resize(last_valid_index + 1);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.busy_wait_declarations.count(); index++)
        {
            if (g_synchronization_globals.busy_wait_declarations[index].synchronization_group_index == group_index)
            {
                g_synchronization_globals.busy_wait_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.busy_wait_declarations.resize(last_valid_index + 1);
    }

    {
        long last_valid_index = NONE;
        for (long index = 0; index < g_synchronization_globals.virtual_guard_block_declarations.count(); index++)
        {
            if (g_synchronization_globals.virtual_guard_block_declarations[index].synchronization_group_index == group_index)
            {
                if (group_created)
                {
                    virtual_guard_block_destroy(&g_synchronization_globals.virtual_guard_blocks[index]);
                }
                g_synchronization_globals.virtual_guard_block_declarations[index].synchronization_group_index = NONE;
            }
            else
            {
                last_valid_index = index;
            }
        }
        g_synchronization_globals.virtual_guard_block_declarations.resize(last_valid_index + 1);
    }

    if (group_index == g_synchronization_globals.group_count - 1)
    {
        g_synchronization_globals.group_count = group_index;
    }
}

bool synchronization_object_group_created(long group_index)
{
    bool created = false;
    if (g_synchronization_globals.initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(485, group_index==k_synchronization_group_base || VALID_INDEX(group_index, g_synchronization_globals.group_count));
        created = TEST_BIT(g_synchronization_globals.group_created_mask, group_index) != 0;
    }
    return created;
}

void synchronization_declare_threads_explicit(long const * thread_indices, long thread_count)
{
    assert_tag_debug_untracked_jul_11_2011(498, g_synchronization_globals.initialized);
    for (long index = 0; index < thread_count; index++)
    {
        long thread_index = thread_indices[index];
        assert_tag_debug_untracked_jul_11_2011(504, VALID_INDEX(thread_index, k_synchronization_maximum_registered_threads));
        assert_tag_debug_untracked_jul_11_2011(505, !g_synchronization_globals.declared_thread_vector.test_bit(thread_index));
        g_synchronization_globals.declared_thread_vector.set_bit(thread_index, true);
    }
}

void synchronization_declare_threads(long thread_count, long * out_thread_indices)
{
    long declared_count = 0;
    assert_tag_debug_untracked_jul_11_2011(519, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(522, thread_count>=1 && thread_count<=k_synchronization_maximum_registered_threads);
    assert_tag_debug_untracked_jul_11_2011(523, out_thread_indices);
    csmemset(out_thread_indices, NONE, thread_count * sizeof(long));
    for (long thread_index = 0; thread_index < k_synchronization_maximum_registered_threads && declared_count < thread_count; thread_index++)
    {
        if (!g_synchronization_globals.registered_thread_vector.test_bit(thread_index) &&
            !g_synchronization_globals.declared_thread_vector.test_bit(thread_index))
        {
            g_synchronization_globals.declared_thread_vector.set_bit(thread_index, true);
            out_thread_indices[declared_count++] = thread_index;
        }
    }
    vassert_tag_debug_untracked_jul_11_2011(536, declared_count == thread_count, "overflowed k_synchronization_maximum_registered_threads");
}

void synchronization_register_thread(long thread_index)
{
    assert_tag_debug_untracked_jul_11_2011(542, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(545, VALID_INDEX(thread_index, k_synchronization_maximum_registered_threads));
    vassert_tag_debug_untracked_jul_11_2011(546, !g_thread_registered, "tried to register a thread twice with the synchronization manager");
    vassert_tag_debug_untracked_jul_11_2011(547, !g_synchronization_globals.registered_thread_vector.test_bit(thread_index), "this thread index is already registered");
    g_current_thread_index = thread_index;
    g_thread_registered = true;
    g_synchronization_globals.registered_thread_vector.set_bit(thread_index, true);
    g_synchronization_globals.lock_trackers[thread_index].initialize(&g_synchronization_globals.lock_hierarchy);
    g_synchronization_lock_tracker = &g_synchronization_globals.lock_trackers[thread_index];
}

void synchronization_unregister_thread(long thread_index)
{
    assert_tag_debug_untracked_jul_11_2011(564, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(567, VALID_INDEX(thread_index, k_synchronization_maximum_registered_threads));
    vassert_tag_debug_untracked_jul_11_2011(568, g_thread_registered, "unregistering a thread that is not currently registered");
    vassert_tag_debug_untracked_jul_11_2011(569, g_current_thread_index == thread_index, "unregistering the wrong thread index");
    assert_tag_debug_untracked_jul_11_2011(570, g_synchronization_globals.registered_thread_vector.test_bit(thread_index));
    g_synchronization_globals.lock_trackers[thread_index].dispose();
    g_synchronization_lock_tracker = NULL;
    g_current_thread_index = NONE;
    g_thread_registered = false;
    g_synchronization_globals.registered_thread_vector.set_bit(thread_index, false);
    g_synchronization_globals.declared_thread_vector.set_bit(thread_index, false);
}

bool synchronization_is_thread_registered(void)
{
    return g_thread_registered;
}

long synchronization_get_maximum_declared_threads(void)
{
    return k_synchronization_maximum_registered_threads;
}

long synchronization_get_declared_threads(void)
{
    long count = 0;
    assert_tag_debug_untracked_jul_11_2011(602, g_synchronization_globals.initialized);
    for (long thread_index = 0; thread_index < k_synchronization_maximum_registered_threads; thread_index++)
    {
        if (g_synchronization_globals.declared_thread_vector.test_bit(thread_index))
        {
            count++;
        }
    }
    return count;
}

long synchronization_get_available_thread_declarations(void)
{
    return synchronization_get_maximum_declared_threads() - synchronization_get_declared_threads();
}

void synchronization_release_objects_owned_by_thread(void)
{
    if (g_synchronization_globals.group_created_mask != 0)
    {
        long thread_index = synchronization_get_current_thread_index();
        for (long index = 0; index < g_synchronization_globals.critical_section_declarations.count(); index++)
        {
            if (TEST_BIT(g_synchronization_globals.group_created_mask, g_synchronization_globals.critical_section_declarations[index].synchronization_group_index))
            {
                critical_section_force_release_if_owned_by_thread(&g_synchronization_globals.critical_sections[index], thread_index);
            }
        }
        for (long index = 0; index < g_synchronization_globals.mutex_declarations.count(); index++)
        {
            if (TEST_BIT(g_synchronization_globals.group_created_mask, g_synchronization_globals.mutex_declarations[index].synchronization_group_index))
            {
                mutex_force_release_if_owned_by_thread(&g_synchronization_globals.mutexes[index], thread_index);
            }
        }
        for (long index = 0; index < g_synchronization_globals.semaphore_declarations.count(); index++)
        {
            if (TEST_BIT(g_synchronization_globals.group_created_mask, g_synchronization_globals.semaphore_declarations[index].synchronization_group_index))
            {
                g_synchronization_globals.semaphores[index].force_release_if_owned_by_thread(thread_index);
            }
        }
    }
}

void synchronization_release_crash_required_objects_owned_by_thread(void)
{
    if (g_synchronization_globals.group_created_mask != 0)
    {
        long thread_index = synchronization_get_current_thread_index();
        for (long index = 0; index < g_synchronization_globals.critical_section_declarations.count(); index++)
        {
            if (TEST_BIT(g_synchronization_globals.group_created_mask, g_synchronization_globals.critical_section_declarations[index].synchronization_group_index) &&
                g_synchronization_globals.critical_section_declarations[index].definition._unk8)
            {
                critical_section_force_release_if_owned_by_thread(&g_synchronization_globals.critical_sections[index], thread_index);
            }
        }
    }
}

void synchronization_enable_lock_enforcement(bool enable)
{
    for (long thread_index = 0; thread_index < k_synchronization_maximum_registered_threads; thread_index++)
    {
        if (g_synchronization_globals.registered_thread_vector.test_bit(thread_index))
        {
            g_synchronization_globals.lock_trackers[thread_index].set_enforcement_enabled(enable);
        }
    }
}

long synchronization_get_current_thread_index(void)
{
    long thread_index = g_current_thread_index;
    vassert_tag_debug_untracked_jul_11_2011(699, g_thread_registered, "you are trying to use the synchronization manager from an unregistered thread");
    assert_tag_debug_untracked_jul_11_2011(700, VALID_INDEX(thread_index, k_synchronization_maximum_registered_threads));
    return thread_index;
}

c_lock_hierarchy * synchronization_get_lock_hierarchy(void)
{
    assert_tag_debug_untracked_jul_11_2011(708, g_synchronization_globals.initialized);
    vassert_tag_debug_untracked_jul_11_2011(709, !g_synchronization_globals.lock_hierarchy.is_finalized(), "you can't get write access to the lock hierarchy after sync objects are created and the hierarchy is finalized");
    return &g_synchronization_globals.lock_hierarchy;
}

c_lock_hierarchy const * synchronization_get_lock_hierarchy_const(void)
{
    assert_tag_debug_untracked_jul_11_2011(716, g_synchronization_globals.initialized);
    return &g_synchronization_globals.lock_hierarchy;
}

unsigned long synchronization_declare_critical_section(long synchronization_group_index, s_critical_section_definition const * definition)
{
    unsigned long result = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(726, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(727, !synchronization_object_group_created(synchronization_group_index));
    if (!g_synchronization_globals.critical_section_declarations.full())
    {
        long index = g_synchronization_globals.critical_section_declarations.push();
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_critical_section, index);
            s_critical_section_declaration & declaration = g_synchronization_globals.critical_section_declarations[index];
            declaration.synchronization_group_index = synchronization_group_index;
            declaration.definition = *definition;
            declaration.lock_node_index = create_lock_node_index(synchronization_group_index, object_id, definition->name);
            result = object_id;
        }
    }
    return result;
}

unsigned long synchronization_declare_mutex(long synchronization_group_index, s_mutex_definition const * definition)
{
    unsigned long object_id = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(751, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(752, !synchronization_object_group_created(synchronization_group_index));
    if (!g_synchronization_globals.mutex_declarations.full())
    {
        long index = g_synchronization_globals.mutex_declarations.push();
        {
            unsigned long new_object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_mutex, index);
            s_mutex_declaration & declaration = g_synchronization_globals.mutex_declarations[index];
            declaration.synchronization_group_index = synchronization_group_index;
            declaration.definition = *definition;
            declaration.lock_node_index = create_lock_node_index(synchronization_group_index, new_object_id, definition->name);
            object_id = new_object_id;
        }
    }
    return object_id;
}

unsigned long synchronization_declare_synchronization_event(long synchronization_group_index, s_synchronization_event_definition const * definition)
{
    unsigned long object_id = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(775, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(776, !synchronization_object_group_created(synchronization_group_index));
    if (!g_synchronization_globals.event_declarations.full())
    {
        long index = g_synchronization_globals.event_declarations.push();
        {
            s_event_declaration & declaration = g_synchronization_globals.event_declarations[index];
            declaration.synchronization_group_index = synchronization_group_index;
            declaration.definition = *definition;
        }
        object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_event, index);
    }
    return object_id;
}

unsigned long synchronization_declare_semaphore(long synchronization_group_index, s_semaphore_definition const * definition)
{
    unsigned long result = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(797, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(798, !synchronization_object_group_created(synchronization_group_index));
    if (!g_synchronization_globals.semaphore_declarations.full())
    {
        long index = g_synchronization_globals.semaphore_declarations.push();
        {
            unsigned long object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_semaphore, index);
            s_semaphore_declaration & declaration = g_synchronization_globals.semaphore_declarations[index];
            declaration.synchronization_group_index = synchronization_group_index;
            declaration.definition = *definition;
            declaration.lock_node_index = create_lock_node_index(synchronization_group_index, object_id, definition->name);
            result = object_id;
        }
    }
    return result;
}

unsigned long synchronization_declare_busy_wait(long synchronization_group_index, s_busy_wait_definition const * definition)
{
    unsigned long object_id = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(821, g_synchronization_globals.initialized);
    if (!g_synchronization_globals.busy_wait_declarations.full())
    {
        long index = g_synchronization_globals.busy_wait_declarations.push();
        s_busy_wait_declaration & declaration = g_synchronization_globals.busy_wait_declarations[index];
        declaration.synchronization_group_index = synchronization_group_index;
        declaration.definition = *definition;
        object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_busy_wait, index);
    }
    return object_id;
}

unsigned long synchronization_declare_virtual_guard_block(long synchronization_group_index, s_virtual_guard_block_definition const * definition)
{
    unsigned long object_id = k_synchronization_object_id_invalid;
    assert_tag_debug_untracked_jul_11_2011(844, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(845, !synchronization_object_group_created(synchronization_group_index));
    if (!g_synchronization_globals.virtual_guard_block_declarations.full())
    {
        long index = g_synchronization_globals.virtual_guard_block_declarations.push();
        {
            unsigned long new_object_id = SYNCHRONIZATION_OBJECT_ID(synchronization_group_index, _synchronization_object_virtual_guard_block, index);
            s_virtual_guard_block_declaration & declaration = g_synchronization_globals.virtual_guard_block_declarations[index];
            declaration.synchronization_group_index = synchronization_group_index;
            declaration.definition = *definition;
            declaration.lock_node_index = create_lock_node_index(synchronization_group_index, new_object_id, definition->name);
            object_id = new_object_id;
        }
    }
    return object_id;
}

char const * synchronization_object_get_name(unsigned long object_id)
{
    char const * name = "<invalid>";
    long object_type = SYNCHRONIZATION_OBJECT_TYPE(object_id);
    long object_index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    if (g_synchronization_globals.initialized)
    {
        switch (object_type)
        {
        case _synchronization_object_critical_section:
            if (g_synchronization_globals.critical_section_declarations.valid(object_index))
            {
                name = g_synchronization_globals.critical_section_declarations[object_index].definition.name;
            }
            break;
        case _synchronization_object_mutex:
            if (g_synchronization_globals.mutex_declarations.valid(object_index))
            {
                name = g_synchronization_globals.mutex_declarations[object_index].definition.name;
            }
            break;
        case _synchronization_object_event:
            if (g_synchronization_globals.event_declarations.valid(object_index))
            {
                name = g_synchronization_globals.event_declarations[object_index].definition.name;
            }
            break;
        case _synchronization_object_semaphore:
            if (g_synchronization_globals.semaphore_declarations.valid(object_index))
            {
                name = g_synchronization_globals.semaphore_declarations[object_index].definition.name;
            }
            break;
        case _synchronization_object_busy_wait:
            if (g_synchronization_globals.busy_wait_declarations.valid(object_index))
            {
                name = g_synchronization_globals.busy_wait_declarations[object_index].definition.name;
            }
            break;
        case _synchronization_object_virtual_guard_block:
            if (g_synchronization_globals.virtual_guard_block_declarations.valid(object_index))
            {
                name = g_synchronization_globals.virtual_guard_block_declarations[object_index].definition.name;
            }
            break;
        }
    }
    return name;
}

long synchronization_object_get_lock_node_index(unsigned long object_id)
{
    long result = NONE;
    long type = SYNCHRONIZATION_OBJECT_TYPE(object_id);
    long object_index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(931, g_synchronization_globals.initialized);
    switch (type)
    {
    case _synchronization_object_critical_section:
        vassert_tag_debug_untracked_jul_11_2011(936, g_synchronization_globals.critical_section_declarations.valid(object_index), "g_synchronization_globals.critical_sections.valid(object_index)");
        result = g_synchronization_globals.critical_section_declarations[object_index].lock_node_index;
        break;
    case _synchronization_object_mutex:
        vassert_tag_debug_untracked_jul_11_2011(941, g_synchronization_globals.mutex_declarations.valid(object_index), "g_synchronization_globals.mutexes.valid(object_index)");
        result = g_synchronization_globals.mutex_declarations[object_index].lock_node_index;
        break;
    case _synchronization_object_semaphore:
        vassert_tag_debug_untracked_jul_11_2011(946, g_synchronization_globals.semaphore_declarations.valid(object_index), "g_synchronization_globals.semaphores.valid(object_index)");
        result = g_synchronization_globals.semaphore_declarations[object_index].lock_node_index;
        break;
    case _synchronization_object_virtual_guard_block:
        vassert_tag_debug_untracked_jul_11_2011(951, g_synchronization_globals.virtual_guard_block_declarations.valid(object_index), "g_synchronization_globals.virtual_guard_blocks.valid(object_index)");
        result = g_synchronization_globals.virtual_guard_block_declarations[object_index].lock_node_index;
        break;
    }
    return result;
}

c_synchronization_object * synchronization_get_object(unsigned long object_id)
{
    c_synchronization_object * object = NULL;
    long object_type = SYNCHRONIZATION_OBJECT_TYPE(object_id);
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(966, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(967, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    switch (object_type)
    {
    case _synchronization_object_critical_section:
        object = &g_synchronization_globals.critical_sections[index];
        break;
    case _synchronization_object_mutex:
        object = &g_synchronization_globals.mutexes[index];
        break;
    case _synchronization_object_event:
        object = &g_synchronization_globals.events[index];
        break;
    case _synchronization_object_semaphore:
        object = &g_synchronization_globals.semaphores[index];
        break;
    case _synchronization_object_virtual_guard_block:
        object = &g_synchronization_globals.virtual_guard_blocks[index];
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(992, "unreachable");
        break;
    }
    return object;
}

c_critical_section_instance * synchronization_get_critical_section(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1004, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1005, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    assert_tag_debug_untracked_jul_11_2011(1006, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_critical_section);
    vassert_tag_debug_untracked_jul_11_2011(1007, g_synchronization_globals.critical_section_declarations.valid(index), "g_synchronization_globals.critical_sections.valid(index)");
    return &g_synchronization_globals.critical_sections[index];
}

c_synchronization_handle * synchronization_get_mutex(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1017, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1018, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    assert_tag_debug_untracked_jul_11_2011(1019, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_mutex);
    vassert_tag_debug_untracked_jul_11_2011(1020, g_synchronization_globals.mutex_declarations.valid(index), "g_synchronization_globals.mutexes.valid(index)");
    return &g_synchronization_globals.mutexes[index];
}

c_synchronization_handle * synchronization_get_synchronization_event(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1030, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1031, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    assert_tag_debug_untracked_jul_11_2011(1032, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_event);
    vassert_tag_debug_untracked_jul_11_2011(1033, g_synchronization_globals.event_declarations.valid(index), "g_synchronization_globals.events.valid(index)");
    return &g_synchronization_globals.events[index];
}

c_semaphore_instance * synchronization_get_semaphore(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1043, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1044, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    assert_tag_debug_untracked_jul_11_2011(1045, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_semaphore);
    vassert_tag_debug_untracked_jul_11_2011(1046, g_synchronization_globals.semaphore_declarations.valid(index), "g_synchronization_globals.semaphores.valid(index)");
    return &g_synchronization_globals.semaphores[index];
}

c_synchronization_object * synchronization_get_virtual_guard_block(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1056, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1057, synchronization_object_group_created(SYNCHRONIZATION_OBJECT_GROUP(object_id)));
    assert_tag_debug_untracked_jul_11_2011(1058, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_virtual_guard_block);
    vassert_tag_debug_untracked_jul_11_2011(1059, g_synchronization_globals.virtual_guard_block_declarations.valid(index), "g_synchronization_globals.virtual_guard_blocks.valid(index)");
    return &g_synchronization_globals.virtual_guard_blocks[index];
}

s_synchronization_event_definition const * synchronization_get_synchronization_event_definition(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1069, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1070, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_event);
    return &g_synchronization_globals.event_declarations[index].definition;
}

s_semaphore_definition const * synchronization_get_semaphore_definition(unsigned long object_id)
{
    long index = SYNCHRONIZATION_OBJECT_INDEX(object_id);
    assert_tag_debug_untracked_jul_11_2011(1080, g_synchronization_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1081, SYNCHRONIZATION_OBJECT_TYPE(object_id)==_synchronization_object_semaphore);
    return &g_synchronization_globals.semaphore_declarations[index].definition;
}

bool wait_for_single_object_internal(void * handle, long timeout_milliseconds)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1093, VALID_HANDLE(handle));
    if (handle != NULL)
    {
        DWORD result = WaitForSingleObjectEx(handle, timeout_milliseconds, FALSE);
        switch (result)
        {
        case WAIT_TIMEOUT:
            success = false;
            break;
        case WAIT_ABANDONED:
            halt_tag_debug_untracked_jul_11_2011(1111, "some thread terminated before releasing a synchronization primative");
            success = true;
            break;
        case WAIT_OBJECT_0:
            success = true;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1121, "unreachable");
            break;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(1126, success || timeout_milliseconds!=INFINITE);
    return success;
}

c_synchronization_block_timer::c_synchronization_block_timer(unsigned long object_id, long blocking_thread_index)
{
    m_object_id = object_id;
    m_blocking_thread_index = blocking_thread_index;
}

c_synchronization_block_timer::~c_synchronization_block_timer(void)
{
    long object_type = SYNCHRONIZATION_OBJECT_TYPE(m_object_id);
    long object_index = SYNCHRONIZATION_OBJECT_INDEX(m_object_id);
    (void)object_type;
    (void)object_index;
}

/* ---------- private code */

long create_lock_node_index(long synchronization_group_index, unsigned long object_id, char const * name)
{
    long lock_node_index = NONE;
    if (synchronization_group_index == k_synchronization_group_base)
    {
        lock_node_index = g_synchronization_globals.lock_hierarchy.declare_object(object_id, name);
    }
    return lock_node_index;
}
