#pragma once
#ifndef __HKPGSK_H__
#define __HKPGSK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpinternal/hkpGskCache.h"

enum hkResult;

class hkpGsk
{
public:
    struct GetClosesetPointInput
    {
        GetClosesetPointInput();
        hkPadSpu<hkTransform const *> m_aTb;
        hkPadSpu<hkTransform const *> m_transformA;
        hkPadSpu<hkpConvexShape const *> m_shapeA;
        hkPadSpu<hkpConvexShape const *> m_shapeB;
        hkPadSpu<float> m_tolerance;
    };
    static hkResult getClosestPoint(GetClosesetPointInput const &, hkpGskCache &, hkVector4 &, hkVector4 &);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSK_H__

