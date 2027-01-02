/* ---------- headers */

#include "havok\hkbase\hkAabbUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include <ppcintrinsics.h>
#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabbUtilInline.h"
#include "havok/hkbase/hkRotation.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\Types\\Geometry\\Aabb\\hkAabbUtil.cpp"

extern __vector4 const hkQuadReal1111;

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

void hkAabbUtil::calcAabb(float const * vertices, int numVertices, int stride, hkAabb & bounds)
{
    hkVector4 minimum;
    minimum.load3(vertices);
    hkVector4 maximum;
    maximum = minimum;
    for (int i = 1; i < numVertices; ++i)
    {
        hkVector4 v;
        v.load3(hkAddByteOffsetConst(vertices, i * stride));
        minimum.setMin4(minimum, v);
        maximum.setMax4(maximum, v);
    }
    bounds.m_min.setXYZ0(minimum);
    bounds.m_max.setXYZ0(maximum);
}

void hkAabbUtil::calcAabb(hkVector4 const * vertices, int numVertices, hkAabb & bounds)
{
    if (numVertices == 0)
    {
        bounds.setEmpty();
        return;
    }
    hkVector4 minimum;
    minimum = vertices[0];
    hkVector4 maximum;
    maximum = minimum;
    for (int i = 1; i < numVertices; ++i)
    {
        hkVector4 v = vertices[i];
        minimum.setMin4(minimum, v);
        maximum.setMax4(maximum, v);
    }
    bounds.m_min.setXYZ0(minimum);
    bounds.m_max.setXYZ0(maximum);
}

void hkAabbUtil::calcAabb(hkVector4 const * const * vertices, int numVertices, hkAabb & bounds)
{
    if (numVertices == 0)
    {
        bounds.setEmpty();
        return;
    }
    bounds.m_min = *vertices[0];
    bounds.m_max = *vertices[0];
    for (int i = 1; i < numVertices; ++i)
    {
        bounds.m_min.setMin4(*vertices[i], bounds.m_min);
        bounds.m_max.setMax4(*vertices[i], bounds.m_max);
    }
    bounds.m_min(3) = 0.0f;
    bounds.m_max(3) = 0.0f;
}

void hkAabbUtil::initOffsetAabbInput(hkMotionState const * motionState, OffsetAabbInput & input)
{
    input.m_motionState = motionState;
    input.m_endTransform.setInverse(motionState->getTransform());
    hkSweptTransform const & sweptTransform = motionState->getSweptTransform();
    sweptTransform._approxTransformAt(sweptTransform.getBaseTime(), input.m_startTransform);
    if (sweptTransform.getInvDeltaTime() != 0.0f)
    {
        float dt = 1.0f / sweptTransform.getInvDeltaTime();
        float angle = motionState->m_deltaAngle(3);
        if (angle <= 0.392699093f)
        {
            float cosAngle = 1.0f - angle * angle * 0.5f;
            input.m_transforms[0] = input.m_startTransform;
            input.m_transforms[0].getTranslation()(3) = 1.0f / cosAngle;
            input.m_numTransforms = 1;
            return;
        }
        if (angle <= 0.785398185f)
        {
            float time = sweptTransform.getBaseTime() + 0.5f * dt;
            motionState->getSweptTransform()._approxTransformAt(time, input.m_transforms[0]);
            float cosHalfAngle = 1.0f - angle * angle * 0.25f * 0.5f;
            input.m_transforms[0].getTranslation()(3) = 1.0f / cosHalfAngle;
            input.m_numTransforms = 1;
            return;
        }

        {
            float numSteps = (angle + 0.392699093f) / 0.392699093f;
            float invNumSteps = 1.0f / numSteps;
            input.m_numTransforms = 0;
            for (float i = 1.0f; i < numSteps; i += 2.0f)
            {
                float time = sweptTransform.getBaseTime() + i * invNumSteps * dt;
#line 117
                HK_ASSERT2(0xad7644aa, input.m_numTransforms < 4, "The fixed-capacity Transforms array to small. Make it larger.");
                hkTransform & transform = input.m_transforms[input.m_numTransforms];
                input.m_numTransforms = input.m_numTransforms + 1;
                motionState->getSweptTransform()._approxTransformAt(time, transform);
                transform.getTranslation()(3) = 1.0824f;
            }
        }
    }
    else
    {
        input.m_numTransforms = 0;
    }
}

inline void hkVector4::load3(float const * values)
{
    hkVector4 & v = *this;
    v(0) = values[0];
    v(1) = values[1];
    v(2) = values[2];
}

inline float hkSweptTransform::getBaseTime() const
{
    return m_centerOfMass0(3);
}

inline float hkSweptTransform::getInvDeltaTime() const
{
    return m_centerOfMass1(3);
}

inline void hkSweptTransform::_approxTransformAt(float time, hkTransform & result) const
{
    hkSimdReal t = hkSimdReal::create((time - getBaseTime()) * getInvDeltaTime());
    hkQuaternion rotation;
    rotation.m_vec.setInterpolate4(m_rotation0.m_vec, m_rotation1.m_vec, t);
    rotation.m_vec.normalize4();
    result.setRotation(rotation);
    result.getTranslation().setInterpolate4(m_centerOfMass0, m_centerOfMass1, t);
    hkVector4 offset;
    offset._setRotatedDir(result.getRotation(), m_centerOfMassLocal);
    result.getTranslation().sub4(offset);
}

