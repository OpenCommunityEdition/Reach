#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkputilities/hkpSaveContactPointsUtil.h"
#include "havok/hkputilities/hkpSaveContactPointsEndianUtil.h"
#include "havok/hkputilities/hkpPhysicsSystemWithContactsClass.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpSimpleConstraintContactMgr.h"
#include "havok/hkpdynamics/hkpConstraintAtomUtil.h"
#include "havok/hkpdynamics/hkpWorldAgentUtil.h"
#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpWorldOperationUtil.h"
#include "havok/hkpdynamics/hkpEntityCallbackUtil.h"
#include "havok/hkpcollide/hkpAgentNnMachine.h"
#include "havok/hkpcollide/hkpAgent1nMachine.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpcollide/hkpPredGskAgent3.h"
#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"
#include <string.h>

#undef HK_SOURCE_ROOT

#ifndef HK_AGENT3_AGENT_SIZE
#define HK_AGENT3_AGENT_SIZE 128
#endif

extern int atomSizeRoundUp(int size);

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

template<typename T>
inline void hkAlgorithm::swap(T & a, T & b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

inline hkUFloat8::hkUFloat8() {}

inline hkpSolverResults::hkpSolverResults()
{
    init();
}

inline void hkpSolverResults::init()
{
    m_impulseApplied = 0.0f;
    m_internalSolverData = 0.0f;
}

inline hkpSimpleContactConstraintDataInfo::hkpSimpleContactConstraintDataInfo()
{
    init();
}

inline void hkpSimpleContactConstraintDataInfo::init()
{
    m_flags = 0;
    m_index = 3;
    for (int i = 0; i < 7; ++i)
    {
        m_data[i] = 0;
    }
}

inline hkpConstraintAtom::hkpConstraintAtom(AtomType type)
    : m_type(type)
{
}

inline hkpSimpleContactConstraintAtom::hkpSimpleContactConstraintAtom()
    : hkpConstraintAtom(TYPE_CONTACT)
{
}

inline hkContactPoint * hkpSimpleContactConstraintAtom::getContactPoints() const
{
    return const_cast<hkContactPoint *>(reinterpret_cast<hkContactPoint const *>(this + 1));
}

inline hkpContactPointPropertiesStream * hkpSimpleContactConstraintAtom::getContactPointPropertiesStream() const
{
    return reinterpret_cast<hkpContactPointPropertiesStream *>(
        const_cast<hkContactPoint *>(
            hkAddByteOffsetConst(getContactPoints(), static_cast<long>(m_numReservedContactPoints * sizeof(hkContactPoint)))));
}

inline int hkpSimpleContactConstraintAtom::getContactPointPropertiesStriding() const
{
    return m_contactPointPropertiesStriding;
}

inline void hkpSimpleContactConstraintAtom::addToConstraintInfo(hkpConstraintInfo & info) const
{
    int numContactPoints = m_numContactPoints;
    info.m_sizeOfSchemas += (numContactPoints >> 1) * 112 + 16 + (numContactPoints & 1) * 48 + 112;
    info.m_maxSizeOfSchema = info.m_sizeOfSchemas + 32;
    info.m_numSolverResults += numContactPoints + 2;
    info.m_numSolverElemTemps += numContactPoints + 3;
    if (numContactPoints >= 2)
    {
        info.m_sizeOfSchemas += 32;
        info.m_numSolverResults += 1;
        info.m_numSolverElemTemps += 1;
    }
}

inline void hkpSimpleContactConstraintAtomUtil::deallocateAtom(hkpSimpleContactConstraintAtom * atom)
{
    hkpSimpleContactConstraintAtom * localAtom = atom;
    int blockSize = atomSizeRoundUp(localAtom->m_sizeOfAllAtoms);
    hkDeallocateChunk<char>(reinterpret_cast<char *>(atom), blockSize, 4);
}

inline void hkContactPointMaterial::setUserData(unsigned long userData)
{
    m_userData = userData;
}

inline hkpContactPointProperties * hkpContactPointPropertiesStream::asProperties()
{
    return reinterpret_cast<hkpContactPointProperties *>(this);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/ConstraintSolver/Constraint/Contact/hkpContactPointProperties.h"

inline unsigned int * hkpContactPointProperties::getStartOfExtendedUserData(hkpSimpleContactConstraintAtom const * atom)
{
#line 96
    HK_ASSERT2(0xad765512, m_internalDataA == 321.0f || ((hkUlong) atom < (hkUlong) this && (hkUlong) this < (hkUlong) hkAddByteOffset( (void*) atom, atom->m_sizeOfAllAtoms ) ), "The properties doesn't belong to that atom.");
    return reinterpret_cast<unsigned int *>(this + 1);
}

inline void hkpConstraintInfo::clear()
{
    m_maxSizeOfSchema = 0;
    m_sizeOfSchemas = 0;
    m_numSolverResults = 0;
    m_numSolverElemTemps = 0;
}

inline void hkpConstraintInfo::add(hkpConstraintInfo const & other)
{
    m_maxSizeOfSchema = hkMath::max2(m_maxSizeOfSchema, other.m_maxSizeOfSchema);
    m_maxSizeOfSchema = hkMath::max2(m_maxSizeOfSchema, other.m_sizeOfSchemas);
    m_sizeOfSchemas += other.m_sizeOfSchemas;
    m_numSolverResults += other.m_numSolverResults;
    m_numSolverElemTemps += other.m_numSolverElemTemps;
}

inline void hkpConstraintInfo::sub(hkpConstraintInfo const & other)
{
    m_sizeOfSchemas -= other.m_sizeOfSchemas;
    m_numSolverResults -= other.m_numSolverResults;
    m_numSolverElemTemps -= other.m_numSolverElemTemps;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Constraint/hkpConstraintInstance.inl"

inline hkpEntity * hkConstraintInternal::getMasterEntity() const
{
    return m_entities[m_whoIsMaster];
}

inline hkpEntity * hkpConstraintInstance::getMasterEntity() const
{
#line 50
    HK_ASSERT2(0xf056d145, m_internal, "You cannot access the master entity, this constraint is not added to the world yet");
    return m_internal->getMasterEntity();
}

inline void hkConstraintInternal::addConstraintInfo(hkpConstraintInfo const & info)
{
    unsigned int numSolverResults = m_numSolverResults + info.m_numSolverResults;
    unsigned int numSolverElemTemps = m_numSolverElemTemps + info.m_numSolverElemTemps;
    unsigned int sizeOfSchemas = m_sizeOfSchemas + info.m_sizeOfSchemas;
#line 164
    HK_ASSERT2(0xf0ff3244, numSolverResults < 0x10000, "Constraint too big for system");
#line 165
    HK_ASSERT2(0xf0ff3244, numSolverElemTemps < 0x10000, "Constraint too big for system");
#line 166
    HK_ASSERT2(0xf0ff3246, sizeOfSchemas < 0x10000, "Constraint too big for system");
    m_numSolverResults = static_cast<unsigned short>(numSolverResults);
    m_numSolverElemTemps = static_cast<unsigned short>(numSolverElemTemps);
    m_sizeOfSchemas = static_cast<unsigned short>(sizeOfSchemas);
}

inline void hkConstraintInternal::subConstraintInfo(hkpConstraintInfo const & info)
{
    unsigned int numSolverResults = m_numSolverResults - info.m_numSolverResults;
    unsigned int numSolverElemTemps = m_numSolverElemTemps - info.m_numSolverElemTemps;
    unsigned int sizeOfSchemas = m_sizeOfSchemas - info.m_sizeOfSchemas;
#line 179
    HK_ASSERT2(0xf0fe3244, numSolverResults < 0x10000, "Constraint internal inconsistency");
#line 180
    HK_ASSERT2(0xf0fe3244, numSolverElemTemps < 0x10000, "Constraint internal inconsistency");
#line 181
    HK_ASSERT2(0xf0fe3246, sizeOfSchemas < 0x10000, "Constraint internal inconsistency");
    m_numSolverResults = static_cast<unsigned short>(numSolverResults);
    m_numSolverElemTemps = static_cast<unsigned short>(numSolverElemTemps);
    m_sizeOfSchemas = static_cast<unsigned short>(sizeOfSchemas);
}

inline void hkpConstraintOwner::addConstraintInfo(hkpConstraintInstance * constraint, hkpConstraintInfo & info)
{
    checkAccessRw();
    if (constraint->m_internal)
    {
        m_constraintInfo.add(info);
        constraint->m_internal->addConstraintInfo(info);
        m_constraintInfo.m_maxSizeOfSchema = hkMath::max2(m_constraintInfo.m_maxSizeOfSchema, static_cast<int>(constraint->m_internal->m_sizeOfSchemas));
    }
}

inline void hkpConstraintOwner::subConstraintInfo(hkpConstraintInstance * constraint, hkpConstraintInfo & info)
{
    checkAccessRw();
    if (constraint->m_internal)
    {
        m_constraintInfo.sub(info);
        constraint->m_internal->subConstraintInfo(info);
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Collide/hkpSimpleConstraintContactMgr.h"

inline hkpSimpleContactConstraintAtom * hkpSimpleConstraintContactMgr::getAtom()
{
#line 70
    HK_ASSERT2(0xad76aba3, m_contactConstraintData.m_atom, "Atom not created yet.");
    return m_contactConstraintData.m_atom;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/World/hkpWorld.inl"

inline void hkpWorld::lockCriticalOperations()
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    ++m_criticalOperationsLockCount;
#line 116
    HK_ASSERT2(0xad000203, m_criticalOperationsLockCount <= 100, "Internal Error: m_criticalOperationsLockCount corrupted (count went above 100)");
}

inline void hkpWorld::unlockCriticalOperations()
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    --m_criticalOperationsLockCount;
#line 123
    HK_ASSERT2(0xad000202, m_criticalOperationsLockCount >= 0, "Internal Error: m_criticalOperationsLockCount corrupted (count went below 0)");
}

inline void hkpWorld::attemptToExecutePendingOperations(bool execute)
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
    if (m_criticalOperationsLockCount == 0 && !m_blockExecutingPendingOperations)
    {
        if (m_pendingOperationsCount)
        {
            internal_executePendingOperations();
        }
        if (m_pendingOperationQueueCount == 1 && execute && m_pendingBodyOperationsCount)
        {
            internal_executePendingBodyOperations();
        }
    }
}

inline void hkpWorld::unlockAndAttemptToExecutePendingOperations()
{
    unlockCriticalOperations();
    attemptToExecutePendingOperations(true);
}

inline void hkpWorld::blockExecutingPendingOperations(hkBool block)
{
    if (this)
    {
        m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 166
    HK_ASSERT2(0xad000400, m_blockExecutingPendingOperations ^ block, "Internal Error: blocking/unblocking executing pending operations performed multiple times...");
    m_blockExecutingPendingOperations = block;
}

inline hkpLinkedCollidable const * hkpWorldObject::getLinkedCollidable() const
{
    checkReadOnly();
    return &m_collidable;
}

inline hkpCollidable * hkpAgentNnEntry::getCollidableA()
{
    return m_collidable[0];
}

inline hkpCollidable * hkpAgentNnEntry::getCollidableB()
{
    return m_collidable[1];
}

inline hkArray<hkpSerializedAgentNnEntry *> & hkpPhysicsSystemWithContacts::getContactsRw()
{
    return m_contacts;
}

inline void * hkpSerializedAgentNnEntry::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * obj = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    obj->m_memSizeAndFlags = static_cast<unsigned short>(size);
    return obj;
}

inline hkpSerializedAgentNnEntry::hkpSerializedAgentNnEntry()
    : m_bodyA(HK_NULL),
      m_bodyB(HK_NULL),
      m_bodyAId(0xffffffff),
      m_bodyBId(0xffffffff),
      m_useEntityIds(false)
{
    endianCheckUint32() = 0x103;
    m_version = 1;
}

inline unsigned int & hkpSerializedAgentNnEntry::endianCheckUint32()
{
    return *reinterpret_cast<unsigned int *>(m_endianCheckBuffer);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/Dynamics/SaveContactPoints/hkpSerializedAgentNnEntry.h"

inline hkBool hkpSerializedTrack1nInfo::isEmpty() const
{
#line 44
    HK_ASSERT2(0xad8753dd, m_subTracks.isEmpty() || m_sectors.getSize(), "Subracks must must be empty when there are no sectors.");
    return m_sectors.isEmpty();
}

inline void * hkpSerializedSubTrack1nInfo::operator new(unsigned int nbytes)
{
#line 52
    HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpSerializedSubTrack1nInfo));
    void * object = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return object;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/1n/hkpAgent1nTrack.h"

inline void * hkpAgent1nTrack::operator new(unsigned int n, void * storage)
{
#line 65
    HK_ASSERT(0x77bb90a1, n == sizeof(hkpAgent1nTrack));
    return storage;
}

inline hkpAgent1nTrack::hkpAgent1nTrack()
{
}

inline void * hkpAgent1nSector::operator new(unsigned int nbytes)
{
#line 19
    HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkpAgent1nSector));
    void * object = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return object;
}

inline hkpAgent1nSector::hkpAgent1nSector()
    : m_bytesAllocated(0)
{
}

inline void * hkpAgent1nSector::getBegin()
{
    return m_data;
}

inline void * hkpAgent1nSector::getEnd()
{
#line 38
    HK_ASSERT(0xf032ef45, unsigned(m_bytesAllocated) <= NET_SECTOR_SIZE);
    return m_data + m_bytesAllocated;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl"

inline void * (*hkpCollisionDispatcher::getAgent3ProcessFunc(int type))(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &)
{
#line 113
    HK_ASSERT2(0xad873433, type >= 0 && type < HK_MAX_AGENT3_TYPES, "Invalid agent type");
    return m_agent3Funcs[type].m_processFunc;
}

inline void (*hkpCollisionDispatcher::getAgent3DestroyFunc(int type))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *)
{
    return m_agent3Funcs[type].m_destroyFunc;
}

inline int hkPredGskAgent3::getGskFlag(void const * cache, hkpGskCache::GskFlagValues flag)
{
    return static_cast<hkpGskCache const *>(cache)->m_flags & flag;
}

inline hkpCollisionEvent::hkpCollisionEvent(CallbackSource source, hkpRigidBody * a, hkpRigidBody * b, hkpSimpleConstraintContactMgr * mgr)
    : m_source(source),
      m_contactMgr(mgr)
{
    m_bodies[0] = a;
    m_bodies[1] = b;
}

inline hkpContactPointEvent::hkpContactPointEvent(CallbackSource source, hkpRigidBody * a, hkpRigidBody * b, hkpSimpleConstraintContactMgr * mgr,
    Type type, hkContactPoint * point, hkpContactPointProperties * props, float * velocity, float * rotateNormal,
    hkBool fullManifold, hkBool first, hkBool last, unsigned int * keys,
    hkpVelocityAccumulator * accumulatorA, hkpVelocityAccumulator * accumulatorB)
    : hkpCollisionEvent(source, a, b, mgr),
      m_type(type),
      m_contactPoint(point),
      m_contactPointProperties(props),
      m_firingCallbacksForFullManifold(fullManifold),
      m_firstCallbackForFullManifold(first),
      m_lastCallbackForFullManifold(last),
      m_separatingVelocity(velocity),
      m_rotateNormal(rotateNormal),
      m_shapeKeyStorage(keys)
{
    m_accumulators[0] = accumulatorA;
    m_accumulators[1] = accumulatorB;
}

inline hkpContactPointAddedEvent::hkpContactPointAddedEvent(hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
    hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
    hkpGskCache const * cache, hkpContactPointProperties * props, float velocity, Type type)
    : m_bodyA(a),
      m_bodyB(b),
      m_type(type),
      m_contactPoint(point),
      m_gskCache(cache),
      m_contactPointProperties(props),
      m_projectedVelocity(velocity),
      m_internalContactMgr(mgr),
      m_collisionInput(input),
      m_collisionOutput(output)
{
    m_status = STATUS_ACCEPT;
}

inline hkpManifoldPointAddedEvent::hkpManifoldPointAddedEvent(hkUint16 id, hkpDynamicsContactMgr * mgr, hkpProcessCollisionInput const * input,
    hkpProcessCollisionOutput * output, hkpCdBody const * a, hkpCdBody const * b, hkContactPoint * point,
    hkpGskCache const * cache, hkpContactPointProperties * props, float velocity)
    : hkpContactPointAddedEvent(mgr, input, output, a, b, point, cache, props, velocity, TYPE_MANIFOLD)
{
    m_contactPointId = id;
    if (mgr->m_type == hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR)
    {
        m_nextProcessCallbackDelay = static_cast<hkpSimpleConstraintContactMgr *>(mgr)->m_contactPointCallbackDelay;
    }
    else
    {
        m_nextProcessCallbackDelay = 0;
    }
}

inline hkpProcessCollisionData::ToiInfo::ToiInfo()
    : m_time(3.402820018375656e+38f)
{
}

inline hkpProcessCollisionData::hkpProcessCollisionData(hkpConstraintOwner * owner)
{
    m_constraintOwner = owner;
}

inline hkpProcessCollisionOutput::hkpProcessCollisionOutput(hkpConstraintOwner * owner)
    : hkpProcessCollisionData(owner)
{
}

inline void hkpEntityCallbackUtil::fireContactPointCallback(hkpEntity * entity, hkpContactPointEvent & event)
{
    if (entity->m_contactListeners.getSize())
    {
        fireContactPointCallbackInternal(entity, event);
    }
}

inline void hkpEntityCallbackUtil::fireContactPointAdded(hkpEntity * entity, hkpContactPointAddedEvent & event)
{
    if (entity->m_contactListeners.getSize())
    {
        fireContactPointAddedInternal(entity, event);
    }
}

inline void hkFireContactPointAddedCallback(hkpWorld * world, hkpEntity * entityA, hkpEntity * entityB, hkpContactPointAddedEvent & event)
{
    hkpWorldCallbackUtil::fireContactPointAdded(world, event);
    hkpEntityCallbackUtil::fireContactPointAdded(entityA, event);
    hkpEntityCallbackUtil::fireContactPointAdded(entityB, event);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Dynamics\\SaveContactPoints\\hkpSaveContactPointsUtil.cpp"

namespace hkBoxBoxAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkCapsuleTriangleAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkPredGskAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkPredGskCylinderAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkConvexListAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
    hkpAgent1nTrack * getAgent1nTrack(hkpAgentEntry const *, void *);
    hkpAgent1nTrack const * getAgent1nTrack(hkpAgentEntry const *, void const *);
}
namespace hkListAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkBvTreeAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkpCollectionCollectionAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}
namespace hkpCollectionAgent3
{
    void * process(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);
}

