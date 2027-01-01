/* ---------- headers */

#include "havok\hkpdynamics\hkpDefaultWorldMemoryWatchDog.h"

#include "havok/hkbase/hkMath.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpWorld.h"

#define __FILE_HAVOK__ ".\\World\\Memory\\Default\\hkpDefaultWorldMemoryWatchDog.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpDefaultWorldMemoryWatchDog::hkpDefaultWorldMemoryWatchDog(int requested)
{
    m_freeHeapMemoryRequested = requested;
}

int hkpDefaultWorldMemoryWatchDog::getAmountOfFreeHeapMemoryRequested()
{
    return m_freeHeapMemoryRequested;
}

void hkpDefaultWorldMemoryWatchDog::freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world)
{
#line 38
    HK_ASSERT(0xf0546523, !world->areCriticalOperationsLocked());

    int memoryRequested = m_freeHeapMemoryRequested;
    int nextRemoveLevel = 0;
    for (int level = 127; level > 0; level = nextRemoveLevel)
    {
        nextRemoveLevel = 0;
        hkArray<hkpSimulationIsland *> const & active = world->getActiveSimulationIslands();
        hkArray<hkpSimulationIsland *> const & inactive = world->getInactiveSimulationIslands();
        for (int i = active.getSize() - 1; i >= -inactive.getSize(); --i)
        {
            if (i >= active.getSize())
            {
                i = active.getSize() - 1;
                if (i < -inactive.getSize())
                {
#line 65
                    HK_ASSERT2(0xf032de45, 0, "No islands left to remove objects from");
                    return;
                }
            }
            hkpSimulationIsland * island = i >= 0 ? active[i] : inactive[-i - 1];
            removeObjectsFromIsland(island, level, memoryRequested, nextRemoveLevel);
            if (hkHasMemoryAvailable(30, memoryRequested))
            {
                return;
            }
        }
    }
}

void hkpDefaultWorldMemoryWatchDog::reduceConstraintsInIsland(hkpSimulationIsland * island, int minimum)
{
    island->getWorld()->removeEntity(island->m_entities[0]);
}

void hkpDefaultWorldMemoryWatchDog::removeObjectsFromIsland(hkpSimulationIsland * island, int level, int requested, int & nextLevel)
{
    for (int i = island->m_entities.getSize() - 1; i >= 0; --i)
    {
        hkpEntity * entity = island->m_entities[i];
        if (entity->m_autoRemoveLevel >= level)
        {
            island->m_world->removeEntity(entity);
            if (!hkHasMemoryAvailable(0, requested))
            {
                return;
            }
        }
        else
        {
            nextLevel = hkMath::max2(nextLevel, static_cast<int>(entity->m_autoRemoveLevel));
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpDefaultWorldMemoryWatchDog::hkpDefaultWorldMemoryWatchDog(int);
// public: virtual int hkpDefaultWorldMemoryWatchDog::getAmountOfFreeHeapMemoryRequested(void);
// public: virtual void hkpDefaultWorldMemoryWatchDog::freeHeapMemoryTillRequestedAmountIsAvailable(class hkpWorld *);
// public: virtual void hkpDefaultWorldMemoryWatchDog::reduceConstraintsInIsland(class hkpSimulationIsland *, int);
// protected: static void hkpDefaultWorldMemoryWatchDog::removeObjectsFromIsland(class hkpSimulationIsland *, int, int, int &);

//public: hkpDefaultWorldMemoryWatchDog::hkpDefaultWorldMemoryWatchDog(int)
//{
//    mangled_ppc("??0hkpDefaultWorldMemoryWatchDog@@QAA@H@Z");
//};

//public: virtual int hkpDefaultWorldMemoryWatchDog::getAmountOfFreeHeapMemoryRequested(void)
//{
//    mangled_ppc("?getAmountOfFreeHeapMemoryRequested@hkpDefaultWorldMemoryWatchDog@@UAAHXZ");
//};

//public: virtual void hkpDefaultWorldMemoryWatchDog::freeHeapMemoryTillRequestedAmountIsAvailable(class hkpWorld *)
//{
//    mangled_ppc("?freeHeapMemoryTillRequestedAmountIsAvailable@hkpDefaultWorldMemoryWatchDog@@UAAXPAVhkpWorld@@@Z");
//};

//public: virtual void hkpDefaultWorldMemoryWatchDog::reduceConstraintsInIsland(class hkpSimulationIsland *, int)
//{
//    mangled_ppc("?reduceConstraintsInIsland@hkpDefaultWorldMemoryWatchDog@@UAAXPAVhkpSimulationIsland@@H@Z");
//};

//protected: static void hkpDefaultWorldMemoryWatchDog::removeObjectsFromIsland(class hkpSimulationIsland *, int, int, int &)
//{
//    mangled_ppc("?removeObjectsFromIsland@hkpDefaultWorldMemoryWatchDog@@KAXPAVhkpSimulationIsland@@HHAAH@Z");
//};

