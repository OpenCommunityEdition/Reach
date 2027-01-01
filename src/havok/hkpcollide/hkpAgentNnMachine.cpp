/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpAgentNnMachine.h"

#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkSweptTransformUtil.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpcollide/hkpSymmetricAgentLinearCast.h"
#include "havok/hkpcollide/hkpLinkedCollidable.h"
#include "havok/hkpcollide/hkpAgent3Bridge.h"
#include "havok/hkpcollide/hkpCollisionAgent.h"
#include "havok/hkpcollide/hkpTransformShapeClass.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include "havok/hkpdynamics/hkpWorld.h"

namespace hkVector4Util
{
    void rotatePoints(hkMatrix3 const &, hkVector4 const *, int, hkVector4 *);
}

hkMemoryAllocator::MemoryState hkGetOutOfMemoryState();

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMotionState.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"

hkMotionState::hkMotionState()
{
}

hkpCdBody::hkpCdBody(hkpCdBody const * parent, hkMotionState const * state)
{
    m_parent = parent;
    m_motion = state;
}

hkpAgent3Input::hkpAgent3Input() : m_bodyBInWorld(0)
{
}

hkpAgent3ProcessInput::hkpAgent3ProcessInput()
{
}

void hkAgentNnMachine_initInputAtTime(hkpAgent3Input & input, hkAgentNnMachineBodyTemp & temp, hkpAgent3Input & output)
{
    hkSweptTransformUtil::lerp2(input.m_bodyA->getMotionState()->getSweptTransform(), input.m_input->m_stepInfo.m_startTime, temp.m_transformA);
    hkSweptTransformUtil::lerp2(input.m_bodyB->getMotionState()->getSweptTransform(), input.m_input->m_stepInfo.m_startTime, temp.m_transformB);
    output.m_bodyA = &temp.m_bodyA;
    output.m_bodyB = &temp.m_bodyB;
    output.m_contactMgr = input.m_contactMgr;
    output.m_input = input.m_input;
    temp.m_bodyA.setShape(input.m_bodyA->getShape(), input.m_bodyA->getShapeKey());
    temp.m_bodyB.setShape(input.m_bodyB->getShape(), input.m_bodyB->getShapeKey());
    new (&temp.m_bodyA) hkpCdBody(input.m_bodyA, &temp.m_transformA);
    new (&temp.m_bodyB) hkpCdBody(input.m_bodyB, &temp.m_transformB);
    output.m_aTb.setMulInverseMul(temp.m_transformA, temp.m_transformB);
}

enum { HK_AGENT3_AGENT_SIZE = 128, HK_MAX_SHAPE_TYPE = 32, HK_MAX_COLLISION_QUALITIES = 8, HK_COLLIDABLE_QUALITY_MAX = 10 };

hkAgentNnMachineBodyTemp::hkAgentNnMachineBodyTemp()
{
}

hkArray<hkpLinkedCollidable::CollisionEntry> & hkpLinkedCollidable::getCollisionEntriesNonDeterministic()
{
    return m_collisionEntries;
}

hkArray<hkpLinkedCollidable::CollisionEntry> const & hkpLinkedCollidable::getCollisionEntriesNonDeterministic() const
{
    return m_collisionEntries;
}

int hkpAgentNnTrack::getSectorSize(int index) const
{
    if (index + 1 == m_sectors.getSize())
        return m_bytesUsedInLastSector;
    return sizeof(hkpAgentNnSector);
}

hkMultiThreadCheck & hkpSimulationIsland::getMultiThreadCheck() const
{
    return const_cast<hkMultiThreadCheck &>(m_multiThreadCheck);
}

hkpCollisionAgent * & hkAgent3Bridge::getChildAgent(void * data)
{
    return *static_cast<hkpCollisionAgent **>(data);
}

void * hkpCdBody::operator new(unsigned int n, void * ptr)
{
    if (n != sizeof(hkpCdBody) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1, "n == sizeof(hkpCdBody)",
        "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent/Collidable/hkpCdBody.h", 42))
        __debugbreak();
    return ptr;
}

float hkpCollisionInput::getTolerance() const
{
    return m_tolerance;
}

bool hkMemoryStateIsOutOfMemory(int)
{
    bool result = hkGetOutOfMemoryState() == 1;
    return result;
}

hkTransform & hkMotionState::getTransform()
{
    return m_transform;
}

hkQuaternion const & hkpTransformShape::getRotation() const
{
    return m_rotation;
}

hkpCollidableQualityType hkpCollidable::getQualityType() const
{
    return hkpCollidableQualityType(m_broadPhaseHandle.m_objectQualityType);
}

void hkpContactMgr::processContact(hkpCollidable const & a, hkpCollidable const & b, hkpProcessCollisionInput const & input, hkpProcessCollisionData & data)
{
    processContactImpl(a, b, input, data);
}

hkBool hkpProcessCollisionData::isEmpty() const
{
    return static_cast<hkpProcessCdPoint *>(m_firstFreeContactPoint) == m_contactPoints;
}

void hkpProcessCollisionOutput::reset()
{
    m_firstFreeContactPoint = m_contactPoints;
    m_toi.m_time = 3.40282e+38f;
    m_potentialContacts = HK_NULL;
}