#define HK_SAVECONTACTPOINTSUTIL_INTERNAL
#include "havok/hkputilities/hkpSaveContactPointsUtilInternal.h"

void hkpSaveContactPointsUtil::saveContactPoints(SavePointsInput const & input, hkpWorld const * world, hkpPhysicsSystemWithContacts * contacts)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }

    hkArray<hkpSimulationIsland *> const & activeSimIslands = world->getActiveSimulationIslands();
    hkArray<hkpSimulationIsland *> const & inactIslands = world->getInactiveSimulationIslands();
    hkArray<hkpSimulationIsland *> simIslands;
    simIslands = activeSimIslands;
    simIslands.insertAt(simIslands.getSize(), inactIslands.begin(), inactIslands.getSize());

    for (int i = 0; i < simIslands.getSize(); ++i)
    {
        for (int s = 0; s < simIslands[i]->m_agentNnTrack.m_sectors.getSize(); )
        {
            hkpAgentNnSector * currentSector = simIslands[i]->m_agentNnTrack.m_sectors[s];
            hkpAgentNnEntry * currentEntry = currentSector->getBegin();
            hkpAgentNnEntry * sectorEnd = (++s == simIslands[i]->m_agentNnTrack.m_sectors.getSize())
                ? hkAddByteOffset(currentEntry, simIslands[i]->m_agentNnTrack.m_bytesUsedInLastSector)
                : currentSector->getEnd();

            for (; currentEntry < sectorEnd; currentEntry = hkAddByteOffset(currentEntry, currentEntry->m_size))
            {
                hkpSerializedAgentNnEntry * serializedEntry = new hkpSerializedAgentNnEntry();
                if (serializeCollisionEntry(input, currentEntry, world->getCollisionInput(), *serializedEntry) == HK_SUCCESS)
                {
                    contacts->addContact(serializedEntry);
                }
                serializedEntry->removeReference();
            }
        }
    }
}

