/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SHAPE_INTERNAL

#include "havok\hkpcollide\hkpShape.h"
#include "havok\hkpcollide\hkpShapeInternal.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpinternal/hkpMoppRayBundleVirtualMachine.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkpShape::resetShapeFunctions()
{
}

float hkpShape::getMaximumProjection(hkVector4 const & direction) const
{
    hkTransform identity;
    identity.setIdentity();
    float tolerance = 0.0f;
    hkAabb aabb;
    getAabb(identity, tolerance, aabb);
    hkVector4 halfExtents;
    aabb.getHalfExtents(halfExtents);
    hkVector4 center;
    aabb.getCenter(center);
    hkVector4Util::mulSigns4(halfExtents, direction);
    halfExtents.add4(center);
    float result = halfExtents.dot3(direction);
    return result;
}

int hkpShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    return -1;
}

#define HK_TRANSPOSE4_LOCAL(v0, v1, v2, v3) \
    { \
        __vector4 tmp0 = __vmrghw((v0), (v2)); \
        __vector4 tmp1 = __vmrghw((v1), (v3)); \
        __vector4 tmp2 = __vmrglw((v0), (v2)); \
        __vector4 tmp3 = __vmrglw((v1), (v3)); \
        (v0) = __vmrghw(tmp0, tmp1); \
        (v1) = __vmrglw(tmp0, tmp1); \
        (v2) = __vmrghw(tmp2, tmp3); \
        (v3) = __vmrglw(tmp2, tmp3); \
    }

hkVector4Comparison hkpShape::castRayBundleImpl(hkpShapeRayBundleCastInput const & input,
    hkpShapeRayBundleCastOutput & output, hkVector4Comparison const & mask) const
{
    hkpShape const * shape = this;
    hkVector4 from[4];
    from[0] = input.m_from[0];
    from[1] = input.m_from[1];
    from[2] = input.m_from[2];
    from[3].setZero4();
    HK_TRANSPOSE4_LOCAL(from[0], from[1], from[2], from[3]);

    hkVector4 t[4];
    t[0] = input.m_to[0];
    t[1] = input.m_to[1];
    t[2] = input.m_to[2];
    t[3].setZero4();
    HK_TRANSPOSE4_LOCAL(t[0], t[1], t[2], t[3]);

    hkpShapeRayCastInput in;
    in.m_filterInfo = input.m_filterInfo;
    in.m_rayShapeCollectionFilter = input.m_rayShapeCollectionFilter;

    int hitMask = 0;
    for (int i = 0; i < 4; ++i)
    {
        if (mask.anyIsSet(hkVector4Comparison::s_components[i]))
        {
            in.m_from = from[i];
            in.m_to = t[i];
            hkBool hit = shape->castRay(in, output.m_outputs[i]);
            if (hit)
            {
                hitMask |= hkVector4Comparison::s_components[i];
            }
        }
    }

    hkVector4Comparison comp;
    comp.set(static_cast<hkVector4Comparison::Mask>(hitMask));
    return comp;
}

void hkVector4Util::mulSigns4(hkVector4 & inout, hkVector4 const & signs)
{
    static __declspec(align(16)) hkUint32 const signmask[4] =
        { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
    __vector4 signBits = __vand(signs.getQuad(), *reinterpret_cast<__vector4 const *>(&signmask));
    inout.getQuad() = __vxor(inout.getQuad(), signBits);
}