inline hkSimdReal hkSimdReal::create(float value)
{
    hkSimdReal result;
    result.set(value);
    return result;
}

inline void hkSimdReal::set(float const & value)
{
    *reinterpret_cast<__vector4 *>(m_real) = __lvlx(&value, 0);
    *reinterpret_cast<__vector4 *>(m_real) = __vspltw(*reinterpret_cast<__vector4 *>(m_real), 0);
}

inline void hkVector4::setInterpolate4(hkVector4 const & a, hkVector4 const & b, hkSimdReal const & t)
{
    __vector4 tVec = __vspltw(t.getQuad(), 0);
    __vector4 sVec = __vsubfp(hkQuadReal1111, tVec);
    __vector4 pVec = __vmulfp(sVec, *reinterpret_cast<__vector4 const *>(a.m_quad));
    *reinterpret_cast<__vector4 *>(m_quad) = __vmaddfp(tVec, *reinterpret_cast<__vector4 const *>(b.m_quad), pVec);
}

inline void hkTransform::setRotation(hkQuaternion const & rotation)
{
    m_rotation.set(rotation);
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkAabbUtil::calcAabb(float const *, int, int, class hkAabb &);
// public: static void hkAabbUtil::calcAabb(class hkVector4const *, int, class hkAabb &);
// public: static void hkAabbUtil::calcAabb(class hkVector4const *const *, int, class hkAabb &);
// public: static void hkAabbUtil::initOffsetAabbInput(class hkMotionState const *, struct hkAabbUtil::OffsetAabbInput &);
// public: void hkPadSpu<class hkMotionState const *>::operator=(class hkMotionState const *);
// float const * hkAddByteOffsetConst<float>(float const *, long);
// public: void hkVector4::load3(float const *);
// public: float hkSweptTransform::getBaseTime(void) const;
// public: float hkSweptTransform::getInvDeltaTime(void) const;
// public: void hkSweptTransform::_approxTransformAt(float, class hkTransform &) const;
// public: static class hkSimdReal hkSimdReal::create(float);
// public: void hkSimdReal::set(float const &);
// public: void hkVector4::setInterpolate4(class hkVector4const &, class hkVector4const &, class hkSimdReal const &);
// public: void hkTransform::setRotation(class hkQuaternion const &);

//public: static void hkAabbUtil::calcAabb(float const *, int, int, class hkAabb &)
//{
//    mangled_ppc("?calcAabb@hkAabbUtil@@SAXPBMHHAAVhkAabb@@@Z");
//};

//public: static void hkAabbUtil::calcAabb(class hkVector4const *, int, class hkAabb &)
//{
//    mangled_ppc("?calcAabb@hkAabbUtil@@SAXPBVhkVector4@@HAAVhkAabb@@@Z");
//};

//public: static void hkAabbUtil::calcAabb(class hkVector4const *const *, int, class hkAabb &)
//{
//    mangled_ppc("?calcAabb@hkAabbUtil@@SAXPBQBVhkVector4@@HAAVhkAabb@@@Z");
//};

//public: static void hkAabbUtil::initOffsetAabbInput(class hkMotionState const *, struct hkAabbUtil::OffsetAabbInput &)
//{
//    mangled_ppc("?initOffsetAabbInput@hkAabbUtil@@SAXPBVhkMotionState@@AAUOffsetAabbInput@1@@Z");
//};

//public: void hkPadSpu<class hkMotionState const *>::operator=(class hkMotionState const *)
//{
//    mangled_ppc("??4?$hkPadSpu@PBVhkMotionState@@@@QAAXPBVhkMotionState@@@Z");
//};

//float const * hkAddByteOffsetConst<float>(float const *, long)
//{
//    mangled_ppc("??$hkAddByteOffsetConst@M@@YAPBMPBMJ@Z");
//};

//public: void hkVector4::load3(float const *)
//{
//    mangled_ppc("?load3@hkVector4@@QAAXPBM@Z");
//};

//public: float hkSweptTransform::getBaseTime(void) const
//{
//    mangled_ppc("?getBaseTime@hkSweptTransform@@QBAMXZ");
//};

//public: float hkSweptTransform::getInvDeltaTime(void) const
//{
//    mangled_ppc("?getInvDeltaTime@hkSweptTransform@@QBAMXZ");
//};

//public: void hkSweptTransform::_approxTransformAt(float, class hkTransform &) const
//{
//    mangled_ppc("?_approxTransformAt@hkSweptTransform@@QBAXMAAVhkTransform@@@Z");
//};

//public: static class hkSimdReal hkSimdReal::create(float)
//{
//    mangled_ppc("?create@hkSimdReal@@SA?AV1@M@Z");
//};

//public: void hkSimdReal::set(float const &)
//{
//    mangled_ppc("?set@hkSimdReal@@QAAXABM@Z");
//};

//public: void hkVector4::setInterpolate4(class hkVector4const &, class hkVector4const &, class hkSimdReal const &)
//{
//    mangled_ppc("?setInterpolate4@hkVector4@@QAAXABV1@0ABVhkSimdReal@@@Z");
//};

//public: void hkTransform::setRotation(class hkQuaternion const &)
//{
//    mangled_ppc("?setRotation@hkTransform@@QAAXABVhkQuaternion@@@Z");
//};

