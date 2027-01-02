#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkpcollide/hkpAgent1nMachineProcess.h"
#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkbase/hkVector4Util.h"

#define __FILE_HAVOK__ ".\\Agent3\\Machine\\1n\\hkpAgent1nMachine.cpp"

bool hkShapeKeyPair::operator==(hkShapeKeyPair const & pair) const
{
    return m_keyB == pair.m_keyB && m_keyA == pair.m_keyA;
}

void * hkpAgent1nSector::getEndOfCapacity()
{
    return m_data + NET_SECTOR_SIZE;
}

int hkpAgent1nSector::getCapacity()
{
    return NET_SECTOR_SIZE;
}

hkpCollisionDispatcher::PointFunc hkpCollisionDispatcher::getAgent3RemovePointFunc(int type)
{
    return m_agent3Funcs[type].m_removePointFunc;
}

hkpCollisionDispatcher::PointFunc hkpCollisionDispatcher::getAgent3CommitPotentialFunc(int type)
{
    return m_agent3Funcs[type].m_commitPotentialFunc;
}

hkpCollisionDispatcher::PointFunc hkpCollisionDispatcher::getAgent3CreateZombieFunc(int type)
{
    return m_agent3Funcs[type].m_createZombieFunc;
}

extern "C" void hkAgent1nMachine_InvalidateTim(hkpAgent1nTrack * track, hkpCollisionInput const & input)
{
    int nextSector;
    hkpAgent1nSector * readSector = track->m_sectors[0];
    void * currentData = readSector->getBegin();
    void * readEnd = readSector->getEnd();
    nextSector = 1;
    for (;;)
    {
        hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentData);
        int command = entry->m_streamCommand;
        switch (command)
        {
        case hkAgent3::STREAM_CALL:
        case hkAgent3::STREAM_CALL_FLIPPED:
        case hkAgent3::STREAM_CALL_AGENT:
        case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineEntry));
            currentData = hkAddByteOffset(currentData, entry->m_size);
            hkpCollisionDispatcher::InvalidateTimFunc func = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (func)
            {
                func(entry, data, input);
            }
            break;
        }
        case hkAgent3::STREAM_CALL_WITH_TIM:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
        case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineTimEntry));
            hkpAgent1nMachineTimEntry * timEntry = static_cast<hkpAgent1nMachineTimEntry *>(currentData);
            timEntry->m_timeOfSeparatingNormal = -1.0f;
            timEntry->m_separatingNormal.setZero4();
            currentData = hkAddByteOffset(currentData, entry->m_size);
            hkpCollisionDispatcher::InvalidateTimFunc func = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (func)
            {
                func(entry, agentData, input);
            }
            break;
        }
        case hkAgent3::STREAM_NULL:
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        case hkAgent3::STREAM_END:
            return;
        default:
#line 216
            HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
        }
        if (currentData >= readEnd)
        {
            readSector = track->m_sectors[nextSector++];
            currentData = readSector->getBegin();
            readEnd = readSector->getEnd();
        }
    }
}

extern "C" void hkAgent1nMachine_WarpTime(hkpAgent1nTrack * track, float oldTime, float newTime, hkpCollisionInput const & input)
{
    int nextSector;
    hkpAgent1nSector * readSector = track->m_sectors[0];
    void * currentData = readSector->getBegin();
    void * readEnd = readSector->getEnd();
    nextSector = 1;
    for (;;)
    {
        hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentData);
        int command = entry->m_streamCommand;
        switch (command)
        {
        case hkAgent3::STREAM_CALL:
        case hkAgent3::STREAM_CALL_FLIPPED:
        case hkAgent3::STREAM_CALL_AGENT:
        case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineEntry));
            currentData = hkAddByteOffset(currentData, entry->m_size);
            hkpCollisionDispatcher::WarpTimeFunc func = input.m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (func)
            {
                func(entry, data, oldTime, newTime, input);
            }
            break;
        }
        case hkAgent3::STREAM_CALL_WITH_TIM:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
        case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * agentData = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineTimEntry));
            hkpAgent1nMachineTimEntry * timEntry = static_cast<hkpAgent1nMachineTimEntry *>(currentData);
            if (timEntry->m_timeOfSeparatingNormal == oldTime)
            {
                timEntry->m_timeOfSeparatingNormal = newTime;
            }
            else
            {
                timEntry->m_timeOfSeparatingNormal = -1.0f;
            }
            currentData = hkAddByteOffset(currentData, entry->m_size);
            hkpCollisionDispatcher::WarpTimeFunc func = input.m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (func)
            {
                func(entry, agentData, oldTime, newTime, input);
            }
            break;
        }
        case hkAgent3::STREAM_NULL:
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        case hkAgent3::STREAM_END:
            return;
        default:
