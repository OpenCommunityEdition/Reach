#pragma once

#include "havok/hkbase/hkAabbUtil.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMotionState.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkbase/hkError.h"

struct hkAabbUtil::OffsetAabbInput
{
    OffsetAabbInput();

    hkPadSpu<hkMotionState const *> m_motionState;
    hkTransform m_transforms[4];
    hkPadSpu<int> m_numTransforms;
    hkTransform m_startTransform;
    hkTransform m_endTransform;
};

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Types/Geometry/Aabb/hkAabbUtil.inl"

inline void hkAabbUtil::sweepAabb(hkMotionState const * motionState, float tolerance, hkAabb const & aabbIn, hkAabb & aabbOut)
{
    float rotationalExtent = motionState->m_deltaAngle(3) * motionState->m_objectRadius;
    hkVector4 delta;
    delta.setAll(rotationalExtent);
    aabbOut.m_min.setSub4(aabbIn.m_min, delta);
    aabbOut.m_max.setAdd4(aabbIn.m_max, delta);
    {
        hkVector4 objectRadius;
        objectRadius.setAll3(motionState->m_objectRadius + tolerance);
        hkVector4 upper;
        upper.setAdd4(motionState->getSweptTransform().m_centerOfMass1, objectRadius);
        hkVector4 lower;
        lower.setSub4(motionState->getSweptTransform().m_centerOfMass1, objectRadius);
        hkVector4Comparison a = aabbIn.m_min.compareLessThanEqual4(upper);
        hkVector4Comparison b = lower.compareLessThanEqual4(aabbIn.m_max);
        hkVector4Comparison both;
        both.setAnd(a, b);
#line 194
        HK_ASSERT2(0x366ca7b2, both.allAreSet(hkVector4Comparison::MASK_XYZ), "Invalid Radius. Did you make changes to a shape or change its center of mass while the owner was added to the world?");

        aabbOut.m_min.setMax4(aabbOut.m_min, lower);
        aabbOut.m_min.setMin4(aabbOut.m_min, aabbIn.m_min);
        aabbOut.m_max.setMin4(aabbOut.m_max, upper);
        aabbOut.m_max.setMax4(aabbOut.m_max, aabbIn.m_max);
    }
    hkVector4 deltaPosition;
    deltaPosition.setSub4(motionState->getSweptTransform().m_centerOfMass0, motionState->getSweptTransform().m_centerOfMass1);
    hkVector4 zero;
    zero.setZero4();
    hkVector4 negativeDelta;
    negativeDelta.setMin4(zero, deltaPosition);
    hkVector4 positiveShift;
    positiveShift.setMax4(zero, deltaPosition);
    aabbOut.m_min.add4(negativeDelta);
    aabbOut.m_max.add4(positiveShift);

    float diffMinX = aabbIn.m_min(0) - aabbOut.m_min(0);
    float diffMinY = aabbIn.m_min(1) - aabbOut.m_min(1);
    float diffMinZ = aabbIn.m_min(2) - aabbOut.m_min(2);
    float diffMaxX = aabbOut.m_max(0) - aabbIn.m_max(0);
    float diffMaxY = aabbOut.m_max(1) - aabbIn.m_max(1);
    float diffMaxZ = aabbOut.m_max(2) - aabbIn.m_max(2);
#line 222
    HK_ASSERT2(0xaf63e413, diffMinX >= 0.0f && diffMinY >= 0.0f && diffMinZ >= 0.0f && diffMaxX >= 0.0f && diffMaxY >= 0.0f && diffMaxZ >= 0.0f, "Expanded AABB is smaller than the unexpanded AABB.");
}
#undef __FILE_HAVOK__
#pragma pop_macro("__FILE_HAVOK__")

inline hkAabbUtil::OffsetAabbInput::OffsetAabbInput()
{
}

inline void hkAabbUtil::sweepOffsetAabb(OffsetAabbInput const & input, hkAabb const & aabbIn, hkAabb & aabbOut)
{
    hkSimdReal half(0.5f);
    hkVector4 aabbHalfSize;
    aabbHalfSize.setSub4(aabbIn.m_max, aabbIn.m_min);
    aabbHalfSize.mul4(half);
    hkVector4 aabbCenter;
    aabbCenter.setInterpolate4(aabbIn.m_max, aabbIn.m_min, half);
    hkVector4 arm;
    arm._setTransformedPos(input.m_endTransform, aabbCenter);

    hkVector4 min;
    reinterpret_cast<__vector4 &>(min) = reinterpret_cast<__vector4 const &>(aabbCenter);
    hkVector4 max;
    reinterpret_cast<__vector4 &>(max) = reinterpret_cast<__vector4 const &>(aabbCenter);
    {
        hkVector4 p;
        p._setTransformedPos(input.m_startTransform, arm);
        min.setMin4(min, p);
        max.setMax4(max, p);
    }

    hkVector4 centerOfMassLocal;
    reinterpret_cast<__vector4 &>(centerOfMassLocal) = reinterpret_cast<__vector4 const &>(input.m_motionState->getSweptTransform().m_centerOfMassLocal);

    for (int i = 0; i < input.m_numTransforms; ++i)
    {
        hkVector4 extendedArm;
        extendedArm.setSub4(arm, centerOfMassLocal);
        extendedArm.mul4(input.m_transforms[i].getTranslation().getSimdAt(3));
        extendedArm.add4(centerOfMassLocal);

        hkVector4 p;
        p._setTransformedPos(input.m_transforms[i], extendedArm);
        min.setMin4(min, p);
        max.setMax4(max, p);
    }

    {
        hkSimdReal r = aabbHalfSize.length3();
        hkVector4 radius;
        radius.setAll(r);

        aabbHalfSize.addMul4(input.m_motionState->m_deltaAngle.getSimdAt(3), radius);
        aabbHalfSize.setMin4(radius, aabbHalfSize);
    }

    aabbOut.m_min.setSub4(min, aabbHalfSize);
    aabbOut.m_max.setAdd4(max, aabbHalfSize);

    aabbOut.m_min.setMin4(aabbIn.m_min, aabbOut.m_min);
    aabbOut.m_max.setMax4(aabbIn.m_max, aabbOut.m_max);
}
