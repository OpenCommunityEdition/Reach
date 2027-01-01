#pragma once
#ifndef __HKPINERTIATENSORCOMPUTER_H__
#define __HKPINERTIATENSORCOMPUTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

struct hkpMassProperties
{
public:
    static hkClass const & staticClass();

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpMassProperties))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                "n == sizeof(hkpMassProperties)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Utilities/Dynamics/Inertia/hkpInertiaTensorComputer.h", 27))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    explicit hkpMassProperties(hkFinishLoadedObjectFlag)
    {
        // The serialized values already occupy this storage.
    }

    float m_volume;
    float m_mass;
    hkVector4 m_centerOfMass;
    hkMatrix3 m_inertiaTensor;
};

class hkpShape;
class hkpRigidBodyCinfo;

class hkpInertiaTensorComputer
{
public:
    static void setShapeVolumeMassProperties(hkpShape const * shape, float mass, hkpRigidBodyCinfo & info);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPINERTIATENSORCOMPUTER_H__

