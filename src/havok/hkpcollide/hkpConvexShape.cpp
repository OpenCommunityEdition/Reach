/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

#include "havok\hkpcollide\hkpConvexShape.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Shape\\Convex\\hkpConvexShape.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float hkpConvexShape::getMaximumProjection(hkVector4 const & direction) const
{
    hkpCdVertex vertex;
    getSupportingVertex(direction, vertex);
    float projection = float(vertex.dot3(direction)) + m_radius;
    return projection;
}

void hkpConvexShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input,
    hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpShape const * thisShape = this;
#line 37
    HK_ASSERT2(0x7f1735a0, cdBody.getShape() == thisShape, "inconsistent cdBody, shapePointer is wrong");
    hkpShapeRayCastOutput results;
    results.m_hitFraction = collector.m_earlyOutHitFraction;
    if (thisShape->castRay(input, results))
    {
#line 44
        HK_ASSERT2(0x6ad83e81, results.m_shapeKeys[0] == HK_INVALID_SHAPE_KEY, "Non leaf convex shape needs to override castRayWithCollector");
        results.m_normal._setMul3(cdBody.getTransform().getRotation(), results.m_normal);
        collector.addRayHit(cdBody, results);
    }
}

int hkpConvexShape::weldContactPointImpl(unsigned short *, unsigned char &, hkVector4 &,
    hkTransform const *, hkpConvexShape const *, hkTransform const *, hkVector4 &) const
{
    return WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
}

void hkpConvexShape::getCentreImpl(hkVector4 & centre) const
{
    hkpShape const * thisShape = this;
    hkAabb aabb;
    thisShape->getAabb(hkTransform::getIdentity(), 0.0f, aabb);
    centre.setAdd4(aabb.m_max, aabb.m_min);
    hkSimdReal scale(0.5f);
    centre.mul4(scale);
}

hkpConvexTransformShapeBase::hkpConvexTransformShapeBase(hkpShapeType type, float radius,
    hkpConvexShape const * child, hkpShapeContainer::ReferencePolicy policy)
    : hkpConvexShape(type, radius), m_childShape(child, policy)
{
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpConvexTransformShapeBase::`RTTI Complete Object Locator'; // "??_R4hkpConvexTransformShapeBase@@6B@"
// hkpConvexTransformShapeBase::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpConvexTransformShapeBase@@8"
// hkpConvexTransformShapeBase::`RTTI Base Class Array'; // "??_R2hkpConvexTransformShapeBase@@8"
// hkpConvexTransformShapeBase::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpConvexTransformShapeBase@@8"
// float hkConvexShapeDefaultRadius; // "?hkConvexShapeDefaultRadius@@3MA"
// class hkpConvexTransformShapeBase::`RTTI Type Descriptor'; // "??_R0?AVhkpConvexTransformShapeBase@@@8"

// public: virtual float hkpConvexShape::getMaximumProjection(class hkVector4const &) const;
// public: virtual void hkpConvexShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// protected: virtual int hkpConvexShape::weldContactPointImpl(unsigned short *, unsigned char &, class hkVector4&, class hkTransform const *, class hkpConvexShape const *, class hkTransform const *, class hkVector4&) const;
// protected: virtual void hkpConvexShape::getCentreImpl(class hkVector4&) const;
// public: hkpConvexTransformShapeBase::hkpConvexTransformShapeBase(enum hkpShapeType, float, class hkpConvexShape const *, enum hkpShapeContainer::ReferencePolicy);

//public: virtual float hkpConvexShape::getMaximumProjection(class hkVector4const &) const
//{
//    mangled_ppc("?getMaximumProjection@hkpConvexShape@@UBAMABVhkVector4@@@Z");
//};

//public: virtual void hkpConvexShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpConvexShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//protected: virtual int hkpConvexShape::weldContactPointImpl(unsigned short *, unsigned char &, class hkVector4&, class hkTransform const *, class hkpConvexShape const *, class hkTransform const *, class hkVector4&) const
//{
//    mangled_ppc("?weldContactPointImpl@hkpConvexShape@@MBAHPAGAAEAAVhkVector4@@PBVhkTransform@@PBV1@32@Z");
//};

//protected: virtual void hkpConvexShape::getCentreImpl(class hkVector4&) const
//{
//    mangled_ppc("?getCentreImpl@hkpConvexShape@@MBAXAAVhkVector4@@@Z");
//};

//public: hkpConvexTransformShapeBase::hkpConvexTransformShapeBase(enum hkpShapeType, float, class hkpConvexShape const *, enum hkpShapeContainer::ReferencePolicy)
//{
//    mangled_ppc("??0hkpConvexTransformShapeBase@@QAA@W4hkpShapeType@@MPBVhkpConvexShape@@W4ReferencePolicy@hkpShapeContainer@@@Z");
//};