template<> inline void hkDeallocateChunk<void>(void * ptr, int count, int)
{
    hkMemoryRouter::getInstance().heap().blockFree(ptr, count);
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Container/String/hkString.inl"
void hkString::memCpy16(void * dst, void const * src, int numQuads)
{
#line 219
    HK_ASSERT2(0xf021d445, (hkUlong(dst) & 0xf) == 0, "Unaligned address");
    HK_ASSERT2(0xf021d446, (hkUlong(src) & 0xf) == 0, "Unaligned address");
    hkUint32 const * source = static_cast<hkUint32 const *>(src);
    hkUint32 * destination = static_cast<hkUint32 *>(dst);
    for (int i = 0; i < numQuads; ++i)
    {
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
        destination[3] = source[3];
        destination += 4;
        source += 4;
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/hkpCollisionDispatcher.inl"

hkBool hkpCollisionDispatcher::getIsFlipped(hkpShapeType typeA, hkpShapeType typeB) const
{
#line 54
    HK_ASSERT2(0x76474747, unsigned(typeA) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE-1 << "]");
    HK_ASSERT2(0x1921f43f, unsigned(typeB) < HK_MAX_SHAPE_TYPE, "You can only access types between [0.." << HK_MAX_SHAPE_TYPE-1 << "]");
    int type = m_agent2Types[typeA][typeB];
    return m_agentFuncs[type].m_isFlipped;
}

int hkpCollisionDispatcher::getAgent3Type(hkpShapeType typeA, hkpShapeType typeB, int predictive) const
{
#line 129
    HK_ASSERT(0x614aca85, (int) typeA >= 0 && (int) typeA < HK_MAX_SHAPE_TYPE);
    HK_ASSERT(0x614aca85, (int) typeB >= 0 && (int) typeB < HK_MAX_SHAPE_TYPE);
    if (predictive)
        return m_agent3TypesPredictive[typeA][typeB];
    return m_agent3Types[typeA][typeB];
}

signed char hkpCollisionDispatcher::getCollisionQualityIndex(hkpCollidableQualityType a, hkpCollidableQualityType b)
{
#line 192
    HK_ASSERT2(0xf056aef3, unsigned(a) < HK_COLLIDABLE_QUALITY_MAX, "You can only use types between [0.." << HK_COLLIDABLE_QUALITY_MAX-1 << "]");
    HK_ASSERT2(0xf056aef4, unsigned(b) < HK_COLLIDABLE_QUALITY_MAX, "You can only use types between [0.." << HK_COLLIDABLE_QUALITY_MAX-1 << "]");
    return m_collisionQualityTable[a][b];
}

hkpCollisionQualityInfo * hkpCollisionDispatcher::getCollisionQualityInfo(signed char index)
{
#line 199
    HK_ASSERT2(0xf056aef4, unsigned(index) < HK_MAX_COLLISION_QUALITIES, "You can only use types between [0.." << HK_MAX_COLLISION_QUALITIES-1 << "]");
    return &m_collisionQualityInfo[index];
}

void * (*hkpCollisionDispatcher::getAgent3CreateFunc(int type))(hkpAgent3Input const &, hkpAgentEntry *, void *)
{
    return m_agent3Funcs[type].m_createFunc;
}

void * (*hkpCollisionDispatcher::getAgent3CleanupFunc(int type))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &)
{
    return m_agent3Funcs[type].m_cleanupFunc;
}

void (*hkpCollisionDispatcher::getAgent3SepNormalFunc(int type))(hkpAgent3Input const &, hkpAgentEntry *, void *, hkVector4 &)
{
    return m_agent3Funcs[type].m_sepNormalFunc;
}

hkAgent3::Symmetric hkpCollisionDispatcher::getAgent3Symmetric(int type)
{
    return m_agent3Funcs[type].m_symmetric;
}

hkpCollisionDispatcher::UpdateFilterFunc hkpCollisionDispatcher::getAgent3UpdateFilterFunc(int type) const
{
    return m_agent3Funcs[type].m_updateFilterFunc;
}

hkpCollisionDispatcher::InvalidateTimFunc hkpCollisionDispatcher::getAgent3InvalidateTimFunc(int type)
{
    return m_agent3Funcs[type].m_invalidateTimFunc;
}

hkpCollisionDispatcher::WarpTimeFunc hkpCollisionDispatcher::getAgent3WarpTimeFunc(int type)
{
    return m_agent3Funcs[type].m_warpTimeFunc;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Agent3\\Machine\\Nn\\hkpAgentNnMachine.cpp"
template<> void hkPadSpu<hkpCdBody const *>::operator=(hkpCdBody const * value)
{
    m_value = value;
}

template<> void hkPadSpu<hkpProcessCollisionInput const *>::operator=(hkpProcessCollisionInput const * value)
{
    m_value = value;
}

template<> void hkPadSpu<hkpContactMgr *>::operator=(hkpContactMgr * value)
{
    m_value = value;
}

template<> void hkPadSpu<hkpCollisionQualityInfo *>::operator=(hkpCollisionQualityInfo * value)
{
    m_value = value;
}

template<> void hkPadSpu<hkUint8>::operator=(hkUint8 value)
{
    m_value = value;
}

template<> void hkPadSpu<hkpProcessCdPoint *>::operator=(hkpProcessCdPoint * value)
{
    m_value = value;
}

template<> void hkPadSpu<hkpProcessCollisionOutput::PotentialInfo *>::operator=(hkpProcessCollisionOutput::PotentialInfo * value)
{
    m_value = value;
}

hkpAgentNnEntry * hkAgentNnMachine_AllocateEntry(hkpAgentNnTrack & track, int)
{
    hkpAgentNnSector * sector;
    hkpAgentNnEntry * current;
    if (track.m_bytesUsedInLastSector < sizeof(hkpAgentNnSector))
    {
        sector = track.m_sectors.back();
        current = hkAddByteOffset(sector->getBegin(), track.m_bytesUsedInLastSector);
        track.m_bytesUsedInLastSector += HK_AGENT3_AGENT_SIZE;
    }
    else
    {
        sector = static_cast<hkpAgentNnSector *>(hkAllocateChunk<void>(sizeof(hkpAgentNnSector), 40));
        current = sector->getBegin();
        track.m_sectors.pushBack(sector);
        track.m_bytesUsedInLastSector = HK_AGENT3_AGENT_SIZE;
    }
    return current;
}

hkpAgentNnEntry * hkAgentNnMachine_getLastEntry(hkpAgentNnTrack & track, int)
{
#line 45
    HK_ASSERT2(0xad000191, track.m_bytesUsedInLastSector, "Internal error: never have empty sectors");
    return hkAddByteOffset(track.m_sectors.back()->getBegin(), track.m_bytesUsedInLastSector - HK_AGENT3_AGENT_SIZE);
}

void hkAgentNnMachine_DeallocateLastEntry(hkpAgentNnTrack & track, int)
{
    track.m_bytesUsedInLastSector -= HK_AGENT3_AGENT_SIZE;
    if (track.m_bytesUsedInLastSector == 0)
    {
        hkpAgentNnSector * sector = track.m_sectors.back();
        track.m_sectors.popBack(1);
        hkDeallocateChunk<void>(sector, sizeof(hkpAgentNnSector), 40);
        track.m_bytesUsedInLastSector = sizeof(hkpAgentNnSector);
    }
    track.m_sectors.optimizeCapacity(4, 0);
}

extern "C" void hkAgentNnMachine_GetAgentType(hkpCdBody const & a, hkpCdBody const & b, hkpCollisionInput const & input, int & typeOut, int & flipOut)
{
    hkpCollisionDispatcher * dispatcher = input.m_dispatcher;
    hkpShapeType typeA = a.getShape()->getType();
    hkpShapeType shape = b.getShape()->getType();
    int type = dispatcher->getAgent3Type(typeA, shape, input.m_createPredictiveAgents);
    int state = dispatcher->getAgent3Symmetric(type) == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED;
    if (type == 1)
        state = dispatcher->getIsFlipped(typeA, shape);
    flipOut = state;
    if (state)
        type = dispatcher->getAgent3Type(shape, typeA, input.m_createPredictiveAgents);
    typeOut = type;
}

extern "C" hkpAgentNnEntry * hkAgentNnMachine_CreateAgent(hkpAgentNnTrack & track, hkpLinkedCollidable * a, hkpCdBody const * bodyA,
    hkpLinkedCollidable * b, hkpCdBody const * bodyB, hkUint8 transform, int type, hkpProcessCollisionInput & input, hkpContactMgr * mgr)
{
    hkpCollisionDispatcher * manager = input.m_dispatcher;
    int current = 0;
    hkpAgentNnEntry * result = hkAgentNnMachine_AllocateEntry(track, current);
    result->m_contactMgr = mgr;
    result->m_collidable[0] = a;
    result->m_collidable[1] = b;
    result->m_agentIndexOnCollidable[0] = hkUint16(a->getCollisionEntriesNonDeterministic().getSize());
    result->m_agentIndexOnCollidable[1] = hkUint16(b->getCollisionEntriesNonDeterministic().getSize());
    {
        hkpLinkedCollidable::CollisionEntry & first = a->getCollisionEntriesNonDeterministic().expandOne();
        hkpLinkedCollidable::CollisionEntry & second = b->getCollisionEntriesNonDeterministic().expandOne();
        first.m_agentEntry = result;
        second.m_agentEntry = result;
        first.m_partner = b;
        second.m_partner = a;
        void * address;
        hkpAgent3Input context;
        context.m_bodyA = bodyA;
        context.m_bodyB = bodyB;
        context.m_contactMgr = result->m_contactMgr;
        context.m_input = &input;
        hkMotionState const * source = bodyA->getMotionState();
        hkMotionState const * state = bodyB->getMotionState();
        context.m_aTb.setMulInverseMul(source->getTransform(), state->getTransform());
        hkpCollidableQualityType quality = a->getQualityType();
        hkpCollidableQualityType index = b->getQualityType();
        result->m_collisionQualityIndex = input.m_dispatcher->getCollisionQualityIndex(quality, index);
        input.m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(result->m_collisionQualityIndex);
        result->m_agentType = hkUint8(type);
        unsigned size;
        void * in_data;
        if (manager->getAgent3SepNormalFunc(type))
        {
            hkpAgentNnTimEntry * agent = static_cast<hkpAgentNnTimEntry *>(result);
            agent->m_streamCommand = hkAgent3::STREAM_CALL_WITH_TIM | transform;
            agent->m_timeOfSeparatingNormal = -1.0f;
            agent->m_separatingNormal.setZero4();
            in_data = agent + 1;
        }
        else
        {
            hkpAgentNnEntry * agent = result;
            agent->m_streamCommand = hkAgent3::STREAM_CALL | transform;
            in_data = agent + 1;
        }
        void * (*callback)(hkpAgent3Input const &, hkpAgentEntry *, void *) = manager->getAgent3CreateFunc(result->m_agentType);
        address = callback(context, result, in_data);
        size = hkGetByteOffset(result, address);
#line 310
        HK_ASSERT2(0xf0100404, size <= HK_AGENT3_AGENT_SIZE, "Your agent's initial size is too big");
        result->m_size = HK_AGENT3_AGENT_SIZE;
    }
    return result;
}

void hkAgentNnMachine_RelinkEntry(hkpAgentNnEntry * entry)
{
    hkpRigidBody * bodyA = hkGetRigidBody(entry->m_collidable[0]);
    hkpRigidBody * bodyB = hkGetRigidBody(entry->m_collidable[1]);
    hkMultiThreadCheck::accessCheckWithParent(bodyA->getWorld() ? &bodyA->getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, bodyA->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkMultiThreadCheck::accessCheckWithParent(bodyB->getWorld() ? &bodyB->getWorld()->getMultiThreadCheck() : HK_NULL,
        hkMultiThreadCheck::HK_ACCESS_RW, bodyB->getSimulationIsland()->getMultiThreadCheck(), hkMultiThreadCheck::HK_ACCESS_RW);
    hkUint16 idx0 = entry->m_agentIndexOnCollidable[0];
    hkUint16 idx1 = entry->m_agentIndexOnCollidable[1];
    entry->m_collidable[0]->getCollisionEntriesNonDeterministic()[idx0].m_agentEntry = entry;
    entry->m_collidable[1]->getCollisionEntriesNonDeterministic()[idx1].m_agentEntry = entry;
}

extern "C" bool hkAgentNnMachine_IsEntryOnTrack(hkpAgentNnTrack & track, hkpAgentNnEntry * entry)
{
    // Retail constructs the search flag but returns the result directly on either path.
    hkBool found(false);
    for (int i = 0; i < track.m_sectors.getSize(); ++i)
    {
        hkpAgentNnSector * sector = track.m_sectors[i];
        hkpAgentNnEntry * end = hkAddByteOffset(sector->getBegin(), track.getSectorSize(i));
        if (sector->getBegin() <= entry && entry < end)
            return true;
    }
    return false;
}

extern "C" void hkAgentNnMachine_InternalDeallocateEntry(hkpAgentNnTrack & track, hkpAgentNnEntry * entry)
{
#line 395
    HK_ASSERT2(0xf0ff0083, hkAgentNnMachine_IsEntryOnTrack(track, entry), "Internal Error: delallocating an entry from an incorrect track.");
    int trackType = entry->m_nnTrackType;
    hkpAgentNnEntry * last = hkAgentNnMachine_getLastEntry(track, trackType);
    if (entry != last)
    {
        hkString::memCpy16(entry, last, HK_AGENT3_AGENT_SIZE / 16);
        hkAgentNnMachine_RelinkEntry(entry);
    }
    hkAgentNnMachine_DeallocateLastEntry(track, trackType);
}

extern "C" hkpAgentNnEntry * hkAgentNnMachine_CopyAndRelinkAgentEntry(hkpAgentNnTrack & track, hkpAgentNnEntry * entry)
{
    hkpAgentNnEntry * copy = hkAgentNnMachine_AllocateEntry(track, entry->m_nnTrackType);
    hkString::memCpy16(copy, entry, HK_AGENT3_AGENT_SIZE / 16);
    hkAgentNnMachine_RelinkEntry(copy);
    return copy;
}

extern "C" void hkAgentNnMachine_AppendTrack(hkpAgentNnTrack & track, hkpAgentNnTrack & other)
{
    while (track.m_bytesUsedInLastSector != sizeof(hkpAgentNnSector) && other.m_sectors.getSize())
    {
        const int trackType = 0;
        hkpAgentNnEntry * entry = hkAgentNnMachine_getLastEntry(other, trackType);
        hkAgentNnMachine_CopyAndRelinkAgentEntry(track, entry);
        hkAgentNnMachine_DeallocateLastEntry(other, trackType);
    }
    if (other.m_sectors.getSize())
    {
        track.m_sectors.insertAt(track.m_sectors.getSize(), other.m_sectors.begin(), other.m_sectors.getSize());
        track.m_bytesUsedInLastSector = other.m_bytesUsedInLastSector;
        other.m_sectors.clear();
        other.m_bytesUsedInLastSector = sizeof(hkpAgentNnSector);
    }
}

extern "C" void hkAgentNnMachine_DestroyAgent(hkpAgentNnTrack & track, hkpAgentNnEntry * entry, hkpCollisionDispatcher * dispatcher, hkpConstraintOwner & owner)
{
    int command = entry->m_streamCommand;
    switch (command)
    {
    case hkAgent3::STREAM_CALL:
    case hkAgent3::STREAM_CALL_AGENT:
    case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(entry, sizeof(hkpAgentNnEntry));
            dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, entry->m_contactMgr, owner, dispatcher);
            break;
        }
    case hkAgent3::STREAM_CALL_WITH_TIM:
    case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(entry, sizeof(hkpAgentNnTimEntry));
            dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, entry->m_contactMgr, owner, dispatcher);
            break;
        }
    case hkAgent3::STREAM_NULL:
        break;
    default:
#line 346
        HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
    }

    for (int i = 0; i < 2; ++i)
    {
        hkpLinkedCollidable * collidable = entry->m_collidable[i];
        int current = entry->m_agentIndexOnCollidable[i];
        collidable->getCollisionEntriesNonDeterministic().removeAt(current);
        if (current < collidable->getCollisionEntriesNonDeterministic().getSize())
        {
            hkpAgentNnEntry * entry_pointer = collidable->getCollisionEntriesNonDeterministic()[current].m_agentEntry;
            int index = entry_pointer->m_collidable[0] != collidable;
            entry_pointer->m_agentIndexOnCollidable[index] = hkUint16(current);
        }
        collidable->getCollisionEntriesNonDeterministic().optimizeCapacity(4, 0);
    }
    hkAgentNnMachine_InternalDeallocateEntry(track, entry);
}

