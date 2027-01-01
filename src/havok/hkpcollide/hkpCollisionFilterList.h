#pragma once
#ifndef __HKPCOLLISIONFILTERLIST_H__
#define __HKPCOLLISIONFILTERLIST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

class hkpCollisionFilterList : public hkpCollisionFilter
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpCollisionFilterList(hkFinishLoadedObjectFlag flag)
        : hkpCollisionFilter(flag), m_collisionFilters(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_FILTER_LIST;
        }
    }

    hkpCollisionFilterList();
    explicit hkpCollisionFilterList(hkArray<hkpCollisionFilter const *> const & filters);
    void addCollisionFilter(hkpCollisionFilter const * filter);
    void removeCollisionFilter(hkpCollisionFilter const * filter);
    hkArray<hkpCollisionFilter const *> const & getCollisionFilters() const;

    virtual ~hkpCollisionFilterList();
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;

    hkArray<hkpCollisionFilter const *> m_collisionFilters;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOLLISIONFILTERLIST_H__

