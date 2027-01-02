/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpStorageSampledHeightFieldShape.h"

#include "havok/hkpcollide/hkpStorageSampledHeightFieldShapeClass.h"
#include "havok/hkpcollide/hkpSampledHeightFieldShape.h"
#include "havok/hkbase/hkVector4Util.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpHeightFieldShape::hkpHeightFieldShape(hkpShapeType type)
    : hkpShape(type)
{
}

hkpSampledHeightFieldShape::hkpSampledHeightFieldShape()
    : hkpHeightFieldShape(HK_SHAPE_SAMPLED_HEIGHT_FIELD)
{
}

float hkSphere::getRadius() const
{
    return m_pos(3);
}

void hkVector4Util::convertToUint16(hkVector4 const & in, hkVector4 const & offset, hkVector4 const & scale, hkIntUnion64 & out)
{
    static __vector4 magicQuad = { 196608.0f, 196608.0f, 196608.0f, 196608.0f };
    hkVector4 x, magic;
    x.setAdd4(in, offset);
    x.mul4(scale);
    magic.getQuad() = magicQuad;
    x.add4(magic);
    union { __vector4 q; unsigned int i[4]; } u;
    u.q = x.getQuad();
    out.m_uint16[0] = static_cast<unsigned short>(u.i[0] >> 6);
    out.m_uint16[1] = static_cast<unsigned short>(u.i[1] >> 6);
    out.m_uint16[2] = static_cast<unsigned short>(u.i[2] >> 6);
    out.m_uint16[3] = static_cast<unsigned short>(u.i[3] >> 6);
}

hkpStorageSampledHeightFieldShape::hkpStorageSampledHeightFieldShape(
    hkpSampledHeightFieldBaseCinfo const & info, hkArray<float> & samples)
    : hkpSampledHeightFieldShape(info, HEIGHTFIELD_STORAGE), m_triangleFlip(false)
{
    m_storage = samples;
}

hkpStorageSampledHeightFieldShape::hkpStorageSampledHeightFieldShape(hkpSampledHeightFieldShape const * original)
{
    m_heightfieldType = HEIGHTFIELD_STORAGE;
    m_xRes = original->m_xRes;
    m_zRes = original->m_zRes;
    m_triangleFlip = original->getTriangleFlip();
    m_heightCenter = original->m_heightCenter;
    m_intToFloatScale = original->m_intToFloatScale;
    m_floatToIntScale = original->m_floatToIntScale;
    m_floatToIntOffsetFloorCorrected = original->m_floatToIntOffsetFloorCorrected;
    m_extents = original->m_extents;
    m_storage.setSize(m_xRes * m_zRes);
    for (int z = 0; z < m_zRes; ++z)
    {
        for (int x = 0; x < m_xRes; ++x)
        {
            m_storage[z * m_xRes + x] = original->getHeightAt(x, z);
        }
    }
}

int hkpStorageSampledHeightFieldShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    int size = sizeof(hkpStorageSampledHeightFieldShape);
    if (size > spuBufferSizeLeft)
    {
        return -1;
    }
    return size;
}

void hkpStorageSampledHeightFieldShape::collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const
{
    hkSampledHeightFieldShape_collideSpheres(*this, input, output);
}

/* ---------- private code */