void hkAgentNnMachine_DestroyTrack(hkpAgentNnTrack & track, hkpCollisionDispatcher * dispatcher, hkpConstraintOwner & owner)
{
#line 655
    HK_ASSERT(0xf0ff0002, !track.m_sectors.getSize());
    while (track.m_sectors.getSize())
    {
        hkpAgentNnEntry * entry = hkAgentNnMachine_getLastEntry(track, 0);
        hkAgentNnMachine_DestroyAgent(track, entry, dispatcher, owner);
    }
}

extern "C" hkpAgentNnEntry * hkAgentNnMachine_FindAgent(hkpLinkedCollidable const * a, hkpLinkedCollidable const * b)
{
    hkpLinkedCollidable const * first;
    hkpLinkedCollidable const * second;
    if (a->getCollisionEntriesNonDeterministic().getSize() <= b->getCollisionEntriesNonDeterministic().getSize())
    {
        first = a;
        second = b;
    }
    else
    {
        first = b;
        second = a;
    }
    hkArray<hkpLinkedCollidable::CollisionEntry> const & entries = first->getCollisionEntriesNonDeterministic();
    int current;
    for (current = 0; current < entries.getSize(); ++current)
        if (entries[current].m_partner == second)
            return entries[current].m_agentEntry;
    return HK_NULL;
}

extern "C" void hkAgentNnMachine_AssertTrackValidity(hkpAgentNnTrack & track)
{
    int i = 0;
    while (i < track.m_sectors.getSize())
    {
        hkpAgentNnSector * component = track.m_sectors[i];
        hkpAgentNnEntry * entry = component->getBegin();
        ++i;
        hkpAgentNnEntry * end = i == track.m_sectors.getSize() ? hkAddByteOffset(entry, track.m_bytesUsedInLastSector) : component->getEnd();
        for (; entry < end; entry = hkAddByteOffset(entry, entry->m_size))
        {
            hkUint16 idx0 = entry->m_agentIndexOnCollidable[0];
            hkUint16 idx1 = entry->m_agentIndexOnCollidable[1];
#line 776
            HK_ASSERT(0xf0ff0084, entry->m_collidable[0]->getCollisionEntriesNonDeterministic()[idx0].m_agentEntry == entry);
            HK_ASSERT(0xf0ff0087, entry->m_collidable[1]->getCollisionEntriesNonDeterministic()[idx1].m_agentEntry == entry);
#line 780
            HK_ASSERT(0xf0ff0085, entry->m_collidable[0]->getCollisionEntriesNonDeterministic()[idx0].m_partner == entry->m_collidable[1]);
            HK_ASSERT(0xf0ff0086, entry->m_collidable[1]->getCollisionEntriesNonDeterministic()[idx1].m_partner == entry->m_collidable[0]);
            for (int side = 0; side < 2; ++side)
            {
                int agentPresent = 0;
                hkArray<hkpLinkedCollidable::CollisionEntry> & entries = entry->m_collidable[side]->getCollisionEntriesNonDeterministic();
                for (int j = 0; j < entries.getSize(); ++j)
                {
                    if (entries[j].m_agentEntry == entry)
                    {
#line 801
                        HK_ASSERT2(0xf0ff0002, !agentPresent, "Duplicated Pntr to an agent entry found");
                        agentPresent = 1;
                    }
                }
#line 805
                HK_ASSERT2(0xf0ff0004, agentPresent, "Cannot find an agent");
            }
        }
    }
}

extern "C" hkpCdBody const * hkAgentMachine_processTransformedShapes(hkpCdBody const * body, hkpCdBody * bodies,
    hkMotionState * motionStates, int numSlots, hkPadSpu<hkUint8> & flag)
{
    hkpShape const * current = body->m_shape;
    while (current->getType() == HK_SHAPE_TRANSFORM)
    {
#line 819
        HK_ASSERT2(0xad348329, numSlots, "Too many hkpTransformShapes in a row. The max supported number is 4. Will crash now.");
        hkpTransformShape const * transform = static_cast<hkpTransformShape const *>(current);
        hkMotionState const * parent = body->getMotionState();
        hkMotionState * child = motionStates;
        {
            hkTransform & thisT = child->getTransform();
            hkTransform const & aTb = parent->getTransform();
            hkTransform const & bTc = transform->getTransform();
#line 836
            HK_ASSERT(0x4763da71, &thisT != &aTb);
            hkVector4Util::rotatePoints(aTb.getRotation(), &bTc.getRotation().getColumn(0), 4, &thisT.getRotation().getColumn(0));
            thisT.getTranslation().add4(aTb.getTranslation());
        }
        {
            hkSweptTransform & destination = child->getSweptTransform();
            hkSweptTransform const & source = parent->getSweptTransform();
            destination.m_centerOfMass0 = source.m_centerOfMass0;
            destination.m_centerOfMass1 = source.m_centerOfMass1;
            destination.m_rotation0.setMul(source.m_rotation0, transform->getRotation());
            destination.m_rotation1.setMul(source.m_rotation1, transform->getRotation());
            destination.m_centerOfMassLocal._setTransformedInversePos(transform->getTransform(), source.m_centerOfMassLocal);
        }
        child->m_deltaAngle = parent->m_deltaAngle;
        child->m_objectRadius = parent->m_objectRadius;
        new (bodies) hkpCdBody(body, motionStates);
        bodies->setShape(transform->getChildShape(), 0);
        body = bodies;
        ++bodies;
        ++motionStates;
        current = body->m_shape;
        --numSlots;
        flag = hkAgent3::STREAM_TRANSFORM_FLAG;
    }
    return body;
}

