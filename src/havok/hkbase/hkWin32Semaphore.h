#pragma once
#ifndef __HKWIN32SEMAPHORE_H__
#define __HKWIN32SEMAPHORE_H__

/* ---------- headers */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkSemaphore
{
public:
    static void * operator new(unsigned int n, void * memory)
    {
        if (n != sizeof(hkSemaphore) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkSemaphore)",
            "d:\\build\\20090926_024535\\Source\\Common/Base/Thread/Semaphore/hkSemaphore.h", 39))
        {
            __debugbreak();
        }
        return memory;
    }

    static void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkSemaphore) && hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkSemaphore)",
            "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Thread/Semaphore/hkSemaphore.h", 39))
        {
            __debugbreak();
        }
        void * memory = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return memory;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSemaphore));
        }
    }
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

