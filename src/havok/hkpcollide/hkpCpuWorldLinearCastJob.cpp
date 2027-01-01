/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpCpuWorldLinearCastJob.h"

#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkpBroadPhase.h"
#include "havok/hkpcollide/hkpBroadPhaseHandle.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionFilter.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpFixedBufferCdPointCollector.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkJobQueue::JobStatus hkCpuWorldLinearCastJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & jobInOut)
{
    HK_MONITOR_TIMER("TtCollQueryWorldLinearCast");

    hkpWorldLinearCastJob const & worldLinearCastJob = reinterpret_cast<hkpWorldLinearCastJob const &>(jobInOut);

    hkpFixedBufferCdPointCollector castCollector(HK_NULL, 1);
    hkCpuWorldLinearCastCollector collector;
    collector.m_filter = worldLinearCastJob.m_collisionInput->m_filter.val();
    collector.m_castCollector = &castCollector;
    static_cast<hkpCollisionInput &>(collector.m_castInput) = *worldLinearCastJob.m_collisionInput;
    collector.m_castInput.m_config = worldLinearCastJob.m_collisionInput->m_config;

    for (int i = 0; i < worldLinearCastJob.m_numCommands; ++i)
    {
        hkpWorldLinearCastCommand * command = const_cast<hkpWorldLinearCastCommand *>(&worldLinearCastJob.m_commandArray[i]);
        new (&castCollector) hkpFixedBufferCdPointCollector(command->m_results, command->m_resultsCapacity);

        hkVector4 path;
        path.setSub4(command->m_input.m_to, command->m_collidable->getTransform().getTranslation());
        collector.m_collidable = command->m_collidable;
        collector.m_shapeType = command->m_collidable->getShape()->getType();
        collector.m_castInput.m_maxExtraPenetration = command->m_input.m_maxExtraPenetration;
        collector.m_castInput.setPathAndTolerance(path, command->m_input.m_startPointTolerance);

        if (!worldLinearCastJob.m_broadPhase)
        {
            hkAabb aabb;
            command->m_collidable->getShape()->getAabb(command->m_collidable->getTransform(), command->m_input.m_startPointTolerance, aabb);

            hkVector4 from;
            from.setAdd4(aabb.m_max, aabb.m_min);
            from.mul4(0.5f);

            hkVector4 to;
            to.setAdd4(from, path);

            hkVector4 halfExtents;
            halfExtents.setSub4(aabb.m_max, aabb.m_min);
            halfExtents.mul4(0.5f);

            if (worldLinearCastJob.m_aabbTree || worldLinearCastJob.m_aabbTree16)
            {
                hkAabbTreeData::CastVolumeInput castInput;
                castInput.m_from = from;
                castInput.m_to = to;
                castInput.m_halfExtents = halfExtents;

                hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::castAabb(
                    worldLinearCastJob.m_aabbTree, aabb, castInput, &collector, 0.0f, HK_NULL, 0);
                hkAabbTreeQueryUtils<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::castAabb(
                    worldLinearCastJob.m_aabbTree16, aabb, castInput, &collector, 0.0f, HK_NULL, 0);
            }

            if (worldLinearCastJob.m_kdTree)
            {
                hkKdTreeAabbCastUtils::hkCastAabbInput castInput;
                castInput.m_from = from;
                castInput.m_to = to;
                castInput.m_halfExtents = halfExtents;

                hkKdTreeAabbCastUtils::castAabb(worldLinearCastJob.m_kdTree, castInput, &collector, 0.0f);
            }
        }
        else
        {
            hkpBroadPhase::hkpCastAabbInput cast;
            hkAabb aabb;
            command->m_collidable->getShape()->getAabb(command->m_collidable->getTransform(), command->m_input.m_startPointTolerance, aabb);
            cast.m_from.setInterpolate4(aabb.m_min, aabb.m_max, 0.5f);
            cast.m_to.setAdd4(cast.m_from, path);
            cast.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
            cast.m_halfExtents.mul4(0.5f);
            cast.m_aabbCacheInfo = HK_NULL;
            worldLinearCastJob.m_broadPhase->castAabb(cast, collector);
        }

        command->m_numResultsOut = castCollector.m_numHits;
    }

    HK_MONITOR_TIMER("Et");

    return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

float hkCpuWorldLinearCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    return testCollidable(collidable);
}

float hkCpuWorldLinearCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    return testCollidable(collidable);
}

float hkCpuWorldLinearCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    return testCollidable(collidable);
}

float hkCpuWorldLinearCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    return testCollidable(collidable);
}

hkBool hkCpuWorldLinearCastCollector::addMidPhaseHit(unsigned long primitiveId)
{
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primitiveId);
    testCollidable(collidable);
    return true;
}

hkBool hkCpuWorldLinearCastCollector::hasHit()
{
    return m_castCollector->hasHit();
}

float hkCpuWorldLinearCastCollector::getHitFraction()
{
    return m_castCollector->getEarlyOutDistance();
}

float hkCpuWorldLinearCastCollector::addBroadPhaseHandle(hkpBroadPhaseHandle const * broadphaseHandle, int castIndex)
{
    hkpCollidable const * collidable = static_cast<hkpCollidable const *>(static_cast<hkpTypedBroadPhaseHandle const *>(broadphaseHandle)->getOwner());
    return testCollidable(collidable);
}

float hkCpuWorldLinearCastCollector::testCollidable(hkpCollidable const * collidable)
{
    hkpShape const * shapeB = collidable->getShape();
    if (shapeB && m_collidable != collidable && m_filter->isCollisionEnabled(*m_collidable, *collidable))
    {
        hkpShapeType typeB = shapeB->getType();
        hkpCollisionDispatcher::LinearCastFunc func = m_castInput.m_dispatcher->getLinearCastFunc(m_shapeType, typeB);
        func(*m_collidable, *collidable, m_castInput, *m_castCollector, HK_NULL);
    }
    return m_castCollector->getEarlyOutDistance();
}

/* ---------- private code */