extern "C" void hkAgentNnMachine_UpdateShapeCollectionFilter(hkpAgentNnEntry * entry, hkpCollisionInput const & input, hkpConstraintOwner & owner)
{
    hkpCdBody out_data[4];
    hkpCdBody local[4];
    hkMotionState current[4];
    hkMotionState motionStates[4];
    hkpCdBody const * body = entry->m_collidable[0];
    hkpCdBody const * target = entry->m_collidable[1];
    int command = entry->m_streamCommand;
    void * agentData;
dispatch:
    switch (command)
    {
    case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            hkPadSpu<hkUint8> transform(0);
            body = hkAgentMachine_processTransformedShapes(body, out_data, current, 4, transform);
            target = hkAgentMachine_processTransformedShapes(target, local, motionStates, 4, transform);
            command = hkUint8(command) & hkUint8(~hkAgent3::STREAM_TRANSFORM_FLAG);
            goto dispatch;
        }
    case hkAgent3::STREAM_CALL:
    case hkAgent3::STREAM_CALL_AGENT:
        agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnEntry));
        goto updateFilter;
    case hkAgent3::STREAM_CALL_WITH_TIM:
        agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnTimEntry));
    updateFilter:
        {
            hkpCollisionDispatcher::UpdateFilterFunc update = input.m_dispatcher->getAgent3UpdateFilterFunc(entry->m_agentType);
            if (update)
                update(entry, agentData, *body, *target, input, entry->m_contactMgr, owner);
            break;
        }
    case hkAgent3::STREAM_NULL:
        break;
    default:
#line 463
        HK_ASSERT2(0xf0000001, 0, "Unknown command in hkAgentNnMachine_UpdateShapeCollectionFilter");
    }
}

extern "C" void hkAgentNnMachine_InvalidateTimInAgent(hkpAgentNnEntry * entry, hkpCollisionInput const & input)
{
    int command = entry->m_streamCommand;
    switch (command)
    {
    case hkAgent3::STREAM_CALL:
    case hkAgent3::STREAM_CALL_AGENT:
    case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnEntry));
            hkpCollisionDispatcher::InvalidateTimFunc callback = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (callback)
                callback(entry, agentData, input);
            break;
        }
    case hkAgent3::STREAM_CALL_WITH_TIM:
    case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnTimEntry));
            hkpAgentNnTimEntry * record = static_cast<hkpAgentNnTimEntry *>(entry);
            record->m_timeOfSeparatingNormal = -1.0f;
            record->m_separatingNormal.setZero4();
            hkpCollisionDispatcher::InvalidateTimFunc callback = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (callback)
                callback(entry, agentData, input);
            break;
        }
    case hkAgent3::STREAM_NULL:
        break;
    default:
#line 509
        HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
    }
}

extern "C" void hkAgentNnMachine_WarpTimeInAgent(hkpAgentNnEntry * entry, float oldTime, float newTime, hkpCollisionInput const & input)
{
    int command = entry->m_streamCommand;
    switch (command)
    {
    case hkAgent3::STREAM_CALL:
    case hkAgent3::STREAM_CALL_AGENT:
    case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnEntry));
            hkpCollisionDispatcher::WarpTimeFunc callback = input.m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (callback)
                callback(entry, agentData, oldTime, newTime, input);
            break;
        }
    case hkAgent3::STREAM_CALL_WITH_TIM:
    case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(entry, sizeof(hkpAgentNnTimEntry));
            hkpAgentNnTimEntry * record = static_cast<hkpAgentNnTimEntry *>(entry);
            if (record->m_timeOfSeparatingNormal == oldTime)
                record->m_timeOfSeparatingNormal = newTime;
            else
                record->m_timeOfSeparatingNormal = -1.0f;
            hkpCollisionDispatcher::WarpTimeFunc callback = input.m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (callback)
                callback(entry, agentData, oldTime, newTime, input);
            break;
        }
    case hkAgent3::STREAM_NULL:
        break;
    default:
#line 558
        HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
    }
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Agent3/Machine/Nn/hkpAgentNnMachine.inl"
void hkAgentNnMachine_InlineProcessAgent(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & input,
    int & numTim, hkpProcessCollisionOutput & output, hkpContactMgr *)
{
    hkpCdBody const * body = entry->getCollidableA();
    hkpCdBody const * target = entry->getCollidableB();
    hkMotionState motionStatesB[4];
    hkMotionState motionStates[4];
    hkpCdBody cdBodiesB[4];
    hkpCdBody data[4];
    int command = entry->m_streamCommand;
dispatch:
    switch (command)
    {
    case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
    case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            hkPadSpu<hkUint8> transform(0);
            body = hkAgentMachine_processTransformedShapes(body, data, motionStates, 4, transform);
            target = hkAgentMachine_processTransformedShapes(target, cdBodiesB, motionStatesB, 4, transform);
            command = hkUint8(command) & hkUint8(~hkAgent3::STREAM_TRANSFORM_FLAG);
            goto dispatch;
        }
    case hkAgent3::STREAM_CALL_AGENT:
        {
            hkpAgentNnEntry * item = entry;
            void * agentData = item + 1;
            hkpCollisionAgent * source = hkAgent3Bridge::getChildAgent(agentData);
            source->processCollision(*body, *target, input, output);
            break;
        }
    case hkAgent3::STREAM_CALL:
        {
            hkpAgentNnEntry * item = entry;
            hkpAgent3ProcessInput parameters;
            parameters.m_bodyA = body;
            parameters.m_bodyB = target;
            parameters.m_contactMgr = entry->m_contactMgr;
            parameters.m_input = &input;
            hkMotionState const * source = parameters.m_bodyA->getMotionState();
            hkMotionState const * state = parameters.m_bodyB->getMotionState();
            hkSweptTransformUtil::calcTimInfo(*source, *state, parameters.m_input->m_stepInfo.m_deltaTime, parameters.m_linearTimInfo);
            parameters.m_aTb.setMulInverseMul(source->getTransform(), state->getTransform());
            void * agentData = item + 1;
            void * end = input.m_dispatcher->getAgent3ProcessFunc(entry->m_agentType)(parameters, entry, agentData, HK_NULL, output);
            unsigned size = hkGetByteOffset(entry, end);
#line 142
            HK_ASSERT2(0xf0436def, size <= HK_AGENT3_AGENT_SIZE, "Agent exceeding its size");
            break;
        }
    case hkAgent3::STREAM_CALL_WITH_TIM:
        {
            hkpAgentNnTimEntry * header = static_cast<hkpAgentNnTimEntry *>(entry);
            hkpAgent3ProcessInput argument;
            argument.m_bodyA = body;
            argument.m_bodyB = target;
            argument.m_contactMgr = entry->m_contactMgr;
            argument.m_input = &input;
            hkMotionState const * transform = argument.m_bodyA->getMotionState();
            hkMotionState const * current = argument.m_bodyB->getMotionState();
            hkSweptTransformUtil::calcTimInfo(*transform, *current, argument.m_input->m_stepInfo.m_deltaTime, argument.m_linearTimInfo);
            void * agentData = header + 1;
            float distAtT1;
            if (header->m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime.val())
            {
                hkpCollisionQualityInfo * quality = input.m_collisionQualityInfo;
                if (!quality->m_useContinuousPhysics.val())
                {
                    header->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                    distAtT1 = -3.40282e+38f;
                    header->m_separatingNormal.setZero4();
                    header->m_separatingNormal(3) = distAtT1;
                    goto processAgent;
                }
                {
                    hkAgentNnMachineBodyTemp temp;
                    hkpAgent3Input initial;
                    hkAgentNnMachine_initInputAtTime(argument, temp, initial);
                    input.m_dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(initial, header, agentData, header->m_separatingNormal);
                }
            }
            header->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
            {
                float tim = argument.m_linearTimInfo.dot4xyz1(header->m_separatingNormal);
                distAtT1 = header->m_separatingNormal(3) - tim;
            }
            if (distAtT1 >= input.getTolerance())
            {
                header->m_separatingNormal(3) = distAtT1;
                if (entry->m_numContactPoints)
                {
                    void * end = input.m_dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, agentData, argument.m_contactMgr, *output.m_constraintOwner.val());
                    unsigned size = hkGetByteOffset(entry, end);
#line 213
                    HK_ASSERT2(0xf0436df0, size <= HK_AGENT3_AGENT_SIZE, "Agent exceeding its size");
                }
                ++numTim;
                break;
            }
        processAgent:
            argument.m_distAtT1 = distAtT1;
            argument.m_aTb.setMulInverseMul(transform->getTransform(), current->getTransform());
            void * address = input.m_dispatcher->getAgent3ProcessFunc(entry->m_agentType)(argument, entry, agentData, &header->m_separatingNormal, output);
            unsigned size = hkGetByteOffset(entry, address);
#line 226
            HK_ASSERT2(0xf0436df0, size <= HK_AGENT3_AGENT_SIZE, "Agent exceeding its size");
            break;
        }
    case hkAgent3::STREAM_NULL:
        break;
    default:
