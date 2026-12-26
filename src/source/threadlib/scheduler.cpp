/* ---------- headers */

#include <stddef.h>
#include "threadlib\scheduler.h"
#include "foundation\threadlib\jobmanager\scheduler\job_list.h"

/* ---------- public code */

void c_scheduler_fifo::initialize(c_job_list * job_list)
{
    m_job_list = job_list;
}

void c_scheduler_fifo::dispose(void)
{
    // The job list is owned by the work unit.
}

unsigned long c_scheduler_fifo::request_jobs(c_job ** out_jobs, c_job_handle * out_handles, unsigned long max_jobs)
{
    return m_job_list->get_executable_jobs(out_jobs, out_handles, max_jobs);
}

void c_scheduler_fifo::report_jobs_complete(c_job ** jobs, unsigned long count)
{
    m_job_list->return_to_free_list(jobs, count);
}

void c_scheduler_fifo::kick_semaphore(void)
{
    m_job_list->kick_semaphore();
}

void c_scheduler_fifo::block_until_work_available(bool wait)
{
    m_job_list->block_until_work_available(wait);
}
