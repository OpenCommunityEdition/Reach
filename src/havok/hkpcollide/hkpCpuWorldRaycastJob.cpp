/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkpcollide\hkpCpuWorldRaycastJob.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkTransform.h"
#include "havok/hkpcollide/hkAabbTreeRaycastUtil.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpRayCastQueryJobQueueUtils.h"
#include "havok/hkpcollide/hkpRayCastQueryJobUtils.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpTypedBroadPhaseHandleClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\RayCastQuery\\Cpu\\hkpCpuWorldRaycastJob.cpp"

/* ---------- constants */

/* ---------- definitions */

template<typename T>
inline void hkPadSpu<T>::operator=(T value)
{
    m_value = value;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpWorldRayCastCommand::hkpWorldRayCastCommand()
{
    m_useCollector = false;
    m_stopAfterFirstHit = false;
}

hkCpuWorldRayCastCollector::hkCpuWorldRayCastCollector()
{
    m_fixedBufferCollector = HK_NULL;
    resetHitInfo();
}

void hkCpuWorldRayCastCollector::resetHitInfo()
{
    m_hitFraction = 1.0f;
    m_hit = false;
}

hkBool hkCpuWorldRayCastCollector::hasHit()
{
    return m_hit;
}

float hkCpuWorldRayCastCollector::getHitFraction()
{
    return m_hitFraction;
}

float hkCpuWorldRayCastCollector::addBroadPhaseHandle(hkpBroadPhaseHandle const * broadPhaseHandle, int castIndex)
{
    hkpCollidable const * collidable = static_cast<hkpCollidable const *>(static_cast<hkpTypedBroadPhaseHandle const *>(broadPhaseHandle)->getOwner());
    testCollidable(collidable);
    return m_hitFraction;
}

hkBool hkCpuWorldRayCastCollector::addMidPhaseHit(unsigned long primitiveId)
{
    hkpCollidable const * collidable = reinterpret_cast<hkpCollidable const *>(primitiveId);
    return testCollidable(collidable);
}

float hkCpuWorldRayCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_hitFraction;
}

float hkCpuWorldRayCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_hitFraction;
}

float hkCpuWorldRayCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_hitFraction;
}

float hkCpuWorldRayCastCollector::addLeaf(hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned int>::Node const * leaf)
{
    hkpCollidable const * collidable = leaf->getLeafData<hkpCollidable const *>();
    testCollidable(collidable);
    return m_hitFraction;
}

hkBool hkCpuWorldRayCastCollector::testCollidable(hkpCollidable const * collidable)
{
    hkpShape const * shape = collidable->getShape();
    hkBool hit(false);

    if (shape && m_filter->isCollisionEnabled(*m_input, *collidable))
    {
        hkTransform const * transform = &collidable->getTransform();
        m_shapeInput.m_from._setTransformedInversePos(*transform, m_input->m_from);
        m_shapeInput.m_to._setTransformedInversePos(*transform, m_input->m_to);

        hkpShapeRayCastOutput output;
        output.m_hitFraction = m_hitFraction;

        if (!m_fixedBufferCollector)
        {
            hkpWorldRayCastOutput * result;
            hit = shape->castRay(m_shapeInput, output);
            if (hit)
            {
                float earlyOutHitFraction;
                result = hkpRayCastJobUtil<hkpWorldRayCastCommand, hkpWorldRayCastOutput>::getNextFreeResult(
                    m_command, m_result, m_nextFreeResult, output.m_hitFraction, earlyOutHitFraction);
                if (result)
                {
                    output.m_normal._setRotatedDir(transform->getRotation(), output.m_normal);
                    hkString::memCpy16NonEmpty(result, &output, sizeof(hkpWorldRayCastOutput) / 16);
                    result->m_rootCollidable = collidable;
                    output.m_hitFraction = m_command->m_stopAfterFirstHit ? 0.0f : output.m_hitFraction;
                    m_hitFraction = (m_command->m_resultsCapacity == 1) ? output.m_hitFraction : earlyOutHitFraction;
                    m_hit = true;
                    m_earlyOutHitFraction.setAll(m_hitFraction);
                }
            }
        }
        else
        {
            shape->castRayWithCollector(m_shapeInput, *collidable, *m_fixedBufferCollector);
            m_command->m_numResultsOut = m_fixedBufferCollector->m_numHits;
            m_earlyOutHitFraction.setAll(m_fixedBufferCollector->m_earlyOutHitFraction);
        }
    }

    return hit;
}