#line 235
        HK_ASSERT2(0xf0de82ea, 0, "Unknown Stream Command in hkAgentNnMachine_ProcessAgent");
    }
}

extern "C" void hkAgentNnMachine_ProcessAgent(hkpAgentNnEntry * entry, hkpProcessCollisionInput const & input, hkpProcessCollisionOutput & output, hkpContactMgr * mgr)
{
    int numTim = 0;
    hkAgentNnMachine_InlineProcessAgent(entry, input, numTim, output, mgr);
}

extern "C" void hkAgentNnMachine_ProcessTrack(hkpConstraintOwner * owner, hkpAgentNnTrack & track, hkpProcessCollisionInput const & input)
{
    int numTim = 0;
    hkpProcessCollisionOutput output(owner);
    int iterator = 0;
    while (iterator < track.m_sectors.getSize())
    {
        hkpAgentNnSector * component = track.m_sectors[iterator];
        hkpAgentNnEntry * entry = component->getBegin();
        ++iterator;
        hkpAgentNnEntry * end = iterator == track.m_sectors.getSize() ? hkAddByteOffset(entry, track.m_bytesUsedInLastSector) : component->getEnd();
        for (; entry < end; entry = hkAddByteOffset(entry, entry->m_size))
        {
            hkpCollidable * first = entry->getCollidableA();
            hkpCollidable * second = entry->getCollidableB();
            output.reset();
            hkMath::prefetch128(entry->m_contactMgr);
            hkMath::prefetch128(hkAddByteOffset(entry, HK_AGENT3_AGENT_SIZE));
            hkAgentNnMachine_InlineProcessAgent(entry, input, numTim, output, entry->m_contactMgr);
            if (hkMemoryStateIsOutOfMemory(19))
                return;
            if (!output.isEmpty())
                entry->m_contactMgr->processContact(*first, *second, input, output);
        }
    }
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::AddValueCommand * command = reinterpret_cast<hkMonitorStream::AddValueCommand *>(stream.getEnd());
            command->m_commandAndMonitor = "MinumTim";
            command->m_value = float(numTim);
            stream.setEnd(reinterpret_cast<char *>(command + 1));
        }
    }
}

extern "C" void hkAgentNnMachine_TouchAgent(hkpAgentNnEntry *, hkpProcessCollisionInput const &)
{
    // The target saves both arguments and immediately returns.
}

/* ---------- private code */

/* ---------- reverse engineering */

// hkAgentNnMachine_GetAgentType;
// hkAgentNnMachine_CreateAgent;
// struct hkpAgentNnEntry * hkAgentNnMachine_AllocateEntry(struct hkpAgentNnTrack &, int);
// hkAgentNnMachine_DestroyAgent;
// hkAgentNnMachine_IsEntryOnTrack;
// hkAgentNnMachine_InternalDeallocateEntry;
// struct hkpAgentNnEntry * hkAgentNnMachine_getLastEntry(struct hkpAgentNnTrack &, int);
// void hkAgentNnMachine_RelinkEntry(struct hkpAgentNnEntry *);
// void hkAgentNnMachine_DeallocateLastEntry(struct hkpAgentNnTrack &, int);
// hkAgentNnMachine_UpdateShapeCollectionFilter;
// hkAgentNnMachine_InvalidateTimInAgent;
// hkAgentNnMachine_WarpTimeInAgent;
// hkAgentNnMachine_AppendTrack;
// hkAgentNnMachine_CopyAndRelinkAgentEntry;
// void hkAgentNnMachine_DestroyTrack(struct hkpAgentNnTrack &, class hkpCollisionDispatcher *, class hkpConstraintOwner &);
// hkAgentNnMachine_ProcessAgent;
// void hkAgentNnMachine_InlineProcessAgent(struct hkpAgentNnEntry *, struct hkpProcessCollisionInput const &, int &, struct hkpProcessCollisionOutput &, class hkpContactMgr *);
// void hkAgentNnMachine_initInputAtTime(struct hkpAgent3Input &, struct hkAgentNnMachineBodyTemp &, struct hkpAgent3Input &);
// hkAgentNnMachine_ProcessTrack;
// hkAgentNnMachine_FindAgent;
// hkAgentNnMachine_AssertTrackValidity;
// hkAgentMachine_processTransformedShapes;
// hkAgentNnMachine_TouchAgent;
// public: class hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator> & hkpLinkedCollidable::getCollisionEntriesNonDeterministic(void);
// public: hkpAgent3Input::hkpAgent3Input(void);
// public: int hkpAgentNnTrack::getSectorSize(int) const;
// public: static void hkString::memCpy16(void *, void const *, int);
// public: class hkMultiThreadCheck & hkpSimulationIsland::getMultiThreadCheck(void) const;
// public: hkMotionState::hkMotionState(void);
// public: hkSweptTransform::hkSweptTransform(void);
// class hkpCollisionAgent *& hkAgent3Bridge::getChildAgent(void *);
// public: static void * hkpCdBody::operator new(unsigned int, void *);
// public: hkpAgent3ProcessInput::hkpAgent3ProcessInput(void);
// public: hkAgentNnMachineBodyTemp::hkAgentNnMachineBodyTemp(void);
// public: float hkpCollisionInput::getTolerance(void) const;
// bool hkMemoryStateIsOutOfMemory(int);
// public: class hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator> const & hkpLinkedCollidable::getCollisionEntriesNonDeterministic(void) const;
// public: class hkBool hkpCollisionDispatcher::getIsFlipped(enum hkpShapeType, enum hkpShapeType) const;
// public: void * (* hkpCollisionDispatcher::getAgent3CreateFunc(int))(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *);
// public: void * (* hkpCollisionDispatcher::getAgent3CleanupFunc(int))(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &);
// public: void (* hkpCollisionDispatcher::getAgent3SepNormalFunc(int))(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *, class hkVector4&);
// public: enum hkAgent3::Symmetric hkpCollisionDispatcher::getAgent3Symmetric(int);
// public: int hkpCollisionDispatcher::getAgent3Type(enum hkpShapeType, enum hkpShapeType, int) const;
// public: void (* hkpCollisionDispatcher::getAgent3UpdateFilterFunc(int) const)(struct hkpAgentEntry *, void *, class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *, class hkpConstraintOwner &);
// public: class hkTransform & hkMotionState::getTransform(void);
// public: class hkQuaternion const & hkpTransformShape::getRotation(void) const;
// public: hkpCdBody::hkpCdBody(class hkpCdBody const *, class hkMotionState const *);
// public: void (* hkpCollisionDispatcher::getAgent3InvalidateTimFunc(int))(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &);
// public: void (* hkpCollisionDispatcher::getAgent3WarpTimeFunc(int))(struct hkpAgentEntry *, void *, float, float, struct hkpCollisionInput const &);
// public: void hkPadSpu<class hkpCdBody const *>::operator=(class hkpCdBody const *);
// public: signed char hkpCollisionDispatcher::getCollisionQualityIndex(enum hkpCollidableQualityType, enum hkpCollidableQualityType);
// public: class hkpCdBody const * hkPadSpu<class hkpCdBody const *>::operator class hkpCdBody const *(void) const;
// public: void hkPadSpu<struct hkpProcessCollisionInput const *>::operator=(struct hkpProcessCollisionInput const *);
// public: struct hkpProcessCollisionInput const * hkPadSpu<struct hkpProcessCollisionInput const *>::operator->(void) const;
// public: void hkPadSpu<class hkpContactMgr *>::operator=(class hkpContactMgr *);
// public: class hkpContactMgr * hkPadSpu<class hkpContactMgr *>::operator class hkpContactMgr *(void) const;
// public: struct hkpCollisionQualityInfo * hkpCollisionDispatcher::getCollisionQualityInfo(signed char);
// public: void hkPadSpu<struct hkpCollisionQualityInfo *>::operator=(struct hkpCollisionQualityInfo *);
// public: struct hkpCollisionQualityInfo * hkPadSpu<struct hkpCollisionQualityInfo *>::operator struct hkpCollisionQualityInfo *(void) const;
// public: void hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator>::optimizeCapacity(int, int);
// public: struct hkpLinkedCollidable::CollisionEntry & hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator>::expandOne(void);
// public: void hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator>::pushBack(struct hkpAgentNnSector *const &);
// public: void hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator>::insertAt(int, struct hkpAgentNnSector *const *, int);
// public: hkPadSpu<unsigned char>::hkPadSpu<unsigned char>(unsigned char);
// public: void hkPadSpu<unsigned char>::operator=(unsigned char);
// public: class hkpCdBody const * hkPadSpu<class hkpCdBody const *>::val(void) const;
// public: class hkpContactMgr * hkPadSpu<class hkpContactMgr *>::val(void) const;
// public: struct hkpCollisionQualityInfo * hkPadSpu<struct hkpCollisionQualityInfo *>::val(void) const;
// public: struct hkpLinkedCollidable::CollisionEntry & hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::operator[](int);
// public: void hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::_optimizeCapacity(class hkMemoryAllocator &, int, int);
// public: void hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::removeAt(int);
// public: struct hkpLinkedCollidable::CollisionEntry & hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::_expandOne(class hkMemoryAllocator &);
// public: enum hkpCollidableQualityType hkpCollidable::getQualityType(void) const;
// public: struct hkpAgentNnSector *& hkArrayBase<struct hkpAgentNnSector *>::back(void);
// public: void hkArrayBase<struct hkpAgentNnSector *>::clear(void);
// public: void hkArrayBase<struct hkpAgentNnSector *>::popBack(int);
// public: void hkArrayBase<struct hkpAgentNnSector *>::_pushBack(class hkMemoryAllocator &, struct hkpAgentNnSector *const &);
// public: void hkArrayBase<struct hkpAgentNnSector *>::_insertAt(class hkMemoryAllocator &, int, struct hkpAgentNnSector *const *, int);
// public: struct hkpAgentNnSector ** hkArrayBase<struct hkpAgentNnSector *>::begin(void);
// public: void hkInplaceArray<struct hkpAgentNnSector *, 1, struct hkContainerHeapAllocator>::optimizeCapacity(int, int);
// void * hkAllocateChunk<void>(int, int);
// void hkDeallocateChunk<void>(void *, int, int);
// public: static void hkArrayUtil::construct<struct hkpLinkedCollidable::CollisionEntry>(struct hkpLinkedCollidable::CollisionEntry *, int, struct hkTraitBool<0>);
// public: int hkArrayBase<struct hkpAgentNnSector *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkpAgentNnSector *>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkpAgentNnSector *const *, int);
// public: static void hkArrayUtil::destruct<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkpAgentNnSector *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkpAgentNnSector *>::_reserve(class hkMemoryAllocator &, int);
// public: static void hkArrayUtil::constructWithArray<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkpAgentNnSector *const *, struct hkTraitBool<1>);
// public: void hkpContactMgr::processContact(class hkpCollidable const &, class hkpCollidable const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionData &);
// public: class hkBool hkpProcessCollisionData::isEmpty(void) const;
// public: void hkpProcessCollisionOutput::reset(void);
// public: hkPadSpu<class hkpCdBody const *>::hkPadSpu<class hkpCdBody const *>(void);
// public: hkPadSpu<class hkpCdBody const *>::hkPadSpu<class hkpCdBody const *>(class hkpCdBody const *);
// public: hkPadSpu<struct hkpProcessCollisionInput const *>::hkPadSpu<struct hkpProcessCollisionInput const *>(void);
// public: hkPadSpu<class hkpContactMgr *>::hkPadSpu<class hkpContactMgr *>(void);
// public: void hkPadSpu<struct hkpProcessCdPoint *>::operator=(struct hkpProcessCdPoint *);
// public: void hkPadSpu<struct hkpProcessCollisionOutput::PotentialInfo *>::operator=(struct hkpProcessCollisionOutput::PotentialInfo *);

