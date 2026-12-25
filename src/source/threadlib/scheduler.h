#pragma once
#ifndef __SCHEDULER_H__
#define __SCHEDULER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_job;
class c_job_handle;
class c_job_list;

class c_scheduler_fifo
{
public:
    c_scheduler_fifo(void) :
        m_job_list(NULL)
    {
    }

    ~c_scheduler_fifo(void)
    {
    }

    void initialize(c_job_list * job_list);
    void dispose(void);
    unsigned long request_jobs(c_job ** out_jobs, c_job_handle * out_handles, unsigned long max_jobs);
    void report_jobs_complete(c_job ** jobs, unsigned long count);
    void kick_semaphore(void);
    void block_until_work_available(bool wait);

private:
    c_job_list * m_job_list;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SCHEDULER_H__

