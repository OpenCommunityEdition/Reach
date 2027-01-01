#pragma once
#ifndef __HKPGROUPCOLLISIONFILTER_H__
#define __HKPGROUPCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

class hkpGroupCollisionFilter : public hkpCollisionFilter
{
public:
    static hkClass const & staticClass();
    hkpGroupCollisionFilter();
    hkBool isCollisionEnabled(unsigned int infoA, unsigned int infoB) const;
    void enableCollisionGroups(unsigned int groupsA, unsigned int groupsB);
    void disableCollisionGroups(unsigned int groupsA, unsigned int groupsB);

    explicit hkpGroupCollisionFilter(hkFinishLoadedObjectFlag flag)
        : hkpCollisionFilter(flag)
    {
    }

    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;

    hkBool m_noGroupCollisionEnabled;
    unsigned int m_collisionGroups[32];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGROUPCOLLISIONFILTER_H__

