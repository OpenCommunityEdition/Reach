/* ---------- headers */

#include <stddef.h>
#include "threadlib\kernel.h"
#include "threadlib\job.h"
#include "threadlib\scheduler.h"

/* ---------- public code */

bool execute_jobs(c_scheduler_fifo * scheduler, unsigned long worker_index,
    unsigned long max_jobs, c_job_pre_post * previous)
{
    c_job_handle handle_array[8];
    c_job * job_array[8];
    unsigned long count = scheduler->request_jobs(job_array, handle_array, max_jobs);

    if (count != 0)
    {
        if (previous->m_context != 0 && previous->m_context != job_array[0]->get_pre_post().m_context)
            previous->m_post();

        for (unsigned long i = 0; i < count - 1; ++i)
        {
            previous->m_context = job_array[i]->execute_pre(previous->m_context);
            job_array[i]->execute(worker_index, handle_array[i], job_manager_get_default_work_unit());
            previous->m_context = job_array[i]->execute_post(job_array[i + 1]->get_pre_post().m_context);
        }

        {
            // Defer the final post callback until the next batch's context is known.
            unsigned long index = count - 1;
            job_array[index]->execute_pre(previous->m_context);
            job_array[index]->execute(worker_index, handle_array[index], job_manager_get_default_work_unit());
            previous->m_context = job_array[index]->get_pre_post().m_context;
            previous->m_post = job_array[index]->get_pre_post().m_post;
        }

        scheduler->report_jobs_complete(job_array, count);
        return true;
    }
    else
    {
        if (previous->m_context != 0)
            previous->m_post();
        return false;
    }
}

c_job_pre_post const & c_job::get_pre_post(void)
{
    return m_parameters.m_pre_post;
}

bool execute_one_job(c_scheduler_fifo * scheduler, unsigned long worker_index)
{
    c_job_pre_post previous;
    return execute_jobs(scheduler, worker_index, 1, &previous);
}

c_kernel::c_kernel(void) :
    m_flags(0),
    m_scheduler(NULL)
{
}

unsigned long c_kernel::do_work(unsigned long worker_index)
{
    while (!should_exit())
    {
        m_scheduler->block_until_work_available(worker_index == 0);

        c_job_pre_post previous;
        c_job_pre_post * context = &previous;
        while (execute_jobs(m_scheduler, worker_index, 4, context))
        {
            // Drain the ready jobs before waiting again.
        }
    }
    return 1;
}

bool c_kernel::should_exit(void)
{
    return 0 != (m_flags & 1);
}

void c_kernel::signal_exit(void)
{
    m_flags |= 1;
}

void c_kernel::reset(void)
{
    m_flags = 0;
}
