/* ---------- headers */

#include "havok\hkbase\hkWin32Thread.h"

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkThread::hkThread()
    : m_handle(0)
{
}

hkThread::~hkThread()
{
    stopThread();
}

void hkThread::stopThread()
{
    if (m_handle)
    {
        CloseHandle(m_handle);
        m_handle = 0;
    }
}

hkResult hkThread::startThread(void * (*entry)(void *), void * argument, char const * name, int stackSize)
{
    DWORD threadId;
    m_handle = CreateThread(0, stackSize, reinterpret_cast<LPTHREAD_START_ROUTINE>(entry), argument, 0, &threadId);
    if (!m_handle)
    {
        return HK_FAILURE;
    }
    else
    {
        m_threadId = threadId;

        // Visual Studio consumes the thread-name exception when a debugger is attached.
        hkThreadNameInfo threadName;
        threadName.type = 0x1000;
        threadName.name = name;
        threadName.threadId = threadId;
        threadName.flags = 0;
        __try
        {
            RaiseException(0x406D1388, 0, sizeof(threadName) / sizeof(ULONG_PTR), reinterpret_cast<ULONG_PTR *>(&threadName));
        }
        __except (GetExceptionCode() == 0x406D1388 ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_EXECUTE_HANDLER)
        {
        }
        return HK_SUCCESS;
    }
}

hkThread::Status hkThread::getStatus()
{
    if (!m_handle)
        return NOT_STARTED;
    DWORD exitCode;
    GetExitCodeThread(m_handle, &exitCode);
    if (exitCode == STILL_ACTIVE)
        return RUNNING;
    return TERMINATED;
}

unsigned __int64 hkThread::getMyThreadId()
{
    return GetCurrentThreadId();
}

unsigned __int64 hkThread::getChildThreadId()
{
    return m_threadId;
}

void * hkThread::getHandle()
{
    return m_handle;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkThread::hkThread(void);
// public: hkThread::~hkThread(void);
// public: void hkThread::stopThread(void);
// public: enum hkResult hkThread::startThread(void * (*)(void *), void *, char const *, int);
// public: enum hkThread::Status hkThread::getStatus(void);
// public: static unsigned __int64 hkThread::getMyThreadId(void);
// public: unsigned __int64 hkThread::getChildThreadId(void);
// public: void * hkThread::getHandle(void);

//public: hkThread::hkThread(void)
//{
//    mangled_ppc("??0hkThread@@QAA@XZ");
//};

//public: hkThread::~hkThread(void)
//{
//    mangled_ppc("??1hkThread@@QAA@XZ");
//};

//public: void hkThread::stopThread(void)
//{
//    mangled_ppc("?stopThread@hkThread@@QAAXXZ");
//};

//public: enum hkResult hkThread::startThread(void * (*)(void *), void *, char const *, int)
//{
//    mangled_ppc("?startThread@hkThread@@QAA?AW4hkResult@@P6APAXPAX@Z0PBDH@Z");
//};

//public: enum hkThread::Status hkThread::getStatus(void)
//{
//    mangled_ppc("?getStatus@hkThread@@QAA?AW4Status@1@XZ");
//};

//public: static unsigned __int64 hkThread::getMyThreadId(void)
//{
//    mangled_ppc("?getMyThreadId@hkThread@@SA_KXZ");
//};

//public: unsigned __int64 hkThread::getChildThreadId(void)
//{
//    mangled_ppc("?getChildThreadId@hkThread@@QAA_KXZ");
//};

//public: void * hkThread::getHandle(void)
//{
//    mangled_ppc("?getHandle@hkThread@@QAAPAXXZ");
//};

