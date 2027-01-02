#pragma once
#ifndef __HKPMOPPCACHEDSHAPEMEDIATORINTERNAL_H__
#define __HKPMOPPCACHEDSHAPEMEDIATORINTERNAL_H__

#ifdef HK_HKPMOPPCACHEDSHAPEMEDIATOR_INTERNAL

struct hkpMoppSplittingPlaneDirection
{
    hkVector4 m_direction;
    int m_index;
    float m_weight;
    int m_reserved[2];
};

struct hkpMoppCachedShapeMediator::hkpConvexShapeData
{
    struct Extent
    {
        float m_min;
        float m_max;
    };

    hkpShapeKey m_key;
    Extent m_extents[13];
};

#endif // HK_HKPMOPPCACHEDSHAPEMEDIATOR_INTERNAL

#endif // __HKPMOPPCACHEDSHAPEMEDIATORINTERNAL_H__
