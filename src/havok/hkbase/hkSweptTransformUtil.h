#pragma once
#ifndef __HKSWEPTTRANSFORMUTIL_H__
#define __HKSWEPTTRANSFORMUTIL_H__

/* ---------- headers */

#include "havok/hkbase/hkSweptTransform.h"
#include "havok/hkbase/hkTransform.h"

/* ---------- constants */

/* ---------- definitions */

class hkStepInfo;
class hkMotionState;

namespace hkSweptTransformUtil
{
    extern __vector4 const _stepMotionStateMaxVelf;
    void _stepMotionState(hkStepInfo const & info, hkVector4 & linearVelocity, hkVector4 & angularVelocity, hkMotionState & motionState);
    void _clipVelocities(hkMotionState const & motionState, hkVector4 & linearVelocity, hkVector4 & angularVelocity);
    void calcCenterOfMassAt(hkMotionState const & state, float time, hkVector4 & center);
    void getVelocity(hkMotionState const & state, hkVector4 & linear, hkVector4 & angular);
    void calcTimInfo(hkMotionState const & a, hkMotionState const & b, float deltaTime, hkVector4 & tim);

    void lerp2(hkSweptTransform const & st, float time, hkTransform & result);
    void lerp2Ha(hkSweptTransform const & st, float time, float offset, hkTransform & result);
    void lerp2Rel(hkSweptTransform const & st, float t, hkTransform & result);
    void backStepMotionState(float time, hkMotionState & state);
    void freezeMotionState(float time, hkMotionState & state);
    void setTimeInformation(float time, float invDeltaTime, hkMotionState & state);
    void warpTo(hkVector4 const & position, hkQuaternion const & rotation, hkMotionState & state);
    void warpTo(hkTransform const & transform, hkMotionState & state);
    void warpToPosition(hkVector4 const & position, hkMotionState & state);
    void warpToRotation(hkQuaternion const & rotation, hkMotionState & state);
    void keyframeMotionState(hkStepInfo const & step, hkVector4 const & position, hkQuaternion const & rotation, hkMotionState & state);
    void setCentreOfRotationLocal(hkVector4 const & center, hkMotionState & state);
    void _lerp2(hkSweptTransform const & st, float t, hkTransform & result);
    void _lerp2(hkSweptTransform const & st, float t, hkQuaternion & result);

    inline void calcTransAtT0(hkSweptTransform const & swept, hkTransform & transform)
    {
        hkQuaternion const & rotation = swept.m_rotation0;
        transform.setRotation(rotation);
        hkVector4 offset;
        offset._setRotatedDir(transform.getRotation(), swept.m_centerOfMassLocal);
        transform.getTranslation().setSub4(swept.m_centerOfMass0, offset);
    }
    inline void calcTransAtT1(hkSweptTransform const & swept, hkTransform & transform)
    {
        hkQuaternion const & rotation = swept.m_rotation1;
        transform.setRotation(rotation);
        hkVector4 offset;
        offset._setRotatedDir(transform.getRotation(), swept.m_centerOfMassLocal);
        transform.getTranslation().setSub4(swept.m_centerOfMass1, offset);
    }
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSWEPTTRANSFORMUTIL_H__

