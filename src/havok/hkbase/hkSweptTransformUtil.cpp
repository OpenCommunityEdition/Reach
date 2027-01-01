/* ---------- headers */

#include "havok\hkbase\hkSweptTransformUtil.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMath.h"
#include "havok/hkbase/hkMathTypes.h"

#define __FILE_HAVOK__ ".\\Math\\SweptTransform\\hkSweptTransformUtil.cpp"

void hkSweptTransformUtil::lerp2(hkSweptTransform const & st, float time, hkTransform & result)
{
    float t = st.getInterpolationValue(time);
    _lerp2(st, t, result);
}

void hkSweptTransformUtil::lerp2Ha(hkSweptTransform const & st, float time, float offset, hkTransform & result)
{
    float t = st.getInterpolationValueHiAccuracy(time, offset);
    _lerp2(st, t, result);
}

void hkSweptTransformUtil::lerp2Rel(hkSweptTransform const & st, float t, hkTransform & result)
{
    _lerp2(st, t, result);
}

void hkSweptTransformUtil::backStepMotionState(float time, hkMotionState & state)
{
    hkSweptTransform & swept = state.getSweptTransform();
    float t = hkMath::max2(swept.getInterpolationValue(time), 1.192092896e-7f);
    _lerp2(swept, t, swept.m_rotation1);
    float invDt = swept.getInvDeltaTime() / t;
    swept.m_centerOfMass1.setInterpolate4(swept.m_centerOfMass0, swept.m_centerOfMass1, t);
    swept.m_centerOfMass1(3) = invDt;
    state.m_deltaAngle.mul4(t);
    calcTransAtT1(swept, state.getTransform());
}

void hkSweptTransformUtil::freezeMotionState(float time, hkMotionState & state)
{
    hkSweptTransform & st = state.getSweptTransform();
#line 56
    HK_ASSERT2(0xf0ff0082, st.getInvDeltaTime() == 0.0f || (( time * st.getInvDeltaTime() ) <= ( st.getBaseTime() * st.getInvDeltaTime() ) + 2.0f ), "Inconsistent time in motion state.");
    time = hkMath::max2(time, st.getBaseTime());
    float t = st.getInterpolationValue(time);
    _lerp2(st, t, st.m_rotation1);
    st.m_rotation0 = st.m_rotation1;
    st.m_centerOfMass1.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
    st.m_centerOfMass0 = st.m_centerOfMass1;
    st.m_centerOfMass0(3) = time;
    st.m_centerOfMass1(3) = 0.0f;
    calcTransAtT1(st, state.getTransform());
}

void hkSweptTransformUtil::setTimeInformation(float time, float invDeltaTime, hkMotionState & state)
{
    state.getSweptTransform().m_centerOfMass0(3) = time;
    state.getSweptTransform().m_centerOfMass1(3) = invDeltaTime;
}

void hkSweptTransformUtil::warpTo(hkVector4 const & position, hkQuaternion const & rotation, hkMotionState & state)
{
    hkSweptTransform & swept = state.getSweptTransform();
    state.m_deltaAngle.setZero4();
    swept.m_rotation0 = rotation;
    swept.m_rotation1 = rotation;
    state.getTransform().setRotation(rotation);
    state.getTransform().setTranslation(position);
    hkVector4 offset;
    offset._setRotatedDir(state.getTransform().getRotation(), swept.m_centerOfMassLocal);
    float startTime = swept.m_centerOfMass0(3);
    swept.m_centerOfMass0.setAdd4(position, offset);
    swept.m_centerOfMass1 = swept.m_centerOfMass0;
    swept.m_centerOfMass0(3) = startTime;
    swept.m_centerOfMass1(3) = 0.0f;
}

void hkSweptTransformUtil::warpTo(hkTransform const & transform, hkMotionState & state)
{
    hkSweptTransform & swept = state.getSweptTransform();
    state.m_deltaAngle.setZero4();
    hkQuaternion rotation;
    rotation.set(transform.getRotation());
    state.getTransform() = transform;
    swept.m_rotation0 = rotation;
    swept.m_rotation1 = rotation;
    hkVector4 offset;
    offset._setRotatedDir(transform.getRotation(), swept.m_centerOfMassLocal);
    float startTime = swept.m_centerOfMass0(3);
    swept.m_centerOfMass0.setAdd4(transform.getTranslation(), offset);
    swept.m_centerOfMass1 = swept.m_centerOfMass0;
    swept.m_centerOfMass0(3) = startTime;
    swept.m_centerOfMass1(3) = 0.0f;
}

