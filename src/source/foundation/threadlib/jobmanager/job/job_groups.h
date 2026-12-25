#pragma once
#ifndef __JOB_GROUPS_H__
#define __JOB_GROUPS_H__

/* ---------- headers */

#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"

/* ---------- constants */

unsigned long const k_job_group_max_jobs = 2048;

enum e_job_group_flags
{
    e_job_group_unset = 0,
    e_job_group_setup = 1,
    e_job_group_activated = 2,
};

/* ---------- definitions */

class c_job_group
{
public:
    c_job_group(c_jm_work_unit_handle & work_unit);
    ~c_job_group(void);

    void activate_jobs(unsigned long start, unsigned long end);
    void allocate_jobs(unsigned long count);
    c_job_handle setup(
        unsigned long index,
        c_job_signature & signature,
        unsigned long p0,
        unsigned long p1,
        unsigned long p2,
        unsigned long p3);

private:
    c_job_handle_unsafe m_handles[k_job_group_max_jobs];
    c_job * m_jobs[k_job_group_max_jobs];
    unsigned char m_setup[k_job_group_max_jobs];
    unsigned long m_num_allocated;
    c_jm_work_unit_handle * m_work_unit;
    bool m_unknown6808;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JOB_GROUPS_H__