void hkpSaveContactPointsUtil::saveContactPoints(SavePointsInput const & input, hkpEntity const ** entities, int numEntities, hkpPhysicsSystemWithContacts * contacts)
{
    hkpWorld * world = entities[0]->getWorld();
#line 70
    HK_ASSERT2(0xad765dda, world, "Attempting to save contact points of an hkpEntity that's not in an hkpWorld.");
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }

    hkMap<unsigned long, unsigned long> visitedEntities(numEntities);
    for (int i = 0; i < numEntities; ++i)
    {
        visitedEntities.insert(reinterpret_cast<unsigned long>(entities[i]->getLinkedCollidable()), 0);
        hkArray<hkpLinkedCollidable::CollisionEntry> entries;
        entities[i]->getLinkedCollidable()->getCollisionEntriesSorted(entries);
        hkArray<hkpLinkedCollidable::CollisionEntry> const & refEntries = entries;
        for (int e = 0; e < refEntries.getSize(); ++e)
        {
            hkpLinkedCollidable::CollisionEntry const & colEntry = refEntries[e];
            hkMap<unsigned long, unsigned long>::Iterator it = visitedEntities.findKey(reinterpret_cast<unsigned long>(colEntry.m_partner));
            if (!visitedEntities.isValid(it))
            {
                hkpSerializedAgentNnEntry * serializedEntry = new hkpSerializedAgentNnEntry();
                if (serializeCollisionEntry(input, colEntry.m_agentEntry, world->getCollisionInput(), *serializedEntry) == HK_SUCCESS)
                {
                    contacts->addContact(serializedEntry);
                }
                serializedEntry->removeReference();
            }
        }
    }
}