#line 303
            HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
        }
        if (currentData >= readEnd)
        {
            readSector = track->m_sectors[nextSector];
            currentData = readSector->getBegin();
            readEnd = readSector->getEnd();
            ++nextSector;
        }
    }
}

extern "C" void hkAgent1nMachine_Destroy(hkpAgent1nTrack * track, hkpCollisionDispatcher * dispatcher, hkpContactMgr * mgr, hkpConstraintOwner & owner)
{
    hkpAgent1nSector ** sectors = track->m_sectors.begin();
    hkpAgent1nSector * readSector = sectors[0];
    void * currentData = readSector->getBegin();
    void * readEnd = readSector->getEnd();
    int nextSectorIndex = 0;
    for (;;)
    {
        hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentData);
        int command = entry->m_streamCommand;
        switch (command)
        {
        case hkAgent3::STREAM_CALL:
        case hkAgent3::STREAM_CALL_FLIPPED:
        case hkAgent3::STREAM_CALL_AGENT:
        case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineEntry));
            currentData = hkAddByteOffset(currentData, entry->m_size);
            dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, mgr, owner, dispatcher);
            break;
        }
        case hkAgent3::STREAM_CALL_WITH_TIM:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
        case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineTimEntry));
            currentData = hkAddByteOffset(currentData, entry->m_size);
            dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, mgr, owner, dispatcher);
            break;
        }
        case hkAgent3::STREAM_NULL:
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        case hkAgent3::STREAM_END:
            goto done;
        default:
#line 123
            HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
        }
        if (currentData >= readEnd)
        {
            delete sectors[nextSectorIndex++];
            readSector = track->m_sectors[nextSectorIndex];
            currentData = readSector->getBegin();
            readEnd = readSector->getEnd();
        }
    }
done:
    delete sectors[nextSectorIndex];
    track->m_sectors.clearAndDeallocate();
}

extern "C" hkpAgent1nMachineEntry * hkAgent1nMachine_FindAgent(hkpAgent1nTrack * track, hkShapeKeyPair key, void *& dataOut)
{
    int nextSector;
    hkpAgent1nSector * readSector = track->m_sectors[0];
    void * currentData = readSector->getBegin();
    void * readEnd = readSector->getEnd();
    nextSector = 1;
    for (;;)
    {
        hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentData);
        int command = entry->m_streamCommand;
        switch (command)
        {
        case hkAgent3::STREAM_CALL:
        case hkAgent3::STREAM_CALL_FLIPPED:
        case hkAgent3::STREAM_CALL_AGENT:
        case hkAgent3::STREAM_CALL | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_AGENT | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineEntry));
            if (entry->m_shapeKeyPair == key)
            {
                dataOut = data;
                return entry;
            }
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        }
        case hkAgent3::STREAM_CALL_WITH_TIM:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
        case hkAgent3::STREAM_CALL_WITH_TIM | hkAgent3::STREAM_TRANSFORM_FLAG:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED | hkAgent3::STREAM_TRANSFORM_FLAG:
        {
            void * data = hkAddByteOffset(currentData, sizeof(hkpAgent1nMachineTimEntry));
            if (entry->m_shapeKeyPair == key)
            {
                dataOut = data;
                return entry;
            }
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        }
        case hkAgent3::STREAM_NULL:
            currentData = hkAddByteOffset(currentData, entry->m_size);
            break;
        case hkAgent3::STREAM_END:
            goto done;
        default:
