#pragma once
#ifndef __HKPAGENT1NMACHINE_H__
#define __HKPAGENT1NMACHINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"

class hkShapeKeyPair
{
public:
    bool operator==(hkShapeKeyPair const & pair) const;
    bool operator<(hkShapeKeyPair const & pair) const;
    unsigned int m_keyA;
    unsigned int m_keyB;
};

struct __declspec(align(16)) hkpAgent1nMachineEntry : hkpAgentEntry
{
    hkShapeKeyPair m_shapeKeyPair;
    float m_timeOfSeparatingNormal;
};

#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpAgent1nTrack.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

struct hkpAgent1nMachine_VisitorInput
{
    hkpCdBody const * m_bodyA;
    hkpCdBody const * m_bodyB;
    hkpShapeContainer const * m_containerA;
    hkpShapeContainer const * m_containerB;
    hkpCollisionInput const * m_input;
    hkpContactMgr * m_contactMgr;
    hkpConstraintOwner * m_constraintOwner;
    void * m_clientData;
};

extern "C"
{
    hkpAgent1nMachineEntry * hkAgent1nMachine_FindAgent(hkpAgent1nTrack * track, hkShapeKeyPair key, void *& dataOut);
    void hkAgentNmMachine_UpdateShapeCollectionFilter(hkpAgent1nTrack * track, hkpAgent1nMachine_VisitorInput & input);
    void hkAgent1nMachine_Create(hkpAgent1nTrack * track);
    void hkAgent1nMachine_Destroy(hkpAgent1nTrack * track, hkpCollisionDispatcher * dispatcher, hkpContactMgr * mgr, hkpConstraintOwner & owner);
    void hkAgent1nMachine_Process(hkpAgent1nTrack * track, hkpAgent3ProcessInput const & input, hkpShapeContainer const * container, hkpShapeKey const * keys, hkpProcessCollisionOutput & output);
    void hkAgent1nMachine_UpdateShapeCollectionFilter(hkpAgent1nTrack * track, hkpAgent1nMachine_VisitorInput & input);
    void hkAgent1nMachine_InvalidateTim(hkpAgent1nTrack * track, hkpCollisionInput const & input);
    void hkAgent1nMachine_WarpTime(hkpAgent1nTrack * track, float oldTime, float newTime, hkpCollisionInput const & input);
}

enum hkContactPairCompare { CONTACT_ACCEPT, CONTACT_REJECT, CONTACT_CONFLICT };

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool hkShapeKeyPair::operator<(hkShapeKeyPair const & pair) const
{
    return (m_keyA < pair.m_keyA) || ((m_keyA == pair.m_keyA) && (m_keyB < pair.m_keyB));
}

#endif // __HKPAGENT1NMACHINE_H__

