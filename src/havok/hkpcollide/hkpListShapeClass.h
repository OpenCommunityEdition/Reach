#pragma once
#ifndef __HKPLISTSHAPECLASS_H__
#define __HKPLISTSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkBitField;

class hkpListShape : public hkpShapeCollection
{
public:
    enum ListShapeFlags
    {
        ALL_FLAGS_CLEAR,
        DISABLE_SPU_CACHE_FOR_LIST_CHILD_INFO
    };

    struct ChildInfo
    {
        static hkClass const & staticClass();

        __declspec(align(16)) hkpShape const * m_shape;
        unsigned int m_collisionFilterInfo;
        int m_shapeSize;
        int m_numChildShapes;
    };

    static hkClass const & staticClass();

    enum { MAX_DISABLED_CHILDREN = 256 };
    hkpListShape(hkpShape const * const * shapes, int count, hkpShapeContainer::ReferencePolicy policy);
    void disableChild(hkpShapeKey index);
    void enableChild(hkpShapeKey index);
    void setEnabledChildren(hkBitField const & enabledChildren);
    void recalcAabbExtents();
    void recalcAabbExtents(hkAabb & bounds);
    void setCollisionFilterInfo(hkpShapeKey key, unsigned int info);
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkBool castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & output) const;
    virtual void castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & body, hkpRayHitCollector & collector) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual int getNumChildShapes() const;
    explicit hkpListShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpListShape();
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;

    hkpShape const * getChildShapeInl(int index) const;
    int isChildEnabled(unsigned int key) const;

    hkArray<ChildInfo> m_childInfo;
    unsigned short m_flags;
    unsigned short m_numDisabledChildren;
    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    unsigned int m_enabledChildren[8];

protected:
    void setShapes(hkpShape const * const * shapes, int numShapes, unsigned int const * filterInfo, ReferencePolicy policy);
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClassEnum const * hkpListShapeListShapeFlagsEnum;
extern hkClass const hkpShapeClass;
extern hkClass const hkpShapeCollectionClass;
extern hkClass const hkpListShapeChildInfoClass;
extern hkTypeInfo const hkpListShapeChildInfoTypeInfo;
extern hkClass const hkpListShapeClass;
extern hkTypeInfo const hkpListShapeTypeInfo;

/* ---------- public code */

#endif // __HKPLISTSHAPECLASS_H__

