/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok\hkpcollide\hkpTransformShape.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#define __FILE_HAVOK__ ".\\Shape\\Misc\\Transform\\hkpTransformShape.cpp"

void hkpTransformShape::setTransform(hkTransform const & transform)
{
    m_transform = transform;
    m_rotation.set(m_transform.getRotation());
}

hkpTransformShape::hkpTransformShape(hkpShape const * childShape, hkTransform const & transform)
    : hkpShape(HK_SHAPE_TRANSFORM), m_childShape(childShape, hkpShapeContainer::REFERENCE_POLICY_INCREMENT)
{
#line 57
    HK_ASSERT2(0x6acf0520, childShape != HK_NULL, "Child shape cannot be NULL");
    setTransform(transform);
}

void hkpTransformShape::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    hkpTransformShape const * shape = this;
    hkTransform childTransform;
    childTransform.setMul(transform, shape->m_transform);
    shape->getChildShape()->getAabb(childTransform, tolerance, bounds);
}

float hkpTransformShape::getMaximumProjection(hkVector4 const & direction) const
{
    hkVector4 localDir;
    localDir._setRotatedInverseDir(m_transform.getRotation(), direction);
    float len = getChildShape()->getMaximumProjection(localDir);
    hkVector4 localPos;
    localPos.setMul4(len, localDir);
    hkVector4 worldPos;
    worldPos._setTransformedPos(m_transform, localPos);
    return worldPos.dot3(direction);
}

hkBool hkpTransformShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    hkpTransformShape const * shape = this;
    HK_MONITOR_TIMER("TtrcTransform");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from._setTransformedInversePos(shape->m_transform, input.m_from);
    newInput.m_to._setTransformedInversePos(shape->m_transform, input.m_to);
    output.changeLevel(1);
    hkBool hit = shape->getChildShape()->castRay(newInput, output);
    output.changeLevel(-1);
    if (hit)
    {
        hkVector4 normal;
        *reinterpret_cast<__vector4 *>(&normal) = *reinterpret_cast<__vector4 const *>(&output.m_normal);
        output.m_normal.setRotatedDir(shape->m_transform.getRotation(), normal);
        output.setKey(0);
    }
    HK_MONITOR_TIMER("Et");
    return hit;
}

void hkpTransformShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    hkpTransformShape const * obj = this;
    HK_MONITOR_TIMER("TtrcTransform");
    hkpShapeRayCastInput newInput = input;
    newInput.m_from._setTransformedInversePos(obj->m_transform, input.m_from);
    newInput.m_to._setTransformedInversePos(obj->m_transform, input.m_to);
    hkTransform childToWorld;
    childToWorld.setMul(body.getTransform(), obj->m_transform);
    __declspec(align(16)) hkpCdBody newCdBody(&body, &childToWorld);
    hkpShape const * childShape = obj->getChildShape();
    newCdBody.setShape(childShape, 0);
    childShape->castRayWithCollector(newInput, newCdBody, collector);
    HK_MONITOR_TIMER("Et");
}

void hkpTransformShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("ChildShape", getChildShape(), 0);
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}

hkpShapeContainer const * hkpTransformShape::getContainer() const
{
    return &m_childShape;
}

int hkpTransformShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    int remaining = spuBufferSizeLeft - sizeof(hkpTransformShape);
    int childSize = m_childShape.getChild()->calcSizeForSpu(input, remaining);
    if (childSize < 0)
    {
#line 151
        HK_WARN(0xad23432a, "hkpTransformShape child (" << hkGetShapeTypeName(getChildShape()->getType()) << ") cannot be processed on SPU.");
        return -1;
    }
    if (childSize > remaining)
    {
#line 158
        HK_WARN(0xad23432a, "hkpTransformShape child (" << hkGetShapeTypeName(getChildShape()->getType()) << ") will not fit on SPU.");
        return -1;
    }

    if (m_childShape.getChild() == this + 1)
    {
        const_cast<hkpTransformShape *>(this)->m_childShapeSize = 0;
        return childSize + sizeof(hkpTransformShape);
    }
    const_cast<hkpTransformShape *>(this)->m_childShapeSize = childSize;
    return sizeof(hkpTransformShape);
}

