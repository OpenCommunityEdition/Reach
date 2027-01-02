#pragma once
#ifndef __HKPGSK_H__
#define __HKPGSK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpinternal/hkpGskCache.h"

#include "havok/hkbase/hkLineSegmentUtil.h"
#include "havok/hkpcollide/hkpCdVertex.h"

enum hkpGskStatus;
enum hkResult;
struct hkpGskOut;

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

    hkpGsk();
    void init(hkpConvexShape const *, hkpConvexShape const *, hkpGskCache const &);
    hkpGskStatus getClosestFeature(hkpConvexShape const *, hkpConvexShape const *, hkTransform const &, hkVector4 &);
    void checkForChangesAndUpdateCache(hkpGskCache & cache) const;
    void convertFeatureToClosestDistance(hkVector4 const & closestFeature, hkpGskOut & out);

    void exitAndExportCacheImpl(hkpGskCache & cache) const;

protected:
    friend class hkpGskBaseAgent;
    hkPadSpu<int> m_dimA;
    hkPadSpu<int> m_dimB;
    hkPadSpu<int> m_maxDimA;
    hkPadSpu<int> m_maxDimB;
    hkPadSpu<unsigned int> m_flags;
    hkPadSpu<int> m_featureChange;
    hkpCdVertex m_verticesA[4];
    hkVector4 m_verticesB[4];
    hkVector4 m_support[4];
    hkpCdVertex m_verticesBinB[4];
    hkVector4 m_closestPoint;
    hkLineSegmentUtil::ClosestLineSegLineSegResult m_lineLineResult;
    hkVector4 m_separatingNormal;
    hkPadSpu<int> m_case;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSK_H__

