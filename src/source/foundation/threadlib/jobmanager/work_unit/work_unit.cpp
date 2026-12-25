#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\jobmanager\\work_unit\\work_unit.cpp"

/* ---------- headers */

#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"

#include "baselib\thread_execution_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\threadlib\jobmanager\job_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_work_unit::initialize(s_work_unit_params const & params)
{
    assert_tag_debug_untracked_jul_11_2011(23, params.m_num_workers <= k_jm_max_num_workers);
    m_num_workers = params.m_num_workers;
    m_job_list.initialize(
        params.m_cs_activelist,
        params.m_cs_freelist,
        params.m_cs_deps,
        params.m_semaphore,
        m_num_workers);
    m_scheduler.initialize(&m_job_list);
    for (unsigned long i = 0; i < m_num_workers; i++)
    {
        m_kernels[i].reset();
        m_kernels[i].set_scheduler(&m_scheduler);
    }
}

void c_work_unit::execute(unsigned long kernel_index)
{
    assert_tag_debug_untracked_jul_11_2011(41, kernel_index < m_num_workers);
    m_kernels[kernel_index].do_work(kernel_index);
}

void c_work_unit::dispose(void)
{
    for (unsigned long i = 0; i < m_num_workers; i++)
    {
        m_kernels[i].signal_exit();
    }
    for (unsigned long i = 0; i < m_num_workers; i++)
    {
        m_scheduler.kick_semaphore();
    }
    thread_sleep(20);
    m_scheduler.dispose();
    m_job_list.dispose();
}

/* ---------- private code */
