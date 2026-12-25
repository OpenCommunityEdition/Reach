#pragma once
#ifndef __THREAD_MANIPULATION_WINDOWS_H__
#define __THREAD_MANIPULATION_WINDOWS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_thread_priority
{
    _thread_priority_normal = 3,
};

struct s_thread_handle
{
    void * handle;
};

struct s_thread_id
{
    unsigned long id;
};

/* ---------- prototypes */

extern s_thread_id thread_get_current_id(void);
extern void thread_set_current_thread_name(char const * name);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_MANIPULATION_WINDOWS_H__

