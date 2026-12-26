/* ---------- headers */

#include "threadlib\work_unit_handle.h"

#include "baselib\thread_execution_windows.h"
#include "foundation\threadlib\jobmanager\job_manager.h"

/* ---------- prototypes */

extern bool execute_one_job(c_scheduler_fifo * scheduler, unsigned long worker_index);

/* ---------- public code */

bool c_jm_work_unit_handle::allocate_inactive(unsigned long num, c_job_handle * out_handles, c_job ** out_jobs)
{
    return m_work_unit->m_job_list.allocate_inactive(num, out_handles, out_jobs);
}

void c_jm_work_unit_handle::free_unused_job(c_job * job)
{
    c_job * jobs[] = { job };
    m_work_unit->m_job_list.return_to_free_list(jobs, 1);
}

c_job_handle c_jm_work_unit_handle::add_job(c_job const & job, unsigned long flags)
{
    return m_work_unit->m_job_list.add(job, flags);
}

void c_jm_work_unit_handle::activate(c_job_handle & handle)
{
    m_work_unit->m_job_list.activate(handle, true);
}

void c_jm_work_unit_handle::activate_array(c_job_handle * handles, unsigned long count)
{
    m_work_unit->m_job_list.activate_array(handles, count);
}

void c_jm_work_unit_handle::add_to_active(c_job_handle * handles, unsigned long count)
{
    m_work_unit->m_job_list.add_to_active(handles, count);
}

void c_jm_work_unit_handle::do_not_use_wait_until_all_work_done(void)
{
    while (!m_work_unit->m_job_list.free_list_full())
    {
        thread_sleep(1);
        get_job_manager().invoke_block_callback();
    }
}

void c_jm_work_unit_handle::block_wait_until_done(c_job_handle const & handle)
{
    while (!m_work_unit->is_done(handle))
    {
        thread_sleep(0);
        get_job_manager().invoke_block_callback();
    }
}

bool c_work_unit::is_done(c_job_handle const & handle)
{
    return m_job_list.is_done(handle);
}

bool c_jm_work_unit_handle::job_is_done(c_job_handle const & handle)
{
    return m_work_unit->is_done(handle);
}

void c_jm_work_unit_handle::relinquish_until_done(c_job_handle const & handle)
{
    unsigned long worker_index = 0;
    while (!m_work_unit->is_done(handle))
    {
        execute_one_job(&m_work_unit->m_scheduler, worker_index);
        get_job_manager().invoke_block_callback();
    }
}

bool c_jm_work_unit_handle::a_depends_on_b(c_job_handle const & a, c_job_handle const & b)
{
    return m_work_unit->m_job_list.depends(a, b);
}

void c_jm_work_unit_handle::thread_entry_point(unsigned long kernel_index)
{
    m_work_unit->execute(kernel_index);
}
