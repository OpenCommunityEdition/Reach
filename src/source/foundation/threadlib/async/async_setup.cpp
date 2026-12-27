#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\async\\async_setup.cpp"

/* ---------- headers */

#include "foundation\threadlib\async\async_setup.h"

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"
#include "foundation\threadlib\async\async.h"
#include "foundation\threadlib\async\async_profile.h"
#include "foundation\threadlib\multithreading\datatypes\thread_safe_linked_list.h"
#include "omaha\cseries\cseries.h"
#include "threadlib\async_compare_private.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void async_setup_set_thread_count(long thread_count);
extern void async_setup_set_categories_for_thread(long thread_index, long const * categories, long category_count);
extern void async_setup_synchronization_for_thread(
    long thread_index,
    s_semaphore work_available_semaphore,
    s_critical_section free_list_section,
    s_critical_section work_list_section,
    s_virtual_guard_block yield_guard);
extern void async_setup_set_thread_work_delay(long thread_index, long work_delay);
extern void async_setup_set_free_list_blocked_callback_for_thread(long thread_index, void (*callback)(void));
extern void async_setup_set_profiler(c_async_profile_interface * profiler);
extern void async_setup_set_compare_interface_for_thread(long thread_index, s_async_task_compare_interface * compare_interface);
extern bool async_setup_is_thread_index_valid(long thread_index);
extern s_async_task_compare_interface * async_setup_get_compare_interface_for_thread(long thread_index);

/* ---------- globals */

static bool g_async_setup_initialized = false;
static s_async_globals g_async_globals;

/* ---------- public code */

bool pointer_is_aligned(void const * pointer, long alignment_bits);
unsigned long address_from_pointer(void const * pointer);
bool address_is_aligned(unsigned long address, long alignment_bits);

bool pointer_is_aligned(void const * pointer, long alignment_bits)
{
    return address_is_aligned(address_from_pointer(pointer), alignment_bits);
}

unsigned long address_from_pointer(void const * pointer)
{
    return reinterpret_cast<unsigned long>(pointer);
}

bool address_is_aligned(unsigned long address, long alignment_bits)
{
    return (address & static_cast<unsigned long>((1ULL << alignment_bits) - 1)) == 0;
}

void async_setup_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(46, !g_async_setup_initialized);
    g_async_globals.total_tasks_added.set(0);
    g_async_globals.registered_profiler = NULL;
    g_async_globals.category_to_thread_index.set_all(NONE);
    g_async_globals.max_thread_count = NONE;
    for (long thread_index = 0; thread_index < g_async_globals.thread_contexts.get_count(); thread_index++)
    {
        s_async_thread_context * context = &g_async_globals.thread_contexts[thread_index];
        context->semaphore.handle.object_id = NONE;
        context->work_list_size.set(0);
        context->full_callback = NULL;
        context->statistics.full_count.set(0);
        context->statistics.tasks_completed = 0;
        context->statistics.tasks_by_category.set_memory(0);
        context->statistics.tasks_by_priority.set_memory(0);
        context->statistics.priority_timings.set_memory(0);
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->begin = NULL;
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->end = NULL;
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->compare = NULL;
    }
    g_async_setup_initialized = true;
}

void async_setup_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(84, g_async_setup_initialized);
    g_async_globals.category_to_thread_index.set_all(NONE);
    g_async_globals.max_thread_count = NONE;
    for (long thread_index = 0; thread_index < g_async_globals.max_thread_count; thread_index++)
    {
        s_async_thread_context * context = &g_async_globals.thread_contexts[thread_index];
        context->thread_index = thread_index;
        context->free_list.dispose();
        context->work_list.dispose();
        context->full_callback = NULL;
    }
    g_async_setup_initialized = false;
}

long async_setup_get_encoding_bit_count_for_thread_indices(void)
{
    return 2;
}

void async_setup_set_thread_count(long thread_count)
{
    assert_tag_debug_untracked_jul_11_2011(115, g_async_setup_initialized);
    assert_tag_debug_untracked_jul_11_2011(116, thread_count>0);
    assert_tag_debug_untracked_jul_11_2011(117, thread_count<k_max_async_thread_count);
    g_async_globals.max_thread_count = thread_count;
}

long async_setup_get_thread_count(void)
{
    assert_tag_debug_untracked_jul_11_2011(127, g_async_setup_initialized);
    return g_async_globals.max_thread_count;
}

void async_setup_set_categories_for_thread(long thread_index, long const * categories, long category_count)
{
    assert_tag_debug_untracked_jul_11_2011(137, g_async_setup_initialized);
    assert_tag_debug_untracked_jul_11_2011(138, async_setup_is_thread_index_valid(thread_index));
    assert_tag_debug_untracked_jul_11_2011(139, categories!=NULL);
    assert_tag_debug_untracked_jul_11_2011(140, VALID_COUNT(category_count, k_maximum_async_category));
    for (long index = 0; index < category_count; index++)
    {
        long category = categories[index];
        g_async_globals.category_to_thread_index[category] = thread_index;
    }
}