//hkAgentNnMachine_GetAgentType
//{
//    mangled_ppc("hkAgentNnMachine_GetAgentType");
//};

//hkAgentNnMachine_CreateAgent
//{
//    mangled_ppc("hkAgentNnMachine_CreateAgent");
//};

//struct hkpAgentNnEntry * hkAgentNnMachine_AllocateEntry(struct hkpAgentNnTrack &, int)
//{
//    mangled_ppc("?hkAgentNnMachine_AllocateEntry@@YAPAUhkpAgentNnEntry@@AAUhkpAgentNnTrack@@H@Z");
//};

//hkAgentNnMachine_DestroyAgent
//{
//    mangled_ppc("hkAgentNnMachine_DestroyAgent");
//};

//hkAgentNnMachine_IsEntryOnTrack
//{
//    mangled_ppc("hkAgentNnMachine_IsEntryOnTrack");
//};

//hkAgentNnMachine_InternalDeallocateEntry
//{
//    mangled_ppc("hkAgentNnMachine_InternalDeallocateEntry");
//};

//struct hkpAgentNnEntry * hkAgentNnMachine_getLastEntry(struct hkpAgentNnTrack &, int)
//{
//    mangled_ppc("?hkAgentNnMachine_getLastEntry@@YAPAUhkpAgentNnEntry@@AAUhkpAgentNnTrack@@H@Z");
//};

//void hkAgentNnMachine_RelinkEntry(struct hkpAgentNnEntry *)
//{
//    mangled_ppc("?hkAgentNnMachine_RelinkEntry@@YAXPAUhkpAgentNnEntry@@@Z");
//};

//void hkAgentNnMachine_DeallocateLastEntry(struct hkpAgentNnTrack &, int)
//{
//    mangled_ppc("?hkAgentNnMachine_DeallocateLastEntry@@YAXAAUhkpAgentNnTrack@@H@Z");
//};

//hkAgentNnMachine_UpdateShapeCollectionFilter
//{
//    mangled_ppc("hkAgentNnMachine_UpdateShapeCollectionFilter");
//};

//hkAgentNnMachine_InvalidateTimInAgent
//{
//    mangled_ppc("hkAgentNnMachine_InvalidateTimInAgent");
//};

//hkAgentNnMachine_WarpTimeInAgent
//{
//    mangled_ppc("hkAgentNnMachine_WarpTimeInAgent");
//};

//hkAgentNnMachine_AppendTrack
//{
//    mangled_ppc("hkAgentNnMachine_AppendTrack");
//};

//hkAgentNnMachine_CopyAndRelinkAgentEntry
//{
//    mangled_ppc("hkAgentNnMachine_CopyAndRelinkAgentEntry");
//};

//void hkAgentNnMachine_DestroyTrack(struct hkpAgentNnTrack &, class hkpCollisionDispatcher *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?hkAgentNnMachine_DestroyTrack@@YAXAAUhkpAgentNnTrack@@PAVhkpCollisionDispatcher@@AAVhkpConstraintOwner@@@Z");
//};

//hkAgentNnMachine_ProcessAgent
//{
//    mangled_ppc("hkAgentNnMachine_ProcessAgent");
//};

//void hkAgentNnMachine_InlineProcessAgent(struct hkpAgentNnEntry *, struct hkpProcessCollisionInput const &, int &, struct hkpProcessCollisionOutput &, class hkpContactMgr *)
//{
//    mangled_ppc("?hkAgentNnMachine_InlineProcessAgent@@YAXPAUhkpAgentNnEntry@@ABUhkpProcessCollisionInput@@AAHAAUhkpProcessCollisionOutput@@PAVhkpContactMgr@@@Z");
//};

//void hkAgentNnMachine_initInputAtTime(struct hkpAgent3Input &, struct hkAgentNnMachineBodyTemp &, struct hkpAgent3Input &)
//{
//    mangled_ppc("?hkAgentNnMachine_initInputAtTime@@YAXAAUhkpAgent3Input@@AAUhkAgentNnMachineBodyTemp@@0@Z");
//};

//hkAgentNnMachine_ProcessTrack
//{
//    mangled_ppc("hkAgentNnMachine_ProcessTrack");
//};

//hkAgentNnMachine_FindAgent
//{
//    mangled_ppc("hkAgentNnMachine_FindAgent");
//};

//hkAgentNnMachine_AssertTrackValidity
//{
//    mangled_ppc("hkAgentNnMachine_AssertTrackValidity");
//};

//hkAgentMachine_processTransformedShapes
//{
//    mangled_ppc("hkAgentMachine_processTransformedShapes");
//};

//hkAgentNnMachine_TouchAgent
//{
//    mangled_ppc("hkAgentNnMachine_TouchAgent");
//};

//public: class hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator> & hkpLinkedCollidable::getCollisionEntriesNonDeterministic(void)
//{
//    mangled_ppc("?getCollisionEntriesNonDeterministic@hkpLinkedCollidable@@QAAAAV?$hkArray@UCollisionEntry@hkpLinkedCollidable@@UhkContainerHeapAllocator@@@@XZ");
//};

