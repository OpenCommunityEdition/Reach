#pragma once
#ifndef __HKPDEFAULTWORLDMEMORYWATCHDOG_H__
#define __HKPDEFAULTWORLDMEMORYWATCHDOG_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpSimulationIsland;
class hkpWorld;

class hkWorldMemoryAvailableWatchDog : public hkReferencedObject
{
public:
    hkWorldMemoryAvailableWatchDog();
    explicit hkWorldMemoryAvailableWatchDog(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag)
    {
    }

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object);
    virtual ~hkWorldMemoryAvailableWatchDog();
    virtual int getAmountOfFreeHeapMemoryRequested() = 0;
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world) = 0;
    virtual void reduceConstraintsInIsland(hkpSimulationIsland * island, int minimum) = 0;
};

class hkpDefaultWorldMemoryWatchDog : public hkWorldMemoryAvailableWatchDog
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpDefaultWorldMemoryWatchDog(int requested);
    explicit hkpDefaultWorldMemoryWatchDog(hkFinishLoadedObjectFlag flag)
        : hkWorldMemoryAvailableWatchDog(flag)
    {
    }

    virtual int getAmountOfFreeHeapMemoryRequested();
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world);
    virtual void reduceConstraintsInIsland(hkpSimulationIsland * island, int minimum);

    int m_freeHeapMemoryRequested;

protected:
    static void removeObjectsFromIsland(hkpSimulationIsland * island, int level, int requested, int & nextLevel);
};

/* ---------- prototypes */

bool hkHasMemoryAvailable(int memoryClass, int size);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDEFAULTWORLDMEMORYWATCHDOG_H__

