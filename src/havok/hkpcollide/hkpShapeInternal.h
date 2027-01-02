#pragma once
#ifndef __HKPSHAPEINTERNAL_H__
#define __HKPSHAPEINTERNAL_H__

#ifdef HK_SHAPE_INTERNAL

#include "havok/hkbase/hkVector4.h"

class hkpRayShapeCollectionFilter;

struct hkpShapeRayBundleCastInput
{
    hkVector4 m_from[3];
    hkVector4 m_to[3];
    hkUint32 m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

#endif // HK_SHAPE_INTERNAL

#endif // __HKPSHAPEINTERNAL_H__
