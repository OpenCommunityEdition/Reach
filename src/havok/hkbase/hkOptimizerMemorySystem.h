#pragma once
#ifndef __HKOPTIMIZERMEMORYSYSTEM_H__
#define __HKOPTIMIZERMEMORYSYSTEM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemorySystem.h"
#include "havok/hkbase/hkSolverAllocator.h"
#include "havok/hkbase/hkTempDetectAllocator.h"

class hkOptimizerMemorySystem : public hkMemorySystem
{
public:
    hkOptimizerMemorySystem();
    void init(hkMemoryAllocator * allocator, void (*output)(char const *, void *), void * userData);
    virtual void advanceFrame();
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
    hkTempDetectAllocator m_temp;
    void (*m_output)(char const *, void *);
    void * m_userData;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKOPTIMIZERMEMORYSYSTEM_H__

