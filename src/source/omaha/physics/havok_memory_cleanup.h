#pragma once
#ifndef __HAVOK_MEMORY_CLEANUP_H__
#define __HAVOK_MEMORY_CLEANUP_H__

/* ---------- headers */

#include "omaha\physics\havok_base.h"

/* ---------- constants */

enum e_havok_reclaim_memory_level
{
    _havok_reclaim_memory_level_garbage = 0,
    _havok_reclaim_memory_level_crates = 1,
    _havok_reclaim_memory_level_items = 2,
    _havok_reclaim_memory_level_creatures = 3,
    _havok_reclaim_memory_level_multiplayer_objects = 4,
    _havok_reclaim_memory_level_units = 5,
    _havok_reclaim_memory_level_critical = 6,
    k_havok_reclaim_memory_level_count = 7,
};

/* ---------- definitions */

class hkpWorld;
class hkpSimulationIsland;
class hkpRigidBody;

class hkWorldMemoryAvailableWatchDog : public hkReferencedObject
{
public:
    static void operator delete(void * p)
    {
        hkReferencedObject * b = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
    }

    hkWorldMemoryAvailableWatchDog() {}

    virtual int getAmountOfFreeHeapMemoryRequested() = 0;
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world) = 0;
    virtual void reduceConstraintsInIsland(hkpSimulationIsland * island, int constraintMemUsage) = 0;
};

class c_memory_watch_dog : public hkWorldMemoryAvailableWatchDog
{
public:
    virtual int getAmountOfFreeHeapMemoryRequested();
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld * world);
    virtual void reduceConstraintsInIsland(hkpSimulationIsland * island, int constraintMemUsage);
};

/* ---------- prototypes */

extern hkWorldMemoryAvailableWatchDog * havok_memory_cleanup_get_watchdog(void);
extern void havok_cull_object(long object_index);
extern bool havok_cull_objects(
    e_havok_reclaim_memory_level havok_reclaim_memory_level,
    bool active_islands,
    bool allow_inactive_objects,
    long ignore_object_index);
extern long havok_cull_objects_filter_rigid_body(
    e_havok_reclaim_memory_level havok_reclaim_memory_level,
    hkpRigidBody const * rigid_body,
    bool allow_players,
    bool allow_inactive_objects,
    bool island_only_contains_players,
    long ignore_object_index);
extern bool havok_all_entities_in_island_contain_players(hkpSimulationIsland const * island);

/* ---------- globals */

/* ---------- public code */

#endif // __HAVOK_MEMORY_CLEANUP_H__

