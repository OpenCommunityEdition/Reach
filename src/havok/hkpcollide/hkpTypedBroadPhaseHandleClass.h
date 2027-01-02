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
    void setCollisionFilterInfo(unsigned int filterInfo);
    friend class hkpBroadPhaseBorder;
protected:
    void setType(int type) { m_type = static_cast<signed char>(type); }
public:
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


inline hkpTypedBroadPhaseHandle::hkpTypedBroadPhaseHandle(int type)
    : m_type(static_cast<signed char>(type))
{
    m_collisionFilterInfo = 0;
    m_objectQualityType = -1;
    m_ownerOffset = 127;
}

inline void hkpTypedBroadPhaseHandle::setOwner(void * owner)
{
    int offset = hkGetByteOffsetInt(this, owner);
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Collide/Dispatch/BroadPhase/hkpTypedBroadPhaseHandle.inl"
#line 13
    HK_ASSERT2(0xfe456f34, offset > -128 && offset < 127, "Can't store offset to typed broadphase handle owner (more than 128 bytes difference).");
#pragma pop_macro("__FILE_HAVOK__")
    m_ownerOffset = static_cast<signed char>(offset);
}

#endif // __HKPTYPEDBROADPHASEHANDLECLASS_H__

