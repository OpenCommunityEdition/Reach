#pragma once
#ifndef __HKPMOPPBVTREESHAPECLASS_H__
#define __HKPMOPPBVTREESHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Comparison.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCode;
class hkStatisticsCollector;
class hkpCdBody;
class hkpRayHitCollector;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;

class hkMoppBvTreeShapeBase : public hkpBvTreeShape
{
public:
    hkMoppBvTreeShapeBase(hkpShapeType type, hkpMoppCode const * code);
    virtual void queryObb(hkTransform const & transform, hkVector4 const & halfExtents, float tolerance, hkArray<unsigned int> & hits) const;
    virtual void queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const;
    virtual unsigned int queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxHits) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const = 0;

    hkpMoppCode const * m_code;
    unsigned char const * m_moppData;
    unsigned int m_moppDataSize;
    hkVector4 m_codeInfoCopy;
};

class hkpMoppBvTreeShape : public hkMoppBvTreeShapeBase
{
public:
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpMoppBvTreeShape(class hkpShapeCollection const * collection, hkpMoppCode const * code);
    explicit hkpMoppBvTreeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpMoppBvTreeShape();

    virtual void getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const;
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & results, hkVector4Comparison const & mask) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;

    class hkpShapeCollection const * getShapeCollection() const;
    hkpMoppCode const * getMoppCode() const;
    hkpSingleShapeContainer m_child;
    int m_childSize;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpMoppCodeClass;
extern hkClass const hkpSingleShapeContainerClass;
extern hkClass const hkpBvTreeShapeClass;
extern hkClass const hkMoppBvTreeShapeBaseClass;
extern hkClass const hkpMoppBvTreeShapeClass;
extern hkTypeInfo const hkpMoppBvTreeShapeTypeInfo;

/* ---------- public code */

#endif // __HKPMOPPBVTREESHAPECLASS_H__

