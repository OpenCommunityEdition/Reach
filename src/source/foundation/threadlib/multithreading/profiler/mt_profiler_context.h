#pragma once
#ifndef __MT_PROFILER_CONTEXT_H__
#define __MT_PROFILER_CONTEXT_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\multithreading\datatypes\initialization_container.h"
#include "foundation\threadlib\multithreading\profiler\mt_profiler_store.h"

/* ---------- constants */

enum e_mt_color
{
    _mt_color_10 = 10,
    _mt_color_12 = 12,
};

/* ---------- definitions */

namespace mt_profiler_internal
{
    unsigned long const k_max_thread_stacks = 32;
    unsigned long const k_max_stack_depth = 128;
    unsigned long const k_history_frame_count = 120;
    long const k_context_buffer_count = 2;
    long const k_context_index_bits = 11;
    long const k_contexts_per_buffer = 1 << k_context_index_bits;

    struct s_mt_context
    {
        unsigned char get_depth(void)
        {
            return depth;
        }

        void set_depth(unsigned char new_depth)
        {
            depth = new_depth;
        }

        unsigned char get_wrapped(void)
        {
            return wrapped;
        }

        void set_wrapped(unsigned char new_wrapped)
        {
            wrapped = new_wrapped;
        }

        long start_time;
        long end_time;
        long hw_counter;
        unsigned short profiler_index;
        unsigned char depth : 6;
        unsigned char wrapped : 2;
        unsigned char thread_index;
    };

    class c_context_stack
    {
    public:
        void initialize(void)
        {
            m_depth = 0;
            m_max_depth = 0;
            m_mode = _mt_profiler_mode_time;
            m_hw_thread = 0;
        }

        void push(s_mt_context * context)
        {
            if (m_depth < k_max_stack_depth)
            {
                m_stack[m_depth] = context;
                m_depth++;
            }
        }

        s_mt_context * pop(void)
        {
            s_mt_context * context = NULL;
            if (m_depth > 0)
            {
                m_depth--;
                context = m_stack[m_depth];
            }
            return context;
        }

        void set_thread_id(unsigned long thread_id);

        unsigned long get_thread_id(void)
        {
            return m_thread_id;
        }

        unsigned long get_hw_thread(void)
        {
            return m_hw_thread;
        }

        unsigned char get_depth(void)
        {
            return (unsigned char)m_depth;
        }

        unsigned char get_max_depth(void)
        {
            return (unsigned char)(m_max_depth >> 8);
        }

        void set_max_depth(unsigned long max_depth)
        {
            m_max_depth = (unsigned short)(max_depth << 8);
        }

        void decay_depth(void)
        {
            if (m_max_depth > 0)
            {
                m_max_depth--;
            }
        }

        e_mt_profiler_mode get_mode(void)
        {
            return m_mode;
        }

        void set_mode(e_mt_profiler_mode mode)
        {
            m_mode = mode;
        }

        s_mt_context ** get_stack_ptr(void)
        {
            return m_stack;
        }

    private:
        s_mt_context * m_stack[k_max_stack_depth];
        unsigned long m_thread_id;
        unsigned short m_depth;
        unsigned short m_max_depth; // 8.8 fixed point, decays every frame
        unsigned long m_hw_thread;
        e_mt_profiler_mode m_mode;
    };

    class c_context_stack_manager
    {
    public:
        void initialize(void);
        void set_hw_mode(unsigned long hw_mode);
        c_context_stack * get_free(void);
        c_context_stack * get_details(unsigned long & count);

        static c_context_stack_manager m_internal_instance;

    private:
        c_context_stack m_stacks[k_max_thread_stacks];
        c_synchronized_int32 m_used;
        unsigned long m_hw_mode;
    };

    s_mt_context * get_free_context(void);
    void context_stack_setup(c_context_stack_manager ** manager);
    c_context_stack_manager * get_context_stack_manager(void);
    c_context_stack * get_context_stack(void);
    unsigned char get_thread_index(unsigned long thread_id);
    long get_current_time_index(void);
    __int64 get_hw_counter(unsigned long hw_thread, e_mt_profiler_mode mode);
    long get_current_hw_counter_offset(unsigned long hw_thread, e_mt_profiler_mode mode);
    float get_user_hw(long hw_counter, float time);
    void set_vsync_point(void);
    void start_frame(void);
    void start_context(unsigned short);
    void end_context(unsigned short);
}

class c_mtp_profiler_context
{
public:
    c_mtp_profiler_context(unsigned short index) :
        m_index(index)
    {
        mt_profiler_internal::start_context(index);
    }

    ~c_mtp_profiler_context(void)
    {
        mt_profiler_internal::end_context(m_index);
    }

private:
    unsigned short m_index;
};

/* ---------- prototypes */

unsigned short profiler_get_index(char const *, char const *, e_mt_color);

/* ---------- globals */

/* ---------- public code */

#endif // __MT_PROFILER_CONTEXT_H__
