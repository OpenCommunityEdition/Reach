#pragma once
#ifndef __HKPSHAPE_H__
#define __HKPSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkpcollide/hkpShapeType.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkVector4;
class hkVector4Comparison;
class hkTransform;
class hkAabb;
class hkpShapeContainer;
class hkpRayHitCollector;
class hkpCdBody;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;

enum hkpShapeType;
class hkpShape : public hkReferencedObject
{
public:
    hkReferencedObject const * iMustBeDerivedFromReferencedObject() const
    {
        return this;
    }

    hkpShapeType getType() const;
    static void * operator new(unsigned int size);
    static void * operator new(unsigned int size, void * storage);

    void getAabb(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    hkBool castRay(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    void castRayWithCollector(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    hkVector4Comparison castRayBundle(hkpShapeRayBundleCastInput const & input,
        hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;
    static void operator delete(void * p);
    static void resetShapeFunctions();
    struct CalcSizeForSpuInput;

    explicit hkpShape(hkFinishLoadedObjectFlag flag);
    explicit hkpShape(hkpShapeType type);
    virtual ~hkpShape();

    virtual float getMaximumProjection(hkVector4 const & direction) const;
    virtual hkpShapeContainer const * getContainer() const;
    virtual bool isConvex() const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;

protected:
    virtual hkVector4Comparison castRayBundleImpl(hkpShapeRayBundleCastInput const & input,
        hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const;

public:
    unsigned long m_userData;
    hkEnum<hkpShapeType, unsigned int> m_type;
};

/* ---------- prototypes */

struct hkpShape::CalcSizeForSpuInput
{
    bool m_useCollectionCollectionAgent;
};

/* ---------- globals */

/* ---------- public code */

inline void hkpShape::castRayWithCollector(hkpShapeRayCastInput const & input,
    hkpCdBody const & body, hkpRayHitCollector & collector) const
{
    castRayWithCollectorImpl(input, body, collector);
}

#endif // __HKPSHAPE_H__

