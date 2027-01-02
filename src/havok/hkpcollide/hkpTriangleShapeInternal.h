#pragma once
#ifndef __HKPTRIANGLESHAPEINTERNAL_H__
#define __HKPTRIANGLESHAPEINTERNAL_H__

#ifdef HK_HKPTRIANGLESHAPE_INTERNAL

#include "havok/hkbase/hkVector4.h"

class hkpRayShapeCollectionFilter;

struct hkpShapeRayBundleCastInput
{
    hkVector4 m_from[3];
    hkVector4 m_to[3];
    unsigned int m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

#endif // HK_HKPTRIANGLESHAPE_INTERNAL

#endif // __HKPTRIANGLESHAPEINTERNAL_H__
