/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok/hkpcollide/hkpCpuKdTreeRayCastJob.h"

#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpShape.h"

/* ---------- constants */

/* ---------- definitions */

#define HK_TRANSPOSE4(v0, v1, v2, v3)                \
    do {                                             \
        __vector4 tmp0 = __vmrghw((v0), (v2));       \
        __vector4 tmp1 = __vmrghw((v1), (v3));       \
        __vector4 tmp2 = __vmrglw((v0), (v2));       \
        __vector4 tmp3 = __vmrglw((v1), (v3));       \
        (v0) = __vmrghw(tmp0, tmp1);                 \
        (v1) = __vmrglw(tmp0, tmp1);                 \
        (v2) = __vmrghw(tmp2, tmp3);                 \
        (v3) = __vmrglw(tmp2, tmp3);                 \
    } while (0)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkKdTreeCpuBroadphaseBundleCastCollector::hkKdTreeCpuBroadphaseBundleCastCollector()
    : m_command(HK_NULL)
{
    m_numHits[0] = 0;
    m_numHits[1] = 0;
    m_numHits[2] = 0;
    m_numHits[3] = 0;
}

void hkKdTreeCpuBroadphaseBundleCastCollector::addMidPhaseHit(unsigned long primId, hkVector4Comparison const & mask)
{
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primId);
    if (!collidable->m_forceCollideOntoPpu && collidable->m_shape)
    {
        hkTransform const * transform = &collidable->getTransform();
        hkpShape const * shape = collidable->getShape();

        if (!m_filter || m_filter->isCollisionEnabled(*m_originalInput, *collidable))
        {
            hkVector4 from;
            hkVector4 to;

            m_workInput.m_from[0]._setTransformedInversePos(*transform, m_originalInput[0].m_from);
            m_workInput.m_to[0]._setTransformedInversePos(*transform, m_originalInput[0].m_to);
            m_workInput.m_from[1]._setTransformedInversePos(*transform, m_originalInput[1].m_from);
            m_workInput.m_to[1]._setTransformedInversePos(*transform, m_originalInput[1].m_to);
            m_workInput.m_from[2]._setTransformedInversePos(*transform, m_originalInput[2].m_from);
            m_workInput.m_to[2]._setTransformedInversePos(*transform, m_originalInput[2].m_to);
            from._setTransformedInversePos(*transform, m_originalInput[3].m_from);
            to._setTransformedInversePos(*transform, m_originalInput[3].m_to);

            HK_TRANSPOSE4(m_workInput.m_from[0], m_workInput.m_from[1], m_workInput.m_from[2], from);
            HK_TRANSPOSE4(m_workInput.m_to[0], m_workInput.m_to[1], m_workInput.m_to[2], to);

            hkpShapeRayBundleCastOutput out;
            out.reset();
            shape->castRayBundle(m_workInput, out, mask);

            for (int i = 0; i < 4; ++i)
            {
                if (out.m_outputs[i].hasHit())
                {
                    if (m_numHits[i] == 0 || out.m_outputs[i].m_hitFraction < m_command->m_results[i].m_hitFraction)
                    {
                        m_command->m_results[i] = static_cast<hkpWorldRayCastOutput const &>(out.m_outputs[i]);
                        m_command->m_results[i].m_rootCollidable = collidable;
                        m_command->m_results[i].m_normal._setRotatedDir(transform->getRotation(), out.m_outputs[i].m_normal);
                        m_command->m_results[i].m_hitFraction = m_command->m_stopAfterFirstHit ? 0.0f : m_command->m_results[i].m_hitFraction;
                        m_numHits[i] = 1;
                    }
                }
            }
        }
    }
}

void hkKdTreeCpuBroadphaseBundleCastCollector::getHitFractions(hkVector4 & hitFractions) const
{
    if (m_command)
    {
        hitFractions(0) = m_command->m_results[0].m_hitFraction;
        hitFractions(1) = m_command->m_results[1].m_hitFraction;
        hitFractions(2) = m_command->m_results[2].m_hitFraction;
        hitFractions(3) = m_command->m_results[3].m_hitFraction;
    }
}

/* ---------- private code */