void hkpSaveContactPointsUtil::saveContactPoints(SavePointsInput const & input, hkpAgentNnEntry const ** agentEntries, int numEntries, hkpPhysicsSystemWithContacts * contacts)
{
    hkpWorld * world = hkGetRigidBody(agentEntries[0]->m_collidable[0])->getWorld();
#line 105
    HK_ASSERT2(0xad765dda, world, "Attempting to save contact points of an hkpEntity that's not in an hkpWorld.");
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RO);
    }

    for (int i = 0; i < numEntries; ++i)
    {
        hkpSerializedAgentNnEntry * serializedEntry = new hkpSerializedAgentNnEntry();
        if (serializeCollisionEntry(input, agentEntries[i], world->getCollisionInput(), *serializedEntry) == HK_SUCCESS)
        {
            contacts->addContact(serializedEntry);
        }
        serializedEntry->removeReference();
    }
}

void hkpSaveContactPointsUtil::loadContactPointsInternal(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpWorld * world, EntitySelector & selector)
{
    if (world)
    {
        world->m_multiThreadCheck.accessCheck(hkMultiThreadCheck::HK_ACCESS_RW);
    }
#line 160
    HK_ASSERT2(0xad85655d, !world->areCriticalOperationsLocked(), "Critical operations must be unlocked for loadingContactPoints.");

    world->lockCriticalOperations();

    hkArray<hkpSerializedAgentNnEntry *> & entries = contacts->getContactsRw();
    for (int i = entries.getSize() - 1; i >= 0; --i)
    {
        hkpSerializedAgentNnEntry * serializedEntry = entries[i];
        hkpEntity * entityA;
        hkpEntity * entityB;
        if (serializedEntry->m_useEntityIds)
        {
            entityA = input.m_idToEntity(serializedEntry->m_bodyAId);
            entityB = input.m_idToEntity(serializedEntry->m_bodyBId);
        }
        else
        {
            entityA = serializedEntry->m_bodyA;
            entityB = serializedEntry->m_bodyB;
        }

        hkpAgentNnEntry * entry = HK_NULL;
        if (entityA && entityB && (selector.isEntityOk(entityA) || selector.isEntityOk(entityB)))
        {
            entry = hkAgentNnMachine_FindAgent(entityA->getLinkedCollidable(), entityB->getLinkedCollidable());
        }

        if (entry)
        {
            if (serializedEntry->endianCheckUint32() != 0x103)
            {
                hkpSaveContactPointsEndianUtil::swapEndianTypeInCollisionEntry(world->getCollisionInput(), *serializedEntry);
            }

            hkResult result = deserializeCollisionEntry(input, *serializedEntry, entityA, entityB, world->getCollisionInput(), entry);
#line 201
            HK_ASSERT2(0xad87666d, HK_SUCCESS == result, "Deserialization failed.");

            if (input.m_removeSerializedAgentsWhenLoaded && result != HK_SUCCESS)
            {
                entries[i]->removeReference();
                entries.removeAt(i);
            }
        }
    }

    world->unlockAndAttemptToExecutePendingOperations();
}

void hkpSaveContactPointsUtil::loadContactPoints(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpWorld * world)
{
    hkEntitySelectorAll selector;
    loadContactPointsInternal(input, contacts, world, selector);
}

void hkpSaveContactPointsUtil::loadContactPoints(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpEntity ** entities, int numEntities)
{
    hkpWorld * world = entities[0]->getWorld();
#line 224
    HK_ASSERT2(0xad765dda, world, "Attempting to load contact points of an hkpEntity that's not in an hkpWorld.");
    hkEntitySelectorListed selector(entities, numEntities);
    loadContactPointsInternal(input, contacts, world, selector);
}

hkResult hkpSaveContactPointsUtil::serializeCollisionEntry(SavePointsInput const & input, hkpAgentNnEntry const * entry, hkpProcessCollisionInput const * collisionInput, hkpSerializedAgentNnEntry & serializedEntryOut)
{
    if (static_cast<hkpDynamicsContactMgr *>(entry->m_contactMgr)->getType() == hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR)
    {
        if (static_cast<hkpSimpleConstraintContactMgr *>(entry->m_contactMgr)->m_contactConstraintData.m_atom->m_numContactPoints > 0)
        {
            int sizeOfThisEntry = -1;
            hkBool isNnEntry(true);
            hkpSerializedAgentNnEntry::SerializedAgentType agentType = hkpSerializedAgentNnEntry::INVALID_AGENT_TYPE;
            hkpAgent1nTrack const * agent1nTrack;
            if (serializeEntry(entry, isNnEntry, collisionInput, sizeOfThisEntry, agentType, agent1nTrack, serializedEntryOut.m_trackInfo) == HK_SUCCESS)
            {
#line 246
                HK_ASSERT2(0xad76454d, agentType != hkpSerializedAgentNnEntry::INVALID_AGENT_TYPE, "Ineternal error when serializing agents.");
                serializedEntryOut.m_agentType = agentType;
                if (sizeOfThisEntry)
                {
                    hkString::memCpy(serializedEntryOut.m_nnEntryData, entry, sizeOfThisEntry);
                }

                hkpSimpleConstraintContactMgr * mgr = static_cast<hkpSimpleConstraintContactMgr *>(entry->m_contactMgr);
                serializedEntryOut.m_cpIdMgr.setSize(mgr->m_contactConstraintData.m_idMgrA.m_values.getSize());
                for (int i = 0; i < serializedEntryOut.m_cpIdMgr.getSize(); ++i)
                {
                    serializedEntryOut.m_cpIdMgr[i] = mgr->m_contactConstraintData.m_idMgrA.m_values[i];
                }

                {
                    hkpSimpleContactConstraintAtom * atom = mgr->m_contactConstraintData.m_atom;
                    serializedEntryOut.m_propertiesStream.setSize(atom->m_numContactPoints * atom->getContactPointPropertiesStriding());
                    hkString::memCpy(serializedEntryOut.m_propertiesStream.begin(), atom->getContactPointPropertiesStream(), atom->m_numContactPoints * atom->getContactPointPropertiesStriding());

                    serializedEntryOut.m_contactPoints.setSize(atom->m_numContactPoints);
                    hkString::memCpy(serializedEntryOut.m_contactPoints.begin(), atom->getContactPoints(), atom->m_numContactPoints * sizeof(hkContactPoint));
                }

                serializedEntryOut.m_atom = *mgr->m_contactConstraintData.m_atom;

                hkpEntity * entityA = hkGetRigidBody(entry->m_collidable[0]);
                hkpEntity * entityB = hkGetRigidBody(entry->m_collidable[1]);
                serializedEntryOut.m_useEntityIds = input.m_useEntityIds;
                if (serializedEntryOut.m_useEntityIds)
                {
#line 285
                    HK_ASSERT2(0xad87655d, input.m_getIdForEntity, "Callback function not specified.");
                    serializedEntryOut.m_bodyAId = input.m_getIdForEntity(entityA);
                    serializedEntryOut.m_bodyBId = input.m_getIdForEntity(entityB);
                }
                else
                {
                    serializedEntryOut.m_bodyA = entityA;
                    serializedEntryOut.m_bodyB = entityB;
                    serializedEntryOut.m_bodyA->addReference();
                    serializedEntryOut.m_bodyB->addReference();
                }

                return HK_SUCCESS;
            }
            else
            {
#line 304
                HK_WARN(0x48368689, "Contacts not saved");
                return HK_FAILURE;
            }
        }
    }
    return HK_FAILURE;
}

