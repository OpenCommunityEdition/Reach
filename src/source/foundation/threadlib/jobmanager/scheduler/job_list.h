#pragma once
#ifndef __JOB_LIST_H__
#define __JOB_LIST_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\indexed_list.h"
#include "foundation\baselib\datatypes\indexed_pool.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\threadlib\jobmanager\work_unit\work_unit.h"

/* ---------- constants */

typedef long int32;
unsigned long const k_jm_max_num_jobs_per_work_unit = 4096;

/* ---------- definitions */

class c_job_list
{
public:
    void initialize(s_critical_section cs_activelist, s_critical_section cs_freelist, s_critical_section cs_deps, s_semaphore sem, unsigned long num_threads);
    void dispose(void);
    bool active_list_empty(void);
    bool free_list_full(void);
    bool is_done(c_job_handle const & external_handle);
    c_job_handle add(c_job const & job, unsigned long flags);
    void lock_activelist(void);
    void unlock_activelist(void);
    void lock_freelist(void);
    void unlock_freelist(void);
    void activate(c_job_handle const & external_handle, bool kick);
    void activate_array(c_job_handle * handles, unsigned long count);
    void add_to_active(c_job_handle * handles, unsigned long count);
    void block_until_work_available(bool wait);
    void kick_semaphore(void);
    unsigned long get_executable_jobs(c_job ** out_jobs, c_job_handle * out_handles, unsigned long max_jobs);
    void free_job_array(c_job ** jobs, unsigned long count);
    void return_to_free_list(c_job ** jobs, unsigned long count);
    void lock_deps(void);
    void unlock_deps(void);
    bool depends(c_job_handle const & external_handle_a, c_job_handle const & external_handle_b);
    bool allocate_inactive(unsigned long num, c_job_handle * out_handles, c_job ** out_jobs);

private:
    c_job_handle_internal m_handles[k_jm_max_num_jobs_per_work_unit];
    c_job m_job_repository[k_jm_max_num_jobs_per_work_unit];
    c_indexed_pool<s_il_node, k_jm_max_num_jobs_per_work_unit> m_dep_pool;
    s_critical_section m_cs_activelist;
    s_critical_section m_cs_freelist;
    s_critical_section m_cs_deps;
    s_semaphore m_semaphore;
    c_indexed_list<unsigned short, k_jm_max_num_jobs_per_work_unit> m_active_list;
    c_indexed_list<unsigned short, k_jm_max_num_jobs_per_work_unit> m_free_list;
    unsigned long m_num_threads;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JOB_LIST_H__
