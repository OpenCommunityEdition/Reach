#pragma once
#ifndef __HKPAABBPHANTOM_H__
#define __HKPAABBPHANTOM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpdynamics/hkpPhantom.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMath.h"

class hkpAabbPhantom : public hkpPhantom
{
public:
    hkpAabbPhantom(hkAabb const & aabb, unsigned int filterInfo);
    hkArray<hkpCollidable *> & getOverlappingCollidables();
    void castRay(struct hkpWorldRayCastInput const & input, class hkpRayHitCollector & collector) const;
    void castRay(struct hkpWorldRayCastInput const & input, struct hkpWorldRayCastOutput & output) const;
    void linearCast(hkpCollidable const * const collidable, struct hkpLinearCastInput const & input,
        class hkpCdPointCollector & collector, class hkpCdPointCollector * startCollector) const;
    hkAabb const & getAabb() const;
    void setAabb(hkAabb const & aabb);
    class OrderByUid
    {
    public:
        hkBool operator()(hkpCollidable const * a, hkpCollidable const * b);
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    explicit hkpAabbPhantom(hkFinishLoadedObjectFlag flag)
        : hkpPhantom(flag)
    {
        if (flag.m_finishing)
        {
            ensureSpuAlignment();
        }
    }

    virtual ~hkpAabbPhantom();
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkpPhantomType getType() const;
    virtual void calcAabb(hkAabb & aabb);
    virtual void addOverlappingCollidable(hkpCollidable * collidable);
    virtual hkBool isOverlappingCollidableAdded(hkpCollidable const * collidable);
    virtual void removeOverlappingCollidable(hkpCollidable * collidable);
    virtual void ensureDeterministicOrder();
    virtual hkpPhantom * clone() const;
    virtual void deallocateInternalArrays();

    hkAabb m_aabb;
    hkArray<hkpCollidable *> m_overlappingCollidables;
    hkBool m_orderDirty;

protected:
    virtual hkMotionState * getMotionState() { return HK_NULL; }

private:
    void ensureSpuAlignment()
    {
        typedef unsigned long hkUlong;
        int capacity = m_overlappingCollidables.getCapacity();
        hkpCollidable ** begin = m_overlappingCollidables.begin();
        if (capacity == 0 || ((hkUlong)begin & 0xf) != 0)
        {
            int newCapacity = hkMath::max2(4, capacity + 1);
            m_overlappingCollidables.reserveExactly(newCapacity);
        }
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Phantom/hkpAabbPhantom.inl"
#line 46
        HK_ASSERT2(0xdafe0001, ( ( (hkUlong) m_overlappingCollidables.begin() ) & 0x0f ) == 0, "Could not align collidables");
#pragma pop_macro("__FILE_HAVOK__")
    }
};

inline hkBool hkpAabbPhantom::OrderByUid::operator()(hkpCollidable const * a, hkpCollidable const * b)
{
    return a->getBroadPhaseHandle()->m_id < b->getBroadPhaseHandle()->m_id;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPAABBPHANTOM_H__