//public: hkpAgent3Input::hkpAgent3Input(void)
//{
//    mangled_ppc("??0hkpAgent3Input@@QAA@XZ");
//};

//public: int hkpAgentNnTrack::getSectorSize(int) const
//{
//    mangled_ppc("?getSectorSize@hkpAgentNnTrack@@QBAHH@Z");
//};

//public: static void hkString::memCpy16(void *, void const *, int)
//{
//    mangled_ppc("?memCpy16@hkString@@SAXPAXPBXH@Z");
//};

//public: class hkMultiThreadCheck & hkpSimulationIsland::getMultiThreadCheck(void) const
//{
//    mangled_ppc("?getMultiThreadCheck@hkpSimulationIsland@@QBAAAVhkMultiThreadCheck@@XZ");
//};

//public: hkMotionState::hkMotionState(void)
//{
//    mangled_ppc("??0hkMotionState@@QAA@XZ");
//};

//public: hkSweptTransform::hkSweptTransform(void)
//{
//    mangled_ppc("??0hkSweptTransform@@QAA@XZ");
//};

//class hkpCollisionAgent *& hkAgent3Bridge::getChildAgent(void *)
//{
//    mangled_ppc("?getChildAgent@hkAgent3Bridge@@YAAAPAVhkpCollisionAgent@@PAX@Z");
//};

//public: static void * hkpCdBody::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2hkpCdBody@@SAPAXIPAX@Z");
//};

//public: hkpAgent3ProcessInput::hkpAgent3ProcessInput(void)
//{
//    mangled_ppc("??0hkpAgent3ProcessInput@@QAA@XZ");
//};

//public: hkAgentNnMachineBodyTemp::hkAgentNnMachineBodyTemp(void)
//{
//    mangled_ppc("??0hkAgentNnMachineBodyTemp@@QAA@XZ");
//};

//public: float hkpCollisionInput::getTolerance(void) const
//{
//    mangled_ppc("?getTolerance@hkpCollisionInput@@QBAMXZ");
//};

//bool hkMemoryStateIsOutOfMemory(int)
//{
//    mangled_ppc("?hkMemoryStateIsOutOfMemory@@YA_NH@Z");
//};

//public: class hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator> const & hkpLinkedCollidable::getCollisionEntriesNonDeterministic(void) const
//{
//    mangled_ppc("?getCollisionEntriesNonDeterministic@hkpLinkedCollidable@@QBAABV?$hkArray@UCollisionEntry@hkpLinkedCollidable@@UhkContainerHeapAllocator@@@@XZ");
//};

//public: class hkBool hkpCollisionDispatcher::getIsFlipped(enum hkpShapeType, enum hkpShapeType) const
//{
//    mangled_ppc("?getIsFlipped@hkpCollisionDispatcher@@QBA?AVhkBool@@W4hkpShapeType@@0@Z");
//};

//public: void * (* hkpCollisionDispatcher::getAgent3CreateFunc(int))(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *)
//{
//    mangled_ppc("?getAgent3CreateFunc@hkpCollisionDispatcher@@QAAP6APAXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAX@ZH@Z");
//};

//public: void * (* hkpCollisionDispatcher::getAgent3CleanupFunc(int))(struct hkpAgentEntry *, void *, class hkpContactMgr *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?getAgent3CleanupFunc@hkpCollisionDispatcher@@QAAP6APAXPAUhkpAgentEntry@@PAXPAVhkpContactMgr@@AAVhkpConstraintOwner@@@ZH@Z");
//};

//public: void (* hkpCollisionDispatcher::getAgent3SepNormalFunc(int))(struct hkpAgent3Input const &, struct hkpAgentEntry *, void *, class hkVector4&)
//{
//    mangled_ppc("?getAgent3SepNormalFunc@hkpCollisionDispatcher@@QAAP6AXABUhkpAgent3Input@@PAUhkpAgentEntry@@PAXAAVhkVector4@@@ZH@Z");
//};

//public: enum hkAgent3::Symmetric hkpCollisionDispatcher::getAgent3Symmetric(int)
//{
//    mangled_ppc("?getAgent3Symmetric@hkpCollisionDispatcher@@QAA?AW4Symmetric@hkAgent3@@H@Z");
//};

//public: int hkpCollisionDispatcher::getAgent3Type(enum hkpShapeType, enum hkpShapeType, int) const
//{
//    mangled_ppc("?getAgent3Type@hkpCollisionDispatcher@@QBAHW4hkpShapeType@@0H@Z");
//};

//public: void (* hkpCollisionDispatcher::getAgent3UpdateFilterFunc(int) const)(struct hkpAgentEntry *, void *, class hkpCdBody const &, class hkpCdBody const &, struct hkpCollisionInput const &, class hkpContactMgr *, class hkpConstraintOwner &)
//{
//    mangled_ppc("?getAgent3UpdateFilterFunc@hkpCollisionDispatcher@@QBAP6AXPAUhkpAgentEntry@@PAXABVhkpCdBody@@2ABUhkpCollisionInput@@PAVhkpContactMgr@@AAVhkpConstraintOwner@@@ZH@Z");
//};

//public: class hkTransform & hkMotionState::getTransform(void)
//{
//    mangled_ppc("?getTransform@hkMotionState@@QAAAAVhkTransform@@XZ");
//};

//public: class hkQuaternion const & hkpTransformShape::getRotation(void) const
//{
//    mangled_ppc("?getRotation@hkpTransformShape@@QBAABVhkQuaternion@@XZ");
//};

//public: hkpCdBody::hkpCdBody(class hkpCdBody const *, class hkMotionState const *)
//{
//    mangled_ppc("??0hkpCdBody@@QAA@PBV0@PBVhkMotionState@@@Z");
//};

//public: void (* hkpCollisionDispatcher::getAgent3InvalidateTimFunc(int))(struct hkpAgentEntry *, void *, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?getAgent3InvalidateTimFunc@hkpCollisionDispatcher@@QAAP6AXPAUhkpAgentEntry@@PAXABUhkpCollisionInput@@@ZH@Z");
//};

//public: void (* hkpCollisionDispatcher::getAgent3WarpTimeFunc(int))(struct hkpAgentEntry *, void *, float, float, struct hkpCollisionInput const &)
//{
//    mangled_ppc("?getAgent3WarpTimeFunc@hkpCollisionDispatcher@@QAAP6AXPAUhkpAgentEntry@@PAXMMABUhkpCollisionInput@@@ZH@Z");
//};

//public: void hkPadSpu<class hkpCdBody const *>::operator=(class hkpCdBody const *)
//{
//    mangled_ppc("??4?$hkPadSpu@PBVhkpCdBody@@@@QAAXPBVhkpCdBody@@@Z");
//};

//public: signed char hkpCollisionDispatcher::getCollisionQualityIndex(enum hkpCollidableQualityType, enum hkpCollidableQualityType)
//{
//    mangled_ppc("?getCollisionQualityIndex@hkpCollisionDispatcher@@QAACW4hkpCollidableQualityType@@0@Z");
//};

//public: class hkpCdBody const * hkPadSpu<class hkpCdBody const *>::operator class hkpCdBody const *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PBVhkpCdBody@@@@QBAPBVhkpCdBody@@XZ");
//};

//public: void hkPadSpu<struct hkpProcessCollisionInput const *>::operator=(struct hkpProcessCollisionInput const *)
//{
//    mangled_ppc("??4?$hkPadSpu@PBUhkpProcessCollisionInput@@@@QAAXPBUhkpProcessCollisionInput@@@Z");
//};

//public: struct hkpProcessCollisionInput const * hkPadSpu<struct hkpProcessCollisionInput const *>::operator->(void) const
//{
//    mangled_ppc("??C?$hkPadSpu@PBUhkpProcessCollisionInput@@@@QBAPBUhkpProcessCollisionInput@@XZ");
//};

//public: void hkPadSpu<class hkpContactMgr *>::operator=(class hkpContactMgr *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAVhkpContactMgr@@@@QAAXPAVhkpContactMgr@@@Z");
//};

//public: class hkpContactMgr * hkPadSpu<class hkpContactMgr *>::operator class hkpContactMgr *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAVhkpContactMgr@@@@QBAPAVhkpContactMgr@@XZ");
//};

//public: struct hkpCollisionQualityInfo * hkpCollisionDispatcher::getCollisionQualityInfo(signed char)
//{
//    mangled_ppc("?getCollisionQualityInfo@hkpCollisionDispatcher@@QAAPAUhkpCollisionQualityInfo@@C@Z");
//};

//public: void hkPadSpu<struct hkpCollisionQualityInfo *>::operator=(struct hkpCollisionQualityInfo *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAUhkpCollisionQualityInfo@@@@QAAXPAUhkpCollisionQualityInfo@@@Z");
//};

//public: struct hkpCollisionQualityInfo * hkPadSpu<struct hkpCollisionQualityInfo *>::operator struct hkpCollisionQualityInfo *(void) const
//{
//    mangled_ppc("??B?$hkPadSpu@PAUhkpCollisionQualityInfo@@@@QBAPAUhkpCollisionQualityInfo@@XZ");
//};

