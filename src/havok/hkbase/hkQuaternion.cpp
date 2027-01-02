/* ---------- headers */

#include <math.h>
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>

#define __FILE_HAVOK__ ".\\Math\\Quaternion\\hkQuaternion.cpp"

#include "havok/hkbase/hkQuaternion.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

extern __vector4 const hkQuadReal0001;

#define HK_REAL_PI 3.14159265358979323846f

/* ---------- definitions */

/* ---------- prototypes */

void quaternionFromRotatation(__vector4 & quatOut, hkRotation const & r);

/* ---------- globals */

hkQuaternion const hkQuaternionIdentity(0.0f, 0.0f, 0.0f, 1.0f);

/* ---------- public code */

#line 14 ".\\Math\\Quaternion\\hkQuaternion.cpp"
void hkQuaternion::setAxisAngle(hkVector4 const & axis, float angle)
{
    float al = hkMath::fabs(static_cast<float>(axis.length3()) - 1.0f);
    HK_ASSERT2(0x34bd3b6e, al < 0.01f, "Axis is not normalized in hkQuaternion::setAxisAngle()");

    float halfAngle = 0.5f * angle;
    hkSimdReal sinHalf = hkMath::sin(halfAngle);
    m_vec.setMul4(sinHalf, axis);
    m_vec(3) = hkMath::cos(halfAngle);
}

hkBool hkQuaternion::isOk() const
{
    hkBool ok = m_vec.isOk4();
    float lenSq = m_vec.lengthSquared4();
    float diff = lenSq - 1.0f;
    hkBool lenOk = hkMath::fabs(diff) < 0.001f;
    ok = ok && lenOk;
    return ok;
}

#line 81 ".\\Math\\Quaternion\\hkQuaternion.cpp"
void hkQuaternion::set(hkRotation const & r)
{
    quaternionFromRotatation(m_vec.getQuad(), r);
    HK_ASSERT2(0x70dc41cb, isOk(), "hkRotation used for hkQuaternion construction is invalid. hkQuaternion is not normalized/invalid!");
}

