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

class hkpSaveContactPointsUtil
{
public:
    struct SavePointsInput
    {
        SavePointsInput() : m_useEntityIds(false), m_entityToId(0) {}

        bool m_useEntityIds;
        unsigned long (*m_entityToId)(hkpEntity const *);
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
    static void loadContactPoints(LoadPointsInput const & input, hkpPhysicsSystemWithContacts * contacts, hkpWorld * world);

    typedef void * (*Agent3ProcessFunc)(hkpAgent3ProcessInput const &, hkpAgentEntry *, void *, hkVector4 *, hkpProcessCollisionOutput &);

private:
    friend class hkpSaveContactPointsEndianUtil;
    static hkpSerializedAgentNnEntry::SerializedAgentType getSerializedAgentType(Agent3ProcessFunc process);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPSAVECONTACTPOINTSUTIL_H__

