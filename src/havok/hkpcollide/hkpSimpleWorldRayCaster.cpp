/* ---------- headers */

#include "havok\hkpcollide\hkpSimpleWorldRayCaster.h"

#include "havok\hkbase\hkAabb.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkMonitorStream.h"
#include "havok\hkbase\hkTransform.h"
#include "havok\hkpcollide\hkpCollidable.h"
#include "havok\hkpcollide\hkpRayHitCollector.h"
#include "havok\hkpcollide\hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float hkpSimpleWorldRayCaster::addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex)
{
    hkpCollidable const * col = static_cast<hkpCollidable const *>(static_cast<hkpTypedBroadPhaseHandle const *>(broadPhaseHandle)->getOwner());
    hkpShape const * shape = col->getShape();
    if (shape && m_filter->isCollisionEnabled(m_input[castIndex], *col))
    {
        hkTransform const & trans = col->getTransform();
        m_shapeInput.m_from._setTransformedInversePos(trans, m_input[castIndex].m_from);
        m_shapeInput.m_to._setTransformedInversePos(trans, m_input[castIndex].m_to);
        m_shapeInput.m_filterInfo = m_input[castIndex].m_filterInfo;

        if (shape->castRay(m_shapeInput, *m_result))
        {
            m_result->m_rootCollidable = col;
            m_result->m_normal._setRotatedDir(trans.getRotation(), m_result->m_normal);
        }
    }
    return m_result->m_hitFraction;
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\CastUtil\\hkpSimpleWorldRayCaster.cpp"

void hkpSimpleWorldRayCaster::castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, hkpWorldRayCastOutput & output)
{
#line 47
    HK_ASSERT2(0x13ddc6c1, filter, "You need to specify a valid filter");
#line 48
    HK_ASSERT2(0x41fd5db8, output.hasHit() == false, "Your output has not been reset");
    HK_MONITOR_TIMER("TtRayCastSimpl");

    m_input = &input;
    m_result = &output;
    m_filter = filter;
    if (input.m_enableShapeCollectionFilter)
    {
        m_shapeInput.m_rayShapeCollectionFilter = filter;
    }
    else
    {
        m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    hkpBroadPhase::hkpCastRayInput broadPhaseInput;
    broadPhaseInput.m_from = input.m_from;
    broadPhaseInput.m_toBase = &input.m_to;

    broadPhase.castRay(broadPhaseInput, this, 0);

    HK_MONITOR_TIMER("Et");
}

void hkpSimpleWorldRayCaster::castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input, hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpWorldRayCastOutput & output)
{
#line 74
    HK_ASSERT2(0x2d198b3b, filter, "You need to specify a valid filter");
#line 75
    HK_ASSERT2(0x3f9759a2, output.hasHit() == false, "Your output has not been reset");
    HK_MONITOR_TIMER("TtRayCstCchSim");

    m_input = &input;
    m_result = &output;
    m_filter = filter;
    if (input.m_enableShapeCollectionFilter)
    {
        m_shapeInput.m_rayShapeCollectionFilter = filter;
    }
    else
    {
        m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    hkpBroadPhase::hkpCastRayInput broadPhaseInput;
    broadPhaseInput.m_from = input.m_from;
    broadPhaseInput.m_toBase = &input.m_to;
    broadPhaseInput.m_aabbCacheInfo = aabbCacheInfo;

    broadPhase.castRay(broadPhaseInput, this, 0);

    HK_MONITOR_TIMER("Et");
}

void hkpSimpleWorldRayCaster::castRayGroup(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray, int numRays, hkpCollisionFilter const * filter, hkpWorldRayCastOutput * outputs)
{
    HK_MONITOR_TIMER("TtRayCstGrpSim");

    hkAabb aabb;
    aabb.m_min.setMin4(inputArray[0].m_from, inputArray[0].m_to);
    aabb.m_max.setMax4(inputArray[0].m_from, inputArray[0].m_to);
    {
        hkpWorldRayCastInput const * currentInput = inputArray;
        currentInput++;
        for (int i = numRays - 2; i >= 0; i--)
        {
            aabb.m_min.setMin4(aabb.m_min, currentInput->m_to);
            aabb.m_min.setMin4(aabb.m_min, currentInput->m_from);
            aabb.m_max.setMax4(aabb.m_max, currentInput->m_to);
            aabb.m_max.setMax4(aabb.m_max, currentInput->m_from);
            currentInput++;
        }
    }

    int cacheSize = broadPhase.getAabbCacheSize();
    char * cache = hkAllocateStack<char>(cacheSize, HK_NULL);
    broadPhase.calcAabbCache(aabb, cache);

    {
        hkpWorldRayCastInput const * in = inputArray;
        hkpWorldRayCastOutput * out = outputs;
        for (int i = numRays - 1; i >= 0; i--)
        {
            castRay(broadPhase, *in, filter, cache, *out);
            in++;
            out++;
        }
    }

    hkDeallocateStack(cache);

    HK_MONITOR_TIMER("Et");
}

void hkpSimpleWorldRayCaster::castRaysFromSinglePoint(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray, int numRays, hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpWorldRayCastOutput * outputs)
{
#line 143
    HK_ASSERT2(0x4791b6a4, filter, "You need to specify a valid filter");
#line 144
    HK_ASSERT2(0x3299aa1e, outputs->hasHit() == false, "Your output has not been reset");
    HK_MONITOR_TIMER("TtRayCstFSPSim");

    m_input = inputArray;
    m_result = outputs;
    m_filter = filter;
    if (inputArray->m_enableShapeCollectionFilter)
    {
        m_shapeInput.m_rayShapeCollectionFilter = filter;
    }
    else
    {
        m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    hkpBroadPhase::hkpCastRayInput broadPhaseInput;
    broadPhaseInput.m_from = inputArray->m_from;
    broadPhaseInput.m_toBase = &inputArray->m_to;
    broadPhaseInput.m_toStriding = sizeof(hkpWorldRayCastInput);
    broadPhaseInput.m_aabbCacheInfo = aabbCacheInfo;
    broadPhaseInput.m_numCasts = numRays;

    broadPhase.castRay(broadPhaseInput, this, 0);

    HK_MONITOR_TIMER("Et");
}

#pragma pop_macro("__FILE_HAVOK__")

/* ---------- private code */
