#pragma once
#ifndef __HKPPHYSICSDATA_H__
#define __HKPPHYSICSDATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"

class hkpPhysicsSystem;
class hkpWorldCinfo;

class hkpPhysicsData : public hkReferencedObject
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    static void * operator new(unsigned int size, void * storage)
    {
        return storage;
    }

    static void operator delete(void * object)
    {
        hkReferencedObject * referenced = static_cast<hkReferencedObject *>(object);
        hkMemoryRouter::getInstance().heap().blockFree(object, referenced->m_memSizeAndFlags);
    }

    explicit hkpPhysicsData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_systems(flag)
    {
    }

    virtual ~hkpPhysicsData();

    hkpWorldCinfo * m_worldCinfo;
    hkArray<hkpPhysicsSystem *> m_systems;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPPHYSICSDATA_H__

