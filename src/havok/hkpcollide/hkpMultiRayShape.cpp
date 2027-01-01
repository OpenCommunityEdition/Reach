/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpMultiRayShape.h"

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMultiRayShape::hkpMultiRayShape(Ray const * rays, int numRays, float rayPenetrationDistance)
    : hkpShape(HK_SHAPE_MULTI_RAY), m_rayPenetrationDistance(rayPenetrationDistance)
{
    Ray * ray = m_rays.expandBy(numRays);
    for (int i = numRays - 1; i >= 0; --i)
    {
        *ray = *rays;
        hkVector4 direction;
        direction.setSub4(ray->m_end, ray->m_start);
        ray->m_start(3) = direction.length3();
        direction.normalize3();
        direction.mul4(m_rayPenetrationDistance);
        ray->m_end.add4(direction);
        ++ray;
        ++rays;
    }
}

void hkpMultiRayShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    // The rays are probes and provide no surface for another ray to hit.
}

hkBool hkpMultiRayShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    return false;
}

void hkpMultiRayShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    hkInplaceArrayAligned16<Ray, 16> transformed;
    transformed.setSize(m_rays.getSize());
    hkVector4Util::transformPoints(transform, &m_rays[0].m_start, m_rays.getSize() * 2, &transformed[0].m_start);

    hkVector4 minimum;
    hkVector4 maximum;
    minimum.setAll3(3.40282e+38f);
    maximum.setAll3(-3.40282e+38f);
    Ray const * ray = &transformed[0];
    for (int i = 0; i < transformed.getSize(); ++i)
    {
        minimum.setMin4(minimum, ray->m_end);
        minimum.setMin4(minimum, ray->m_start);
        maximum.setMax4(maximum, ray->m_end);
        maximum.setMax4(maximum, ray->m_start);
        ++ray;
    }
    bounds.m_min = minimum;
    bounds.m_max = maximum;
}

void hkpMultiRayShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addArray("Rays", m_rays);
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpMultiRayShape::hkpMultiRayShape(struct hkpMultiRayShape::Ray const *, int, float);
// public: virtual void hkpMultiRayShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual class hkBool hkpMultiRayShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpMultiRayShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual void hkpMultiRayShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: struct hkpMultiRayShape::Ray & hkpMultiRayShape::Ray::operator=(struct hkpMultiRayShape::Ray const &);
// public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::setSize(int);
// public: struct hkpMultiRayShape::Ray * hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::expandBy(int);
// public: hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>::~hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>(void);
// public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(void);
// public: struct hkpMultiRayShape::Ray & hkArrayBase<struct hkpMultiRayShape::Ray>::operator[](int);
// public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_setSize(class hkMemoryAllocator &, int);
// public: struct hkpMultiRayShape::Ray * hkArrayBase<struct hkpMultiRayShape::Ray>::_expandBy(class hkMemoryAllocator &, int);
// public: hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>::hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>(int);
// public: void hkStatisticsCollector::addArray<struct hkpMultiRayShape::Ray>(char const *, class hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator> const &);
// public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(struct hkpMultiRayShape::Ray *, int, int);
// public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, int);
// public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_reserve(class hkMemoryAllocator &, int);
// public: struct hkpMultiRayShape::Ray const * hkArrayBase<struct hkpMultiRayShape::Ray>::begin(void) const;
// public: static void hkArrayUtil::construct<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, struct hkTraitBool<0>);

//public: hkpMultiRayShape::hkpMultiRayShape(struct hkpMultiRayShape::Ray const *, int, float)
//{
//    mangled_ppc("??0hkpMultiRayShape@@QAA@PBURay@0@HM@Z");
//};

//public: virtual void hkpMultiRayShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpMultiRayShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual class hkBool hkpMultiRayShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpMultiRayShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpMultiRayShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpMultiRayShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual void hkpMultiRayShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpMultiRayShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: struct hkpMultiRayShape::Ray & hkpMultiRayShape::Ray::operator=(struct hkpMultiRayShape::Ray const &)
//{
//    mangled_ppc("??4Ray@hkpMultiRayShape@@QAAAAU01@ABU01@@Z");
//};

//public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::setSize(int)
//{
//    mangled_ppc("?setSize@?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAAXH@Z");
//};

//public: struct hkpMultiRayShape::Ray * hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::expandBy(int)
//{
//    mangled_ppc("?expandBy@?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAAPAURay@hkpMultiRayShape@@H@Z");
//};

//public: hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>::~hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>(void)
//{
//    mangled_ppc("??1?$hkInplaceArrayAligned16@URay@hkpMultiRayShape@@$0BA@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@URay@hkpMultiRayShape@@@@QAA@XZ");
//};

//public: struct hkpMultiRayShape::Ray & hkArrayBase<struct hkpMultiRayShape::Ray>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAAAURay@hkpMultiRayShape@@H@Z");
//};

//public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_setSize(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_setSize@?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkpMultiRayShape::Ray * hkArrayBase<struct hkpMultiRayShape::Ray>::_expandBy(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_expandBy@?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAPAURay@hkpMultiRayShape@@AAVhkMemoryAllocator@@H@Z");
//};

//public: hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>::hkInplaceArrayAligned16<struct hkpMultiRayShape::Ray, 16>(int)
//{
//    mangled_ppc("??0?$hkInplaceArrayAligned16@URay@hkpMultiRayShape@@$0BA@@@QAA@H@Z");
//};

//public: void hkStatisticsCollector::addArray<struct hkpMultiRayShape::Ray>(char const *, class hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator> const &)
//{
//    mangled_ppc("??$addArray@URay@hkpMultiRayShape@@@hkStatisticsCollector@@QAAXPBDABV?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>::hkArray<struct hkpMultiRayShape::Ray, struct hkContainerHeapAllocator>(struct hkpMultiRayShape::Ray *, int, int)
//{
//    mangled_ppc("??0?$hkArray@URay@hkpMultiRayShape@@UhkContainerHeapAllocator@@@@QAA@PAURay@hkpMultiRayShape@@HH@Z");
//};

//public: hkArrayBase<struct hkpMultiRayShape::Ray>::hkArrayBase<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, int)
//{
//    mangled_ppc("??0?$hkArrayBase@URay@hkpMultiRayShape@@@@QAA@PAURay@hkpMultiRayShape@@HH@Z");
//};

//public: void hkArrayBase<struct hkpMultiRayShape::Ray>::_reserve(class hkMemoryAllocator &, int)
//{
//    mangled_ppc("?_reserve@?$hkArrayBase@URay@hkpMultiRayShape@@@@QAAXAAVhkMemoryAllocator@@H@Z");
//};

//public: struct hkpMultiRayShape::Ray const * hkArrayBase<struct hkpMultiRayShape::Ray>::begin(void) const
//{
//    mangled_ppc("?begin@?$hkArrayBase@URay@hkpMultiRayShape@@@@QBAPBURay@hkpMultiRayShape@@XZ");
//};

//public: static void hkArrayUtil::construct<struct hkpMultiRayShape::Ray>(struct hkpMultiRayShape::Ray *, int, struct hkTraitBool<0>)
//{
//    mangled_ppc("??$construct@URay@hkpMultiRayShape@@@hkArrayUtil@@SAXPAURay@hkpMultiRayShape@@HU?$hkTraitBool@$0A@@@@Z");
//};