void quaternionFromRotatation(__vector4 & quatOut, hkRotation const & r)
{
    __declspec(align(16)) float q[4];
    float sum = r(0, 0) + r(1, 1) + r(2, 2);

    if (sum > 0.0f)
    {
        float s = hkMath::sqrt(sum + 1.0f);
        float t = 0.5f / s;
        q[0] = (r(2, 1) - r(1, 2)) * t;
        q[1] = (r(0, 2) - r(2, 0)) * t;
        q[2] = (r(1, 0) - r(0, 1)) * t;
        q[3] = 0.5f * s;
    }
    else
    {
        int next[3] = { 1, 2, 0 };
        int i = 0;
        if (r(1, 1) > r(0, 0))
        {
            i = 1;
        }
        if (r(2, 2) > r(i, i))
        {
            i = 2;
        }
        int j = next[i];
        int k = next[j];
        float s = hkMath::sqrt((r(i, i) - (r(j, j) + r(k, k))) + 1.0f);
        float t = 0.5f / s;
        q[i] = 0.5f * s;
        q[3] = (r(k, j) - r(j, k)) * t;
        q[j] = (r(j, i) + r(i, j)) * t;
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    quatOut = reinterpret_cast<__vector4 const &>(q);
}

void hkQuaternion::setFlippedRotation(hkVector4 const & from)
{
    hkVector4 perp;
    hkVector4Util::calculatePerpendicularVector(from, perp);
    perp.normalize3();
    perp(3) = 0.0f;
    m_vec = perp;
}

#line 100 ".\\Math\\Quaternion\\hkQuaternion.cpp"
void hkQuaternion::setAndNormalize(hkRotation const & r)
{
    quaternionFromRotatation(m_vec.getQuad(), r);
    normalize();
    HK_ASSERT2(0x70dc41cc, isOk(), "hkRotation used for hkQuaternion construction is invalid.");
}

#line 107 ".\\Math\\Quaternion\\hkQuaternion.cpp"
void hkQuaternion::setSlerp(hkQuaternion const & q0, hkQuaternion const & q1, float t)
{
    HK_ASSERT(0x10060af0, (t>=0)&&(t<=1));

    float cosTheta = q0.m_vec.dot4(q1.m_vec);
    float signOfT1 = 1.0f;

    if (cosTheta < 0.0f)
    {
        cosTheta = -cosTheta;
        signOfT1 = -1.0f;
    }

    hkVector4 slerp;
    static float const delta = 0.001f;
    if (cosTheta < 1.0f - delta)
    {
        float theta = hkMath::acos(cosTheta);
        float tTheta;
        float sinThetaInv = hkMath::sqrtInverse(1.0f - cosTheta * cosTheta);
        tTheta = t * theta;
        float t0 = hkMath::sin(theta - tTheta) * sinThetaInv;
        float t1 = hkMath::sin(tTheta) * sinThetaInv;
        slerp.setMul4(t0, q0.m_vec);
        slerp.addMul4(t1 * signOfT1, q1.m_vec);
    }
    else
    {
        float t0 = 1.0f - t;
        float t1 = t;
        slerp.setMul4(t0, q0.m_vec);
        slerp.addMul4(t1 * signOfT1, q1.m_vec);
    }

    slerp.normalize4();
    m_vec = slerp;
}

void hkQuaternion::removeAxisComponent(hkVector4 const & axis)
{
    hkVector4 rotatedAxis;
    rotatedAxis.setRotatedDir(*this, axis);
    float cosAngle = axis.dot3(rotatedAxis);

    if (cosAngle - 1.0f > -0.001f)
    {
        setIdentity();
    }
    else if (cosAngle + 1.0f < 0.001f)
    {
        hkVector4 perp;
        hkVector4Util::calculatePerpendicularVector(axis, perp);
        setAxisAngle(perp, HK_REAL_PI);
    }
    else
    {
        float angle = hkMath::acos(cosAngle);
        hkVector4 cross;
        cross.setCross(axis, rotatedAxis);
        cross.normalize3();
        setAxisAngle(cross, angle);
    }
}

void hkQuaternion::decomposeRestAxis(hkVector4 const & axis, hkQuaternion & restOut, float & angleOut) const
{
    hkQuaternion res;
    restOut = *this;
    restOut.removeAxisComponent(axis);
    hkQuaternion invRest;
    invRest.setInverse(restOut);
    res.setMul(invRest, *this);
    angleOut = res.getAngle();
    float r = res.getReal();
    float zeroVal = 0.0f;
    hkBool invert = (hkSimdReal(r) * res.getImag().dot3(axis)) < hkSimdReal(zeroVal);
    if (invert)
    {
        angleOut = -angleOut;
    }
}

void hkVector4Util::calculatePerpendicularVector(hkVector4 const & in, hkVector4 & out)
{
    int min = 0;
    int ok1 = 1;
    int ok2 = 2;

    float a0 = hkMath::fabs(in(0));
    float a1 = hkMath::fabs(in(1));
    float a2 = hkMath::fabs(in(2));

    if (a1 < a0)
    {
        ok1 = 0;
        min = 1;
        a0 = a1;
    }
    if (a2 < a0)
    {
        ok2 = min;
        min = 2;
    }

    out.setZero4();
    out(ok1) = in(ok2);
    out(ok2) = -in(ok1);
}

hkSimdReal const operator*(hkSimdReal a, hkSimdReal b)
{
    hkSimdReal c;
    c.getQuad() = __vmulfp(a.getQuad(), b.getQuad());
    return c;
}

float hkMath::sqrtInverse(float x)
{
    return 1.0f / static_cast<float>(__fsqrts(x));
}

float hkMath::sin(float x)
{
    return sinf(x);
}

float hkMath::cos(float x)
{
    return cosf(x);
}

hkSimdReal hkVector4::lengthSquared4() const
{
    hkSimdReal res;
    res.getQuad() = __vmsum4fp(reinterpret_cast<__vector4 const &>(*this), reinterpret_cast<__vector4 const &>(*this));
    return res;
}

float hkQuaternion::getReal() const
{
    return m_vec(3);
}

void hkQuaternion::setIdentity()
{
    m_vec.getQuad() = hkQuadReal0001;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Quaternion/hkQuaternion.inl"
#line 36 "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/Quaternion/hkQuaternion.inl"
hkQuaternion::hkQuaternion(float x, float y, float z, float w)
{
    m_vec.set(x, y, z, w);
    HK_ASSERT2(0x3c15eca2, isOk(), "hkQuaternion components were not normalized.");
}

/* ---------- private code */

/* ---------- reverse engineering */
