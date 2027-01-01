#pragma once
#ifndef __HKPDISABLEENTITYCOLLISIONFILTER_H__
#define __HKPDISABLEENTITYCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkbase/hkArrayInline.h"

extern hkClass const hkpEntityClass;

extern hkClass const hkpDisableEntityCollisionFilterClass;

class hkpDisableEntityCollisionFilter : public hkpCollisionFilter, public hkpEntityListener
{
public:
    static hkClass const & staticClass();

    explicit hkpDisableEntityCollisionFilter(hkFinishLoadedObjectFlag flag)
        : hkpCollisionFilter(flag), m_disabledEntities(flag)
    {
    }

    hkpDisableEntityCollisionFilter();
    hkBool addEntityToFilter(hkpEntity * entity);
    hkBool removeEntityFromFilter(hkpEntity * entity);

    virtual ~hkpDisableEntityCollisionFilter();
    virtual hkBool isCollisionEnabled(hkpCollidable const & a, hkpCollidable const & b) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerB, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpCollisionInput const & input, hkpCdBody const & a, hkpCdBody const & b,
        hkpShapeContainer const & containerA, hkpShapeContainer const & containerB, unsigned int keyA, unsigned int keyB) const;
    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const & input, hkpShape const & shape,
        hkpShapeContainer const & container, unsigned int key) const;
    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const & input, hkpCollidable const & collidable) const;

    virtual void entityRemovedCallback(hkpEntity * entity);
    virtual void entityDeletedCallback(hkpEntity * entity);

    hkArray<hkpEntity *> m_disabledEntities;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDISABLEENTITYCOLLISIONFILTER_H__

