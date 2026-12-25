#pragma once
#ifndef __BUSY_WAIT_H__
#define __BUSY_WAIT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_busy_wait_definition
{
    char const * name;
};

struct s_busy_wait
{
    unsigned long index;
};

class c_busy_wait_timer
{
public:
    c_busy_wait_timer(struct s_busy_wait busy_wait);
    ~c_busy_wait_timer(void);

private:
    __int64 m_start_time;
    struct s_busy_wait m_busy_wait;
};

/* ---------- prototypes */

struct s_busy_wait busy_wait_declare(long lock_level, struct s_busy_wait_definition const * definition);

/* ---------- globals */

/* ---------- public code */

#endif // __BUSY_WAIT_H__

