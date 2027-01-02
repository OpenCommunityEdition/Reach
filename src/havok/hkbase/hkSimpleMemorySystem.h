#pragma once
#ifndef __HKSIMPLEMEMORYSYSTEM_H__
#define __HKSIMPLEMEMORYSYSTEM_H__

/* ---------- headers */

#include "havok\hkbase\hkMemorySystem.h"
#include "havok\hkbase\hkSolverAllocator.h"
#include "havok\hkbase\hkError.h"

/* ---------- constants */

/* ---------- definitions */

class hkSimpleMemorySystem : public hkMemorySystem
{
public:
    hkSimpleMemorySystem();
    void setAllocator(hkMemoryAllocator * allocator);
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, Flags flags);
    virtual void mainQuit(Flags flags);
    virtual void threadInit(hkMemoryRouter & router, char const * name, Flags flags);
    virtual void threadQuit(hkMemoryRouter & router, Flags flags);
    virtual void printStatistics(hkOstream & stream);
    virtual hkResult walkMemory(MemoryWalkCallback callback, void * userData);

private:
    FrameInfo m_frameInfo;
    hkMemoryAllocator * m_allocator;
    hkMemoryRouter m_mainRouter;
    hkSolverAllocator m_solver;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void hkSimpleMemorySystem::setAllocator(hkMemoryAllocator * a)
{
    if (!(m_allocator == HK_NULL || a == HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x62b32838,
        "m_allocator==HK_NULL || a == HK_NULL",
        "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Memory/System/Simple/hkSimpleMemorySystem.h", 32))
    {
        __debugbreak();
    }
    m_allocator = a;
}

#endif // __HKSIMPLEMEMORYSYSTEM_H__