#line 385
            HK_ASSERT2(0xf0000001, 0, "Unknown command in hkCdAgentStream");
        }
        if (currentData >= readEnd)
        {
            readSector = track->m_sectors[nextSector];
            currentData = readSector->getBegin();
            readEnd = readSector->getEnd();
            ++nextSector;
        }
    }
done:
    return HK_NULL;
}

extern "C" void hkAgent1nMachine_Create(hkpAgent1nTrack * track)
{
    track->m_sectors.clear();
    track->m_sectors.reserve(4);
    track->m_sectors.expandOne();
    hkpAgent1nSector * sector = new hkpAgent1nSector;
    track->m_sectors[0] = sector;
    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(sector->getBegin());
    entry->m_size = sizeof(hkpAgent1nMachineEntry);
    entry->m_streamCommand = hkAgent3::STREAM_END;
    entry->m_shapeKeyPair.m_keyB = HK_INVALID_SHAPE_KEY;
    entry->m_shapeKeyPair.m_keyA = HK_INVALID_SHAPE_KEY;
    sector->m_bytesAllocated = sizeof(hkpAgent1nMachineEntry);
}

namespace hkVector4Util
{
    void dot3_3vs3(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, hkVector4 const & d,
        hkVector4 const & e, hkVector4 const & f, hkVector4 & out)
    {
        out(0) = a.dot3(b);
        out(1) = c.dot3(d);
        out(2) = e.dot3(f);
        out(3) = 0.0f;
    }
}

hkContactPairCompare contactPointIsValid(float radius, hkContactPoint const & point, hkpCollisionQualityInfo const & quality,
    float tolerance, hkpProcessCdPoint const & other)
{
    hkContactPoint const & refPt = other.m_contact;
    hkVector4 deltaPos;
    deltaPos.setSub4(refPt.getPosition(), point.getPosition());
    hkVector4 dotN;
    hkVector4Util::dot3_3vs3(point.getNormal(), deltaPos, refPt.getNormal(), deltaPos, point.getNormal(), refPt.getNormal(), dotN);
    float distanceA = -dotN(1);
    float distPointB = dotN(0);
    float cosA = dotN(2);
    distanceA += radius * (cosA - 1.0f);
    distPointB += radius * (cosA - 1.0f);
    float tol = radius + tolerance;
    if (distanceA > tol)
        return CONTACT_ACCEPT;
    if (cosA > 0.9999f && other.m_contactPointId == 0xffff)
        return CONTACT_ACCEPT;
    float distance0 = point.getDistance();
    float oldDepth = other.m_contact.getDistance();
    if (other.m_contactPointId == 0xffff && cosA < 0.8f && distanceA + distPointB < 0.1f && distance0 + oldDepth < -tol * 2.0f)
        return CONTACT_CONFLICT;
    float keepDist = 0.0f;
    if (other.m_contactPointId != 0xffff)
        keepDist = quality.m_keepContact * 0.05f;
    if (point.getDistance() <= refPt.getDistance() - keepDist)
        return CONTACT_ACCEPT;
    return CONTACT_REJECT;
}

hkResult hkCalcMultiPenetrationDepth(hkTransform const &, hkpConvexShape const *, hkpConvexShape const **, int, hkTransform const &, hkContactPoint **);

