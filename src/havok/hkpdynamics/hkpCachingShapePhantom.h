#pragma once
#ifndef __HKPCACHINGSHAPEPHANTOM_H__
#define __HKPCACHINGSHAPEPHANTOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpShapePhantom.h"

class hkpCollisionAgent;

class hkpCachingShapePhantom : public hkpShapePhantom
{
public:
    struct hkpCollisionDetail
    {
        hkpCollisionAgent * m_agent;
        hkpCollidable * m_collidable;
    };

    class OrderByUid
    {
    public:
        hkBool operator()(hkpCollisionDetail const & a, hkpCollisionDetail const & b)
        {
            return a.m_collidable->getBroadPhaseHandle()->m_id < b.m_collidable->getBroadPhaseHandle()->m_id;
        }
    };

    hkpCachingShapePhantom(hkpShape const * shape, hkTransform const & transform, unsigned int filterInfo);

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpCachingShapePhantom(hkFinishLoadedObjectFlag flag)
        : hkpShapePhantom(flag)
    {
    }

    virtual ~hkpCachingShapePhantom();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpPhantomType getType() const;
    virtual void addOverlappingCollidable(hkpCollidable * collidable);
    virtual hkBool isOverlappingCollidableAdded(hkpCollidable const * collidable);
    virtual void removeOverlappingCollidable(hkpCollidable * collidable);
    virtual void ensureDeterministicOrder();
    virtual hkpPhantom * clone() const;
    virtual void updateShapeCollectionFilter();
    virtual void deallocateInternalArrays();

    virtual void setPositionAndLinearCast(hkVector4 const & position, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void setTransformAndLinearCast(hkTransform const & transform, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void getClosestPoints(hkpCdPointCollector & collector, hkpCollisionInput const * input);
    virtual void getPenetrations(hkpCdBodyPairCollector & collector, hkpCollisionInput const * input);


    hkArray<hkpCollisionDetail> m_collisionDetails;
    hkBool m_orderDirty;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCACHINGSHAPEPHANTOM_H__

