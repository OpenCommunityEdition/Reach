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

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_MANIPULATION_WINDOWS_H__

