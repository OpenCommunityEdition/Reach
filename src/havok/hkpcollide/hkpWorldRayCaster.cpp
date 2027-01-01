/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpWorldRayCaster.h"
#include "havok\hkbase\hkAabb.h"
#include "havok\hkbase\hkError.h"
#include "havok\hkbase\hkMemoryRouter.h"
#include "havok\hkbase\hkMonitorStream.h"
#include "havok\hkpcollide\hkpCollidable.h"
#include "havok\hkpcollide\hkpRayHitCollector.h"
#include "havok\hkpcollide\hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float hkpWorldRayCaster::addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex)
{
    hkpCollidable const * collidable = static_cast<hkpCollidable const *>(
        static_cast<hkpTypedBroadPhaseHandle const *>(broadPhaseHandle)->getOwner());
    hkpShape const * shape = collidable->getShape();
    hkpRayHitCollector * collector = hkAddByteOffset(m_collector, m_collectorStriding * castIndex);

    if (shape)
    {
        hkpWorldRayCastInput const * input = m_input + castIndex;
        if (m_filter->isCollisionEnabled(*input, *collidable))
        {
            hkTransform const & transform = collidable->getTransform();
            m_shapeInput.m_from._setTransformedInversePos(transform, m_input->m_from);
            m_shapeInput.m_to._setTransformedInversePos(transform, input->m_to);
            m_shapeInput.m_filterInfo = input->m_filterInfo;
            shape->castRayWithCollector(m_shapeInput, *collidable, *collector);
        }
    }

    return collector->m_earlyOutHitFraction;
}

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\CastUtil\\hkpWorldRayCaster.cpp"
#line 43
void hkpWorldRayCaster::castRay(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const & input,
    hkpCollisionFilter const * filter, char const * aabbCacheInfo, hkpRayHitCollector & collector)
{
    HK_ASSERT2(0x4527a42f, filter, "You need to specify a valid filter");
    HK_ASSERT2(0x381faadf, collector.m_earlyOutHitFraction == 1.0f, "Your collector has not been reset");

    HK_MONITOR_TIMER("TtRayCstCached");

    m_input = &input;
    m_collector = &collector;
    m_collectorStriding = 0;
    m_filter = filter;

    if (input.m_enableShapeCollectionFilter)
    {
        m_shapeInput.m_rayShapeCollectionFilter = filter;
    }
    else
    {
        m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    hkpBroadPhase::hkpCastRayInput rayInput;
    rayInput.m_from = input.m_from;
    rayInput.m_toBase = &input.m_to;
    rayInput.m_aabbCacheInfo = aabbCacheInfo;

    broadPhase.castRay(rayInput, this, 0);

    HK_MONITOR_TIMER("Et");
}

void hkpWorldRayCaster::castRayGroup(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray,
    int numRays, hkpCollisionFilter const * filter, hkpRayHitCollector * collectorBase, int collectorStriding)
{
    HK_MONITOR_TIMER("TtRayCastGroup");

    hkAabb aabb;
    aabb.m_min.setMin4(inputArray->m_from, inputArray->m_to);
    aabb.m_max.setMax4(inputArray->m_from, inputArray->m_to);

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
        hkpWorldRayCastInput const * rayInput = inputArray;
        hkpRayHitCollector * collector = collectorBase;
        for (int i = numRays - 1; i >= 0; i--)
        {
            castRay(broadPhase, *rayInput, filter, cache, *collector);
            rayInput++;
            collector = hkAddByteOffset(collector, collectorStriding);
        }
    }

    hkDeallocateStack(cache);

    HK_MONITOR_TIMER("Et");
}

#line 112
void hkpWorldRayCaster::castRaysFromSinglePoint(hkpBroadPhase const & broadPhase, hkpWorldRayCastInput const * inputArray,
    int numRays, hkpCollisionFilter const * filter, char const * aabbCacheInfo,
    hkpRayHitCollector * collectorBase, int collectorStriding)
{
    HK_ASSERT2(0x6fe88ced, filter || !inputArray->m_enableShapeCollectionFilter, "You need to specify a valid filter");

    HK_MONITOR_TIMER("TtRayCastFSP");

    m_input = inputArray;
    m_filter = filter;
    m_collector = collectorBase;
    m_collectorStriding = collectorStriding;

    if (inputArray->m_enableShapeCollectionFilter)
    {
        m_shapeInput.m_rayShapeCollectionFilter = filter;
    }
    else
    {
        m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    hkpBroadPhase::hkpCastRayInput rayInput;
    rayInput.m_from = inputArray->m_from;
    rayInput.m_toBase = &inputArray->m_to;
    rayInput.m_toStriding = sizeof(hkpWorldRayCastInput);
    rayInput.m_aabbCacheInfo = aabbCacheInfo;
    rayInput.m_numCasts = numRays;

    broadPhase.castRay(rayInput, this, 0);

    HK_MONITOR_TIMER("Et");
}

/* ---------- private code */
