#pragma once
#ifndef __HKPCOLLISIONCALLBACKUTIL_H__
#define __HKPCOLLISIONCALLBACKUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpWorldCallbackUtil.h"
#include "havok/hkpdynamics/hkpEndOfStepCallbackUtil.h"

class hkpCollisionCallbackUtil : public hkReferencedObject, public hkpConstraintListener, public hkpWorldDeletionListener
{
public:
    static void * operator new(unsigned int size)
    {
        HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
        void * ptr = hkMemoryRouter::getInstance().heap().blockAlloc(size);
        static_cast<hkpCollisionCallbackUtil *>(ptr)->m_memSizeAndFlags = static_cast<hkUint16>(size);
        return ptr;
    }

    static void operator delete(void * ptr)
    {
        hkpCollisionCallbackUtil * util = static_cast<hkpCollisionCallbackUtil *>(ptr);
        hkMemoryRouter::getInstance().heap().blockFree(ptr, util->m_memSizeAndFlags);
    }

    static void addCollisionCallbackUtil(hkpWorld * world);
    static void removeCollisionCallbackUtil(hkpWorld * world);
    virtual void worldDeletedCallback(hkpWorld * world);
    virtual void constraintAddedCallback(hkpConstraintInstance * constraint);
    virtual void constraintRemovedCallback(hkpConstraintInstance * constraint);

protected:
    hkpCollisionCallbackUtil() : m_count(1) {}

    hkUint32 m_count;
    hkpEndOfStepCallbackUtil m_endOfStepCallbackUtil;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONCALLBACKUTIL_H__

