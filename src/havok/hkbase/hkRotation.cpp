#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMath.h"

extern __vector4 const hkQuadReal1111;

#define __FILE_HAVOK__ ".\\Math\\Matrix\\hkRotation.cpp"

#define VPERM_YZXW 0x63 /* (1<<6)|(2<<4)|(0<<2)|3 */
#define VPERM_ZXYW 0x87 /* (2<<6)|(0<<4)|(1<<2)|3 */

void hkRotation::set(hkQuaternion const & qi)
{
#line 13
    HK_ASSERT2(0x1ff88f0e, qi.isOk(), "hkQuaternion not normalized/invalid!");

    hkVector4 qSrc(qi.m_vec);
    hkVector4 qPlusQ;
    hkVector4 qwww;
    hkVector4 q_120;
    hkVector4 zxy;
    hkVector4 q2_perm0;
    hkVector4 q2_zxyw;
    hkVector4 add;
    hkVector4 diag;
    hkVector4 sVec;
    hkVector4 c0;
    hkVector4 row1;
    hkVector4 c2;

    qPlusQ.setAdd4(qSrc, qSrc);
    qwww.setBroadcast(qSrc, 3);

    q_120 = __vpermwi(qSrc, VPERM_YZXW);
    zxy = __vpermwi(qSrc, VPERM_ZXYW);
    q2_perm0 = __vpermwi(qPlusQ, VPERM_YZXW);
    q2_zxyw = __vpermwi(qPlusQ, VPERM_ZXYW);

    add.setMul4(q2_perm0, qwww);
    diag = hkQuadReal1111;
    diag.subMul4(q_120, q2_perm0);
    sVec.setMul4(q_120, qPlusQ);
    add.addMul4(zxy, qPlusQ);
    diag.subMul4(zxy, q2_zxyw);
    sVec.subMul4(q2_zxyw, qwww);

    hkVector4Comparison mask_x;
    hkVector4Comparison mz;
    mask_x.set(hkVector4Comparison::MASK_X);
    mz.set(hkVector4Comparison::MASK_Z);

    c0.select32(add, diag, mask_x);
    row1.select32(diag, sVec, mask_x);
    c2.select32(sVec, add, mask_x);

    getColumn(0).select32(c0, sVec, mz);
    getColumn(1).select32(row1, add, mz);
    getColumn(2).select32(c2, diag, mz);
}

void hkRotation::setAxisAngle(hkVector4 const & axis, float angle)
{
    hkQuaternion q;
    q.setAxisAngle(axis, angle);
    set(q);
}

hkBool hkRotation::isOrthonormal(float epsilon) const
{
    float dot0 = m_col0.dot3(m_col0);
    if (hkMath::fabs(dot0 - 1.0f) > epsilon)
    {
        return false;
    }
    float dot1 = m_col1.dot3(m_col1);
    if (hkMath::fabs(dot1 - 1.0f) > epsilon)
    {
        return false;
    }
    float dot2 = m_col2.dot3(m_col2);
    if (hkMath::fabs(dot2 - 1.0f) > epsilon)
    {
        return false;
    }
    hkVector4 c;
    c.setCross(m_col0, m_col1);
    return c.equals3(m_col2, epsilon) != 0;
}

hkBool hkRotation::isOk() const
{
    return hkMatrix3::isOk();
}

void hkRotation::renormalize()
{
    hkQuaternion q;
    q.setAndNormalize(*this);
    set(q);
}

void hkVector4Comparison::set(Mask mask)
{
    m_mask = s_maskFromBits[mask];
}

void hkVector4::subMul4(hkVector4 const & a, hkVector4 const & b)
{
    reinterpret_cast<__vector4 &>(m_quad) = __vnmsubfp(
        reinterpret_cast<__vector4 const &>(a.m_quad),
        reinterpret_cast<__vector4 const &>(b.m_quad),
        reinterpret_cast<__vector4 const &>(m_quad));
}

void hkVector4::select32(hkVector4 const & a, hkVector4 const & b, hkVector4Comparison const & mask)
{
    reinterpret_cast<__vector4 &>(m_quad) = __vsel(
        reinterpret_cast<__vector4 const &>(a.m_quad),
        reinterpret_cast<__vector4 const &>(b.m_quad),
        reinterpret_cast<__vector4 const &>(mask));
}
