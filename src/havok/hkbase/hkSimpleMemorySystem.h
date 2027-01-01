#pragma once
#ifndef __HKSIMPLEMEMORYSYSTEM_H__
#define __HKSIMPLEMEMORYSYSTEM_H__

/* ---------- headers */

#include "havok\hkbase\hkMemorySystem.h"
#include "havok\hkbase\hkSolverAllocator.h"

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

#endif // __HKSIMPLEMEMORYSYSTEM_H__

