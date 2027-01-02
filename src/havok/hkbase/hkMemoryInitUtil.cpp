/* ---------- headers */

#include "havok\hkbase\hkMemoryInitUtil.h"

#include "havok\hkbase\hkMallocAllocator.h"
#include "havok\hkbase\hkMemorySystem.h"
#include "havok\hkbase\hkFreeListMemorySystem.h"
#include "havok\hkbase\hkCheckingMemorySystem.h"
#include "havok\hkbase\hkSimpleMemorySystem.h"
#include "havok\hkbase\hkOptimizerMemorySystem.h"
#include "havok\hkbase\hkMemoryTracker.h"
#include "havok\hkbase\hkDefaultMemoryTracker.h"
#include "havok\hkbase\hkStackTracer.h"
#include "havok\hkbase\hkError.h"

#include <stdio.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

template<typename T>
T & hkSingleton<T>::getInstance()
{
    return *s_instance;
}

static void outputDebugString(char const * s, void * context);

/* ---------- globals */

hkMallocAllocator s_defaultSystemAllocator(256);
hkMemoryAllocator * hkMemoryInitUtil::defaultSystemAllocator = &s_defaultSystemAllocator;

static hkMemorySystem * s_system = HK_NULL;
static char s_systemBuffer[sizeof(hkFreeListMemorySystem)];
static char s_trackerBuffer[sizeof(hkDefaultMemoryTracker)];

/* ---------- public code */

static void outputDebugString(char const * s, void * context)
{
    printf("%s", s);
}

hkMemoryRouter * hkMemoryInitUtil::initFreeList(hkMemoryAllocator * systemAllocator)
{
    if (!(s_system == HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x3242a432, "s_system == HK_NULL", ".\\Memory\\System\\Util\\hkMemoryInitUtil.cpp", 64))
    {
        __debugbreak();
    }
    hkFreeListMemorySystem * mem = new (s_systemBuffer) hkFreeListMemorySystem();
    s_system = mem;
    mem->setAllocator(systemAllocator);
    hkMemorySystem::replaceInstance(mem);
    return mem->mainInit(hkMemorySystem::FrameInfo(), hkMemorySystem::FLAG_PERSISTENT | hkMemorySystem::FLAG_TEMPORARY);
}

hkMemoryRouter * hkMemoryInitUtil::initChecking(hkMemoryAllocator * systemAllocator)
{
    if (!(s_system == HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x3242a432, "s_system == HK_NULL", ".\\Memory\\System\\Util\\hkMemoryInitUtil.cpp", 77))
    {
        __debugbreak();
    }
    hkCheckingMemorySystem * mem = new (s_systemBuffer) hkCheckingMemorySystem();
    s_system = mem;
    mem->init(systemAllocator, outputDebugString, HK_NULL);
    hkMemorySystem::replaceInstance(mem);
    return mem->mainInit(hkMemorySystem::FrameInfo(), hkMemorySystem::FLAG_PERSISTENT | hkMemorySystem::FLAG_TEMPORARY);
}

hkMemoryRouter * hkMemoryInitUtil::initSimple(hkMemoryAllocator * systemAllocator)
{
    if (!(s_system == HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x3242a432, "s_system == HK_NULL", ".\\Memory\\System\\Util\\hkMemoryInitUtil.cpp", 90))
    {
        __debugbreak();
    }
    hkSimpleMemorySystem * mem = new (s_systemBuffer) hkSimpleMemorySystem();
    s_system = mem;
    mem->setAllocator(systemAllocator);
    hkMemorySystem::replaceInstance(mem);
    return mem->mainInit(hkMemorySystem::FrameInfo(), hkMemorySystem::FLAG_PERSISTENT | hkMemorySystem::FLAG_TEMPORARY);
}

hkMemoryRouter * hkMemoryInitUtil::initOptimizer(hkMemoryAllocator * systemAllocator)
{
    if (!(s_system == HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x3242a432, "s_system == HK_NULL", ".\\Memory\\System\\Util\\hkMemoryInitUtil.cpp", 104))
    {
        __debugbreak();
    }
    hkOptimizerMemorySystem * mem = new (s_systemBuffer) hkOptimizerMemorySystem();
    s_system = mem;
    mem->init(systemAllocator, outputDebugString, HK_NULL);
    hkMemorySystem::replaceInstance(mem);
    return mem->mainInit(hkMemorySystem::FrameInfo(), hkMemorySystem::FLAG_PERSISTENT | hkMemorySystem::FLAG_TEMPORARY);
}

void hkMemoryInitUtil::quit()
{
    if (!(s_system != HK_NULL) && hkSingleton<hkError>::getInstance().message(
        hkError::MESSAGE_ASSERT, 0x23432aa3, "s_system != HK_NULL", ".\\Memory\\System\\Util\\hkMemoryInitUtil.cpp", 116))
    {
        __debugbreak();
    }
    if (s_system != HK_NULL)
    {
        s_system->mainQuit(hkMemorySystem::FLAG_PERSISTENT | hkMemorySystem::FLAG_TEMPORARY);
        s_system->~hkMemorySystem();
        s_system = HK_NULL;
        hkMemorySystem::replaceInstance(HK_NULL);
    }
}

void hkMemoryInitUtil::refreshDebugSymbols()
{
    if (&hkSingleton<hkStackTracer>::getInstance() != HK_NULL)
    {
        hkSingleton<hkStackTracer>::getInstance().refreshSymbols();
    }
}

void hkMemoryInitUtil::initMemoryTracker()
{
    static hkMallocAllocator mallocAllocator(16);
    hkDefaultMemoryTrackerAllocator::s_allocator = &mallocAllocator;
    hkMemoryTracker * tracker = new (s_trackerBuffer) hkDefaultMemoryTracker(&mallocAllocator);
    hkMemoryTracker::setInstance(tracker);
}

void hkMemoryInitUtil::quitMemoryTracker()
{
    hkMemoryTracker * tracker = &hkMemoryTracker::getInstance();
    if (tracker != HK_NULL)
    {
        tracker->~hkMemoryTracker();
        hkMemoryTracker::setInstance(HK_NULL);
    }
}
