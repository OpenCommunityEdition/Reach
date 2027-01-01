#pragma once
#ifndef __HKKDTREEAABBCASTUTILS_H__
#define __HKKDTREEAABBCASTUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

class hkKdTree;

class hkKdTreeCastCollector
{
public:
    virtual ~hkKdTreeCastCollector();

protected:
    virtual hkBool addMidPhaseHit(unsigned long primitiveId) = 0;
    virtual hkBool hasHit() = 0;
    virtual float getHitFraction() = 0;
};

class hkKdTreeAabbCastUtils
{
public:
    struct hkCastAabbInput
    {
        hkCastAabbInput() {}

        hkVector4 m_from;
        hkVector4 m_to;
        hkVector4 m_halfExtents;
    };

    static hkBool castAabb(hkKdTree const * tree, hkCastAabbInput & input, hkKdTreeCastCollector * collector, float earlyOutDistance);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkKdTreeCastCollector::~hkKdTreeCastCollector()
{
}

#endif // __HKKDTREEAABBCASTUTILS_H__