void async_setup_synchronization_for_thread(
    long thread_index,
    s_semaphore work_available_semaphore,
    s_critical_section free_list_section,
    s_critical_section work_list_section,
    s_virtual_guard_block yield_guard)
{
    s_async_thread_context * context = NULL;
    assert_tag_debug_untracked_jul_11_2011(160, g_async_setup_initialized);
    assert_tag_debug_untracked_jul_11_2011(163, free_list_section.object_id!=work_list_section.object_id);
    assert_tag_debug_untracked_jul_11_2011(166, free_list_section.object_id!=NONE);
    assert_tag_debug_untracked_jul_11_2011(167, work_list_section.object_id!=NONE);
    vassert_tag_debug_untracked_jul_11_2011(
        170,
        work_available_semaphore.handle.object_id != NONE,
        "work_available_semaphore.object_id!=NONE");
    assert_tag_debug_untracked_jul_11_2011(173, semaphore_get_initial_count(work_available_semaphore)==0);
    assert_tag_debug_untracked_jul_11_2011(174, semaphore_get_maximum_count(work_available_semaphore)==k_maximum_async_work_items_per_thread);
    context = async_setup_get_context_for_thread(thread_index);
    context->semaphore = work_available_semaphore;
    context->free_list.initialize(free_list_section);
    context->work_list.initialize(work_list_section);
    context->yield_guard = yield_guard;
    context->element_storage.set_memory(0);
    for (long element_index = 0; element_index < context->element_storage.get_count(); element_index++)
    {
        context->element_storage[element_index].task_id = k_invalid_async_task_id;
        context->free_list.add_element_to_front(&context->element_storage[element_index]);
    }
}

void async_setup_set_thread_work_delay(long thread_index, long work_delay)
{
    async_setup_get_context_for_thread(thread_index)->work_delay.set(work_delay);
}

void async_setup_set_free_list_blocked_callback_for_thread(long thread_index, void (*callback)(void))
{
    s_async_thread_context * context = NULL;
    assert_tag_debug_untracked_jul_11_2011(212, g_async_setup_initialized);
    context = async_setup_get_context_for_thread(thread_index);
    context->full_callback = callback;
}

void async_setup_set_profiler(c_async_profile_interface * profiler)
{
    char const * block_names[k_async_profile_block_count] = { NULL };
    assert_tag_debug_untracked_jul_11_2011(224, g_async_setup_initialized);
    g_async_globals.registered_profiler = profiler;
    for (unsigned long block_index = 0; block_index < k_async_profile_block_count; block_index++)
    {
        block_names[block_index] = async_profile_get_block_name(static_cast<e_async_profile_blocks>(block_index));
    }
    profiler->register_profile_blocks(block_names, k_async_profile_block_count);
}

void async_setup_set_compare_interface_for_thread(long thread_index, s_async_task_compare_interface * compare_interface)
{
    assert_tag_debug_untracked_jul_11_2011(243, g_async_setup_initialized);
    s_async_thread_context * context = async_setup_get_context_for_thread(thread_index);
    if (compare_interface != NULL)
    {
        *reinterpret_cast<s_async_task_compare_interface *>(context->unused0) = *compare_interface;
    }
    else
    {
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->begin = NULL;
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->compare = NULL;
        reinterpret_cast<s_async_task_compare_interface *>(context->unused0)->end = NULL;
    }
}

long async_setup_get_thread_work_delay(long thread_index)
{
    long work_delay = 0;
    work_delay = async_setup_get_context_for_thread(thread_index)->work_delay;
    return work_delay;
}

long async_setup_get_thread_index_for_category(long category)
{
    long thread_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(278, g_async_setup_initialized);
    thread_index = g_async_globals.category_to_thread_index[category];
    assert_tag_debug_untracked_jul_11_2011(284, VALID_INDEX(thread_index, g_async_globals.max_thread_count));
    return thread_index;
}

bool async_setup_is_thread_index_valid(long thread_index)
{
    bool valid = false;
    if (g_async_setup_initialized)
    {
        valid = VALID_INDEX(thread_index, k_max_async_thread_count);
        valid = valid && VALID_INDEX(thread_index, g_async_globals.max_thread_count);
    }
    return valid;
}

s_async_thread_context * async_setup_get_context_for_thread(long thread_index)
{
    assert_tag_debug_untracked_jul_11_2011(306, g_async_setup_initialized);
    assert_tag_debug_untracked_jul_11_2011(307, async_setup_is_thread_index_valid(thread_index));
    return &g_async_globals.thread_contexts[thread_index];
}

s_async_thread_context * async_setup_get_context_for_category(long category)
{
    long thread_index = NONE;
    s_async_thread_context * context = NULL;
    assert_tag_debug_untracked_jul_11_2011(318, g_async_setup_initialized);
    thread_index = async_setup_get_thread_index_for_category(category);
    context = async_setup_get_context_for_thread(thread_index);
    return context;
}

long async_setup_get_total_tasks_added(void)
{
    assert_tag_debug_untracked_jul_11_2011(329, g_async_setup_initialized);
    return g_async_globals.total_tasks_added.peek();
}

long async_setup_increment_total_tasks_added(void)
{
    assert_tag_debug_untracked_jul_11_2011(337, g_async_setup_initialized);
    return g_async_globals.total_tasks_added.add(1);
}

c_async_profile_interface * async_setup_get_registered_profiler(void)
{
    assert_tag_debug_untracked_jul_11_2011(346, g_async_setup_initialized);
    return g_async_globals.registered_profiler;
}

s_async_task_compare_interface * async_setup_get_compare_interface_for_thread(long thread_index)
{
    s_async_thread_context * context = NULL;
    assert_tag_debug_untracked_jul_11_2011(356, g_async_setup_initialized);
    context = async_setup_get_context_for_thread(thread_index);
    return reinterpret_cast<s_async_task_compare_interface *>(context->unused0);
}

/* ---------- private code */
