/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkpcollide\hkpCompressedSampledHeightFieldShape.h"

#include "havok/hkpcollide/hkpSampledHeightFieldShape.h"
#include "havok/hkbase/hkMath.h"
#undef HK_SOURCE_ROOT

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(
    hkpSampledHeightFieldBaseCinfo const & info, hkArray<unsigned short> & samples, float offset, float scale)
    : hkpSampledHeightFieldShape(info, HEIGHTFIELD_COMPRESSED), m_triangleFlip(false)
{
    m_storage = samples;
    m_scale = scale;
    m_offset = offset;
}

hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(hkpSampledHeightFieldShape const * source)
{
    m_heightfieldType = HEIGHTFIELD_COMPRESSED;
    m_xRes = source->m_xRes;
    m_zRes = source->m_zRes;
    m_triangleFlip = source->getTriangleFlip();
    m_heightCenter = source->m_heightCenter;
    m_intToFloatScale = source->m_intToFloatScale;
    m_floatToIntScale = source->m_floatToIntScale;
    m_floatToIntOffsetFloorCorrected = source->m_floatToIntOffsetFloorCorrected;
    m_extents = source->m_extents;
    m_storage.setSize(m_xRes * m_zRes);
    float minHeight = 3.40282e+38f;
    float maxHeight = -3.40282e+38f;
    for (int z = 0; z < m_zRes; ++z)
    {
        for (int x = 0; x < m_xRes; ++x)
        {
            float height = source->getHeightAt(x, z);
            minHeight = hkMath::min2(height, minHeight);
            maxHeight = hkMath::max2(height, maxHeight);
        }
    }
    m_offset = minHeight;
    m_scale = (maxHeight - minHeight) / 65535.0f;
    for (int z = 0; z < m_zRes; ++z)
    {
        for (int x = 0; x < m_xRes; ++x)
        {
            m_storage[z * m_xRes + x] = _compress(source->getHeightAt(x, z));
        }
    }
}

int hkpCompressedSampledHeightFieldShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int sizeLeft) const
{
    int size = sizeof(hkpCompressedSampledHeightFieldShape);
    if (size > sizeLeft)
    {
        return -1;
    }
    return size;
}

void hkpCompressedSampledHeightFieldShape::collideSpheres(CollideSpheresInput const & input, hkVector4 * output) const
{
    hkSampledHeightFieldShape_collideSpheres(*this, input, output);
}

unsigned short hkpCompressedSampledHeightFieldShape::_compress(float value) const
{
    return static_cast<unsigned short>((value - m_offset) / m_scale);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkpSampledHeightFieldBaseCinfo const &, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, float, float);
// public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkpSampledHeightFieldShape const *);
// public: virtual int hkpCompressedSampledHeightFieldShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const;
// public: virtual void hkpCompressedSampledHeightFieldShape::collideSpheres(struct hkpHeightFieldShape::CollideSpheresInput const &, class hkVector4*) const;
// protected: unsigned short hkpCompressedSampledHeightFieldShape::_compress(float) const;
// void hkSampledHeightFieldShape_collideSpheres<class hkpCompressedSampledHeightFieldShape>(class hkpCompressedSampledHeightFieldShape const &, struct hkpHeightFieldShape::CollideSpheresInput const &, class hkVector4*);

//public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkpSampledHeightFieldBaseCinfo const &, class hkArray<unsigned short, struct hkContainerHeapAllocator> &, float, float)
//{
//    mangled_ppc("??0hkpCompressedSampledHeightFieldShape@@QAA@ABVhkpSampledHeightFieldBaseCinfo@@AAV?$hkArray@GUhkContainerHeapAllocator@@@@MM@Z");
//};

//public: hkpCompressedSampledHeightFieldShape::hkpCompressedSampledHeightFieldShape(class hkpSampledHeightFieldShape const *)
//{
//    mangled_ppc("??0hkpCompressedSampledHeightFieldShape@@QAA@PBVhkpSampledHeightFieldShape@@@Z");
//};

//public: virtual int hkpCompressedSampledHeightFieldShape::calcSizeForSpu(struct hkpShape::CalcSizeForSpuInput const &, int) const
//{
//    mangled_ppc("?calcSizeForSpu@hkpCompressedSampledHeightFieldShape@@UBAHABUCalcSizeForSpuInput@hkpShape@@H@Z");
//};

//public: virtual void hkpCompressedSampledHeightFieldShape::collideSpheres(struct hkpHeightFieldShape::CollideSpheresInput const &, class hkVector4*) const
//{
//    mangled_ppc("?collideSpheres@hkpCompressedSampledHeightFieldShape@@UBAXABUCollideSpheresInput@hkpHeightFieldShape@@PAVhkVector4@@@Z");
//};

//protected: unsigned short hkpCompressedSampledHeightFieldShape::_compress(float) const
//{
//    mangled_ppc("?_compress@hkpCompressedSampledHeightFieldShape@@IBAGM@Z");
//};

//void hkSampledHeightFieldShape_collideSpheres<class hkpCompressedSampledHeightFieldShape>(class hkpCompressedSampledHeightFieldShape const &, struct hkpHeightFieldShape::CollideSpheresInput const &, class hkVector4*)
//{
//    mangled_ppc("??$hkSampledHeightFieldShape_collideSpheres@VhkpCompressedSampledHeightFieldShape@@@@YAXABVhkpCompressedSampledHeightFieldShape@@ABUCollideSpheresInput@hkpHeightFieldShape@@PAVhkVector4@@@Z");
//};

