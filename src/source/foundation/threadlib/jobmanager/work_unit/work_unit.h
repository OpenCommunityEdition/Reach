#pragma once
#ifndef __WORK_UNIT_H__
#define __WORK_UNIT_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\indexed_list.h"

/* ---------- constants */

enum ejob_state
{
    _e_job_inactive = 0,
    _e_job_active = 1,
    _e_job_running = 2,
};

/* ---------- definitions */

class c_job_handle;
class c_jm_work_unit_handle;

typedef void (*job_entry_point)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, c_job_handle, c_jm_work_unit_handle);

class c_job_pre_post
{
public:
    c_job_pre_post(void);
    c_job_pre_post(void (*pre)(void), void (*post)(void), char const * context);

    void (*m_pre)(void);
    void (*m_post)(void);
    unsigned long m_context;
    char const * m_context_name;
};

class c_job_signature
{
public:
    job_entry_point get_entry_point(void);
    c_job_pre_post const * get_pre_post(void) const;

    union
    {
    unsigned long m_data[3];
        struct
        {
            job_entry_point m_entry_point;
            unsigned long m_unknown4;
            c_job_pre_post const * m_pre_post;
        };
    };
};

class c_job_handle_internal
{
public:
    long get_usage(void) const
    {
        return m_usage;
    }

    unsigned short const & get_index(void) const
    {
        return m_index;
    }

    void set_state(ejob_state state)
    {
        m_state = static_cast<unsigned char>(state);
    }

    ejob_state get_state(void) const
    {
        return static_cast<ejob_state>(m_state);
    }

    void increment_usage(void)
    {
        m_usage.increment();
    }

    c_synchronized_int32 m_usage;
    unsigned short m_index;
    unsigned char m_state;
    unsigned char m_unused;
};

class c_job_handle_unsafe
{
    friend class c_job_list;

public:
    long m_usage;
    unsigned short m_index;
    unsigned short m_unused;

protected:
    unsigned short get_index(void) const
    {
        return m_index;
    }

    long get_usage(void) const
    {
        return m_usage;
    }
};

class c_job_handle : public c_job_handle_unsafe
{
public:
    c_job_handle(void);
    c_job_handle(c_job_handle_internal & internal_handle);
};

class c_job_deps
{
public:
    void clear(void)
    {
        m_dep_count.set(0);
        m_dep_list = k_il_index_null;
        m_flags = 0;
    }

    void increment_depcount(void)
    {
        m_dep_count.increment();
    }

    void decrement_depcount(void)
    {
        m_dep_count.decrement();
    }

    long depcount(void) const
    {
        return m_dep_count;
    }

    unsigned short get_deplist(void)
    {
        return m_dep_list;
    }

    unsigned short set_dependant(unsigned short new_dep)
    {
        unsigned short old = m_dep_list;
        m_dep_list = new_dep;
        return old;
    }

    c_interlocked_int32 m_dep_count;
    unsigned short m_dep_list;
    unsigned short m_flags;
};

class c_jm_work_unit_handle;

struct s_job_parameters
{
    union
    {
    unsigned long values[4];
        struct
        {
            c_job_pre_post m_pre_post;
        };
    };
};

class c_job
{
public:
    c_job(void);
    c_job(c_job_signature & signature, unsigned long p0, unsigned long p1, unsigned long p2, unsigned long p3);
    ~c_job(void);

    void setup(c_job_signature & signature, unsigned long p0, unsigned long p1, unsigned long p2, unsigned long p3);
    void execute(unsigned long flags, c_job_handle handle, c_jm_work_unit_handle & work_unit);

    void clear(void)
    {
        m_entry_point = 0;
        m_dependencies.clear();
    }

    c_job_deps & dependencies(void)
    {
        return m_dependencies;
    }

    c_job_pre_post const & get_pre_post(void);
    unsigned long execute_pre(unsigned long previous_context);
    unsigned long execute_post(unsigned long next_context);

    unsigned long m_entry_point;
    unsigned long m_unknown4;
    unsigned long m_unknown8;
    unsigned long m_unknownC;
    unsigned long m_unknown10;
    c_job_deps m_dependencies;
    s_job_parameters m_parameters;
    unsigned long m_unknown2C;
    __int64 m_unknown30;
};

class c_jm_work_unit_handle
{
public:
    c_jm_work_unit_handle(void);
    ~c_jm_work_unit_handle(void);
    void thread_entry_point(unsigned long kernel_index);
    bool valid(void);
    c_job_handle add_job(c_job const & job, unsigned long flags);
    void activate(c_job_handle & handle);
    void activate_array(c_job_handle * handles, unsigned long count);
    bool a_depends_on_b(c_job_handle const & a, c_job_handle const & b);
    void block_wait_until_done(c_job_handle const & handle);
    void relinquish_until_done(c_job_handle const & handle);
    bool job_is_done(c_job_handle const & handle);
    void do_not_use_wait_until_all_work_done(void);
    bool allocate_inactive(unsigned long num, c_job_handle * out_handles, c_job ** out_jobs);
    void free_unused_job(c_job * job);
    void add_to_active(c_job_handle * handles, unsigned long count);

    unsigned long m_handle;
    class c_work_unit * m_work_unit;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __WORK_UNIT_H__
