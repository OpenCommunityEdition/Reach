#pragma once
#ifndef __HKPCONTINUOUSSIMULATION_H__
#define __HKPCONTINUOUSSIMULATION_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpCollisionListener.h"
#include "havok/hkbase/hkContactPointClass.h"

struct hkpToiEvent
{
    float m_time;
    float m_separatingVelocity;
    hkBool m_useSimpleToiHandling;
    hkpRigidBody * m_entities[2];
    hkpDynamicsContactMgr * m_contactMgr;
    hkpContactPointProperties m_properties;
    unsigned int m_extendedUserData[7];
    hkContactPoint m_contactPoint;
};

#include "havok/hkpdynamics/hkpDynamicsJobs.h"

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONTINUOUSSIMULATION_H__
