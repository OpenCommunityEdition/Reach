#pragma once
#ifndef __HKKDTREEUTILS_H__
#define __HKKDTREEUTILS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkBaseTypes.h"

class hkKdTree;
class hkKdTreeCastCollector;
class hkVector4;

class hkKdTreeUtils
{
public:
    static hkBool castRayIterative(hkKdTree const * tree, hkVector4 const & start, hkVector4 const & end, hkKdTreeCastCollector * collector);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKKDTREEUTILS_H__

