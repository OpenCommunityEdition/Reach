/* ---------- headers */

#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkQsTransform.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkVector4Comparison.h"

/* ---------- constants */

typedef float hkReal;

extern __vector4 const hkQuadReal0000;
extern __vector4 const hkQuadReal1111;

static __vector4 convertToUint16WithClipMagicQuad = { 65536.0f, 65536.0f, 65536.0f, 65536.0f };

/* ---------- definitions */

inline __vector4 const & hkVector4::getQuad() const
{
    return *reinterpret_cast<__vector4 const *>(m_quad);
}

inline hkReal const & hkMatrix3::operator()(int r, int c) const
{
    return getColumn(c)(r);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/Xbox360/hkXbox360Vector4.inl"

inline void hkVector4::load4a(hkReal const * p)
{
#line 687
    HK_ASSERT2(0x64211c2f, ( ((hkUlong)p) & 0xf ) == 0, "p must be 16-byte aligned.");
    reinterpret_cast<__vector4 &>(m_quad) = __lvx(p, 0);
}

inline void hkVector4::store4a(hkReal * p) const
{
#line 694
    HK_ASSERT2(0x6b865439, ( ((hkUlong)p) & 0xf ) == 0, "p must be 16-byte aligned.");
    __stvx(reinterpret_cast<__vector4 const &>(m_quad), p, 0);
}

inline int hkVector4::equals3(hkVector4 const & v, hkReal epsilon) const
{
    hkVector4 t;
    t.setSub4(*this, v);
    t.setAbs4(t);
    hkVector4 eps;
    eps.setAll3(epsilon);
    return t.compareLessThanEqual4(eps).allAreSet(static_cast<hkVector4Comparison::Mask>(14));
}

inline void hkVector4::_setMul3(hkMatrix3 const & a, hkVector4 const & b)
{
    __vector4 v0 = __vspltw(reinterpret_cast<__vector4 const &>(b), 0);
    __vector4 v1 = __vspltw(reinterpret_cast<__vector4 const &>(b), 1);
    __vector4 v2 = __vspltw(reinterpret_cast<__vector4 const &>(b), 2);
    __vector4 r0 = __vmulfp(reinterpret_cast<__vector4 const &>(a.getColumn(0)), v0);
    __vector4 r1 = __vmaddfp(reinterpret_cast<__vector4 const &>(a.getColumn(1)), v1, r0);
    reinterpret_cast<__vector4 &>(m_quad) = __vmaddfp(reinterpret_cast<__vector4 const &>(a.getColumn(2)), v2, r1);
}

inline void hkVector4::_setRotatedDir(hkRotation const & a, hkVector4 const & b)
{
    _setMul3(a, b);
}

inline void hkVector4::_setRotatedInverseDir(hkRotation const & a, hkVector4 const & b)
{
    __vector4 const & bvec = b.getQuad();
    __vector4 const & col0 = a.getColumn(0).getQuad();
    __vector4 const & col1 = a.getColumn(1).getQuad();
    __vector4 const & col2 = a.getColumn(2).getQuad();
    __vector4 r_0 = __vmsum3fp(col0, bvec);
    __vector4 r_1 = __vmsum3fp(col1, bvec);
    __vector4 r_2 = __vmsum3fp(col2, bvec);
    __vector4 mrgXZ = __vmrghw(r_0, r_2);
    __vector4 mrgYW = __vmrghw(r_1, hkQuadReal0000);
    reinterpret_cast<__vector4 &>(m_quad) = __vmrghw(mrgXZ, mrgYW);
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Vector/hkVector4Util.inl"

inline void hkVector4Util::checkRegisters(unsigned int)
{
}

inline void hkVector4Util::rotatePoints(hkMatrix3 const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut)
{
#line 254
    HK_ASSERT2(0xf0237ac0, numVectors > 0, "At least one element required");
    checkRegisters(0x70000000);
    hkMatrix3 unaliased = t;
    int i = numVectors - 1;
    do
    {
        vectorsOut[i]._setMul3(unaliased, vectorsIn[i]);
    } while (--i >= 0);
}

inline void hkVector4Util::rotateInversePoints(hkRotation const & t, hkVector4 const * vectorsIn, int numVectors, hkVector4 * vectorsOut)
{
#line 268
    HK_ASSERT2(0xf0237ac1, numVectors > 0, "At least one element required");
    hkRotation unaliased = t;
    int i = numVectors - 1;
    do
    {
        vectorsOut[i]._setRotatedInverseDir(unaliased, vectorsIn[i]);
    } while (--i >= 0);
}

/* ---------- globals */

__declspec(align(16)) hkReal hkTransformIdentity_storage[] =
{
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};

hkTransform hkTransformIdentity(*reinterpret_cast<hkTransform const *>(hkTransformIdentity_storage));

/* ---------- public code */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Math\\Matrix\\hkTransform.cpp"

void hkTransform::get4x4ColumnMajor(hkReal * d) const
{
    hkReal const * p = &reinterpret_cast<hkRotation const &>(m_rotation)(0, 0);
#line 17
    HK_ASSERT2(0x4320146f, (((hkUlong)d) & 0x0f) == 0, "Pointer must be aligned to 16 bytes, to work on all platforms if SIMD is enabled");
    hkVector4 v;
    v.load4a(p + 0);
    v.setXYZ0(v);
    v.store4a(d + 0);

    v.load4a(p + 4);
    v.setXYZ0(v);
    v.store4a(d + 4);

    v.load4a(p + 8);
    v.setXYZ0(v);
    v.store4a(d + 8);

    v.load4a(p + 12);
    hkVector4 w(hkQuadReal1111);
    v.setXYZW(v, w);
    v.store4a(d + 12);
}

void hkTransform::set4x4ColumnMajor(hkReal const * p)
{
    hkReal * d = &reinterpret_cast<hkRotation &>(m_rotation)(0, 0);
#line 51
    HK_ASSERT2(0x4320146f, (((hkUlong)p) & 0x0f) == 0, "Pointer must be aligned to 16 bytes, to work on all platforms if SIMD is enabled");
    hkVector4 v;
    v.load4a(p + 0);
    v.setXYZ0(v);
    v.store4a(d + 0);

    v.load4a(p + 4);
    v.setXYZ0(v);
    v.store4a(d + 4);

    v.load4a(p + 8);
    v.setXYZ0(v);
    v.store4a(d + 8);

    v.load4a(p + 12);
    hkVector4 w(hkQuadReal1111);
    v.setXYZW(v, w);
    v.store4a(d + 12);
}

void hkTransform::setInverse(hkTransform const & t)
{
    reinterpret_cast<hkRotation &>(m_rotation).setTranspose(t.getRotation());
    hkVector4 tr;
    tr.setNeg4(t.getTranslation());
    m_translation._setRotatedDir(reinterpret_cast<hkRotation &>(m_rotation), tr);
}

void hkTransform::setMul(hkTransform const & aTb, hkTransform const & bTc)
{
#line 94
    HK_ASSERT(0x4763da71, this != &aTb);
    hkVector4Util::rotatePoints(aTb.getRotation(), &bTc.getRotation().getColumn(0), 4, &getRotation().getColumn(0));
    m_translation.add4(aTb.m_translation);
}

void hkTransform::setMul(hkQsTransform const & a, hkTransform const & b)
{
    hkTransform ta;
    a.copyToTransform(ta);
    setMul(ta, b);
}

void hkTransform::setMulInverseMul(hkTransform const & bTa, hkTransform const & bTc)
{
    hkVector4Util::rotateInversePoints(bTa.getRotation(), &bTc.getRotation().getColumn(0), 3, &getRotation().getColumn(0));
    hkVector4 h;
    h.setSub4(bTc.m_translation, bTa.m_translation);
    m_translation._setRotatedInverseDir(reinterpret_cast<hkRotation const &>(bTa.m_rotation), h);
}

void hkTransform::setMulEq(hkTransform const & b)
{
    hkTransform copy = *this;
    setMul(copy, b);
}

hkBool hkTransform::isOk() const
{
    return getTranslation().isOk3() && getRotation().isOk();
}

void hkTransform::setMulMulInverse(hkTransform const & a, hkTransform const & b)
{
    hkTransform bInv;
    bInv.setInverse(b);
    setMul(a, bInv);
}

hkBool hkTransform::isApproximatelyEqual(hkTransform const & t, hkReal epsilon) const
{
    return reinterpret_cast<hkRotation const &>(m_rotation).isApproximatelyEqual(t.getRotation(), epsilon) && m_translation.equals3(t.getTranslation(), epsilon);
}
