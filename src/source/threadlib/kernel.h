#pragma once
#ifndef __KERNEL_H__
#define __KERNEL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_scheduler_fifo;

class c_kernel
{
public:
    c_kernel(void);

    unsigned long do_work(unsigned long worker_index);
    bool should_exit(void);
    void signal_exit(void);
    void reset(void);

    void set_scheduler(c_scheduler_fifo * scheduler)
    {
        m_scheduler = scheduler;
    }

private:
    unsigned long m_flags;
    c_scheduler_fifo * m_scheduler;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __KERNEL_H__

