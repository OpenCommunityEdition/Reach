/* ---------- headers */

#include "havok\hkpcollide\hkpCpuPairGetClosestPointsJob.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkPadSpuInline.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkWin32CriticalSection.h"
#include "havok/hkpcollide/hkpCollidable.h"
#include "havok/hkpcollide/hkpCollisionDispatcher.h"
#include "havok/hkpcollide/hkpCollisionQueryJobs.h"
#include "havok/hkpcollide/hkpFixedBufferCdPointCollector.h"
#include "havok/hkpcollide/hkpShape.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Query\\Multithreaded\\CollisionQuery\\Cpu\\hkpCpuPairGetClosestPointsJob.cpp"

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

void hkCpuPairGetClosestPointsImplementation(
    hkpPairGetClosestPointsJob const & job,
    hkpProcessCollisionInput const & collisionInput,
    hkpPairGetClosestPointsCommand * commandArray,
    int numCommands)
{
    __declspec(align(16)) char pointBuffer[16 * sizeof(hkpRootCdPoint)];
    hkpFixedBufferCdPointCollector pointCollector(reinterpret_cast<hkpRootCdPoint *>(pointBuffer), 1);
    hkpCollisionInput localInput;

    localInput.m_tolerance = job.m_tolerance;
    localInput.m_dispatcher = collisionInput.m_dispatcher;
    localInput.m_filter = collisionInput.m_filter;

    hkpPairGetClosestPointsCommand * currentCmd = commandArray;
    for (int i = 0; i < numCommands; ++i)
    {
        hkpShape const * shapeA = currentCmd->m_collidableA->getShape();
        hkpShape const * shapeB = currentCmd->m_collidableB->getShape();

        new (&pointCollector) hkpFixedBufferCdPointCollector(reinterpret_cast<hkpRootCdPoint *>(pointBuffer), currentCmd->m_resultsCapacity);

        hkpCollisionDispatcher::GetClosestPointsFunc closestFunc =
            collisionInput.m_dispatcher->getGetClosestPointsFunc(shapeA->getType(), shapeB->getType());
        closestFunc(*currentCmd->m_collidableA, *currentCmd->m_collidableB, localInput, pointCollector);

        hkpRootCdPoint * outBuffer;
        if (!currentCmd->m_indexIntoSharedResults)
        {
            outBuffer = currentCmd->m_results;
        }
        else
        {
            int numHits = pointCollector.getNumHits();
            int startIndex = hkCriticalSection::atomicExchangeAdd(currentCmd->m_indexIntoSharedResults, numHits);
            if (startIndex + numHits <= currentCmd->m_resultsCapacity)
            {
                outBuffer = currentCmd->m_results + startIndex;
            }
            else
            {
                hkCriticalSection::atomicExchangeAdd(currentCmd->m_indexIntoSharedResults, -numHits);
                outBuffer = 0;
#line 91
                HK_WARN_ONCE(0xaf131e10, "Shared result array's remaining capacity too small. Current results will be dropped.");
            }
        }

        if (outBuffer)
        {
            currentCmd->m_numResultsOut = static_cast<unsigned short>(pointCollector.getNumHits());
            if (currentCmd->m_numResultsOut > 0)
            {
                hkString::memCpy16NonEmpty(outBuffer, pointBuffer, currentCmd->m_numResultsOut * 3);
            }
        }

        ++currentCmd;
    }
}

hkJobQueue::JobStatus hkCpuPairGetClosestPointsJob(hkJobQueue & jobQueue, hkJobQueue::JobQueueEntry & jobInOut)
{
    HK_MONITOR_TIMER("TtCollQueryPairGetClosestPoints");
    hkpPairGetClosestPointsJob const & job = reinterpret_cast<hkpPairGetClosestPointsJob const &>(jobInOut);
    hkCpuPairGetClosestPointsImplementation(
        job,
        *job.m_collisionInput,
        const_cast<hkpPairGetClosestPointsCommand *>(job.m_commandArray),
        job.m_numCommands);
    HK_MONITOR_TIMER("Et");
    return jobQueue.finishJobAndGetNextJob(&jobInOut, jobInOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}

/* ---------- private code */
