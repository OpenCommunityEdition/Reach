#pragma once
#ifndef __JOB_MANAGER_H__
#define __JOB_MANAGER_H__

/* ---------- headers */

#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"
#include "foundation\threadlib\jobmanager\scheduler\job_list.h"
#include "threadlib\kernel.h"
#include "threadlib\scheduler.h"
#include "threadlib\work_unit_params.h"

/* ---------- constants */

unsigned long const k_jm_max_num_workers = 8;
unsigned long const k_jm_max_work_units = 1;

/* ---------- definitions */

class c_work_unit
{
public:
    c_work_unit(void)
    {
    }

    ~c_work_unit(void)
    {
    }

    void initialize(s_work_unit_params const & params);
    void execute(unsigned long kernel_index);
    void dispose(void);

    bool is_used(void)
    {
        return (m_flags & 1) != 0;
    }

    void set_used(void)
    {
        set_flag(1);
    }

    void set_flag(unsigned long flag)
    {
        m_flags |= flag;
    }

    void unset_flag(unsigned long flag)
    {
        m_flags &= ~flag;
    }

private:
    unsigned long m_flags;
    unsigned long m_num_workers;
    c_kernel m_kernels[k_jm_max_num_workers];
    c_job_list m_job_list;
    unsigned long m_unknown50090;
    c_scheduler_fifo m_scheduler;
};

/* ---------- prototypes */

extern c_jm_work_unit_handle & job_manager_get_default_work_unit(void);

/* ---------- globals */

/* ---------- public code */

#endif // __JOB_MANAGER_H__
