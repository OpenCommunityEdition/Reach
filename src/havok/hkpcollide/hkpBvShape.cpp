/* ---------- headers */

#include "havok\hkpcollide\hkpBvShape.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Misc\\Bv\\hkpBvShape.cpp"

hkpBvShape::hkpBvShape(hkpShape const * boundingVolumeShape, hkpShape const * childShape)
    : hkpShape(HK_SHAPE_BV),
      m_boundingVolumeShape(boundingVolumeShape),
      m_childShape(childShape, hkpShapeContainer::REFERENCE_POLICY_INCREMENT)
{
#line 18
    HK_ASSERT2(0x1f5e7ff0, childShape != HK_NULL, "Child shape cannot be NULL");
    HK_ASSERT2(0x2d058dd7, boundingVolumeShape != HK_NULL, "Bounding volume cannot be NULL");
    m_boundingVolumeShape->addReference();
}

hkpBvShape::~hkpBvShape()
{
    m_boundingVolumeShape->removeReference();
}

void hkpBvShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    getBoundingVolumeShape()->getAabb(transform, tolerance, bounds);
}

hkBool hkpBvShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    HK_MONITOR_TIMER("TtrcBvShape");
    output.changeLevel(1);
    hkBool hit = m_childShape->castRay(input, output);
    output.changeLevel(-1);
    if (hit)
    {
        output.setKey(0);
    }
    HK_MONITOR_TIMER("Et");
    return hit;
}

void hkpBvShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    HK_MONITOR_TIMER("TtrcBvShape");
    {
        hkpShape const * childShape;
        {
            __declspec(align(16)) hkpCdBody childBody(&body);
            childShape = getChildShape();
            childBody.setShape(childShape, 0);
            childShape->castRayWithCollector(input, childBody, collector);
        }
    }
    HK_MONITOR_TIMER("Et");
}

void hkpBvShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("Child", getChildShape(), 0);
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}

hkpShapeContainer const * hkpBvShape::getContainer() const
{
    return &m_childShape;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpBvShape::hkpBvShape(class hkpShape const *, class hkpShape const *);
// public: virtual hkpBvShape::~hkpBvShape(void);
// public: virtual void hkpBvShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual class hkBool hkpBvShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpBvShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual void hkpBvShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual class hkpShapeContainer const * hkpBvShape::getContainer(void) const;

//public: hkpBvShape::hkpBvShape(class hkpShape const *, class hkpShape const *)
//{
//    mangled_ppc("??0hkpBvShape@@QAA@PBVhkpShape@@0@Z");
//};

//public: virtual hkpBvShape::~hkpBvShape(void)
//{
//    mangled_ppc("??1hkpBvShape@@UAA@XZ");
//};

//public: virtual void hkpBvShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpBvShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual class hkBool hkpBvShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpBvShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpBvShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpBvShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual void hkpBvShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpBvShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpBvShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpBvShape@@UBAPBVhkpShapeContainer@@XZ");
//};

