#pragma once
#ifndef __HKPSTORAGESAMPLEDHEIGHTFIELDSHAPECLASS_H__
#define __HKPSTORAGESAMPLEDHEIGHTFIELDSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"

/* ---------- constants */

/* ---------- definitions */

class hkpStorageSampledHeightFieldShape : public hkpSampledHeightFieldShape
{
public:
    static hkClass const & staticClass();

    hkpStorageSampledHeightFieldShape(hkpSampledHeightFieldBaseCinfo const & info, hkArray<float> & samples);
    explicit hkpStorageSampledHeightFieldShape(hkpSampledHeightFieldShape const * original);
    explicit hkpStorageSampledHeightFieldShape(hkFinishLoadedObjectFlag flag)
        : hkpSampledHeightFieldShape(flag), m_storage(flag)
    {
        if (flag.m_finishing)
        {
            m_heightfieldType = HEIGHTFIELD_STORAGE;
        }
    }

    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const;
    virtual void collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const;

    virtual float getHeightAtImpl(int x, int z) const
    {
        hkpStorageSampledHeightFieldShape const * shape = this;
        int index = z * shape->m_xRes + x;
        return shape->m_storage[index];
    }

    virtual hkBool getTriangleFlipImpl() const
    {
        hkpStorageSampledHeightFieldShape const * shape = this;
        return shape->m_triangleFlip;
    }

    hkArray<float> m_storage;
    hkBool m_triangleFlip;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpStorageSampledHeightFieldShapeClass;
extern hkTypeInfo const hkpStorageSampledHeightFieldShapeTypeInfo;

/* ---------- public code */

#endif // __HKPSTORAGESAMPLEDHEIGHTFIELDSHAPECLASS_H__

