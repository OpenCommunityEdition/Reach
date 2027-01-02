/* ---------- headers */

#include "havok/hkbase/hkQsTransform.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkMathUtil.h"
#include "havok/hkbase/hkMatrix3.h"
#include "havok/hkbase/hkMatrix4.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkVector4Util.h"

extern __vector4 const hkQuadReal1111;
extern __vector4 const hkQuadRealHalf;

__declspec(align(16)) float hkQsTransformIdentity_storage[12] =
{
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 0.0f,
};

hkQsTransform hkQsTransformIdentity(*reinterpret_cast<hkQsTransform const *>(hkQsTransformIdentity_storage));

void hkQsTransform::fastRenormalizeBatch(hkQsTransform * poseOut, float * weight, unsigned int numTransforms)
{
    for (unsigned int i = 0; i < numTransforms; ++i)
    {
        hkSimdReal invWeight = hkSimdReal::create(1.0f) / hkSimdReal(weight[i]);
        poseOut[i].m_translation.mul4(invWeight);
        poseOut[i].m_scale.mul4(invWeight);
    }

    hkQsTransform * t = poseOut;
    unsigned int numGroups = numTransforms / 4;
    for (unsigned int i = 0; i < numGroups; ++i)
    {
        hkVector4 lengthsSq;
        hkVector4Util::dot4_4vs4(
            t[0].m_rotation.m_vec, t[0].m_rotation.m_vec,
            t[1].m_rotation.m_vec, t[1].m_rotation.m_vec,
            t[2].m_rotation.m_vec, t[2].m_rotation.m_vec,
            t[3].m_rotation.m_vec, t[3].m_rotation.m_vec,
            lengthsSq);
        hkVector4 invLengths;
        invLengths.setSqrtInverse4(lengthsSq);
        t[0].m_rotation.m_vec.mul4(invLengths.getSimdAt(0));
        t[1].m_rotation.m_vec.mul4(invLengths.getSimdAt(1));
        t[2].m_rotation.m_vec.mul4(invLengths.getSimdAt(2));
        t[3].m_rotation.m_vec.mul4(invLengths.getSimdAt(3));
        t += 4;
    }

    unsigned int numRest = numTransforms % 4;
    for (unsigned int i = 0; i < numRest; ++i)
    {
        t[i].m_rotation.normalize();
    }
}

void hkQsTransform::get4x4ColumnMajor(float * p) const
{
    hkRotation rotM;
    rotM.set(m_rotation);
    hkRotation scaleM;
    scaleM.setZero();
    scaleM.setDiagonal(m_scale(0), m_scale(1), m_scale(2));
    hkRotation rsM;
    rsM.setMul(rotM, scaleM);
    hkTransform tr(rsM, m_translation);
    tr.get4x4ColumnMajor(p);
}

hkBool hkQsTransform::set4x4ColumnMajor(float const * p)
{
    hkMathUtil::Decomposition decomp;
    hkMathUtil::decompose4x4ColTransform(p, decomp);
    set(decomp.m_translation, decomp.m_rotation, decomp.m_scale);
    return !decomp.m_hasSkew;
}

void hkQsTransform::setFromTransformNoScale(hkTransform const & transform)
{
    m_rotation.set(transform.getRotation());
    m_translation = transform.getTranslation();
    m_scale.getQuad() = hkQuadReal1111;
}

void hkQsTransform::copyToTransformNoScale(hkTransform & transform) const
{
    transform.set(m_rotation, m_translation);
}

void hkQsTransform::setFromTransform(hkTransform const & transform)
{
    set4x4ColumnMajor(&transform(0, 0));
}

void hkQsTransform::copyToTransform(hkTransform & transform) const
{
    get4x4ColumnMajor(&transform(0, 0));
}

hkBool hkQsTransform::isOk() const
{
    float const * data = reinterpret_cast<float const *>(this);
    for (int i = 0; i < 12; ++i)
    {
        if (i == 3 || i == 11)
        {
            continue;
        }
        if (hkMath::isFinite(data[i]) == false)
        {
            return false;
        }
    }
    return true;
}

hkBool hkQsTransform::isApproximatelyEqual(hkQsTransform const & other, float epsilon) const
{
    if (!m_translation.equals3(other.m_translation, epsilon))
    {
        return false;
    }
    if (!m_scale.equals3(other.m_scale, epsilon))
    {
        return false;
    }
    hkVector4 q0 = m_rotation.m_vec;
    hkVector4 q1 = other.m_rotation.m_vec;
    if (q0.dot4(q1) < 0.0f)
    {
        q0.mul4(-1.0f);
    }
    return q0.equals4(q1, epsilon) != 0;
}

void hkVector4Util::dot4_4vs4(
    hkVector4 const & a0, hkVector4 const & b0,
    hkVector4 const & a1, hkVector4 const & b1,
    hkVector4 const & a2, hkVector4 const & b2,
    hkVector4 const & a3, hkVector4 const & b3,
    hkVector4 & dotsOut)
{
    dotsOut.getQuad() = __vrlimi(__vmsum4fp(a0, b0), __vmsum4fp(a1, b1), 4, 0);
    dotsOut.getQuad() = __vrlimi(dotsOut.getQuad(), __vmsum4fp(a2, b2), 2, 0);
    dotsOut.getQuad() = __vrlimi(dotsOut.getQuad(), __vmsum4fp(a3, b3), 1, 0);
}

hkVector4::operator __vector4() const
{
    return *reinterpret_cast<__vector4 const *>(this);
}

hkMatrix4::hkMatrix4()
{
}

void hkVector4::setSqrtInverse4(hkVector4 const & v)
{
    reinterpret_cast<__vector4 &>(*this) = hkMath::quadReciprocalSquareRoot(reinterpret_cast<__vector4 const &>(v));
}

__vector4 hkMath::quadReciprocalSquareRoot(__vector4 x)
{
    __vector4 approx = __vrsqrtefp(x);
    __vector4 xHalf = __vmulfp(x, hkQuadRealHalf);
    __vector4 approxSq = __vmulfp(approx, approx);
    __vector4 error = __vnmsubfp(xHalf, approxSq, hkQuadRealHalf);
    return __vmaddfp(approx, error, approx);
}

int hkVector4::equals4(hkVector4 const & other, float tolerance) const
{
    hkVector4 diff;
    diff.setSub4(*this, other);
    diff.setAbs4(diff);
    hkVector4 tol;
    tol.setAll(tolerance);
    return diff.compareLessThanEqual4(tol).allAreSet(static_cast<hkVector4Comparison::Mask>(15));
}

void hkMatrix3::setDiagonal(float x, float y, float z)
{
    setZero();
    (*this)(0, 0) = x;
    (*this)(1, 1) = y;
    (*this)(2, 2) = z;
}

hkTransform::hkTransform(hkRotation const & rotation, hkVector4 const & translation)
    : m_rotation(rotation)
    , m_translation(translation)
{
}

float & hkTransform::operator()(int row, int column)
{
    return m_rotation(row, column);
}

float const & hkTransform::operator()(int row, int column) const
{
    return m_rotation(row, column);
}

void hkTransform::set(hkQuaternion const & rotation, hkVector4 const & translation)
{
    m_rotation.set(rotation);
    m_translation = translation;
}

void hkQsTransform::set(hkVector4 const & translation, hkQuaternion const & rotation, hkVector4 const & scale)
{
    m_translation = translation;
    m_rotation = rotation;
    m_scale = scale;
}

hkQsTransform::hkQsTransform(hkQsTransform const & other)
{
    m_translation = other.m_translation;
    m_rotation = other.m_rotation;
    m_scale = other.m_scale;
}