//public: void hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator>::optimizeCapacity(int, int)
//{
//    mangled_ppc("?optimizeCapacity@?$hkArray@UCollisionEntry@hkpLinkedCollidable@@UhkContainerHeapAllocator@@@@QAAXHH@Z");
//};

//public: struct hkpLinkedCollidable::CollisionEntry & hkArray<struct hkpLinkedCollidable::CollisionEntry, struct hkContainerHeapAllocator>::expandOne(void)
//{
//    mangled_ppc("?expandOne@?$hkArray@UCollisionEntry@hkpLinkedCollidable@@UhkContainerHeapAllocator@@@@QAAAAUCollisionEntry@hkpLinkedCollidable@@XZ");
//};

//public: void hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator>::pushBack(struct hkpAgentNnSector *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUhkpAgentNnSector@@UhkContainerHeapAllocator@@@@QAAXABQAUhkpAgentNnSector@@@Z");
//};

//public: void hkArray<struct hkpAgentNnSector *, struct hkContainerHeapAllocator>::insertAt(int, struct hkpAgentNnSector *const *, int)
//{
//    mangled_ppc("?insertAt@?$hkArray@PAUhkpAgentNnSector@@UhkContainerHeapAllocator@@@@QAAXHPBQAUhkpAgentNnSector@@H@Z");
//};

//public: hkPadSpu<unsigned char>::hkPadSpu<unsigned char>(unsigned char)
//{
//    mangled_ppc("??0?$hkPadSpu@E@@QAA@E@Z");
//};

//public: void hkPadSpu<unsigned char>::operator=(unsigned char)
//{
//    mangled_ppc("??4?$hkPadSpu@E@@QAAXE@Z");
//};

//public: class hkpCdBody const * hkPadSpu<class hkpCdBody const *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PBVhkpCdBody@@@@QBAPBVhkpCdBody@@XZ");
//};

//public: class hkpContactMgr * hkPadSpu<class hkpContactMgr *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAVhkpContactMgr@@@@QBAPAVhkpContactMgr@@XZ");
//};

//public: struct hkpCollisionQualityInfo * hkPadSpu<struct hkpCollisionQualityInfo *>::val(void) const
//{
//    mangled_ppc("?val@?$hkPadSpu@PAUhkpCollisionQualityInfo@@@@QBAPAUhkpCollisionQualityInfo@@XZ");
//};

//public: struct hkpLinkedCollidable::CollisionEntry & hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@UCollisionEntry@hkpLinkedCollidable@@@@QAAAAUCollisionEntry@hkpLinkedCollidable@@H@Z");
//};

//public: void hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::_optimizeCapacity(class hkMemoryAllocator &, int, int)
//{
//    mangled_ppc("?_optimizeCapacity@?$hkArrayBase@UCollisionEntry@hkpLinkedCollidable@@@@QAAXAAVhkMemoryAllocator@@HH@Z");
//};

//public: void hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::removeAt(int)
//{
//    mangled_ppc("?removeAt@?$hkArrayBase@UCollisionEntry@hkpLinkedCollidable@@@@QAAXH@Z");
//};

//public: struct hkpLinkedCollidable::CollisionEntry & hkArrayBase<struct hkpLinkedCollidable::CollisionEntry>::_expandOne(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_expandOne@?$hkArrayBase@UCollisionEntry@hkpLinkedCollidable@@@@QAAAAUCollisionEntry@hkpLinkedCollidable@@AAVhkMemoryAllocator@@@Z");
//};

//public: enum hkpCollidableQualityType hkpCollidable::getQualityType(void) const
//{
//    mangled_ppc("?getQualityType@hkpCollidable@@QBA?AW4hkpCollidableQualityType@@XZ");
//};

//public: struct hkpAgentNnSector *& hkArrayBase<struct hkpAgentNnSector *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAAAPAUhkpAgentNnSector@@XZ");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXXZ");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::_pushBack(class hkMemoryAllocator &, struct hkpAgentNnSector *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXAAVhkMemoryAllocator@@ABQAUhkpAgentNnSector@@@Z");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::_insertAt(class hkMemoryAllocator &, int, struct hkpAgentNnSector *const *, int)
//{
//    mangled_ppc("?_insertAt@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXAAVhkMemoryAllocator@@HPBQAUhkpAgentNnSector@@H@Z");
//};

//public: struct hkpAgentNnSector ** hkArrayBase<struct hkpAgentNnSector *>::begin(void)
//{
//    mangled_ppc("?begin@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAPAPAUhkpAgentNnSector@@XZ");
//};

//public: void hkInplaceArray<struct hkpAgentNnSector *, 1, struct hkContainerHeapAllocator>::optimizeCapacity(int, int)
//{
//    mangled_ppc("?optimizeCapacity@?$hkInplaceArray@PAUhkpAgentNnSector@@$00UhkContainerHeapAllocator@@@@QAAXHH@Z");
//};

//void * hkAllocateChunk<void>(int, int)
//{
//    mangled_ppc("??$hkAllocateChunk@X@@YAPAXHH@Z");
//};

//void hkDeallocateChunk<void>(void *, int, int)
//{
//    mangled_ppc("??$hkDeallocateChunk@X@@YAXPAXHH@Z");
//};

//public: static void hkArrayUtil::construct<struct hkpLinkedCollidable::CollisionEntry>(struct hkpLinkedCollidable::CollisionEntry *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@UCollisionEntry@hkpLinkedCollidable@@@hkArrayUtil@@SAXPAUCollisionEntry@hkpLinkedCollidable@@HU?$hkTraitBool@$0A@@@@Z");
//};

//public: int hkArrayBase<struct hkpAgentNnSector *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUhkpAgentNnSector@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::_spliceInto(class hkMemoryAllocator &, int, int, struct hkpAgentNnSector *const *, int)
//{
//    mangled_ppc("?_spliceInto@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXAAVhkMemoryAllocator@@HHPBQAUhkpAgentNnSector@@H@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUhkpAgentNnSector@@@hkArrayUtil@@SAXPAPAUhkpAgentNnSector@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkpAgentNnSector *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUhkpAgentNnSector@@@hkArrayUtil@@SAXPAPAUhkpAgentNnSector@@HABQAU1@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkpAgentNnSector *>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@PAUhkpAgentNnSector@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: static void hkArrayUtil::constructWithArray<struct hkpAgentNnSector *>(struct hkpAgentNnSector **, int, struct hkpAgentNnSector *const *, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithArray@PAUhkpAgentNnSector@@@hkArrayUtil@@SAXPAPAUhkpAgentNnSector@@HPBQAU1@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkpContactMgr::processContact(class hkpCollidable const &, class hkpCollidable const &, struct hkpProcessCollisionInput const &, struct hkpProcessCollisionData &)
//{
//    mangled_ppc("?processContact@hkpContactMgr@@QAAXABVhkpCollidable@@0ABUhkpProcessCollisionInput@@AAUhkpProcessCollisionData@@@Z");
//};

//public: class hkBool hkpProcessCollisionData::isEmpty(void) const
//{
//    mangled_ppc("?isEmpty@hkpProcessCollisionData@@QBA?AVhkBool@@XZ");
//};

//public: void hkpProcessCollisionOutput::reset(void)
//{
//    mangled_ppc("?reset@hkpProcessCollisionOutput@@QAAXXZ");
//};

//public: hkPadSpu<class hkpCdBody const *>::hkPadSpu<class hkpCdBody const *>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PBVhkpCdBody@@@@QAA@XZ");
//};

//public: hkPadSpu<class hkpCdBody const *>::hkPadSpu<class hkpCdBody const *>(class hkpCdBody const *)
//{
//    mangled_ppc("??0?$hkPadSpu@PBVhkpCdBody@@@@QAA@PBVhkpCdBody@@@Z");
//};

//public: hkPadSpu<struct hkpProcessCollisionInput const *>::hkPadSpu<struct hkpProcessCollisionInput const *>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PBUhkpProcessCollisionInput@@@@QAA@XZ");
//};

//public: hkPadSpu<class hkpContactMgr *>::hkPadSpu<class hkpContactMgr *>(void)
//{
//    mangled_ppc("??0?$hkPadSpu@PAVhkpContactMgr@@@@QAA@XZ");
//};

//public: void hkPadSpu<struct hkpProcessCdPoint *>::operator=(struct hkpProcessCdPoint *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAUhkpProcessCdPoint@@@@QAAXPAUhkpProcessCdPoint@@@Z");
//};

//public: void hkPadSpu<struct hkpProcessCollisionOutput::PotentialInfo *>::operator=(struct hkpProcessCollisionOutput::PotentialInfo *)
//{
//    mangled_ppc("??4?$hkPadSpu@PAUPotentialInfo@hkpProcessCollisionOutput@@@@QAAXPAUPotentialInfo@hkpProcessCollisionOutput@@@Z");
//};

