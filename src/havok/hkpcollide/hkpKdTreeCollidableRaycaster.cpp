/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SHAPE_INTERNAL

#include "havok\hkpcollide\hkpKdTreeCollidableRaycaster.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkbase/hkVector4Comparison.h"
#include "havok/hkinternal/hkKdTreeUtils.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpRayHitCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeInternal.h"
#include "havok/hkpinternal/hkpMoppRayBundleVirtualMachine.h"

/* ---------- constants */

/* ---------- definitions */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Collector\\KdTreeCollector\\hkpKdTreeCollidableRaycaster.cpp"

#define HK_TRANSPOSE4_LOCAL(v0, v1, v2, v3) \
    { \
        __vector4 tmp0 = __vmrghw((v0), (v2)); \
        __vector4 tmp1 = __vmrghw((v1), (v3)); \
        __vector4 tmp2 = __vmrglw((v0), (v2)); \
        __vector4 tmp3 = __vmrglw((v1), (v3)); \
        (v0) = __vmrghw(tmp0, tmp1); \
        (v1) = __vmrglw(tmp0, tmp1); \
        (v2) = __vmrghw(tmp2, tmp3); \
        (v3) = __vmrglw(tmp2, tmp3); \
    }

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkpKdTreeCollidableRaycaster::addMidPhaseHit(unsigned long primitiveId)
{
#define m_output m_result
#line 38
    HK_ASSERT2(0xad810081, m_output, "Output must be always provided.");
#undef m_output
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primitiveId);
    hkpShape const * shape = collidable->getShape();
    if (shape && (!m_collidableFilter || m_collidableFilter->isCollisionEnabled(*m_input, *collidable)))
    {
        hkTransform const & transform = collidable->getTransform();
        hkpShapeRayCastInput shapeInput;
        shapeInput.m_from._setTransformedInversePos(transform, m_input->m_from);
        shapeInput.m_to._setTransformedInversePos(transform, m_input->m_to);
        shapeInput.m_filterInfo = m_input->m_filterInfo;
        shapeInput.m_rayShapeCollectionFilter = m_shapeCollectionFilter;

        if (m_collector)
        {
            shape->castRayWithCollector(shapeInput, *collidable, *m_collector);
        }
        else if (shape->castRay(shapeInput, *m_result))
        {
            m_result->m_rootCollidable = collidable;
            m_result->m_normal._setRotatedDir(transform.getRotation(), m_result->m_normal);
            return true;
        }
    }
    return false;
}

hkBool hkpKdTreeCollidableRaycaster::hasHit()
{
    return m_result->hasHit();
}

hkBool hkpKdTreeCollidableRaycaster::castRayIterative(hkKdTree const * tree, hkpWorldRayCastInput const & input, hkpWorldRayCastOutput & output)
{
    HK_MONITOR_TIMER("TtKdTreeCastRayIter");
    hkTimeFunctionHelper timer;
    m_input = &input;
    m_result = &output;
    hkKdTreeUtils::castRayIterative(tree, input.m_from, input.m_to, this);
    return hasHit();
}

float hkpKdTreeCollidableRaycaster::getHitFraction()
{
    return m_result->m_hitFraction;
}

hkKdTreeCollidableRayBundleCaster::hkKdTreeCollidableRayBundleCaster()
    : m_input(HK_NULL)
    , m_filter(HK_NULL)
    , m_collectionFilter(HK_NULL)
    , m_output(HK_NULL)
{
}

void hkKdTreeCollidableRayBundleCaster::addMidPhaseHit(unsigned long primitiveId, hkVector4Comparison const & mask)
{
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primitiveId);
    hkpShape const * shape = collidable->getShape();
    if (shape)
    {
        hkTransform const & trans = collidable->getTransform();
        hkpShapeRayBundleCastInput shapeInput;
        hkVector4 filterVec;
        if (m_filter)
        {
            for (int i = 0; i < 4; ++i)
            {
                if (mask.anyIsSet(hkVector4Comparison::s_components[i]) && m_filter->isCollisionEnabled(m_input[i], *collidable))
                {
                    filterVec(i) = 1.0f;
                }
                else
                {
                    filterVec(i) = -1.0f;
                }
            }
        }
        else
        {
            filterVec.setAll(1.0f);
        }

        hkVector4 zeroVec;
        zeroVec.setZero4();
        hkVector4Comparison cmpMask;
        cmpMask = filterVec.compareGreaterThanEqual4(zeroVec);

        shapeInput.m_from[0]._setTransformedInversePos(trans, m_input[0].m_from);
        shapeInput.m_to[0]._setTransformedInversePos(trans, m_input[0].m_to);
        shapeInput.m_from[1]._setTransformedInversePos(trans, m_input[1].m_from);
        shapeInput.m_to[1]._setTransformedInversePos(trans, m_input[1].m_to);
        shapeInput.m_from[2]._setTransformedInversePos(trans, m_input[2].m_from);
        shapeInput.m_to[2]._setTransformedInversePos(trans, m_input[2].m_to);
        hkVector4 fromVec;
        fromVec._setTransformedInversePos(trans, m_input[3].m_from);
        hkVector4 end3;
        end3._setTransformedInversePos(trans, m_input[3].m_to);

        HK_TRANSPOSE4_LOCAL(shapeInput.m_from[0], shapeInput.m_from[1], shapeInput.m_from[2], fromVec);
        HK_TRANSPOSE4_LOCAL(shapeInput.m_to[0], shapeInput.m_to[1], shapeInput.m_to[2], end3);

        shapeInput.m_filterInfo = m_input->m_filterInfo;
        shapeInput.m_rayShapeCollectionFilter = m_collectionFilter;

        hkpShapeRayBundleCastOutput bundleOutput;
        bundleOutput.reset();
        shape->castRayBundle(shapeInput, bundleOutput, cmpMask);

        for (int i = 0; i < 4; ++i)
        {
            if (bundleOutput.m_outputs[i].hasHit() && bundleOutput.m_outputs[i].m_hitFraction < m_output[i].m_hitFraction)
            {
                m_output[i] = static_cast<hkpWorldRayCastOutput const &>(bundleOutput.m_outputs[i]);
                m_output[i].m_rootCollidable = collidable;
                m_output[i].m_normal._setRotatedDir(trans.getRotation(), bundleOutput.m_outputs[i].m_normal);
            }
        }
    }
}

void hkKdTreeCollidableRayBundleCaster::getHitFractions(hkVector4 & hitFractions) const
{
    hitFractions(0) = m_output[0].m_hitFraction;
    hitFractions(1) = m_output[1].m_hitFraction;
    hitFractions(2) = m_output[2].m_hitFraction;
    hitFractions(3) = m_output[3].m_hitFraction;
}

/* ---------- private code */
