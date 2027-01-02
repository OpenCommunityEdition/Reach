#pragma once
#ifndef __HKKDTREEUTILS_H__
#define __HKKDTREEUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkVector4.h"

class hkKdTree;
class hkKdTreeCastCollector;
class hkKdTreeBundleCastCollector;
class hkVector4;

class hkKdTreeUtils
{
public:
    struct RayBundle
    {
        hkVector4 m_vec[3];
    };

    static hkBool castRayIterative(hkKdTree const * tree, hkVector4 const & start, hkVector4 const & end, hkKdTreeCastCollector * collector);
    static hkBool castRayBundleIterative(hkKdTree const * tree, RayBundle const & start, RayBundle const & end, hkKdTreeBundleCastCollector * collector, hkVector4Comparison::Mask rayMask);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREEUTILS_H__