extern "C" void hkAgent1nMachine_Weld(hkpAgent3ProcessInput & input, hkpShapeContainer const * container, hkpProcessCollisionOutput & output)
{
    int numConflicts = 0;
    hkpProcessCollisionOutput::PotentialInfo * potentialInfo = output.m_potentialContacts;
    hkpConvexShape const * convexA = static_cast<hkpConvexShape const *>(input.m_bodyA->getShape());
    unsigned short pointIds[256];
    unsigned short contactIds[256];
    hkpShapeBuffer bufB;
    hkpProcessCollisionOutput::PotentialInfo::ContactRef * pRef = potentialInfo->m_potentialContacts;
    for (int i = 0; pRef < potentialInfo->m_firstFreePotentialContact; ++i, ++pRef)
    {
        pointIds[i] = 0xffff;
        hkpProcessCdPoint * point = pRef->m_contactPoint;
        hkBool hasConflict = false;
        for (hkpProcessCdPoint ** rep = potentialInfo->m_representativeContacts; rep < potentialInfo->m_firstFreeRepresentativeContact; ++rep)
        {
            hkpProcessCdPoint * other = *rep;
            if (point != other)
            {
                float tolerance = 0.0f;
                hkContactPairCompare cmp = contactPointIsValid(convexA->getRadius(), point->m_contact, *input.m_input->m_collisionQualityInfo, tolerance, *other);
                if (cmp != CONTACT_ACCEPT)
                {
                    if (cmp == CONTACT_REJECT)
                    {
                        goto nextPoint;
                    }
                    hasConflict = true;
                }
            }
        }
        if (hasConflict)
        {
            contactIds[numConflicts++] = static_cast<unsigned short>(i);
        }
        {
            hkpProcessCollisionOutput::PotentialInfo::ContactRef * cur = &potentialInfo->m_potentialContacts[i];
            hkpAgent1nMachineEntry * entryB = static_cast<hkpAgent1nMachineEntry *>(cur->m_agentEntry);
            hkpShape const * pShapeB = container->getChildShape(entryB->m_shapeKeyPair.m_keyB, bufB);
            hkpCdBody curBodyB(input.m_bodyB);
            curBodyB.setShape(pShapeB, entryB->m_shapeKeyPair.m_keyB);
            pointIds[i] = input.m_contactMgr->addContactPoint(*input.m_bodyA, curBodyB, *input.m_input, output, HK_NULL, cur->m_contactPoint->m_contact);
            if (pointIds[i] != 0xffff)
            {
                input.m_contactMgr->reserveContactPoints(-1);
            }
        }
    nextPoint:
        continue;
    }

    {
        hkpCollisionDispatcher * dispatcher = input.m_input->m_dispatcher;
        for (int i = 0; i < numConflicts; ++i)
        {
            int idx = contactIds[i];
            hkpProcessCollisionOutput::PotentialInfo::ContactRef * cur = &potentialInfo->m_potentialContacts[idx];
            dispatcher->getAgent3CreateZombieFunc(cur->m_agentEntry->m_agentType)(cur->m_agentEntry, cur->m_agentData, 0xffff);
        }
    }

    while (numConflicts >= 2)
    {
        HK_MONITOR_TIMER("TtConflicts");
        int best0 = 0;
        int bestIdxA = 1;
        {
            float minCos = 2.0f;
            for (int i = 0; i < numConflicts; ++i)
            {
                hkpProcessCollisionOutput::PotentialInfo::ContactRef * refA = &potentialInfo->m_potentialContacts[contactIds[i]];
                hkVector4 const & normalA = refA->m_contactPoint->m_contact.getNormal();
                for (int j = i + 1; j < numConflicts; ++j)
                {
                    hkpProcessCollisionOutput::PotentialInfo::ContactRef * refB = &potentialInfo->m_potentialContacts[contactIds[j]];
                    float d = normalA.dot3(refB->m_contactPoint->m_contact.getNormal());
                    if (d < minCos)
                    {
                        minCos = d;
                        best0 = i;
                        bestIdxA = j;
                    }
                }
            }
        }
        {
            hkpProcessCollisionOutput::PotentialInfo::ContactRef * refA = &potentialInfo->m_potentialContacts[contactIds[best0]];
            hkpProcessCollisionOutput::PotentialInfo::ContactRef * cRefA = &potentialInfo->m_potentialContacts[contactIds[bestIdxA]];
            hkpAgent1nMachineEntry * pEntryA = static_cast<hkpAgent1nMachineEntry *>(refA->m_agentEntry);
            hkpAgent1nMachineEntry * entryB = static_cast<hkpAgent1nMachineEntry *>(cRefA->m_agentEntry);
            hkpShape const * childShapeB0 = input.m_bodyA->getShape();
            if (!input.m_input->m_dispatcher->hasAlternateType(childShapeB0->getType(), HK_SHAPE_CONVEX))
                break;
            hkpShape const * pShapeB1 = container->getChildShape(pEntryA->m_shapeKeyPair.m_keyB, bufB);
            if (!input.m_input->m_dispatcher->hasAlternateType(pShapeB1->getType(), HK_SHAPE_CONVEX))
                break;
            hkpShapeBuffer shapeBuffer1;
            hkpShape const * shape1 = container->getChildShape(entryB->m_shapeKeyPair.m_keyB, shapeBuffer1);
            if (!input.m_input->m_dispatcher->hasAlternateType(shape1->getType(), HK_SHAPE_CONVEX))
                break;
            hkpConvexShape const * shapesB[2] = { static_cast<hkpConvexShape const *>(pShapeB1), static_cast<hkpConvexShape const *>(shape1) };
            hkContactPoint * points[2] = { &refA->m_contactPoint->m_contact, &cRefA->m_contactPoint->m_contact };
            hkCalcMultiPenetrationDepth(input.m_bodyA->getTransform(), static_cast<hkpConvexShape const *>(childShapeB0), shapesB, 2, input.m_aTb, points);
        }
        contactIds[bestIdxA] = contactIds[--numConflicts];
        contactIds[best0] = contactIds[--numConflicts];
        HK_MONITOR_TIMER("Et");
    }

    if (numConflicts && pointIds[contactIds[0]] != 0xffff)
    {
        input.m_contactMgr->removeContactPoint(pointIds[contactIds[0]], *output.m_constraintOwner.val());
        pointIds[contactIds[0]] = 0xffff;
        input.m_contactMgr->reserveContactPoints(1);
    }

    {
        hkpCollisionDispatcher * dispatcher = input.m_input->m_dispatcher;
        hkpProcessCollisionOutput::PotentialInfo::ContactRef * cur = potentialInfo->m_firstFreePotentialContact;
        int numPotential = static_cast<int>(cur - potentialInfo->m_potentialContacts);
        for (int i = numPotential - 1; i >= 0; --i)
        {
            --cur;
            unsigned short id = pointIds[i];
            if (id != 0xffff)
            {
                dispatcher->getAgent3CommitPotentialFunc(cur->m_agentEntry->m_agentType)(cur->m_agentEntry, cur->m_agentData, id);
                cur->m_contactPoint->m_contactPointId = id;
            }
            else
            {
                input.m_contactMgr->reserveContactPoints(-1);
                dispatcher->getAgent3RemovePointFunc(cur->m_agentEntry->m_agentType)(cur->m_agentEntry, cur->m_agentData, id);
                output.m_firstFreeContactPoint = output.m_firstFreeContactPoint - 1;
                *cur->m_contactPoint = *output.m_firstFreeContactPoint;
            }
        }
    }
}

