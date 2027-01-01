#pragma once
#ifndef __HKPSIMPLESHAPEPHANTOMCLASS_H__
#define __HKPSIMPLESHAPEPHANTOMCLASS_H__

/* ---------- headers */

#include "havok/hkpdynamics/hkpShapePhantom.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSimpleShapePhantom : public hkpShapePhantom
{
public:
    struct CollisionDetail
    {
        static hkClass const & staticClass();

        hkpCollidable * m_collidable;
    };

    class OrderByUid
    {
    public:
        hkBool operator()(CollisionDetail const & a, CollisionDetail const & b);
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    hkpSimpleShapePhantom(hkpShape const * shape, hkTransform const & transform, unsigned int collisionFilterInfo);

    explicit hkpSimpleShapePhantom(hkFinishLoadedObjectFlag flag)
        : hkpShapePhantom(flag)
    {
    }

    virtual ~hkpSimpleShapePhantom();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpPhantomType getType() const;
    virtual void addOverlappingCollidable(hkpCollidable * collidable);
    virtual hkBool isOverlappingCollidableAdded(hkpCollidable const * collidable);
    virtual void removeOverlappingCollidable(hkpCollidable * collidable);
    virtual void ensureDeterministicOrder();
    virtual hkpPhantom * clone() const;
    virtual void deallocateInternalArrays();

    virtual void setPositionAndLinearCast(hkVector4 const & position, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void setTransformAndLinearCast(hkTransform const & transform, hkpLinearCastInput const & input,
        hkpCdPointCollector & collector, hkpCdPointCollector * startCollector);
    virtual void getClosestPoints(hkpCdPointCollector & collector, hkpCollisionInput const * input);
    virtual void getPenetrations(hkpCdBodyPairCollector & collector, hkpCollisionInput const * input);

    hkArray<CollisionDetail> m_collisionDetails;
    hkBool m_orderDirty;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapePhantomClass;
extern hkClass const hkpCollidableClass;
extern hkClass const hkpSimpleShapePhantomCollisionDetailClass;
extern hkTypeInfo const hkpSimpleShapePhantomCollisionDetailTypeInfo;
extern hkClass const hkpSimpleShapePhantomClass;
extern hkTypeInfo const hkpSimpleShapePhantomTypeInfo;

/* ---------- public code */

#endif // __HKPSIMPLESHAPEPHANTOMCLASS_H__