void hkpTransformShape::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpTransformShape::`RTTI Complete Object Locator'; // "??_R4hkpTransformShape@@6B@"
// hkpTransformShape::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpTransformShape@@8"
// hkpTransformShape::`RTTI Base Class Array'; // "??_R2hkpTransformShape@@8"
// hkpTransformShape::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpTransformShape@@8"
// const hkpSingleShapeContainer::`RTTI Complete Object Locator'; // "??_R4hkpSingleShapeContainer@@6B@"
// hkpSingleShapeContainer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpSingleShapeContainer@@8"
// hkpSingleShapeContainer::`RTTI Base Class Array'; // "??_R2hkpSingleShapeContainer@@8"
// hkpSingleShapeContainer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpSingleShapeContainer@@8"
// hkpShapeContainer::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpShapeContainer@@8"
// hkpShapeContainer::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpShapeContainer@@8"
// hkpShapeContainer::`RTTI Base Class Array'; // "??_R2hkpShapeContainer@@8"
// const hkpShapeContainer::`RTTI Complete Object Locator'; // "??_R4hkpShapeContainer@@6B@"
// class hkpTransformShape::`RTTI Type Descriptor'; // "??_R0?AVhkpTransformShape@@@8"
// class hkpSingleShapeContainer::`RTTI Type Descriptor'; // "??_R0?AVhkpSingleShapeContainer@@@8"
// class hkpShapeContainer::`RTTI Type Descriptor'; // "??_R0?AVhkpShapeContainer@@@8"

// public: void hkpTransformShape::setTransform(class hkTransform const &);
// public: hkpTransformShape::hkpTransformShape(class hkpShape const *, class hkTransform const &);
// public: virtual void hkpTransformShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual float hkpTransformShape::getMaximumProjection(class hkVector4const &) const;
// public: virtual class hkBool hkpTransformShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpTransformShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual void hkpTransformShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual class hkpShapeContainer const * hkpTransformShape::getContainer(void) const;
// public: virtual int hkpTransformShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// merged_83F69E48;
// public: static void hkpTransformShape::operator delete(void *);
// public: void hkpShape::castRayWithCollector(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: void hkpShapeRayCastOutput::changeLevel(int);
// public: hkpCdBody::hkpCdBody(class hkpCdBody const *, class hkTransform const *);
// public: void hkpCdBody::setShape(class hkpShape const *, unsigned int);

//public: void hkpTransformShape::setTransform(class hkTransform const &)
//{
//    mangled_ppc("?setTransform@hkpTransformShape@@QAAXABVhkTransform@@@Z");
//};

//public: hkpTransformShape::hkpTransformShape(class hkpShape const *, class hkTransform const &)
//{
//    mangled_ppc("??0hkpTransformShape@@QAA@PBVhkpShape@@ABVhkTransform@@@Z");
//};

//public: virtual void hkpTransformShape::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpTransformShape@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual float hkpTransformShape::getMaximumProjection(class hkVector4const &) const
//{
//    mangled_ppc("?getMaximumProjection@hkpTransformShape@@UBAMABVhkVector4@@@Z");
//};

//public: virtual class hkBool hkpTransformShape::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpTransformShape@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpTransformShape::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpTransformShape@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual void hkpTransformShape::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpTransformShape@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpTransformShape::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpTransformShape@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: virtual int hkpTransformShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpTransformShape@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//merged_83F69E48
//{
//    mangled_ppc("merged_83F69E48");
//};

//public: static void hkpTransformShape::operator delete(void *)
//{
//    mangled_ppc("??3hkpTransformShape@@SAXPAX@Z");
//};

//public: void hkpShape::castRayWithCollector(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollector@hkpShape@@QBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: void hkpShapeRayCastOutput::changeLevel(int)
//{
//    mangled_ppc("?changeLevel@hkpShapeRayCastOutput@@QAAXH@Z");
//};

//public: hkpCdBody::hkpCdBody(class hkpCdBody const *, class hkTransform const *)
//{
//    mangled_ppc("??0hkpCdBody@@QAA@PBV0@PBVhkTransform@@@Z");
//};

//public: void hkpCdBody::setShape(class hkpShape const *, unsigned int)
//{
//    mangled_ppc("?setShape@hkpCdBody@@QAAXPBVhkpShape@@I@Z");
//};
