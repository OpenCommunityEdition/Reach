#pragma once
#ifndef __HKPCOMPRESSEDSAMPLEDHEIGHTFIELDSHAPE_H__
#define __HKPCOMPRESSEDSAMPLEDHEIGHTFIELDSHAPE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShapeClass.h"

class hkpCompressedSampledHeightFieldShape : public hkpSampledHeightFieldShape
{
public:
    static hkClass const & staticClass();

    hkpCompressedSampledHeightFieldShape(hkpSampledHeightFieldBaseCinfo const & info,
        hkArray<unsigned short> & samples, float offset, float scale);
    explicit hkpCompressedSampledHeightFieldShape(hkpSampledHeightFieldShape const * source);

    explicit hkpCompressedSampledHeightFieldShape(hkFinishLoadedObjectFlag flag)
        : hkpSampledHeightFieldShape(flag), m_storage(flag)
    {
        if (flag.m_finishing)
        {
            m_heightfieldType = HEIGHTFIELD_COMPRESSED;
        }
    }

    virtual int calcSizeForSpu(CalcSizeForSpuInput const & input, int sizeLeft) const;
    virtual void collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const;

    virtual float getHeightAtImpl(int x, int z) const
    {
        hkpCompressedSampledHeightFieldShape const * shape = this;
        int index = z * shape->m_xRes + x;
        return _decompress(shape->m_storage[index]);
    }

    virtual hkBool getTriangleFlipImpl() const
    {
        hkpCompressedSampledHeightFieldShape const * shape = this;
        return shape->m_triangleFlip;
    }

    hkArray<unsigned short> m_storage;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;

protected:
    unsigned short _compress(float value) const;

    float _decompress(unsigned short value) const
    {
        return float(value) * m_scale + m_offset;
    }
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOMPRESSEDSAMPLEDHEIGHTFIELDSHAPE_H__

