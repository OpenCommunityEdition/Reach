#pragma once
#ifndef __HKWIN32THREAD_H__
#define __HKWIN32THREAD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkResult.h"

struct hkThreadNameInfo
{
    unsigned long type;
    char const * name;
    unsigned long threadId;
    unsigned long flags;
};

class hkThread
{
public:
    static unsigned __int64 getMyThreadId();

    enum Status
    {
        TERMINATED,
        RUNNING,
        NOT_STARTED
    };

    hkThread();
    ~hkThread();
    void stopThread();
    hkResult startThread(void * (*entry)(void *), void * argument, char const * name, int stackSize);
    Status getStatus();
    unsigned __int64 getChildThreadId();
    void * getHandle();

private:
    void * m_handle;
    unsigned __int64 m_threadId;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKWIN32THREAD_H__

