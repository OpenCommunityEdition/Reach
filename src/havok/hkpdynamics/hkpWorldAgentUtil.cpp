/* ---------- headers */

#include "havok\hkpdynamics\hkpWorldAgentUtil.h"

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpSimulation.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpContactMgrFactory.h"
#include "havok/hkpcollide/hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
void hkAlgorithm::swap(T & a, T & b)
{
    T temp = a;
    a = b;
    b = temp;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\World\\Util\\hkpWorldAgentUtil.cpp"

hkpSimulationIsland * getAnyNonFixedIsland(hkpSimulationIsland * islandA, hkpSimulationIsland * islandB)
{
    if (!islandA->isFixed())
    {
        return islandA;
    }
    if (!islandB->isFixed())
    {
        return islandB;
    }
#line 45
    HK_ASSERT2(0x48af8302, islandA == islandB, "Internal error: two different fixed islands.");
    return islandA;
}

hkpAgentNnEntry * hkpWorldAgentUtil::addAgent(hkpLinkedCollidable * collA, hkpLinkedCollidable * collB, hkpProcessCollisionInput const & input)
{
#line 54
    HK_ASSERT2(0xad000710, !hkAgentNnMachine_FindAgent(collA, collB), "An agent already exists between the two collidables specified.");
    hkpEntity * entityA = static_cast<hkpEntity *>(collA->getOwner());
    hkpEntity * entityB = static_cast<hkpEntity *>(collB->getOwner());
    hkpWorldOperationUtil::mergeIslandsIfNeeded(entityA, entityB);
    hkpSimulationIsland * curIsland = getAnyNonFixedIsland(entityA->getSimulationIsland(), entityB->getSimulationIsland());
    hkMultiThreadCheck::accessCheckWithParent(curIsland->m_world ? &curIsland->m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, curIsland->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);

    hkpCdBody bodiesA[4], bodiesBTemp[4];
    hkMotionState motionsA[4], motionsB[4];
    hkPadSpu<hkUint8> callCmd(0);
    hkpCdBody const * bodyA = collA;
    hkpCdBody const * bodyBPtr = collB;
    if (collA->m_shape->getType() == HK_SHAPE_TRANSFORM)
    {
        bodyA = hkAgentMachine_processTransformedShapes(collA, bodiesA, motionsA, 4, callCmd);
    }
    if (collB->m_shape->getType() == HK_SHAPE_TRANSFORM)
    {
        bodyBPtr = hkAgentMachine_processTransformedShapes(collB, bodiesBTemp, motionsB, 4, callCmd);
    }

    int agentType, flipped;
    hkAgentNnMachine_GetAgentType(*bodyA, *bodyBPtr, input, agentType, flipped);
    if (flipped)
    {
        hkAlgorithm::swap(collA, collB);
        hkAlgorithm::swap(bodyA, bodyBPtr);
    }

    hkpContactMgr * mgr;
    {
        hkpContactMgrFactory * factory = input.m_dispatcher->getContactMgrFactory(entityA->getMaterial().getResponseType(),
            entityB->getMaterial().getResponseType());
        mgr = factory->createContactMgr(*collA, *collB, input);
    }
    hkpAgentNnTrack & trk = curIsland->m_agentNnTrack;
    hkpAgentNnEntry * newAgent = hkAgentNnMachine_CreateAgent(trk, collA, bodyA, collB, bodyBPtr, callCmd, agentType, const_cast<hkpProcessCollisionInput &>(input), mgr);
    return newAgent;
}

void hkpWorldAgentUtil::removeAgent(hkpAgentNnEntry * entry)
{
    hkpSimulation * currSim = static_cast<hkpEntity *>(entry->m_collidable[0]->getOwner())->getSimulationIsland()->getWorld()->m_simulation;
    currSim->assertThereIsNoCollisionInformationForAgent(entry);
    hkpEntity * entityA = static_cast<hkpEntity *>(entry->m_collidable[0]->getOwner());
    hkpEntity * entityB = static_cast<hkpEntity *>(entry->m_collidable[1]->getOwner());
    hkpSimulationIsland * islandA = entityA->getSimulationIsland();
    hkpSimulationIsland * islandB = entityB->getSimulationIsland();
    hkpSimulationIsland * island;
    if (islandA == islandB)
    {
        island = islandA;
        island->m_splitCheckRequested = 1;
    }
    else if (entityA->isFixed())
    {
        island = islandB;
    }
    else if (entityB->isFixed())
    {
        island = islandA;
    }
    else
    {
        island = getIslandFromAgentEntry(entry, islandA, islandB);
        entityA->getSimulationIsland()->m_splitCheckRequested = 1;
        entityB->getSimulationIsland()->m_splitCheckRequested = 1;
    }

    hkMultiThreadCheck::accessCheckWithParent(island->m_world ? &island->m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_IGNORE, island->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkpAgentNnTrack & track = island->m_agentNnTrack;
    hkpCollisionDispatcher * dispatcher = island->getWorld()->getCollisionDispatcher();
    hkpContactMgr * mgr = entry->m_contactMgr;
    hkAgentNnMachine_DestroyAgent(track, entry, dispatcher, *island);
    mgr->cleanup();
}

void hkpWorldAgentUtil::removeAgentAndItsToiEvents(hkpAgentNnEntry * entry)
{
    hkpSimulation * simulation = static_cast<hkpEntity *>(entry->m_collidable[0]->getOwner())->getSimulationIsland()->getWorld()->m_simulation;
    simulation->removeCollisionInformationForAgent(entry);
    removeAgent(entry);
}

hkpSimulationIsland * hkpWorldAgentUtil::getIslandFromAgentEntry(hkpAgentNnEntry * entry, hkpSimulationIsland * islandA, hkpSimulationIsland * islandB)
{
    hkBool checkA = islandA->m_agentNnTrack.m_sectors.getSize() <= islandB->m_agentNnTrack.m_sectors.getSize();
    hkpSimulationIsland * chosenIsland = checkA ? islandA : islandB;
    hkBool found = false;
    hkArray<hkpAgentNnSector *> & sectors = chosenIsland->m_agentNnTrack.m_sectors;
    for (int i = 0; i < sectors.getSize(); ++i)
    {
        hkpAgentNnSector * sector = sectors[i];
        if (sector->getBegin() <= entry && entry < sector->getEnd())
        {
            found = true;
            break;
        }
    }
    return (checkA ^ found) ? islandB : islandA;
}

void * getAgentData(hkpAgentNnEntry * entry)
{
    int streamCommand = entry->m_streamCommand;
    if (streamCommand == hkAgent3::STREAM_CALL_WITH_TIM)
    {
        return hkAddByteOffset(static_cast<void *>(entry), sizeof(hkpAgentNnEntry) + sizeof(hkVector4));
    }
    else
    {
        return hkAddByteOffset(static_cast<void *>(entry), sizeof(hkpAgentNnEntry));
    }
}

void hkpWorldAgentUtil::updateEntityShapeCollectionFilter(hkpEntity * entity, hkpCollisionInput & input)
{
    if (entity->getWorld())
    {
        entity->getWorld()->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }

    hkpLinkedCollidable * collidable = entity->getLinkedCollidable();
    hkArray<hkpLinkedCollidable::CollisionEntry> tmpEntries;
    collidable->getCollisionEntriesSorted(tmpEntries);
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = tmpEntries;
    for (int i = 0; i < entries.getSize(); ++i)
    {
        hkpAgentNnEntry * entry = entries[i].m_agentEntry;
        hkpCollisionDispatcher::UpdateFilterFunc func = input.m_dispatcher->getAgent3UpdateFilterFunc(entry->m_agentType);
        if (func)
        {
            hkpEntity * entityA = static_cast<hkpEntity *>(entry->getCollidableA()->getOwner());
            hkpEntity * entityB = static_cast<hkpEntity *>(entry->getCollidableB()->getOwner());
            hkpSimulationIsland * island = entityA->isFixed() ? entityB->getSimulationIsland() : entityA->getSimulationIsland();
            void * agentData = getAgentData(entry);
            func(entry, agentData, *entry->getCollidableA(), *entry->getCollidableB(), input, entry->m_contactMgr, *island);
        }
    }
}

void hkpWorldAgentUtil::invalidateTim(hkpEntity * entity, hkpCollisionInput const & input)
{
    hkpLinkedCollidable * collidable = entity->getLinkedCollidable();
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = collidable->getCollisionEntriesNonDeterministic();
    for (int i = 0; i < entries.getSize(); ++i)
    {
        hkpAgentNnEntry * entry = entries[i].m_agentEntry;
        hkAgentNnMachine_InvalidateTimInAgent(entry, input);
    }
}

void hkpWorldAgentUtil::warpTime(hkpSimulationIsland * island, float oldTime, float newTime, hkpCollisionInput const & input)
{
    hkMultiThreadCheck::accessCheckWithParent(island->m_world ? &island->m_world->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RO, island->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);

    int i = 0;
    while (i < island->m_agentNnTrack.m_sectors.getSize())
    {
        hkpAgentNnSector * sector = island->m_agentNnTrack.m_sectors[i];
        hkpAgentNnEntry * e = sector->getBegin();
        ++i;
        hkpAgentNnEntry * end = i == island->m_agentNnTrack.m_sectors.getSize()
            ? hkAddByteOffset(e, island->m_agentNnTrack.m_bytesUsedInLastSector) : sector->getEnd();
        for (; e < end; e = hkAddByteOffset(e, e->m_size))
        {
            hkAgentNnMachine_WarpTimeInAgent(e, oldTime, newTime, input);
        }
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static struct hkpAgentNnEntry * hkpWorldAgentUtil::addAgent(class hkpLinkedCollidable *, class hkpLinkedCollidable *, struct hkpProcessCollisionInput const &);
// class hkpSimulationIsland * getAnyNonFixedIsland(class hkpSimulationIsland *, class hkpSimulationIsland *);
// public: static void hkpWorldAgentUtil::removeAgent(struct hkpAgentNnEntry *);
// public: static void hkpWorldAgentUtil::removeAgentAndItsToiEvents(struct hkpAgentNnEntry *);
// public: static class hkpSimulationIsland * hkpWorldAgentUtil::getIslandFromAgentEntry(struct hkpAgentNnEntry *, class hkpSimulationIsland *, class hkpSimulationIsland *);
// public: static void hkpWorldAgentUtil::updateEntityShapeCollectionFilter(class hkpEntity *, struct hkpCollisionInput &);
// void * getAgentData(struct hkpAgentNnEntry *);
// public: static void hkpWorldAgentUtil::invalidateTim(class hkpEntity *, struct hkpCollisionInput const &);
// public: static void hkpWorldAgentUtil::warpTime(class hkpSimulationIsland *, float, float, struct hkpCollisionInput const &);
// public: class hkpContactMgrFactory * hkpCollisionDispatcher::getContactMgrFactory(int, int) const;
// void hkAlgorithm::swap<class hkpCdBody const *>(class hkpCdBody const *&, class hkpCdBody const *&);

//public: static struct hkpAgentNnEntry * hkpWorldAgentUtil::addAgent(class hkpLinkedCollidable *, class hkpLinkedCollidable *, struct hkpProcessCollisionInput const &)
//{
//    mangled_ppc("?addAgent@hkpWorldAgentUtil@@SAPAUhkpAgentNnEntry@@PAVhkpLinkedCollidable@@0ABUhkpProcessCollisionInput@@@Z");
//};

//class hkpSimulationIsland * getAnyNonFixedIsland(class hkpSimulationIsland *, class hkpSimulationIsland *)
//{
//    mangled_ppc("?getAnyNonFixedIsland@@YAPAVhkpSimulationIsland@@PAV1@0@Z");
//};

//public: static void hkpWorldAgentUtil::removeAgent(struct hkpAgentNnEntry *)
//{
//    mangled_ppc("?removeAgent@hkpWorldAgentUtil@@SAXPAUhkpAgentNnEntry@@@Z");
//};

//public: static void hkpWorldAgentUtil::removeAgentAndItsToiEvents(struct hkpAgentNnEntry *)
//{
//    mangled_ppc("?removeAgentAndItsToiEvents@hkpWorldAgentUtil@@SAXPAUhkpAgentNnEntry@@@Z");
//};

//public: static class hkpSimulationIsland * hkpWorldAgentUtil::getIslandFromAgentEntry(struct hkpAgentNnEntry *, class hkpSimulationIsland *, class hkpSimulationIsland *)
//{
//    mangled_ppc("?getIslandFromAgentEntry@hkpWorldAgentUtil@@SAPAVhkpSimulationIsland@@PAUhkpAgentNnEntry@@PAV2@1@Z");
//};

//public: static void hkpWorldAgentUtil::updateEntityShapeCollectionFilter(class hkpEntity *, struct hkpCollisionInput &)
//{
//    mangled_ppc("?updateEntityShapeCollectionFilter@hkpWorldAgentUtil@@SAXPAVhkpEntity@@AAUhkpCollisionInput@@@Z");
//};

//void * getAgentData(struct hkpAgentNnEntry *)
//{
//    mangled_ppc("?getAgentData@@YAPAXPAUhkpAgentNnEntry@@@Z");
//};

//public: static void hkpWorldAgentUtil::invalidateTim(class hkpEntity *, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?invalidateTim@hkpWorldAgentUtil@@SAXPAVhkpEntity@@ABUhkpCollisionInput@@@Z");
//};

//public: static void hkpWorldAgentUtil::warpTime(class hkpSimulationIsland *, float, float, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?warpTime@hkpWorldAgentUtil@@SAXPAVhkpSimulationIsland@@MMABUhkpCollisionInput@@@Z");
//};

//public: class hkpContactMgrFactory * hkpCollisionDispatcher::getContactMgrFactory(int, int) const
//{
//    mangled_ppc("?getContactMgrFactory@hkpCollisionDispatcher@@QBAPAVhkpContactMgrFactory@@HH@Z");
//};

//void hkAlgorithm::swap<class hkpCdBody const *>(class hkpCdBody const *&, class hkpCdBody const *&)
//{
//    mangled_ppc("??$swap@PBVhkpCdBody@@@hkAlgorithm@@YAXAAPBVhkpCdBody@@0@Z");
//};

