#pragma once
#ifndef __HKPSAVECONTACTPOINTSUTIL_H__
#define __HKPSAVECONTACTPOINTSUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkputilities/hkpSerializedAgentNnEntry.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"

class hkpWorld;
class hkpEntity;
class hkpPhysicsSystemWithContacts;
class hkpDynamicsContactMgr;
class hkpConstraintOwner;
struct hkpAgentNnEntry;
struct hkpAgent1nTrack;
struct hkpAgent1nSector;
struct hkpSerializedTrack1nInfo;
struct hkpProcessCollisionInput;

class hkpSaveContactPointsUtil
{
public:
    struct SavePointsInput
    {
        SavePointsInput() : m_useEntityIds(false), m_getIdForEntity(0) {}

        bool m_useEntityIds;
        unsigned long (*m_getIdForEntity)(hkpEntity const *);
    };

    struct LoadPointsInput
    {
        LoadPointsInput()
            : m_removeSerializedAgentsWhenLoaded(false), m_zeroUserDataInContactPointProperties(false),
              m_idToEntity(0), m_fireContactPointAddedCallbacks(true), m_fireContactPointCallbacks(true),
              m_useCollidablePointers(false) {}

        bool m_removeSerializedAgentsWhenLoaded;
        bool m_zeroUserDataInContactPointProperties;
        hkpEntity * (*m_idToEntity)(unsigned long);
        bool m_fireContactPointAddedCallbacks;
        bool m_fireContactPointCallbacks;
        bool m_useCollidablePointers;
    };

    static void saveContactPoints(SavePointsInput const & input, hkpWorld const * world, hkpPhysicsSystemWithContacts * contacts);
    static void saveContactPoints(SavePointsInput const & input, hkpEntity const ** entities, int numEntities, hkpPhysicsSystemWithContacts * contacts);
    static void saveContactPoints(SavePointsInput const & input, hkpAgentNnEntry const ** agentEntries, int numEntries, hkpPhysicsSystemWithContacts * contacts);
    static void loadContactPoints(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpWorld * world);
    static void loadContactPoints(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpEntity ** entities, int numEntities);

    class EntitySelector
    {
    public:
        virtual ~EntitySelector() {}
        virtual int isEntityOk(hkpEntity const * entity) = 0;
    };

    typedef void * (*Agent3ProcessFunc)(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);

private:
    static void loadContactPointsInternal(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpWorld * world, EntitySelector & selector);
    static hkResult serializeCollisionEntry(SavePointsInput const & input, hkpAgentNnEntry const * entry, hkpProcessCollisionInput const * collisionInput, hkpSerializedAgentNnEntry & serializedEntryOut);
    static hkResult deserializeCollisionEntry(LoadPointsInput const & input, hkpSerializedAgentNnEntry const & serializedEntryIn, hkpEntity * entityA, hkpEntity * entityB, hkpProcessCollisionInput const * collisionInput, hkpAgentNnEntry * entry);
    static hkResult serializeEntry(hkpAgentEntry const * entry, hkBool isNnEntry, hkpProcessCollisionInput const * input, int & sizeOfThisEntryOut, hkpSerializedAgentNnEntry::SerializedAgentType & agentTypeOut, hkpAgent1nTrack const *& agent1nTrackOut, hkpSerializedTrack1nInfo & trackInfoOut);
    static hkResult destroyOldEntry(hkpSerializedAgentNnEntry::SerializedAgentType agentType, hkpProcessCollisionInput const * input, hkpDynamicsContactMgr * mgr, hkpConstraintOwner * constraintOwner, hkpAgentNnEntry * entryInOut);
    static hkResult deserializeEntry(hkpSerializedAgentNnEntry const & serializedEntryIn, hkpSerializedAgentNnEntry::SerializedAgentType agentType, hkpSerializedTrack1nInfo const & serializedTrack, hkpProcessCollisionInput const * input, hkpAgentNnEntry * entryInOut);
    static hkResult serialize1nTrack(hkArray<hkpAgent1nSector *> const & sectorsIn, hkpProcessCollisionInput const * input, hkpSerializedTrack1nInfo & trackInfoOut);
    static hkResult deserialize1nTrack(hkpSerializedTrack1nInfo const & serializedTrack, hkpProcessCollisionInput const * input, hkArray<hkpAgent1nSector *> & sectorsOut);
    friend class hkpSaveContactPointsEndianUtil;
    static hkpSerializedAgentNnEntry::SerializedAgentType getSerializedAgentType(Agent3ProcessFunc process);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSAVECONTACTPOINTSUTIL_H__


