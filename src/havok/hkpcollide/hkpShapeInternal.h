#pragma once
#ifndef __HKPSHAPEINTERNAL_H__
#define __HKPSHAPEINTERNAL_H__

#ifdef HK_SHAPE_INTERNAL

#include "havok/hkbase/hkVector4.h"

class hkpRayShapeCollectionFilter;

struct hkpShapeRayBundleCastInput
{
    inline hkpShapeRayBundleCastInput();

    hkVector4 m_from[3];
    hkVector4 m_to[3];
    hkUint32 m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

inline hkpShapeRayBundleCastInput::hkpShapeRayBundleCastInput()
    : m_filterInfo(0),
      m_rayShapeCollectionFilter(HK_NULL)
{
}

#endif // HK_SHAPE_INTERNAL

#endif // __HKPSHAPEINTERNAL_H__