void castRayBroadPhase(hkpBroadPhase const * broadPhase, hkpWorldRayCastCommand * command,
    hkCpuWorldRayCastCollector * collector, hkpFixedBufferRayHitCollector * fixedBufferCollector)
{
    hkpBroadPhase::hkpCastRayInput bpInput;
    bpInput.m_numCasts = 1;
    bpInput.m_from = command->m_rayInput.m_from;
    bpInput.m_toBase = &command->m_rayInput.m_to;

    collector->m_input = &command->m_rayInput;
    collector->m_shapeInput.m_filterInfo = command->m_rayInput.m_filterInfo;
    collector->m_result = command->m_results;
    collector->m_nextFreeResult = command->m_results;
    collector->m_command = command;

    if (command->m_rayInput.m_enableShapeCollectionFilter)
    {
        collector->m_shapeInput.m_rayShapeCollectionFilter = collector->m_filter;
    }
    else
    {
        collector->m_shapeInput.m_rayShapeCollectionFilter = HK_NULL;
    }

    if (command->m_useCollector)
    {
        collector->m_fixedBufferCollector = new (fixedBufferCollector) hkpFixedBufferRayHitCollector(command->m_results, command->m_resultsCapacity);
        registerFixedBufferRayHitCollectorAddRayHitCallbackFunction(hkpFixedBufferRayHitCollector::addRayHitImplementation);
    }
    else
    {
        collector->m_fixedBufferCollector = HK_NULL;
    }

    command->m_results->reset();
    broadPhase->markForRead();
    broadPhase->castRay(bpInput, collector, 0);
    broadPhase->unmarkForRead();
}

