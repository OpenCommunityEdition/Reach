#pragma once
#ifndef __ASYNC_H__
#define __ASYNC_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_async_task_id
{
    unsigned long m_id;
};

class c_async_completion_flag
{
public:
    c_async_completion_flag(void);
    c_async_completion_flag(long value);
    ~c_async_completion_flag(void);

    c_async_completion_flag & operator=(c_async_completion_flag const & other);
    operator long(void) const;

private:
    long m_data[2];
};

/* ---------- prototypes */

extern bool async_task_id_is_valid(s_async_task_id task_id);

/* ---------- globals */

extern s_async_task_id const k_invalid_async_task_id;

/* ---------- public code */

#endif // __ASYNC_H__

