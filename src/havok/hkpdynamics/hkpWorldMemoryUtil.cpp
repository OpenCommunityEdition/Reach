/* ---------- headers */

#include "havok\hkpdynamics\hkpWorldMemoryUtil.h"

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpDefaultWorldMemoryWatchDog.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"

#define __FILE_HAVOK__ ".\\World\\Util\\hkpWorldMemoryUtil.cpp"

static hkMemoryAllocator::MemoryState const MEMORY_STATE_OK = static_cast<hkMemoryAllocator::MemoryState>(0);

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpWorldMemoryUtil::watchHeapMemory(hkpWorld * world)
{
    if (world->getMemoryWatchDog())
    {
        int requested = world->getMemoryWatchDog()->getAmountOfFreeHeapMemoryRequested();
        hkMemoryAllocator & heap = hkMemoryRouter::getInstance().heap();
        if (!heap.canAllocTotal(requested))
        {
            HK_MONITOR_TIMER("TtWatchDog:FreeMem");
            world->getMemoryWatchDog()->freeHeapMemoryTillRequestedAmountIsAvailable(world);
            HK_MONITOR_TIMER("Et");
        }
        if (hkGetOutOfMemoryState() != MEMORY_STATE_OK)
        {
            hkSetOutOfMemoryState(MEMORY_STATE_OK);
        }
    }
}

void hkpWorldMemoryUtil::checkMemoryForIntegration(hkpWorld * world)
{
    world->lock();
#line 48
    HK_ASSERT2(0xad907073, world->getMemoryWatchDog(), "Memory watchdog required.");

    unsigned int oldMinDesiredIslandSize = world->m_minDesiredIslandSize;
    hkpWorld::MemUsageInfo memInfo;
    world->getMemUsageForIntegration(memInfo);
    while (!hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize))
    {
        int numIterations = 0;
        const int MAX_ITERATIONS = 1000;
        while (memInfo.m_largestIsland->m_isSparse && numIterations < MAX_ITERATIONS)
        {
            hkpSimulationIsland * island = memInfo.m_largestIsland;
            int size = memInfo.m_maxRuntimeBlockSize;
            while (memInfo.m_largestIsland->m_isSparse && numIterations < MAX_ITERATIONS)
            {
                ++numIterations;
                hkpWorldOperationUtil::splitSimulationIsland(world, island);
                world->getMemUsageForIntegration(memInfo);
                if (memInfo.m_largestIsland != island || memInfo.m_maxRuntimeBlockSize != size)
                {
                    break;
                }
                {
                    char buffer[512];
                    hkErrStream message(buffer, sizeof(buffer));
                    message << "Your hkpWorld::m_minDesiredIslandSize is bigger than supported by the largest runtime block";
#line 74
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xf03465fd, buffer, __FILE_HAVOK__, __LINE__);
                }
                world->m_minDesiredIslandSize >>= 1;
            }
        }
        if (numIterations == MAX_ITERATIONS)
        {
            char buffer[512];
            hkErrStream message(buffer, sizeof(buffer));
            message << "hkpWorldMemoryUtil::checkMemoryForIntegration reached island split iteration count";
#line 81
            hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xaabbccdd, buffer, __FILE_HAVOK__, __LINE__);
        }
        if (!hkMemoryRouter::getInstance().solver().canAllocSingleBlock(memInfo.m_maxRuntimeBlockSize))
        {
            hkpSimulationIsland * largest = memInfo.m_largestIsland;
            world->getMemoryWatchDog()->reduceConstraintsInIsland(largest, 0);
            world->getMemUsageForIntegration(memInfo);
        }
    }
    world->m_minDesiredIslandSize = oldMinDesiredIslandSize;
    world->unlock();
}

void hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(hkpWorld * world)
{
    if (world->getMemoryWatchDog())
    {
        int attempts = 10;
        while (world->m_simulation->m_previousStepResult != HK_STEP_RESULT_SUCCESS && attempts-- > 0)
        {
            world->getMemoryWatchDog()->freeHeapMemoryTillRequestedAmountIsAvailable(world);
            hkSetOutOfMemoryState(MEMORY_STATE_OK);
            repeatCollideAndToiHandling(world);
        }
#line 130
        HK_ASSERT2(0xad907041, world->m_simulation->m_previousStepResult == HK_STEP_RESULT_SUCCESS, "Critical error: Failed to recover simluation after 10 attempts. Simulation will stall, and you must correct the problem by reducing the hkpWorld's memory.");
    }
}

void hkpWorldMemoryUtil::repeatCollideAndToiHandling(hkpWorld * world)
{
    if (world->m_simulation->m_previousStepResult == HK_STEP_RESULT_SUCCESS ||
        world->m_simulation->m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE)
    {
        world->m_simulation->collide();
    }
    if (world->m_simulation->m_previousStepResult == HK_STEP_RESULT_SUCCESS ||
        world->m_simulation->m_previousStepResult == HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE)
    {
        world->m_simulation->advanceTime();
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkpWorldMemoryUtil::watchHeapMemory(class hkpWorld *);
// public: static void hkpWorldMemoryUtil::checkMemoryForIntegration(class hkpWorld *);
// public: static void hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(class hkpWorld *);
// private: static void hkpWorldMemoryUtil::repeatCollideAndToiHandling(class hkpWorld *);

//public: static void hkpWorldMemoryUtil::watchHeapMemory(class hkpWorld *)
//{
//    mangled_ppc("?watchHeapMemory@hkpWorldMemoryUtil@@SAXPAVhkpWorld@@@Z");
//};

//public: static void hkpWorldMemoryUtil::checkMemoryForIntegration(class hkpWorld *)
//{
//    mangled_ppc("?checkMemoryForIntegration@hkpWorldMemoryUtil@@SAXPAVhkpWorld@@@Z");
//};

//public: static void hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(class hkpWorld *)
//{
//    mangled_ppc("?tryToRecoverFromMemoryErrors@hkpWorldMemoryUtil@@SAXPAVhkpWorld@@@Z");
//};

//private: static void hkpWorldMemoryUtil::repeatCollideAndToiHandling(class hkpWorld *)
//{
//    mangled_ppc("?repeatCollideAndToiHandling@hkpWorldMemoryUtil@@CAXPAVhkpWorld@@@Z");
//};