void hkSweptTransformUtil::warpToPosition(hkVector4 const & position, hkMotionState & state)
{
    hkRotation const & rotation = state.getTransform().getRotation();
    hkSweptTransform & swept = state.getSweptTransform();
    state.m_deltaAngle.setZero4();
    state.getTransform().setTranslation(position);
    hkVector4 offset;
    offset._setRotatedDir(rotation, swept.m_centerOfMassLocal);
    float startTime = swept.m_centerOfMass0(3);
    swept.m_centerOfMass0.setAdd4(position, offset);
    swept.m_centerOfMass1 = swept.m_centerOfMass0;
    swept.m_rotation0 = swept.m_rotation1;
    swept.m_centerOfMass0(3) = startTime;
    swept.m_centerOfMass1(3) = 0.0f;
}

void hkSweptTransformUtil::warpToRotation(hkQuaternion const & rotation, hkMotionState & state)
{
    warpTo(state.getTransform().getTranslation(), rotation, state);
}

void hkSweptTransformUtil::keyframeMotionState(hkStepInfo const & step, hkVector4 const & position, hkQuaternion const & rotation, hkMotionState & state)
{
    hkSweptTransform & swept = state.getSweptTransform();
    swept.m_centerOfMass0 = swept.m_centerOfMass1;
    swept.m_rotation0 = swept.m_rotation1;
    swept.m_centerOfMass1 = position;
    swept.m_rotation1 = rotation;
    hkQuaternion delta;
    delta.setMulInverse(rotation, swept.m_rotation0);
    float angle = delta.getAngle();
    hkVector4 axis;
    if (delta.hasValidAxis())
    {
        delta.getAxis(axis);
    }
    else
    {
        axis.setZero4();
    }
    state.m_deltaAngle.setMul4(angle, axis);
    state.m_deltaAngle(3) = angle;
    swept.m_centerOfMass0(3) = step.m_startTime;
    swept.m_centerOfMass1(3) = step.m_invDeltaTime;
    calcTransAtT1(swept, state.getTransform());
}

void hkSweptTransformUtil::setCentreOfRotationLocal(hkVector4 const & center, hkMotionState & state)
{
    hkVector4 delta;
    delta.setSub4(center, state.getSweptTransform().m_centerOfMassLocal);
    state.getSweptTransform().m_centerOfMassLocal = center;
    hkVector4 offset;
    offset.setRotatedDir(state.getTransform().getRotation(), delta);
    offset.zeroElement(3);
    state.getSweptTransform().m_centerOfMass0.add3clobberW(offset);
    state.getSweptTransform().m_centerOfMass1.add3clobberW(offset);
}

void hkSweptTransformUtil::_lerp2(hkSweptTransform const & st, float t, hkTransform & result)
{
    hkQuaternion rotation;
    _lerp2(st, t, rotation);
    result.setRotation(rotation);
    result.getTranslation().setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
    hkVector4 offset;
    offset._setRotatedDir(result.getRotation(), st.m_centerOfMassLocal);
    result.getTranslation().sub4(offset);
}

