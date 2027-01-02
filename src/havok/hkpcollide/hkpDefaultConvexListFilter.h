#pragma once
#ifndef __HKPDEFAULTCONVEXLISTFILTER_H__
#define __HKPDEFAULTCONVEXLISTFILTER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpConvexListFilterClass.h"

class hkpDefaultConvexListFilter : public hkpConvexListFilter
{
public:
    hkpDefaultConvexListFilter() {}
    static hkClass const & staticClass();

    explicit hkpDefaultConvexListFilter(hkFinishLoadedObjectFlag flag)
        : hkpConvexListFilter(flag)
    {
    }

    virtual ConvexListCollisionType getConvexListCollisionType(hkpCdBody const & a, hkpCdBody const & b,
        hkpCollisionInput const & input) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPDEFAULTCONVEXLISTFILTER_H__