void hkAgent1nMachine_VisitAllAgents(hkpAgent1nTrack & track, hkpAgent1nMachine_VisitorInput & input,
    void * (*visitor)(hkpAgent1nMachine_VisitorInput &, hkpAgent1nMachineEntry *, void *))
{
    enum { MAX_NUM_SECTORS = 1365 };
    int currentSectorIndex = 0;
    hkpAgent1nSector * readSector = track.m_sectors[0];
    hkpAgent1nSector * spareSector = HK_NULL;
    hkpAgent1nSector * currentSector = new hkpAgent1nSector;
    int nextReadSectorIndex = 1;
    bool inExtensionBuffer = false;
    void * readData = readSector->getBegin();
    void * readEnd = readSector->getEnd();
    void * currentWrite = currentSector->getBegin();
    void * maximum = currentSector->getEndOfCapacity();
    int bytesUsedInCurrentSector = 0;
    __declspec(align(16)) hkUint8 extensionBuffer[hkAgent3::MAX_SIZE];

    for (;;)
    {
        {
            hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(readData);
#line 784
            HK_ASSERT2(0xad875daa, entry->m_size % 16 == 0, "hkpAgentEntry size is expected to be a multiple of 16.");
            hkString::memCpy16NonEmpty(currentWrite, readData, entry->m_size >> 4);
            readData = hkAddByteOffset(readData, entry->m_size);
        }
        hkpAgent1nMachine_VisitorInput visitorInput;
        visitorInput = input;
        {
            int command = static_cast<hkpAgent1nMachineEntry *>(currentWrite)->m_streamCommand;
            int headerSize = sizeof(hkpAgent1nMachineEntry);
            command = hkUint8(command) & hkUint8(~hkAgent3::STREAM_TRANSFORM_FLAG);
            switch (command)
            {
            case hkAgent3::STREAM_CALL_WITH_TIM:
            case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
                headerSize = sizeof(hkpAgent1nMachineTimEntry);
            case hkAgent3::STREAM_CALL:
            case hkAgent3::STREAM_CALL_FLIPPED:
            case hkAgent3::STREAM_CALL_AGENT:
                {
                    hkpAgent1nMachineEntry * entry = static_cast<hkpAgent1nMachineEntry *>(currentWrite);
                    void * data = hkAddByteOffset(entry, headerSize);
                    currentWrite = visitor(visitorInput, entry, data);
                    break;
                }
            case hkAgent3::STREAM_NULL:
                break;
            case hkAgent3::STREAM_END:
                currentWrite = hkAddByteOffset(currentWrite, sizeof(hkpAgent1nMachineEntry));
                break;
            default:
#line 825
                HK_ASSERT2(0xf0000111, 0, "Unknown command in hkCdAgentStream");
            }
        }
#line 831
        HK_ASSERT(0x2612f888, readData <= readEnd);
        if (readData == readEnd)
        {
            if (spareSector)
                delete spareSector;
            spareSector = readSector;
            if (nextReadSectorIndex < track.m_sectors.getSize())
            {
                readSector = track.m_sectors[nextReadSectorIndex];
                readData = readSector->getBegin();
                readEnd = readSector->getEnd();
                ++nextReadSectorIndex;
            }
            else
                break;
        }
        if (hkAddByteOffset(currentWrite, hkAgent3::MAX_SIZE) <= maximum)
            continue;

        if (!inExtensionBuffer)
        {
            inExtensionBuffer = true;
            bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
#line 867
            HK_ASSERT2(0xf0100405, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE, "Overflow");
            currentWrite = extensionBuffer;
            maximum = hkAddByteOffset(extensionBuffer, sizeof(extensionBuffer));
            continue;
        }
        int extUsed = hkGetByteOffset(extensionBuffer, currentWrite);
        {
            int remaining = currentSector->getCapacity() - bytesUsedInCurrentSector;
            if (extUsed <= remaining)
            {
                hkString::memCpy16NonEmpty(hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector),
                    extensionBuffer, extUsed >> 4);
                bytesUsedInCurrentSector += extUsed;
                if (bytesUsedInCurrentSector < currentSector->getCapacity())
                {
                    currentWrite = extensionBuffer;
                    continue;
                }
                inExtensionBuffer = false;
                currentWrite = HK_NULL;
                maximum = HK_NULL;
            }
        }
        currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
        if (currentSectorIndex >= nextReadSectorIndex)
        {
            track.m_sectors.expandAt(nextReadSectorIndex, 1);
            ++nextReadSectorIndex;
        }
        track.m_sectors[currentSectorIndex] = currentSector;
#line 914
        HK_ASSERT(0xf0346fde, currentSectorIndex < MAX_NUM_SECTORS);
        ++currentSectorIndex;
        if (spareSector)
        {
            currentSector = spareSector;
            spareSector = HK_NULL;
        }
        else
            currentSector = new hkpAgent1nSector;
        currentWrite = currentSector->getBegin();
        maximum = currentSector->getEndOfCapacity();
        if (inExtensionBuffer)
        {
            hkString::memCpy16NonEmpty(currentWrite, extensionBuffer, extUsed >> 4);
            currentWrite = hkAddByteOffset(currentWrite, extUsed);
            inExtensionBuffer = false;
        }
    }
    if (!inExtensionBuffer)
        bytesUsedInCurrentSector = hkGetByteOffset(currentSector->getBegin(), currentWrite);
    else
    {
        int bytesUsedInExtensionBuffer = hkGetByteOffset(extensionBuffer, currentWrite);
#line 948
        HK_ASSERT(0xf034defe, bytesUsedInExtensionBuffer==16);
        hkString::memCpy16NonEmpty(hkAddByteOffset(currentSector->getBegin(), bytesUsedInCurrentSector),
            extensionBuffer, bytesUsedInExtensionBuffer >> 4);
        bytesUsedInCurrentSector += bytesUsedInExtensionBuffer;
    }
#line 952
    HK_ASSERT(0x441076d0, bytesUsedInCurrentSector <= hkpAgent1nSector::NET_SECTOR_SIZE);
    currentSector->m_bytesAllocated = bytesUsedInCurrentSector;
    track.m_sectors.setSize(currentSectorIndex + 1);
    track.m_sectors[currentSectorIndex] = currentSector;
    if (spareSector)
        delete spareSector;
}

void * hkAgent1nMachine_UpdateShapeCollectionFilterVisitor(hkpAgent1nMachine_VisitorInput & input, hkpAgent1nMachineEntry * entry, void * data)
{
#line 1003
    HK_ASSERT2(0xad876ddd, entry->m_streamCommand != hkAgent3::STREAM_NULL, "entry's command cannot be STREAM_NULL");
    hkShapeKeyPair keys = entry->m_shapeKeyPair;
    if (input.m_input->m_filter->isCollisionEnabled(*input.m_input, *input.m_bodyA, *input.m_bodyB,
        *input.m_containerB, keys.m_keyB))
    {
        hkpCollisionDispatcher::UpdateFilterFunc update = input.m_input->m_dispatcher->getAgent3UpdateFilterFunc(entry->m_agentType);
        if (update)
        {
            __declspec(align(16)) hkpShapeBuffer shapeBufferB;
            hkpShape const * shapeB = input.m_containerB->getChildShape(keys.m_keyB, shapeBufferB);
            hkpCdBody childCdBodyB(input.m_bodyB);
            childCdBodyB.setShape(shapeB, keys.m_keyB);
            hkMotionState motionB[4];
            hkpCdBody cdBodiesB[4];
            hkpCdBody const * pBodyB = &childCdBodyB;
            hkpCdBody const * bodyA = input.m_bodyA;
            if (entry->m_streamCommand & hkAgent3::STREAM_TRANSFORM_FLAG)
            {
                hkPadSpu<unsigned char> flags(0);
                pBodyB = hkAgentMachine_processTransformedShapes(pBodyB, cdBodiesB, motionB, 4, flags);
            }
            hkBool flipped = (entry->m_streamCommand & 7) == hkAgent3::STREAM_CALL_FLIPPED ||
                (entry->m_streamCommand & 7) == hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED;
            if (!flipped)
                update(entry, data, *bodyA, *pBodyB, *input.m_input, input.m_contactMgr, *input.m_constraintOwner);
            else
                update(entry, data, *pBodyB, *bodyA, *input.m_input, input.m_contactMgr, *input.m_constraintOwner);
        }
        return hkAddByteOffset(entry, entry->m_size);
    }
    else
    {
        input.m_input->m_dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, input.m_contactMgr,
            *input.m_constraintOwner, input.m_input->m_dispatcher);
        return entry;
    }
}

