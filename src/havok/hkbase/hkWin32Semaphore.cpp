/* ---------- headers */

#include "havok\hkbase\hkWin32Semaphore.h"

#include "havok\hkbase\hkError.h"
#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkSemaphore::hkSemaphore(int initialCount, int maxCount)
{
    m_semaphore = CreateSemaphore(NULL, initialCount, maxCount, NULL);
}

hkSemaphore::~hkSemaphore()
{
    CloseHandle(m_semaphore);
}

void hkSemaphore::acquire()
{
    DWORD dwWaitResult = WaitForSingleObject(m_semaphore, INFINITE);
    if (dwWaitResult != WAIT_OBJECT_0)
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0324354,
            "dwWaitResult == WAIT_OBJECT_0", ".\\Thread\\Semaphore\\Win32\\hkWin32Semaphore.cpp", 100))
        {
            __debugbreak();
        }
    }
}

void hkSemaphore::release(int count)
{
    ReleaseSemaphore(m_semaphore, count, NULL);
}

void hkSemaphore::acquire(hkSemaphore * semaphore)
{
    semaphore->acquire();
}

void hkSemaphore::release(hkSemaphore * semaphore, int count)
{
    semaphore->release(count);
}