hkResult hkpSaveContactPointsUtil::deserializeCollisionEntry(LoadPointsInput const & input, hkpSerializedAgentNnEntry const & serializedEntryIn, hkpEntity * entityA, hkpEntity * entityB, hkpProcessCollisionInput const * collisionInput, hkpAgentNnEntry * entry)
{
#line 316
    HK_ASSERT(0x2456f501, ((hkpDynamicsContactMgr*)(entry->m_contactMgr))->getType() == hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR);

    hkpSimpleConstraintContactMgr * mgr = static_cast<hkpSimpleConstraintContactMgr *>(entry->m_contactMgr);
    hkpSimulationIsland * islandA = entityA->getSimulationIsland();
    hkpSimulationIsland * islandB = entityB->getSimulationIsland();
    hkpSimulationIsland * island;
    if (islandA == islandB)
    {
        island = islandA;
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
#line 340
        HK_ASSERT2(0x68979636, false, "This shoudl never happen if this utility is used outside of the deltaStep");
        island = hkpWorldAgentUtil::getIslandFromAgentEntry(entry, islandA, islandB);
    }

    if (destroyOldEntry(serializedEntryIn.m_agentType, collisionInput, mgr, island, entry) == HK_SUCCESS)
    {
        hkpEntity * entityAInActiveEntry = hkGetRigidBody(entry->getCollidableA());
        hkpEntity * entityBInActiveEntry = hkGetRigidBody(entry->getCollidableB());
        if (entityA != entityAInActiveEntry)
        {
#line 353
            HK_ASSERT2(0xad7644da, ( ( entityA == entityBInActiveEntry ) && ( entityB == entityAInActiveEntry ) ), "AgentNnEntry corrupted.");
#line 356
            HK_ASSERT2(0xad87654a, !mgr->m_constraint.getOwner(), "The constraint should have been automatically removed when destroying the agent.");

            hkAlgorithm::swap(entry->m_collidable[0], entry->m_collidable[1]);
            hkAlgorithm::swap(entry->m_agentIndexOnCollidable[0], entry->m_agentIndexOnCollidable[1]);

            {
                hkpConstraintInstance * constraint = &mgr->m_constraint;
                hkAlgorithm::swap(constraint->m_entities[0], constraint->m_entities[1]);
                if (constraint->m_internal)
                {
                    hkAlgorithm::swap(reinterpret_cast<unsigned long &>(constraint->m_internal->m_entities[0]), reinterpret_cast<unsigned long &>(constraint->m_internal->m_entities[1]));
                    constraint->m_internal->m_whoIsMaster = !constraint->m_internal->m_whoIsMaster;
                }
            }
        }
        else
        {
#line 381
            HK_ASSERT2(0xad7644da, entityB == hkGetRigidBody(entry->getCollidableB()), "AgentNnEntry corrupted.");
        }

        if (deserializeEntry(serializedEntryIn, serializedEntryIn.m_agentType, serializedEntryIn.m_trackInfo, collisionInput, entry) == HK_SUCCESS)
        {
            mgr->m_contactConstraintData.m_idMgrA.m_values.setSize(serializedEntryIn.m_cpIdMgr.getSize());
            for (int i = 0; i < mgr->m_contactConstraintData.m_idMgrA.m_values.getSize(); ++i)
            {
                mgr->m_contactConstraintData.m_idMgrA.m_values[i] = serializedEntryIn.m_cpIdMgr[i];
            }

            if (mgr->m_contactConstraintData.m_atom->m_numContactPoints == 0)
            {
                hkpWorld * world = hkGetRigidBody(entry->m_collidable[0])->getWorld();
                world->blockExecutingPendingOperations(true);
                world->unlockCriticalOperations();
                hkpWorldOperationUtil::addConstraintImmediately(world, &mgr->m_constraint, hkpWorldOperationUtil::FIRE_CALLBACKS);
                world->lockCriticalOperations();
                world->blockExecutingPendingOperations(false);
            }

            {
                hkpConstraintInfo info;
                info.clear();
                mgr->m_contactConstraintData.m_atom->addToConstraintInfo(info);
                mgr->m_constraint.getMasterEntity()->getSimulationIsland()->subConstraintInfo(&mgr->m_constraint, info);
            }
            hkpSimpleContactConstraintAtomUtil::deallocateAtom(mgr->m_contactConstraintData.m_atom);

#line 414
            HK_ASSERT2(0xad0966dd, serializedEntryIn.m_atom.m_numContactPoints > 0, "Desieralizing a constraint with no contacts.");
            int numPoints = serializedEntryIn.m_atom.m_numContactPoints;
#line 417
            HK_ASSERT2(0xad834732, serializedEntryIn.m_atom.m_numUserDatasForBodyA == entityA->m_numShapeKeysInContactPointProperties && serializedEntryIn.m_atom.m_numUserDatasForBodyB == entityB->m_numShapeKeysInContactPointProperties, "hkpEntity::m_numShapeKeysInContactPointProperties doesn't match with the hkpSerializedAgentNnEntry.");

            mgr->m_contactConstraintData.m_atom = hkpSimpleContactConstraintAtomUtil::allocateAtom(
                serializedEntryIn.m_atom.m_numContactPoints,
                serializedEntryIn.m_atom.m_numUserDatasForBodyA,
                serializedEntryIn.m_atom.m_numUserDatasForBodyB,
                serializedEntryIn.m_atom.m_maxNumContactPoints);
            mgr->m_contactConstraintData.m_atom->m_numContactPoints = static_cast<unsigned short>(numPoints);
            mgr->m_contactConstraintData.m_atom->m_info = serializedEntryIn.m_atom.m_info;

            mgr->m_constraint.m_internal->m_atoms = mgr->m_contactConstraintData.m_atom;
            mgr->m_constraint.m_internal->m_atomsSize = mgr->m_contactConstraintData.m_atom->m_sizeOfAllAtoms;

            {
                hkpConstraintInfo newInfo;
                newInfo.clear();
                mgr->m_contactConstraintData.m_atom->addToConstraintInfo(newInfo);
                mgr->m_constraint.getMasterEntity()->getSimulationIsland()->addConstraintInfo(&mgr->m_constraint, newInfo);
            }

            hkString::memCpy(mgr->m_contactConstraintData.m_atom->getContactPointPropertiesStream(), serializedEntryIn.m_propertiesStream.begin(), numPoints * mgr->m_contactConstraintData.m_atom->getContactPointPropertiesStriding());
            hkString::memCpy(mgr->m_contactConstraintData.m_atom->getContactPoints(), serializedEntryIn.m_contactPoints.begin(), numPoints * sizeof(hkContactPoint));

            if (input.m_zeroUserDataInContactPointProperties)
            {
                hkpContactPointPropertiesStream * propertiesStream = mgr->m_contactConstraintData.m_atom->getContactPointPropertiesStream();
                int propStriding = mgr->m_contactConstraintData.m_atom->getContactPointPropertiesStriding();
                for (int i = 0; i < mgr->m_contactConstraintData.m_atom->m_numContactPoints; ++i)
                {
                    hkpContactPointProperties * props = propertiesStream->asProperties();
                    props->setUserData(0);
                    propertiesStream = hkAddByteOffset(propertiesStream, propStriding);
                }
            }

            hkArray<unsigned short> cpIds;
            mgr->getAllContactPointIds(cpIds);

            if (input.m_fireContactPointAddedCallbacks)
            {
                for (int i = 0; i < cpIds.getSize(); ++i)
                {
                    unsigned short contactPointId = cpIds[i];
                    hkpProcessCollisionOutput output(HK_NULL);
                    hkpCdBody const * collA = HK_NULL;
                    hkpCdBody const * bodyB = HK_NULL;
                    if (input.m_useCollidablePointers)
                    {
                        collA = entityA->getCollidable();
                        bodyB = entityB->getCollidable();
                    }
                    hkpGskCache const * gskCache = HK_NULL;
                    float projectedVelocity = 0.0f;
                    hkpManifoldPointAddedEvent event(contactPointId, mgr, collisionInput, &output, collA, bodyB,
                        mgr->getContactPoint(contactPointId), HK_NULL, mgr->getContactPointProperties(contactPointId), projectedVelocity);
                    hkFireContactPointAddedCallback(entityA->getWorld(), entityA, entityB, event);
#define HK_CONTACT_POINT_ACCEPT hkpContactPointAddedEvent::STATUS_ACCEPT
#line 480
                    HK_ASSERT2(0xad8751dd, event.m_status == HK_CONTACT_POINT_ACCEPT, "Deserialized contact points cannot be rejected.");
#undef HK_CONTACT_POINT_ACCEPT
                }
            }

            if (input.m_fireContactPointCallbacks)
            {
                int numIds = cpIds.getSize();
                for (int i = 0; i < numIds; ++i)
                {
                    unsigned short id = cpIds[i];
                    if (!(mgr->getContactPointProperties(id)->m_flags & hkContactPointMaterial::CONTACT_IS_NEW))
                    {
                        hkpContactPointProperties * contactProps = mgr->getContactPointProperties(id);
                        unsigned int * extendedUserData = contactProps->getStartOfExtendedUserData(mgr->getAtom());
                        hkpContactPointEvent pEvent(
                            hkpCollisionEvent::SOURCE_WORLD,
                            static_cast<hkpRigidBody *>(entityA),
                            static_cast<hkpRigidBody *>(entityB),
                            mgr,
                            hkpContactPointEvent::TYPE_MANIFOLD_FROM_SAVED_CONTACT_POINT,
                            mgr->getContactPoint(id),
                            contactProps,
                            HK_NULL,
                            HK_NULL,
                            false,
                            false,
                            false,
                            extendedUserData,
                            HK_NULL,
                            HK_NULL);
                        hkpWorld * world = entityA->getWorld();
                        hkpWorldCallbackUtil::fireContactPointCallback(world, pEvent);
                        pEvent.m_source = hkpCollisionEvent::SOURCE_A;
                        hkpEntityCallbackUtil::fireContactPointCallback(entityA, pEvent);
                        pEvent.m_source = hkpCollisionEvent::SOURCE_B;
                        hkpEntityCallbackUtil::fireContactPointCallback(entityB, pEvent);
                    }
                }
            }

            hkAgentNnMachine_InvalidateTimInAgent(entry, *collisionInput);
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

hkResult hkpSaveContactPointsUtil::serializeEntry(hkpAgentEntry const * entry, hkBool isNnEntry, hkpProcessCollisionInput const * input, int & sizeOfThisEntryOut, hkpSerializedAgentNnEntry::SerializedAgentType & agentTypeOut, hkpAgent1nTrack const *& agent1nTrackOut, hkpSerializedTrack1nInfo & trackInfoOut)
{
    using namespace hkAgent3;

    agent1nTrackOut = HK_NULL;
    void const * data;
    int command = entry->m_streamCommand;
    switch (command)
    {
    case STREAM_CALL_AGENT:
    case STREAM_CALL_AGENT | STREAM_TRANSFORM_FLAG:
#line 537
        HK_ASSERT2(0xad7654dd, false, "Agent2 technology not supported by hkpSaveContactPointsUtil. Unregister agent2 agents, to save contact points between hkRigidBodies.");
        return HK_FAILURE;

    case STREAM_CALL_WITH_TIM_FLIPPED:
    case STREAM_CALL_WITH_TIM_FLIPPED | STREAM_TRANSFORM_FLAG:
#line 543
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. NnEntry cannot be flipped.");
    case STREAM_CALL_WITH_TIM:
    case STREAM_CALL_WITH_TIM | STREAM_TRANSFORM_FLAG:
        data = hkAddByteOffsetConst(entry, 32 + (isNnEntry ? 16 : 0));
        goto processAgent;

    case STREAM_CALL_FLIPPED:
    case STREAM_CALL_FLIPPED | STREAM_TRANSFORM_FLAG:
#line 555
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. NnEntry cannot be flipped.");
    case STREAM_CALL:
    case STREAM_CALL | STREAM_TRANSFORM_FLAG:
        data = hkAddByteOffsetConst(entry, 16 + (isNnEntry ? 16 : 0));
    processAgent:
        {
            Agent3ProcessFunc func = input->m_dispatcher->getAgent3ProcessFunc(entry->m_agentType);
            agentTypeOut = getSerializedAgentType(func);
            switch (agentTypeOut)
            {
            case hkpSerializedAgentNnEntry::BOX_BOX_AGENT3:
            case hkpSerializedAgentNnEntry::CAPSULE_TRIANGLE_AGENT3:
            case hkpSerializedAgentNnEntry::PRED_GSK_AGENT3:
            case hkpSerializedAgentNnEntry::PRED_GSK_CYLINDER_AGENT3:
                agentTypeOut = getSerializedAgentType(func);
#line 576
                HK_ASSERT2(0xad7644dd, entry->m_size == HK_AGENT3_AGENT_SIZE || !isNnEntry, "Top level (nn) entry must be of HK_AGENT3_AGENT_SIZE.");
                sizeOfThisEntryOut = entry->m_size;
                return HK_SUCCESS;

            case hkpSerializedAgentNnEntry::CONVEX_LIST_AGENT3:
                agentTypeOut = getSerializedAgentType(func);
#line 584
                HK_ASSERT2(0xad7644dd, entry->m_size == HK_AGENT3_AGENT_SIZE || !isNnEntry, "Top level (nn) entry must be of HK_AGENT3_AGENT_SIZE.");
                sizeOfThisEntryOut = entry->m_size;
                if (!hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE))
                {
                    agent1nTrackOut = hkConvexListAgent3::getAgent1nTrack(entry, data);
                    return serialize1nTrack(agent1nTrackOut->m_sectors, input, trackInfoOut);
                }
                return HK_SUCCESS;

            case hkpSerializedAgentNnEntry::LIST_AGENT3:
            case hkpSerializedAgentNnEntry::BV_TREE_AGENT3:
            case hkpSerializedAgentNnEntry::COLLECTION_COLLECTION_AGENT3:
            case hkpSerializedAgentNnEntry::COLLECTION_AGENT3:
                sizeOfThisEntryOut = entry->m_size;
                agentTypeOut = getSerializedAgentType(func);
                agent1nTrackOut = static_cast<hkpAgent1nTrack const *>(data);
                return serialize1nTrack(agent1nTrackOut->m_sectors, input, trackInfoOut);

            default:
#line 606
                HK_ASSERT2(0xad54baa1, false, "Unsupported agent3 type. Unregister some agent3 agents.");
                return HK_FAILURE;
            }
        }

    case STREAM_NULL:
    case STREAM_END:
#line 615
        HK_ASSERT2(0xad7644dd, !isNnEntry, "Internal error. Stream null & stream end commands not supported for NnEntries.");
        sizeOfThisEntryOut = 16;
        return HK_SUCCESS;
    }

    return HK_SUCCESS;
}

hkResult hkpSaveContactPointsUtil::destroyOldEntry(hkpSerializedAgentNnEntry::SerializedAgentType agentType, hkpProcessCollisionInput const * input, hkpDynamicsContactMgr * mgr, hkpConstraintOwner * constraintOwner, hkpAgentNnEntry * entryInOut)
{
    using namespace hkAgent3;
    int command = entryInOut->m_streamCommand;
    void * data;
    switch (command)
    {
    case STREAM_CALL_WITH_TIM:
        data = hkAddByteOffset(entryInOut, 48);
        goto destroyAgent;
    case STREAM_CALL:
        data = hkAddByteOffset(entryInOut, 32);
    destroyAgent:
        {
            Agent3ProcessFunc func = input->m_dispatcher->getAgent3ProcessFunc(entryInOut->m_agentType);
            hkpSerializedAgentNnEntry::SerializedAgentType currentType = getSerializedAgentType(func);
            if (currentType != agentType || agentType == hkpSerializedAgentNnEntry::INVALID_AGENT_TYPE)
            {
#line 654
                HK_ASSERT2(0xad76444d, false, "Agent types don't match.");
                return HK_FAILURE;
            }

            void (*destroyFunc)(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *) =
                input->m_dispatcher->getAgent3DestroyFunc(entryInOut->m_agentType);
            destroyFunc(entryInOut, data, mgr, *constraintOwner, input->m_dispatcher);
            return HK_SUCCESS;
        }
    case STREAM_CALL_AGENT:
#line 666
        HK_ASSERT2(0x0556f708, false, "Agent2 agents not supported.");
        return HK_FAILURE;
    default:
#line 671
        HK_ASSERT2(0x5ed1a61b, false, "Unhandled command in stream.");
        return HK_FAILURE;
    }
}

hkResult hkpSaveContactPointsUtil::deserializeEntry(hkpSerializedAgentNnEntry const & serializedEntryIn, hkpSerializedAgentNnEntry::SerializedAgentType agentType, hkpSerializedTrack1nInfo const & serializedTrack, hkpProcessCollisionInput const * input, hkpAgentNnEntry * entryInOut)
{
    using namespace hkAgent3;
    int command = entryInOut->m_streamCommand;
    void * data;
    switch (command)
    {
    case STREAM_CALL_WITH_TIM:
        data = hkAddByteOffset(entryInOut, 48);
        goto deserializeAgent;
    case STREAM_CALL:
        data = hkAddByteOffset(entryInOut, 32);
    deserializeAgent:
        {
            Agent3ProcessFunc func = input->m_dispatcher->getAgent3ProcessFunc(entryInOut->m_agentType);
            hkpSerializedAgentNnEntry::SerializedAgentType currentType = getSerializedAgentType(func);
            if (currentType != agentType)
            {
#line 701
                HK_ASSERT2(0xad76444d, false, "Agent types don't match.");
                return HK_FAILURE;
            }

            switch (agentType)
            {
            case hkpSerializedAgentNnEntry::BOX_BOX_AGENT3:
            case hkpSerializedAgentNnEntry::CAPSULE_TRIANGLE_AGENT3:
            case hkpSerializedAgentNnEntry::PRED_GSK_AGENT3:
            case hkpSerializedAgentNnEntry::PRED_GSK_CYLINDER_AGENT3:
                {
                    hkString::memCpy(reinterpret_cast<char *>(entryInOut) + 24, serializedEntryIn.m_nnEntryData + 24, 104);
                    hkpAgentEntry const * srcEntry = reinterpret_cast<hkpAgentEntry const *>(serializedEntryIn.m_nnEntryData);
                    entryInOut->m_numContactPoints = srcEntry->m_numContactPoints;
                    entryInOut->m_size = srcEntry->m_size;
                    return HK_SUCCESS;
                }
            case hkpSerializedAgentNnEntry::CONVEX_LIST_AGENT3:
                {
                    hkString::memCpy(reinterpret_cast<char *>(entryInOut) + 24, serializedEntryIn.m_nnEntryData + 24, 104);
                    hkpAgentEntry const * srcEntry = reinterpret_cast<hkpAgentEntry const *>(serializedEntryIn.m_nnEntryData);
                    entryInOut->m_numContactPoints = srcEntry->m_numContactPoints;
                    entryInOut->m_size = srcEntry->m_size;
                    if (!hkPredGskAgent3::getGskFlag(data, hkpGskCache::FLAG_CONVEX_LIST_IN_GSK_MODE))
                    {
                        hkpAgent1nTrack * track = hkConvexListAgent3::getAgent1nTrack(entryInOut, data);
                        new (track) hkpAgent1nTrack();
                        return deserialize1nTrack(serializedTrack, input, track->m_sectors);
                    }
                    return HK_SUCCESS;
                }
            case hkpSerializedAgentNnEntry::LIST_AGENT3:
            case hkpSerializedAgentNnEntry::BV_TREE_AGENT3:
            case hkpSerializedAgentNnEntry::COLLECTION_COLLECTION_AGENT3:
            case hkpSerializedAgentNnEntry::COLLECTION_AGENT3:
                {
                    hkString::memCpy(reinterpret_cast<char *>(entryInOut) + 24, serializedEntryIn.m_nnEntryData + 24, 104);
                    hkpAgent1nTrack * track = static_cast<hkpAgent1nTrack *>(data);
                    new (track) hkpAgent1nTrack();
                    return deserialize1nTrack(serializedTrack, input, track->m_sectors);
                }
            default:
#line 759
                HK_ASSERT2(0xad7644dd, false, "Invalid data in serialized hkpAgentNnEntry.");
                return HK_FAILURE;
            }
        }
    case STREAM_CALL_AGENT:
#line 766
        HK_ASSERT2(0x70c13d4b, false, "Agent2 agents not supported.");
        return HK_FAILURE;
    default:
#line 771
        HK_ASSERT2(0x2692aea1, false, "Unhandled command in stream.");
        return HK_FAILURE;
    }
}

hkResult hkpSaveContactPointsUtil::serialize1nTrack(hkArray<hkpAgent1nSector *> const & sectorsIn, hkpProcessCollisionInput const * input, hkpSerializedTrack1nInfo & trackInfoOut)
{
    trackInfoOut.m_sectors.reserve(sectorsIn.getSize());
    for (int i = 0; i < sectorsIn.getSize(); ++i)
    {
        hkpAgent1nSector * curSector = sectorsIn[i];
        void * curData = curSector->getBegin();
        void * end = curSector->getEnd();
        while (curData < end)
        {
            hkpAgentEntry * entry = static_cast<hkpAgentEntry *>(curData);
            hkpAgent1nTrack const * agent1nTrack = HK_NULL;
            hkBool isNnEntry(false);
            int sizeOfThisEntry = 0;
            hkpSerializedAgentNnEntry::SerializedAgentType serializedAgentType;
            hkpSerializedSubTrack1nInfo * newSubTrack = new hkpSerializedSubTrack1nInfo();
            if (serializeEntry(entry, isNnEntry, input, sizeOfThisEntry, serializedAgentType, agent1nTrack, *newSubTrack) == HK_SUCCESS)
            {
                if (!newSubTrack->isEmpty())
                {
#line 802
                    HK_ASSERT(0x68d5618e, agent1nTrack);
                    newSubTrack->m_sectorIndex = i;
                    newSubTrack->m_offsetInSector = hkGetByteOffset(curSector->getBegin(), agent1nTrack);
                    trackInfoOut.m_subTracks.pushBack(newSubTrack);
                }
                else
                {
                    delete newSubTrack;
                }
                curData = hkAddByteOffset(curData, sizeOfThisEntry);
            }
            else
            {
                delete newSubTrack;
                return HK_FAILURE;
            }
        }

        trackInfoOut.m_sectors.expandOne();
        trackInfoOut.m_sectors[i] = new hkpAgent1nSector();
        *trackInfoOut.m_sectors[i] = *curSector;
#line 825
        HK_ASSERT2(0xad7655dd, trackInfoOut.m_sectors[i]->m_bytesAllocated <= 512, "Sector corrupted.");
    }
    return HK_SUCCESS;
}

hkResult hkpSaveContactPointsUtil::deserialize1nTrack(hkpSerializedTrack1nInfo const & serializedTrack, hkpProcessCollisionInput const * input, hkArray<hkpAgent1nSector *> & sectorsOut)
{
#line 832
    HK_ASSERT2(0xad764aaa, sectorsOut.isEmpty(), "Output sectors are not empty.");
    sectorsOut.setSize(serializedTrack.m_sectors.getSize());
    for (int s = 0; s < serializedTrack.m_sectors.getSize(); ++s)
    {
        sectorsOut[s] = new hkpAgent1nSector();
        *sectorsOut[s] = *serializedTrack.m_sectors[s];
#line 840
        HK_ASSERT2(0xad7655dd, sectorsOut[s]->m_bytesAllocated <= 512, "Sector corrupted.");
    }
    for (int t = 0; t < serializedTrack.m_subTracks.getSize(); ++t)
    {
        hkpSerializedSubTrack1nInfo * subTrack = serializedTrack.m_subTracks[t];
        void * trackPtr = hkAddByteOffset(sectorsOut[subTrack->m_sectorIndex]->getBegin(), subTrack->m_offsetInSector);
        new (trackPtr) hkpAgent1nTrack();
        if (deserialize1nTrack(*subTrack, input, static_cast<hkpAgent1nTrack *>(trackPtr)->m_sectors) == HK_FAILURE)
        {
#line 851
            HK_ASSERT2(0xad8752dd, false, "Internal error / Unrecoverable error?");
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

hkpSerializedAgentNnEntry::SerializedAgentType hkpSaveContactPointsUtil::getSerializedAgentType(Agent3ProcessFunc process)
{
    if (process == hkBoxBoxAgent3::process)
    {
        return hkpSerializedAgentNnEntry::BOX_BOX_AGENT3;
    }
    else if (process == hkCapsuleTriangleAgent3::process)
    {
        return hkpSerializedAgentNnEntry::CAPSULE_TRIANGLE_AGENT3;
    }
    else if (process == hkPredGskAgent3::process)
    {
        return hkpSerializedAgentNnEntry::PRED_GSK_AGENT3;
    }
    else if (process == hkPredGskCylinderAgent3::process)
    {
        return hkpSerializedAgentNnEntry::PRED_GSK_CYLINDER_AGENT3;
    }
    else if (process == hkConvexListAgent3::process)
    {
        return hkpSerializedAgentNnEntry::CONVEX_LIST_AGENT3;
    }
    else if (process == hkListAgent3::process)
    {
        return hkpSerializedAgentNnEntry::LIST_AGENT3;
    }
    else if (process == hkBvTreeAgent3::process)
    {
        return hkpSerializedAgentNnEntry::BV_TREE_AGENT3;
    }
    else if (process == hkpCollectionCollectionAgent3::process)
    {
        return hkpSerializedAgentNnEntry::COLLECTION_COLLECTION_AGENT3;
    }
    else if (process == hkpCollectionAgent3::process)
    {
        return hkpSerializedAgentNnEntry::COLLECTION_AGENT3;
    }
    else
    {
        return hkpSerializedAgentNnEntry::INVALID_AGENT_TYPE;
    }
}