extern "C" void hkAgent1nMachine_UpdateShapeCollectionFilter(hkpAgent1nTrack * track, hkpAgent1nMachine_VisitorInput & input)
{
    hkAgent1nMachine_VisitAllAgents(*track, input, hkAgent1nMachine_UpdateShapeCollectionFilterVisitor);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ HK_SOURCE_ROOT "Physics/Collide/Agent3/Machine/1n/hkpAgent1nMachine.cpp"

void * hkAgentNmMachine_UpdateShapeCollectionFilterVisitor(hkpAgent1nMachine_VisitorInput & input, hkpAgent1nMachineEntry * entry, void * data)
{
#line 1003
    HK_ASSERT2(0xad876ddd, entry->m_streamCommand != hkAgent3::STREAM_NULL, "entry's command cannot be STREAM_NULL");
    hkShapeKeyPair keys = entry->m_shapeKeyPair;
    if (input.m_input->m_filter->isCollisionEnabled(*input.m_input, *input.m_bodyA, *input.m_bodyB,
        *input.m_containerA, *input.m_containerB, keys.m_keyA, keys.m_keyB))
    {
        hkpCollisionDispatcher::UpdateFilterFunc update = input.m_input->m_dispatcher->getAgent3UpdateFilterFunc(entry->m_agentType);
        if (update)
        {
            __declspec(align(16)) hkpShapeBuffer shapeBufferB;
            hkpShape const * shapeB = input.m_containerB->getChildShape(keys.m_keyB, shapeBufferB);
            __declspec(align(16)) hkpShapeBuffer sBufA;
            hkpShape const * shapeA = input.m_containerA->getChildShape(keys.m_keyA, sBufA);
            hkpCdBody childCdBodyB(input.m_bodyB);
            childCdBodyB.setShape(shapeB, keys.m_keyB);
            hkpCdBody childCdBodyA(input.m_bodyA);
            childCdBodyA.setShape(shapeA, keys.m_keyA);
            hkMotionState motionB[4];
            hkMotionState motionStorageA[4];
            hkpCdBody cdBodiesB[4];
            hkpCdBody tBodiesA[4];
            hkpCdBody const * pBodyB = &childCdBodyB;
            hkpCdBody const * bodyA = &childCdBodyA;
            if (entry->m_streamCommand & hkAgent3::STREAM_TRANSFORM_FLAG)
            {
                hkPadSpu<unsigned char> flags(0);
                pBodyB = hkAgentMachine_processTransformedShapes(pBodyB, cdBodiesB, motionB, 4, flags);
                bodyA = hkAgentMachine_processTransformedShapes(bodyA, tBodiesA, motionStorageA, 4, flags);
            }
            hkBool flipped = (entry->m_streamCommand & 7) == hkAgent3::STREAM_CALL_FLIPPED ||
                (entry->m_streamCommand & 7) == hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED;
            if (!flipped)
                update(entry, data, *bodyA, *pBodyB, *input.m_input, input.m_contactMgr, *input.m_constraintOwner);
            else
                update(entry, data, *pBodyB, *bodyA, *input.m_input, input.m_contactMgr, *input.m_constraintOwner);
        }
        return hkAddByteOffset(entry, entry->m_size);
    }
    else
    {
        input.m_input->m_dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, data, input.m_contactMgr,
            *input.m_constraintOwner, input.m_input->m_dispatcher);
        return entry;
    }
}

extern "C" void hkAgentNmMachine_UpdateShapeCollectionFilter(hkpAgent1nTrack * track, hkpAgent1nMachine_VisitorInput & input)
{
    hkAgent1nMachine_VisitAllAgents(*track, input, hkAgentNmMachine_UpdateShapeCollectionFilterVisitor);
}