void hkSweptTransformUtil::_lerp2(hkSweptTransform const & st, float t, hkQuaternion & result)
{
    hkVector4 a = st.m_rotation0.m_vec;
    hkVector4 b = st.m_rotation1.m_vec;
    result.m_vec.setAdd4(a, b);
    {
        float lengthSquared = result.m_vec.lengthSquared4();
        float scale = 0.75f - 0.125f * lengthSquared;
        scale *= 1.5f - 0.5f * lengthSquared * scale * scale;
        result.m_vec.mul4(scale);
    }
    if (t < 0.5f)
    {
        result.m_vec.setInterpolate4(a, result.m_vec, 2.0f * t);
    }
    else
    {
        result.m_vec.setInterpolate4(result.m_vec, b, 2.0f * t - 1.0f);
    }
    result.m_vec.normalize4();
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Math/SweptTransform/hkSweptTransform.inl"

float hkSweptTransform::getInterpolationValueHiAccuracy(float time, float offset) const
{
#line 38
    HK_ASSERT2(0xad67fa3a, getInvDeltaTime() == 0 || getInvDeltaTime() > 0.01f, "hkSweptTransforms time period (which corresponds to simulation-step deltaTime) is neither set to infinity (as for fixed/not-integrated motion) nor is less than 100 seconds.");
    float dt = time - getBaseTime();
    dt += offset;
    float ddt = dt * getInvDeltaTime();
#line 43
    HK_ASSERT2(0xad67fa3a, ddt >= 0.0f, "Disable this assert if it gets fired from your user code. It is only used to check internal consistency.");
    HK_ASSERT2(0xad67fa3a, ddt <= 1.01f, "Disable this assert if it gets fired from your user code. It is only used to check internal consistency.");
    return ddt;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct __vector4const hkSweptTransformUtil::_stepMotionStateMaxVelf; // "?_stepMotionStateMaxVelf@hkSweptTransformUtil@@3U__vector4@@B"

// void hkSweptTransformUtil::lerp2(class hkSweptTransform const &, float, class hkTransform &);
// void hkSweptTransformUtil::lerp2Ha(class hkSweptTransform const &, float, float, class hkTransform &);
// void hkSweptTransformUtil::lerp2Rel(class hkSweptTransform const &, float, class hkTransform &);
// void hkSweptTransformUtil::backStepMotionState(float, class hkMotionState &);
// void hkSweptTransformUtil::freezeMotionState(float, class hkMotionState &);
// void hkSweptTransformUtil::setTimeInformation(float, float, class hkMotionState &);
// void hkSweptTransformUtil::warpTo(class hkVector4const &, class hkQuaternion const &, class hkMotionState &);
// void hkSweptTransformUtil::warpTo(class hkTransform const &, class hkMotionState &);
// void hkSweptTransformUtil::warpToPosition(class hkVector4const &, class hkMotionState &);
// void hkSweptTransformUtil::warpToRotation(class hkQuaternion const &, class hkMotionState &);
// void hkSweptTransformUtil::keyframeMotionState(class hkStepInfo const &, class hkVector4const &, class hkQuaternion const &, class hkMotionState &);
// void hkSweptTransformUtil::setCentreOfRotationLocal(class hkVector4const &, class hkMotionState &);
// void hkSweptTransformUtil::_lerp2(class hkSweptTransform const &, float, class hkTransform &);
// void hkSweptTransformUtil::_lerp2(class hkSweptTransform const &, float, class hkQuaternion &);
// public: float hkSweptTransform::getInterpolationValueHiAccuracy(float, float) const;

//void hkSweptTransformUtil::lerp2(class hkSweptTransform const &, float, class hkTransform &)
//{
//    mangled_ppc("?lerp2@hkSweptTransformUtil@@YAXABVhkSweptTransform@@MAAVhkTransform@@@Z");
//};

//void hkSweptTransformUtil::lerp2Ha(class hkSweptTransform const &, float, float, class hkTransform &)
//{
//    mangled_ppc("?lerp2Ha@hkSweptTransformUtil@@YAXABVhkSweptTransform@@MMAAVhkTransform@@@Z");
//};

//void hkSweptTransformUtil::lerp2Rel(class hkSweptTransform const &, float, class hkTransform &)
//{
//    mangled_ppc("?lerp2Rel@hkSweptTransformUtil@@YAXABVhkSweptTransform@@MAAVhkTransform@@@Z");
//};

//void hkSweptTransformUtil::backStepMotionState(float, class hkMotionState &)
//{
//    mangled_ppc("?backStepMotionState@hkSweptTransformUtil@@YAXMAAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::freezeMotionState(float, class hkMotionState &)
//{
//    mangled_ppc("?freezeMotionState@hkSweptTransformUtil@@YAXMAAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::setTimeInformation(float, float, class hkMotionState &)
//{
//    mangled_ppc("?setTimeInformation@hkSweptTransformUtil@@YAXMMAAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::warpTo(class hkVector4const &, class hkQuaternion const &, class hkMotionState &)
//{
//    mangled_ppc("?warpTo@hkSweptTransformUtil@@YAXABVhkVector4@@ABVhkQuaternion@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::warpTo(class hkTransform const &, class hkMotionState &)
//{
//    mangled_ppc("?warpTo@hkSweptTransformUtil@@YAXABVhkTransform@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::warpToPosition(class hkVector4const &, class hkMotionState &)
//{
//    mangled_ppc("?warpToPosition@hkSweptTransformUtil@@YAXABVhkVector4@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::warpToRotation(class hkQuaternion const &, class hkMotionState &)
//{
//    mangled_ppc("?warpToRotation@hkSweptTransformUtil@@YAXABVhkQuaternion@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::keyframeMotionState(class hkStepInfo const &, class hkVector4const &, class hkQuaternion const &, class hkMotionState &)
//{
//    mangled_ppc("?keyframeMotionState@hkSweptTransformUtil@@YAXABVhkStepInfo@@ABVhkVector4@@ABVhkQuaternion@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::setCentreOfRotationLocal(class hkVector4const &, class hkMotionState &)
//{
//    mangled_ppc("?setCentreOfRotationLocal@hkSweptTransformUtil@@YAXABVhkVector4@@AAVhkMotionState@@@Z");
//};

//void hkSweptTransformUtil::_lerp2(class hkSweptTransform const &, float, class hkTransform &)
//{
//    mangled_ppc("?_lerp2@hkSweptTransformUtil@@YAXABVhkSweptTransform@@MAAVhkTransform@@@Z");
//};

//void hkSweptTransformUtil::_lerp2(class hkSweptTransform const &, float, class hkQuaternion &)
//{
//    mangled_ppc("?_lerp2@hkSweptTransformUtil@@YAXABVhkSweptTransform@@MAAVhkQuaternion@@@Z");
//};

//public: float hkSweptTransform::getInterpolationValueHiAccuracy(float, float) const
//{
//    mangled_ppc("?getInterpolationValueHiAccuracy@hkSweptTransform@@QBAMMM@Z");
//};

