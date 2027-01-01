/* ---------- headers */

#include "havok\hkpcollide\hkpShapeCollection.h"

#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMonitorStream.h"

#define __FILE_HAVOK__ ".\\Shape\\Compound\\Collection\\hkpShapeCollection.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpShapeCollection::hkpShapeCollection(hkpShapeType type, CollectionType collectionType) : hkpShape(type)
{
    m_disableWelding = false;
    m_collectionType = collectionType;
}

hkBool hkpShapeCollection::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const
{
    HK_MONITOR_TIMER("TtrcShpCollect");
    output.changeLevel(1);
    hkpShapeKey hitKey = HK_INVALID_SHAPE_KEY;
    __declspec(align(16)) hkpShapeBuffer buffer;
    if (!input.m_rayShapeCollectionFilter)
    {
        for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
        {
            hkpShape const * child = getChildShape(key, buffer);
            if (child->castRay(input, output))
                hitKey = key;
        }
    }
    else
    {
        for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
        {
            if (input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *this, *this, key))
            {
                hkpShape const * child = getChildShape(key, buffer);
                if (child->castRay(input, output))
                    hitKey = key;
            }
        }
    }
    output.changeLevel(-1);
    if (hitKey != HK_INVALID_SHAPE_KEY)
        output.setKey(hitKey);
    HK_MONITOR_TIMER("Et");
    return hitKey != HK_INVALID_SHAPE_KEY;
}

void hkpShapeCollection::getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const
{
    HK_MONITOR_TIMER("TthkpShapeCollection::getAabb");
    bounds.setEmpty();
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkAabb boundsOut;
    hkpShape const * child;
    for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
    {
        child = getChildShape(key, buffer);
        child->getAabb(transform, tolerance, boundsOut);
        bounds.m_min.setMin4(bounds.m_min, boundsOut.m_min);
        bounds.m_max.setMax4(bounds.m_max, boundsOut.m_max);
    }
    HK_MONITOR_TIMER("Et");
}

float hkpShapeCollection::getMaximumProjection(hkVector4 const & direction) const
{
    __declspec(align(16)) hkpShapeBuffer buffer;
    {
        HK_MONITOR_TIMER("TthkpShapeCollection::getMaximumProjection");
        float result = -3.40282e38f;
        for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
        {
            hkpShape const * child = getChildShape(key, buffer);
            float projection = child->getMaximumProjection(direction);
            result = hkMath::max2(result, projection);
        }
        HK_MONITOR_TIMER("Et");
        return result;
    }
}

void hkpShapeCollection::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    HK_MONITOR_TIMER("TtrcShpCollect");
#line 194
    HK_ASSERT2(0x5c50f827, cdBody.getShape() == this, "inconsistent cdBody, shapePointer is wrong");
    __declspec(align(16)) hkpShapeBuffer buffer;
    if (!input.m_rayShapeCollectionFilter)
    {
        for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
        {
            hkpShape const * child = getChildShape(key, buffer);
            __declspec(align(16)) hkpCdBody childBody(&cdBody);
            childBody.setShape(child, key);
            child->castRayWithCollector(input, childBody, collector);
        }
    }
    else
    {
        for (hkpShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key))
        {
            if (input.m_rayShapeCollectionFilter->isCollisionEnabled(input, *this, *this, key))
            {
                hkpShape const * child = getChildShape(key, buffer);
                __declspec(align(16)) hkpCdBody childBody(&cdBody);
                childBody.setShape(child, key);
                child->castRayWithCollector(input, childBody, collector);
            }
        }
    }
    HK_MONITOR_TIMER("Et");
}

hkpShapeContainer const * hkpShapeCollection::getContainer() const
{
    return this;
}

void hkpShapeCollection::calcContentStatistics(hkStatisticsCollector * collector, hkClass const *) const
{
    hkReferencedObject::calcContentStatistics(collector, &hkpShapeClass);
}

void hkpShapeCollection::setWeldingInfo(hkpShapeKey, short)
{
#line 239
    HK_ASSERT2(0x3b082fa1, false, "Shape does not support welding.");
}

void hkpShapeCollection::initWeldingInfo(hkpWeldingUtility::WeldingType)
{
#line 244
    HK_ASSERT2(0x3b082fa1, false, "Shape does not support welding.");
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpShapeCollection::hkpShapeCollection(enum hkpShapeType, enum hkpShapeCollection::CollectionType);
// public: virtual class hkBool hkpShapeCollection::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const;
// public: virtual void hkpShapeCollection::getAabbImpl(class hkTransform const &, float, class hkAabb &) const;
// public: virtual float hkpShapeCollection::getMaximumProjection(class hkVector4const &) const;
// public: virtual void hkpShapeCollection::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const;
// public: virtual class hkpShapeContainer const * hkpShapeCollection::getContainer(void) const;
// public: virtual void hkpShapeCollection::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const;
// public: virtual void hkpShapeCollection::setWeldingInfo(unsigned int, short);
// public: virtual void hkpShapeCollection::initWeldingInfo(enum hkpWeldingUtility::WeldingType);

//public: hkpShapeCollection::hkpShapeCollection(enum hkpShapeType, enum hkpShapeCollection::CollectionType)
//{
//    mangled_ppc("??0hkpShapeCollection@@QAA@W4hkpShapeType@@W4CollectionType@0@@Z");
//};

//public: virtual class hkBool hkpShapeCollection::castRayImpl(struct hkpShapeRayCastInput const &, struct hkpShapeRayCastOutput &) const
//{
//    mangled_ppc("?castRayImpl@hkpShapeCollection@@UBA?AVhkBool@@ABUhkpShapeRayCastInput@@AAUhkpShapeRayCastOutput@@@Z");
//};

//public: virtual void hkpShapeCollection::getAabbImpl(class hkTransform const &, float, class hkAabb &) const
//{
//    mangled_ppc("?getAabbImpl@hkpShapeCollection@@UBAXABVhkTransform@@MAAVhkAabb@@@Z");
//};

//public: virtual float hkpShapeCollection::getMaximumProjection(class hkVector4const &) const
//{
//    mangled_ppc("?getMaximumProjection@hkpShapeCollection@@UBAMABVhkVector4@@@Z");
//};

//public: virtual void hkpShapeCollection::castRayWithCollectorImpl(struct hkpShapeRayCastInput const &, class hkpCdBody const &, class hkpRayHitCollector &) const
//{
//    mangled_ppc("?castRayWithCollectorImpl@hkpShapeCollection@@UBAXABUhkpShapeRayCastInput@@ABVhkpCdBody@@AAVhkpRayHitCollector@@@Z");
//};

//public: virtual class hkpShapeContainer const * hkpShapeCollection::getContainer(void) const
//{
//    mangled_ppc("?getContainer@hkpShapeCollection@@UBAPBVhkpShapeContainer@@XZ");
//};

//public: virtual void hkpShapeCollection::calcContentStatistics(class hkStatisticsCollector *, class hkClass const *) const
//{
//    mangled_ppc("?calcContentStatistics@hkpShapeCollection@@UBAXPAVhkStatisticsCollector@@PBVhkClass@@@Z");
//};

//public: virtual void hkpShapeCollection::setWeldingInfo(unsigned int, short)
//{
//    mangled_ppc("?setWeldingInfo@hkpShapeCollection@@UAAXIF@Z");
//};

//public: virtual void hkpShapeCollection::initWeldingInfo(enum hkpWeldingUtility::WeldingType)
//{
//    mangled_ppc("?initWeldingInfo@hkpShapeCollection@@UAAXW4WeldingType@hkpWeldingUtility@@@Z");
//};

