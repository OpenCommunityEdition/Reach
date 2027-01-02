#pragma once
#ifndef __HKKDTREEAABBQUERYUTILSINTERNAL_H__
#define __HKKDTREEAABBQUERYUTILSINTERNAL_H__

#ifdef HK_KDTREEAABBQUERYUTILS_INTERNAL

#include "havok/hkinternal/hkKdTree.h"

hkKdTreeNode const * hkGetNodeFromMainMemory(hkKdTreeNode const * ppuNode, hkBool waitForCompletion = true);
hkKdTreeNode const * hkGetLeftMainMemoryAddr(hkKdTreeNode const & spuNode, hkKdTreeNode const * ppuNode);
hkKdTreeNode const * hkGetRightMainMemoryAddr(hkKdTreeNode const & spuNode, hkKdTreeNode const * ppuNode);
hkKdTreeProjectedEntry const * hkGetProjectedEntry(hkKdTreeNode const & spuNode, hkKdTreeProjectedEntry const * base, int primIdx = 0);
float hkConvertSplitTypeToReal(hkUint16 in, float offset, float scale);

static inline __vector4 hkGetOneOver65K()
{
    static __vector4 x = { 1.0f / 65535.0f, 1.0f / 65535.0f, 1.0f / 65535.0f, 1.0f / 65535.0f };
    return x;
}

class hkKdTreeMath
{
public:
    static inline void getAabbFromProjectedEntry(hkKdTreeProjectedEntry const * aabbData, hkAabb & aabb, hkVector4 const & offset, hkVector4 const & scale);
};

inline void hkKdTreeMath::getAabbFromProjectedEntry(hkKdTreeProjectedEntry const * aabbData, hkAabb & aabb, hkVector4 const & offset, hkVector4 const & scale)
{
    hkVector4 scaledScale;
    scaledScale.getQuad() = hkGetOneOver65K();
    scaledScale.mul4(scale);
    (void)aabbData;
    (void)aabb;
    (void)offset;
}

#endif // HK_KDTREEAABBQUERYUTILS_INTERNAL

#endif // __HKKDTREEAABBQUERYUTILSINTERNAL_H__
