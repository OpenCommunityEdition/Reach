/* ---------- headers */

#include "omaha\job_manager\job_manager_spasm.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "foundation\threadlib\jobmanager\job_manager.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\job_manager\\job_manager_spasm.cpp"

/* ---------- constants */

enum e_registered_threads
{
    _thread_job_manager_first = 12,
    _thread_job_manager_last = 15
};

/* ---------- prototypes */

extern unsigned long address_from_pointer(void const * pointer);
extern void thread_sleep(unsigned long milliseconds);
extern void mt_profiler_initialize(void);
extern long system_processor_get_logical_count(void);
extern long exceptions_update(void);
extern bool thread_has_crashed(e_registered_threads thread);
extern e_registered_threads & operator++(e_registered_threads & thread);

void job_manager_block_callback(void);
bool job_manager_has_any_job_thread_crashed(void);

/* ---------- globals */

bool volatile g_signal_active_job_threads;
static c_jm_work_unit_handle g_work_unit_handle;

/* ---------- public code */

unsigned long job_main_thread(void * parameter)
{
    unsigned long index = address_from_pointer(parameter);
    while (!g_signal_active_job_threads)
        thread_sleep(100);

    g_work_unit_handle.thread_entry_point(index);
    return 0;
}

inline e_registered_threads operator++(e_registered_threads & thread, int)
{
    e_registered_threads previous = thread;
    thread = static_cast<e_registered_threads>(thread + 1);
    return previous;
}

void job_manager_omaha_initialize(void)
{
    long worker_count = 2;

    mt_profiler_initialize();
    assert_tag_debug_untracked_jul_11_2011(64, !g_work_unit_handle.valid());

    job_manager_initialize(
        g_omaha_critical_sections[_critical_section_job_manager_0],
        g_omaha_critical_sections[_critical_section_job_manager_1],
        g_omaha_critical_sections[_critical_section_job_manager_2],
        g_omaha_semaphores[_synchronization_semaphore_job_manager_0],
        g_omaha_semaphores[_synchronization_semaphore_job_manager_1]);

    worker_count = (worker_count > 1 ? worker_count : 1) < system_processor_get_logical_count()
        ? (worker_count > 1 ? worker_count : 1) : system_processor_get_logical_count();

    c_job_manager & job_manager = get_job_manager();
    job_manager.register_block_callback(job_manager_block_callback);

    s_work_unit_params work_unit_params(worker_count, job_manager.get_cs(0), job_manager.get_cs(1),
        job_manager.get_cs(2), job_manager.get_semaphore(1));
    g_work_unit_handle = c_job_manager::create_work_unit(work_unit_params);
    job_manager_set_default_work_unit(g_work_unit_handle);
    assert_tag_debug_untracked_jul_11_2011(93, g_work_unit_handle.valid());

    for (e_registered_threads thread = _thread_job_manager_first; thread < _thread_job_manager_first + worker_count; thread++)
        start_thread(thread);

    g_signal_active_job_threads = true;
}

void job_manager_omaha_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(113, g_work_unit_handle.valid());
    c_job_manager::destroy_work_unit(g_work_unit_handle);
    job_manager_set_default_work_unit(c_jm_work_unit_handle());
    job_manager_dispose();
}

inline c_jm_work_unit_handle::c_jm_work_unit_handle(void) :
    m_handle(-1),
    m_work_unit(0)
{
}

void job_manager_block_callback(void)
{
    if (is_main_thread())
        exceptions_update();
    else if (job_manager_has_any_job_thread_crashed())
        *static_cast<char const * volatile *>(0) = "Job Manager crashed, propagate please!";
}

bool job_manager_has_any_job_thread_crashed(void)
{
    bool crashed = false;
    for (e_registered_threads thread = _thread_job_manager_first; !crashed && thread <= _thread_job_manager_last; ++thread)
        crashed = crashed || thread_has_crashed(thread);

    return crashed;
}
