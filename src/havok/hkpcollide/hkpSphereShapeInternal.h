#pragma once
#ifndef __HKPSPHERESHAPEINTERNAL_H__
#define __HKPSPHERESHAPEINTERNAL_H__

#ifdef HK_SPHERE_SHAPE_INTERNAL

#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

class hkpRayShapeCollectionFilter;

struct hkpShapeRayBundleCastInput
{
    hkVector4 m_from[3];
    hkVector4 m_to[3];
    unsigned int m_filterInfo;
    hkpRayShapeCollectionFilter const * m_rayShapeCollectionFilter;
};

struct hkpShapeRayBundleCastOutput
{
    hkpShapeRayCastOutput m_outputs[4];
};

class hkpSphereUtil
{
public:
    static hkBool castRayUtil(float radius, hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results);

protected:
    hkpSphereUtil();
};

#endif // HK_SPHERE_SHAPE_INTERNAL

#endif // __HKPSPHERESHAPEINTERNAL_H__
