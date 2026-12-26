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
    bool is_done(c_job_handle const & handle);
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
    friend class c_jm_work_unit_handle;

    unsigned long m_flags;
    unsigned long m_num_workers;
    c_kernel m_kernels[k_jm_max_num_workers];
    c_job_list m_job_list;
    unsigned long m_unknown50090;
    c_scheduler_fifo m_scheduler;
};

class c_job_manager
{
public:
    s_critical_section const & get_cs(unsigned long index) const
    {
        return m_critical_sections[index];
    }

    s_semaphore const & get_semaphore(unsigned long index) const
    {
        return m_semaphores[index];
    }

    void invoke_block_callback(void);
    void register_block_callback(void (*callback)(void));
    static c_jm_work_unit_handle create_work_unit(s_work_unit_params const & params);
    static void destroy_work_unit(c_jm_work_unit_handle & handle);

private:
    s_critical_section m_critical_sections[3];
    s_semaphore m_semaphores[2];
};

/* ---------- prototypes */

extern c_job_manager & get_job_manager(void);
extern void job_manager_initialize(s_critical_section const &, s_critical_section const &, s_critical_section const &, s_semaphore const &, s_semaphore const &);
extern void job_manager_dispose(void);
extern void job_manager_set_default_work_unit(c_jm_work_unit_handle const & handle);

extern c_jm_work_unit_handle & job_manager_get_default_work_unit(void);

/* ---------- globals */

/* ---------- public code */

#endif // __JOB_MANAGER_H__
