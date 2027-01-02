#pragma once
#ifndef __HKPNULLCOLLISIONFILTER_H__
#define __HKPNULLCOLLISIONFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"

class hkpNullCollisionFilter : public hkpCollisionFilter
{
public:
    hkpNullCollisionFilter()
    {
        m_type = HK_FILTER_NULL;
    }

    static hkClass const & staticClass();

    explicit hkpNullCollisionFilter(hkFinishLoadedObjectFlag flag)
        : hkpCollisionFilter(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_FILTER_NULL;
        }
    }

    virtual ~hkpNullCollisionFilter();

    // This filter accepts every body pair, collection child and ray hit.
    virtual hkBool isCollisionEnabled(hkpCollidable const &, hkpCollidable const &) const
    {
        return true;
    }

    virtual hkBool isCollisionEnabled(hkpCollisionInput const &, hkpCdBody const &, hkpCdBody const &,
        hkpShapeContainer const &, unsigned int) const
    {
        return true;
    }

    virtual hkBool isCollisionEnabled(hkpCollisionInput const &, hkpCdBody const &, hkpCdBody const &,
        hkpShapeContainer const &, hkpShapeContainer const &, unsigned int, unsigned int) const
    {
        return true;
    }

    virtual hkBool isCollisionEnabled(hkpShapeRayCastInput const &, hkpShape const &,
        hkpShapeContainer const &, unsigned int) const
    {
        return true;
    }

    virtual hkBool isCollisionEnabled(hkpWorldRayCastInput const &, hkpCollidable const &) const
    {
        return true;
    }
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPNULLCOLLISIONFILTER_H__

