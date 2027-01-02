#pragma once
#ifndef __HKMEMORYSYSTEM_H__
#define __HKMEMORYSYSTEM_H__

/* ---------- headers */

#include "havok\hkbase\hkArrayUtil.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkOStream.h"

/* ---------- constants */

/* ---------- definitions */

class hkThreadMemory;
class hkDebugMemorySnapshot;
enum hkResult;

class hkMemorySystem
{
public:
    struct FrameInfo
    {
        FrameInfo();
        int m_stackSize;
        int m_solverBufferSize;
    };

    struct MemoryStatistics;
    enum FlagBits
    {
        FLAG_PERSISTENT = 1,
        FLAG_TEMPORARY = 2
    };
    typedef hkFlags<FlagBits, int> Flags;
    typedef void (*MemoryWalkCallback)(void *, unsigned int, hkBool, int, void *);

    static void replaceInstance(hkMemorySystem * instance);
    static hkMemorySystem & getInstance();
    static hkMemorySystem * getInstancePtr();

    static void * operator new(unsigned int size, void * p);
    static void operator delete(void * p);
    virtual ~hkMemorySystem();
    virtual hkMemoryRouter * mainInit(FrameInfo const & info, Flags flags) = 0;
    virtual void mainQuit(Flags flags) = 0;
    virtual void threadInit(hkMemoryRouter & router, char const * name, Flags flags) = 0;
    virtual void threadQuit(hkMemoryRouter & router, Flags flags) = 0;
    virtual void printStatistics(hkOstream & stream) = 0;
    virtual hkResult walkMemory(MemoryWalkCallback callback, void * userData) = 0;
    virtual void advanceFrame();
    virtual void const * debugFindBaseAddress(void const * p, int size);
    virtual hkResult getMemorySnapshot(hkDebugMemorySnapshot & snapshot);
    virtual void debugLockBaseAddress(void const * p);
    virtual void debugUnlockBaseAddress(void const * p);
    virtual void debugTagAddress(void const * p, void const * tag);
    virtual void getMemoryStatistics(MemoryStatistics & stats);

protected:
    struct _PrintStatisticsInput
    {
        hkMemoryAllocator * m_heap;
        hkArray<hkThreadMemory *, hkContainerDebugAllocator> m_threads;
        hkArray<hkStackMemory *, hkContainerDebugAllocator> m_stacks;
        int m_stackSize;
        unsigned int m_softLimit;
    };

    void _printStatistics(hkOstream & stream, _PrintStatisticsInput const & input);
    static hkMemorySystem * s_instance;
};

struct hkMemorySystem::MemoryStatistics
{
    unsigned int m_allocated;
    unsigned int m_inUse;
    unsigned int m_available;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMEMORYSYSTEM_H__

