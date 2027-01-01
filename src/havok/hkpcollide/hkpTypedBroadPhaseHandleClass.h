#pragma once
#ifndef __HKPTYPEDBROADPHASEHANDLECLASS_H__
#define __HKPTYPEDBROADPHASEHANDLECLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpBroadPhaseHandleClass.h"

extern hkClass const hkpTypedBroadPhaseHandleClass;
extern hkTypeInfo const hkpTypedBroadPhaseHandleTypeInfo;

class hkpTypedBroadPhaseHandle
    : public hkpBroadPhaseHandle
{
public:
    explicit hkpTypedBroadPhaseHandle(int type);

    void setOwner(void * owner);
    int getType() const;
    void * getOwner() const;

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpTypedBroadPhaseHandle))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpTypedBroadPhaseHandle)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/BroadPhase/hkpTypedBroadPhaseHandle.h", 28))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    explicit hkpTypedBroadPhaseHandle(hkFinishLoadedObjectFlag flag)
        : hkpBroadPhaseHandle(flag)
    {
    }

    signed char m_type;
    signed char m_ownerOffset;
    signed char m_objectQualityType;
    unsigned int m_collisionFilterInfo;
};

class hkpTypedBroadPhaseHandlePair
{
public:
    hkpTypedBroadPhaseHandle * getElementA() const;
    hkpTypedBroadPhaseHandle * getElementB() const;

    hkpTypedBroadPhaseHandle * m_a;
    hkpTypedBroadPhaseHandle * m_b;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPTYPEDBROADPHASEHANDLECLASS_H__

