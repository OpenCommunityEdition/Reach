#pragma once
#ifndef __HKWIN32SEMAPHORE_H__
#define __HKWIN32SEMAPHORE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkSemaphore
{
public:
    hkSemaphore(int initialCount, int maxCount);
    ~hkSemaphore();

    void acquire();
    void release(int count);
    static void acquire(hkSemaphore * semaphore);
    static void release(hkSemaphore * semaphore, int count);

private:
    void * m_semaphore;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKWIN32SEMAPHORE_H__