hkJobQueue::JobStatus hkCpuWorldRayCastJob(hkJobQueue & queue, hkJobQueue::JobQueueEntry & nextJobOut)
{
    HK_MONITOR_TIMER("TtCollQueryWorldRayCast");

    hkpWorldRayCastJob const & worldRayCastJob = static_cast<hkpWorldRayCastJob const &>(reinterpret_cast<hkJob const &>(nextJobOut));

    if (worldRayCastJob.m_broadPhase && worldRayCastJob.m_kdTree && worldRayCastJob.m_aabbTree && worldRayCastJob.m_extraTree)
    {
        if (hkSingleton<hkError>::getInstance().message(
            hkError::MESSAGE_ASSERT, 0x5c2fc2ed,
            "!worldRayCastJob.m_broadphase || !worldRayCastJob.m_aabbTreeFp || !worldRayCastJob.m_aabbTreeInt16 || !worldRayCastJob.m_kdTree",
            __FILE_HAVOK__, 194))
        {
            __debugbreak();
        }
    }

    if (!worldRayCastJob.m_broadPhase)
    {
        hkpCollisionFilter const * filter = worldRayCastJob.m_collisionInput->m_filter.val();
        int numCommands = worldRayCastJob.m_numCommands;
        hkpWorldRayCastCommand * commandArray = const_cast<hkpWorldRayCastCommand *>(worldRayCastJob.m_commandArray);
        {
            hkLocalArray<hkAabbTreeData::Ray> rays(numCommands);
            rays.setSize(numCommands);
            hkCpuWorldRayCastCollector collectors[4];
            {
                hkpFixedBufferRayHitCollector * fixedBufferCollector = hkAllocateStack<hkpFixedBufferRayHitCollector>(4, HK_NULL);
                for (int i = 0; i < numCommands; ++i)
                {
                    rays[i].setRay(commandArray[i].m_rayInput.m_from, commandArray[i].m_rayInput.m_to);
                }
                for (int i = 0; i < 4; ++i)
                {
                    collectors[i].m_earlyOutHitFraction.setAll(1.0f);
                    collectors[i].m_filter = filter;
                }
                hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb, unsigned short>::castRayFiltering(
                    static_cast<hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> const *>(static_cast<void const *>(worldRayCastJob.m_kdTree)),
                    rays.begin(), commandArray, filter, collectors, fixedBufferCollector, numCommands);
                hkAabbTreeRayCastUtil<hkAabbTreeData::hkAabbTreeAabb16, unsigned short>::castRayFiltering(
                    static_cast<hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const *>(worldRayCastJob.m_aabbTree),
                    rays.begin(), commandArray, filter, collectors, fixedBufferCollector, numCommands);
                hkDeallocateStack(fixedBufferCollector);
            }
        }
        {
            hkKdTree const * kdTree = static_cast<hkKdTree const *>(worldRayCastJob.m_extraTree);
            int numQueries = worldRayCastJob.m_numCommands;
            hkpWorldRayCastCommand * commandArray = const_cast<hkpWorldRayCastCommand *>(worldRayCastJob.m_commandArray);
            hkpFixedBufferRayHitCollector fixedBufferRayHitCollector(HK_NULL, 1);
            for (int i = 0; i < numQueries; ++i)
            {
                hkTreeRayCastJobUtil::castRayKdTree(kdTree, commandArray, filter, &fixedBufferRayHitCollector, HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                commandArray++;
            }
            int numBundleCommands = worldRayCastJob.m_useRayBundles;
            hkpWorldRayCastBundleCommand * bundleCommand = const_cast<hkpWorldRayCastBundleCommand *>(
                static_cast<hkpWorldRayCastBundleCommand const *>(worldRayCastJob.m_rayBundleThreshold));
            for (int i = 0; i < numBundleCommands; ++i)
            {
                hkVector4 earlyOut;
                earlyOut.setAll(1.0f);
                hkTreeRayCastJobUtil::castRayBundleAabbTree<hkAabbTreeData::hkAabbTreeAabb>(
                    static_cast<hkAabbTree<hkAabbTreeData::hkAabbTreeAabb, unsigned short> const *>(static_cast<void const *>(worldRayCastJob.m_kdTree)),
                    bundleCommand, filter, earlyOut, HK_NULL, HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                hkTreeRayCastJobUtil::castRayBundleAabbTree<hkAabbTreeData::hkAabbTreeAabb16>(
                    static_cast<hkAabbTree<hkAabbTreeData::hkAabbTreeAabb16, unsigned short> const *>(worldRayCastJob.m_aabbTree),
                    bundleCommand, filter, earlyOut, HK_NULL, HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                hkTreeRayCastJobUtil::castRayBundleKdTree(
                    kdTree, bundleCommand, filter, earlyOut, HK_NULL, HK_NULL, HK_NULL, HK_NULL, HK_NULL);
                bundleCommand++;
            }
        }
    }
    else
    {
        hkCpuWorldRayCastCollector collector;
        collector.m_filter = worldRayCastJob.m_collisionInput->m_filter.val();
        hkpFixedBufferRayHitCollector fixedBufferCollector(HK_NULL, 1);
        {
            hkpWorldRayCastCommand * commands = const_cast<hkpWorldRayCastCommand *>(worldRayCastJob.m_commandArray);
            for (int i = 0; i < worldRayCastJob.m_numCommands; ++i)
            {
                collector.resetHitInfo();
                castRayBroadPhase(worldRayCastJob.m_broadPhase, commands, &collector, &fixedBufferCollector);
                commands++;
            }
            int numBundles = worldRayCastJob.m_useRayBundles;
            hkpWorldRayCastBundleCommand * bundleCommands = const_cast<hkpWorldRayCastBundleCommand *>(
                static_cast<hkpWorldRayCastBundleCommand const *>(worldRayCastJob.m_rayBundleThreshold));
            for (int i = 0; i < numBundles; ++i)
            {
                for (int j = 0; j < bundleCommands->m_numRays; ++j)
                {
                    hkpWorldRayCastCommand cmd;
                    cmd.m_rayInput = bundleCommands->m_rayInput[j];
                    cmd.m_results = bundleCommands->m_results[j];
                    cmd.m_resultsCapacity = 1;
                    cmd.m_numResultsOut = 0;
                    cmd.m_useCollector = bundleCommands->m_useCollector;
                    collector.resetHitInfo();
                    castRayBroadPhase(worldRayCastJob.m_broadPhase, &cmd, &collector, &fixedBufferCollector);
                    bundleCommands->m_numResultsOut[j] = cmd.m_numResultsOut;
                }
                bundleCommands++;
            }
        }
    }

    HK_MONITOR_TIMER("Et");

    return queue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

/* ---------- private code */
