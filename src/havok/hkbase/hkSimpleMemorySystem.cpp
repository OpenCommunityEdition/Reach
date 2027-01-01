/* ---------- headers */

#include "havok\hkbase\hkSimpleMemorySystem.h"

#include "havok\hkbase\hkMemUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Memory\\System\\Simple\\hkSimpleMemorySystem.cpp"

hkSimpleMemorySystem::hkSimpleMemorySystem()
{
}

hkMemoryRouter * hkSimpleMemorySystem::mainInit(FrameInfo const & info, Flags flags)
{
    m_frameInfo = info;
    if (flags.get(FLAG_PERSISTENT))
        threadInit(m_mainRouter, "main", flags);
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_frameInfo.m_solverBufferSize;
        if (size)
        {
            void * buffer = m_allocator->blockAlloc(size);
            m_solver.setBuffer(buffer, size);
        }
    }
    return &m_mainRouter;
}

void hkSimpleMemorySystem::mainQuit(Flags flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = m_solver.getBufferSize();
        if (size)
        {
            m_allocator->blockFree(m_solver.m_buffer, size);
            m_solver.setBuffer(0, 0);
        }
    }
    if (flags.get(FLAG_PERSISTENT))
    {
        threadQuit(m_mainRouter, flags);
        setAllocator(0);
    }
}

void hkSimpleMemorySystem::threadInit(hkMemoryRouter & router, char const *, Flags flags)
{
    if (flags.get(FLAG_PERSISTENT))
    {
        router.setTemp(0);
        router.setHeap(m_allocator);
        router.setDebug(m_allocator);
        router.setGlobal(m_allocator);
        router.setSolver(0);
    }
    if (flags.get(FLAG_TEMPORARY))
    {
#line 63
        HK_ASSERT(0x52555219, &router.heap());
        int size = m_frameInfo.m_stackSize;
        void * buffer = m_allocator->blockAlloc(size);
        router.stack().initMemory(buffer, size);
        router.setUserData(reinterpret_cast<void *>(size));
        router.setTemp(m_allocator);
        router.setSolver(&m_solver);
    }
}

void hkSimpleMemorySystem::threadQuit(hkMemoryRouter & router, Flags flags)
{
    if (flags.get(FLAG_TEMPORARY))
    {
        int size = reinterpret_cast<int>(router.getUserData());
        if (size)
        {
#line 79
            HK_ASSERT(0x7cbc9d47, router.stack().getStackStart() == router.stack().getStackNext());
            m_allocator->blockFree(const_cast<void *>(router.stack().getStackStart()), size);
            router.stack().initMemory(0, 0);
            router.setUserData(0);
        }
        router.setTemp(0);
        router.setSolver(0);
    }
    if (flags.get(FLAG_PERSISTENT))
        hkMemUtil::memSet(&router, 0, sizeof(router));
}

void hkSimpleMemorySystem::printStatistics(hkOstream & stream)
{
    hkMemoryAllocator::MemoryStatistics stats;
    m_allocator->getMemoryStatistics(stats);
    stream.printf("%i in use, %i available, %i peak", stats.m_inUse, stats.m_available, stats.m_peakInUse);
}

hkResult hkSimpleMemorySystem::walkMemory(MemoryWalkCallback, void *)
{
    // This allocator has no block enumeration support.
    return static_cast<hkResult>(1);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkSimpleMemorySystem::`RTTI Complete Object Locator'; // "??_R4hkSimpleMemorySystem@@6B@"
// hkSimpleMemorySystem::`RTTI Class Hierarchy Descriptor'; // "??_R3hkSimpleMemorySystem@@8"
// hkSimpleMemorySystem::`RTTI Base Class Array'; // "??_R2hkSimpleMemorySystem@@8"
// hkSimpleMemorySystem::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkSimpleMemorySystem@@8"
// class hkSimpleMemorySystem::`RTTI Type Descriptor'; // "??_R0?AVhkSimpleMemorySystem@@@8"

// public: hkSimpleMemorySystem::hkSimpleMemorySystem(void);
// public: virtual class hkMemoryRouter * hkSimpleMemorySystem::mainInit(struct hkMemorySystem::FrameInfo const &, class hkFlags<enum hkMemorySystem::FlagBits, int>);
// public: virtual void hkSimpleMemorySystem::mainQuit(class hkFlags<enum hkMemorySystem::FlagBits, int>);
// public: virtual void hkSimpleMemorySystem::threadInit(class hkMemoryRouter &, char const *, class hkFlags<enum hkMemorySystem::FlagBits, int>);
// public: virtual void hkSimpleMemorySystem::threadQuit(class hkMemoryRouter &, class hkFlags<enum hkMemorySystem::FlagBits, int>);
// public: virtual void hkSimpleMemorySystem::printStatistics(class hkOstream &);
// public: virtual enum hkResult hkSimpleMemorySystem::walkMemory(void (*)(void *, unsigned int, class hkBool, int, void *), void *);
// merged_83EE9F80;
// public: virtual hkSimpleMemorySystem::~hkSimpleMemorySystem(void);

//public: hkSimpleMemorySystem::hkSimpleMemorySystem(void)
//{
//    mangled_ppc("??0hkSimpleMemorySystem@@QAA@XZ");
//};

//public: virtual class hkMemoryRouter * hkSimpleMemorySystem::mainInit(struct hkMemorySystem::FrameInfo const &, class hkFlags<enum hkMemorySystem::FlagBits, int>)
//{
//    mangled_ppc("?mainInit@hkSimpleMemorySystem@@UAAPAVhkMemoryRouter@@ABUFrameInfo@hkMemorySystem@@V?$hkFlags@W4FlagBits@hkMemorySystem@@H@@@Z");
//};

//public: virtual void hkSimpleMemorySystem::mainQuit(class hkFlags<enum hkMemorySystem::FlagBits, int>)
//{
//    mangled_ppc("?mainQuit@hkSimpleMemorySystem@@UAAXV?$hkFlags@W4FlagBits@hkMemorySystem@@H@@@Z");
//};

//public: virtual void hkSimpleMemorySystem::threadInit(class hkMemoryRouter &, char const *, class hkFlags<enum hkMemorySystem::FlagBits, int>)
//{
//    mangled_ppc("?threadInit@hkSimpleMemorySystem@@UAAXAAVhkMemoryRouter@@PBDV?$hkFlags@W4FlagBits@hkMemorySystem@@H@@@Z");
//};

//public: virtual void hkSimpleMemorySystem::threadQuit(class hkMemoryRouter &, class hkFlags<enum hkMemorySystem::FlagBits, int>)
//{
//    mangled_ppc("?threadQuit@hkSimpleMemorySystem@@UAAXAAVhkMemoryRouter@@V?$hkFlags@W4FlagBits@hkMemorySystem@@H@@@Z");
//};

//public: virtual void hkSimpleMemorySystem::printStatistics(class hkOstream &)
//{
//    mangled_ppc("?printStatistics@hkSimpleMemorySystem@@UAAXAAVhkOstream@@@Z");
//};

//public: virtual enum hkResult hkSimpleMemorySystem::walkMemory(void (*)(void *, unsigned int, class hkBool, int, void *), void *)
//{
//    mangled_ppc("?walkMemory@hkSimpleMemorySystem@@UAA?AW4hkResult@@P6AXPAXIVhkBool@@H0@Z0@Z");
//};

//merged_83EE9F80
//{
//    mangled_ppc("merged_83EE9F80");
//};

//public: virtual hkSimpleMemorySystem::~hkSimpleMemorySystem(void)
//{
//    mangled_ppc("??1hkSimpleMemorySystem@@UAA@XZ");
//};

